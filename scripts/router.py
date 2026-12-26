from __future__ import annotations

import datetime as dt
import json
import os
import random
import re
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any, Literal

from pydantic import BaseModel, ConfigDict, Field, ValidationError


Mode = Literal["light", "kaggle_gpu"]


class TaskPlan(BaseModel):
    model_config = ConfigDict(extra="forbid")

    job_id: str = Field(min_length=8, max_length=64, pattern=r"^[A-Za-z0-9_-]+$")
    mode: Mode
    max_runtime_sec: int = Field(default=300, ge=30, le=43200)
    summary: str = Field(min_length=1, max_length=240)
    inputs: dict[str, Any] = Field(default_factory=dict)
    telegram: dict[str, Any] = Field(default_factory=dict)


def http_json_request(
    url: str,
    payload: dict[str, Any],
    headers: dict[str, str] | None = None,
    timeout: int = 45,
    retries: int = 3,
) -> dict[str, Any]:
    data = json.dumps(payload, ensure_ascii=False, allow_nan=False).encode("utf-8")
    req_headers = {"Content-Type": "application/json", **(headers or {})}

    for attempt in range(retries + 1):
        request = urllib.request.Request(url, data=data, headers=req_headers, method="POST")
        try:
            with urllib.request.urlopen(request, timeout=timeout) as response:
                raw = response.read().decode("utf-8")
                result = json.loads(raw) if raw else {}
                if not isinstance(result, dict):
                    raise RuntimeError("A API retornou um JSON fora do formato de objeto.")
                return result
        except urllib.error.HTTPError as exc:
            # Never echo the URL or response body: Telegram URLs contain the bot token.
            if exc.code in (429, 500, 502, 503, 504) and attempt < retries:
                retry_after = exc.headers.get("Retry-After") if exc.headers else None
                try:
                    delay = min(60.0, max(0.0, float(retry_after))) if retry_after else (2**attempt) + random.uniform(0.1, 0.7)
                except ValueError:
                    delay = (2**attempt) + random.uniform(0.1, 0.7)
                time.sleep(delay)
                continue
            raise RuntimeError(f"Falha HTTP {exc.code} ao chamar serviço externo.") from None
        except (urllib.error.URLError, TimeoutError) as exc:
            if attempt < retries:
                time.sleep((2**attempt) + random.uniform(0.1, 0.7))
                continue
            raise RuntimeError("Falha de rede ao chamar serviço externo.") from None
        except (UnicodeDecodeError, json.JSONDecodeError) as exc:
            raise RuntimeError("O serviço externo retornou uma resposta inválida.") from None

    raise RuntimeError("Esgotaram-se as tentativas de comunicação.")


def send_telegram(
    chat_id: int | str | None,
    text: str,
    reply_to: int | None = None,
) -> bool:
    token = os.environ.get("TG_BOT_TOKEN", "").strip()
    if not token or chat_id is None or str(chat_id).strip() == "":
        return False

    payload: dict[str, Any] = {"chat_id": chat_id, "text": text[:4000]}
    if reply_to is not None:
        payload["reply_to_message_id"] = reply_to

    response = http_json_request(
        f"https://api.telegram.org/bot{token}/sendMessage",
        payload=payload,
        timeout=20,
        retries=2,
    )
    if response.get("ok") is not True:
        raise RuntimeError("Telegram recusou a notificação.")
    return True


def call_llm_plan(
    command: str,
    forced_mode: str,
    job_id: str,
) -> tuple[TaskPlan, str]:
    base_url = os.environ.get(
        "LLM_BASE_URL", "https://integrate.api.nvidia.com/v1"
    ).rstrip("/")
    api_key = os.environ.get("NVIDIA_API_KEY", "").strip()
    if not api_key:
        raise RuntimeError("NVIDIA_API_KEY não está configurada.")

    model = os.environ.get(
        "LLM_MODEL", "nvidia/nemotron-3-ultra-550b-a55b"
    ).strip()

    system_prompt = (
        "Você roteia tarefas para um agente assíncrono. Responda somente JSON válido. "
        "Campos: mode (light ou kaggle_gpu), max_runtime_sec (30..43200), "
        "summary (até 240 caracteres), inputs (objeto), light_answer (texto). "
        "A única operação Kaggle GPU implementada é generate_pbr_materials. "
        "Use kaggle_gpu somente quando o pedido for gerar mapas PBR procedurais "
        "para os materiais basalt_absorptive, slate_conductive e aged_copper. "
        "Nesse caso, inputs deve conter operation=generate_pbr_materials, "
        "resolution (256, 512, 1024 ou 2048), materials (lista dos IDs permitidos) "
        "e seed inteiro. Para qualquer outra tarefa, use light e explique que "
        "o worker GPU específico ainda não existe. Não invente entradas nem "
        "afirme que um processamento foi executado."
    )
    user_prompt = (
        f"job_id={job_id}\nforced_mode={forced_mode}\ncommand={command}"
    )

    response = http_json_request(
        f"{base_url}/chat/completions",
        payload={
            "model": model,
            "temperature": 0.2,
            "response_format": {"type": "json_object"},
            "messages": [
                {"role": "system", "content": system_prompt},
                {"role": "user", "content": user_prompt},
            ],
        },
        headers={"Authorization": f"Bearer {api_key}"},
        timeout=90,
        retries=3,
    )
    try:
        content = response["choices"][0]["message"]["content"]
        parsed = json.loads(content)
    except (KeyError, IndexError, TypeError, json.JSONDecodeError):
        raise RuntimeError("A resposta do modelo não contém um plano JSON válido.") from None
    if not isinstance(parsed, dict):
        raise RuntimeError("O plano retornado pelo modelo não é um objeto JSON.")

    if forced_mode not in ("auto", "light", "kaggle_gpu"):
        raise ValueError("Modo inválido. Use auto, light ou kaggle_gpu.")
    selected_mode: Mode = (
        forced_mode if forced_mode in ("light", "kaggle_gpu")
        else ("kaggle_gpu" if parsed.get("mode") == "kaggle_gpu" else "light")
    )
    runtime = int(parsed.get("max_runtime_sec", 3600 if selected_mode == "kaggle_gpu" else 120))
    task_inputs = parsed.get("inputs") if isinstance(parsed.get("inputs"), dict) else {"command": command}
    if selected_mode == "kaggle_gpu" and task_inputs.get("operation") != "generate_pbr_materials":
        raise RuntimeError(
            "O worker Kaggle GPU só aceita generate_pbr_materials; "
            "a tarefa solicitada não corresponde ao processamento implementado."
        )
    plan = TaskPlan(
        job_id=job_id,
        mode=selected_mode,
        max_runtime_sec=max(30, min(runtime, 43200)),
        summary=str(parsed.get("summary") or command[:240]),
        inputs=task_inputs,
    )
    return plan, str(parsed.get("light_answer") or "")[:3500]


def main() -> None:
    raw_payload = os.environ.get("PAYLOAD_JSON", "{}")
    try:
        payload = json.loads(raw_payload)
    except json.JSONDecodeError:
        raise ValueError("PAYLOAD_JSON não contém JSON válido.") from None
    if not isinstance(payload, dict):
        raise ValueError("O payload precisa ser um objeto JSON.")

    command = str(payload.get("command") or payload.get("body") or "").strip()
    if not command:
        raise ValueError("Payload sem 'command'.")

    forced_mode = str(payload.get("mode") or "auto").strip().lower()
    if command.startswith("/gpu " ) or command == "/gpu":
        forced_mode = "kaggle_gpu"
        command = command[4:].strip()
    elif command.startswith("/light ") or command == "/light":
        forced_mode = "light"
        command = command[6:].strip()
    elif forced_mode == "gpu":
        forced_mode = "kaggle_gpu"
    if not command:
        raise ValueError("Comando vazio após remover o prefixo de modo.")
    if forced_mode not in ("auto", "light", "kaggle_gpu"):
        raise ValueError("Modo inválido. Use auto, light ou kaggle_gpu.")

    chat_id = payload.get("chat_id")
    message_id = payload.get("message_id")
    job_id = dt.datetime.now(dt.timezone.utc).strftime("%Y%m%dT%H%M%S") + f"_{random.SystemRandom().randrange(100000, 999999)}"

    try:
        plan, light_answer = call_llm_plan(command, forced_mode, job_id)
    except (ValidationError, KeyError, ValueError, RuntimeError) as exc:
        try:
            send_telegram(chat_id, f"[{job_id}] Falha no roteamento: {exc}", reply_to=message_id)
        except Exception:
            pass
        raise

    plan.telegram = {
        "chat_id": chat_id,
        "message_id": message_id,
        "repo": os.environ.get("GITHUB_REPOSITORY", ""),
        "target_ref": os.environ.get("AGENT_TARGET_REF", "production/unreal-engine-foundation"),
    }

    if plan.mode == "light":
        output_dir = Path("outputs")
        output_dir.mkdir(parents=True, exist_ok=True)
        (output_dir / f"{job_id}.json").write_text(
            json.dumps(
                {
                    "job_id": job_id,
                    "mode": "light",
                    "command": command,
                    "summary": plan.summary,
                    "answer": light_answer,
                    "created_at": dt.datetime.now(dt.timezone.utc).isoformat(),
                },
                ensure_ascii=False,
                indent=2,
            ),
            encoding="utf-8",
        )
        send_telegram(
            chat_id,
            f"[{job_id}] {plan.summary}\n\n{light_answer or 'Tarefa roteada.'}",
            reply_to=message_id,
        )
    else:
        plan_path = Path("kaggle_job/tasks") / job_id / "task_plan.json"
        plan_path.parent.mkdir(parents=True, exist_ok=True)
        plan_path.write_text(
            json.dumps(plan.model_dump(), ensure_ascii=False, indent=2),
            encoding="utf-8",
        )
        send_telegram(
            chat_id,
            f"[{job_id}] Tarefa aceita para envio ao Kaggle GPU: {plan.summary}",
            reply_to=message_id,
        )

    output_file = os.environ.get("GITHUB_OUTPUT")
    if output_file:
        with open(output_file, "a", encoding="utf-8") as handle:
            handle.write(f"mode={plan.mode}\njob_id={job_id}\n")
    print(json.dumps({"job_id": job_id, "mode": plan.mode, "summary": plan.summary}, ensure_ascii=False))


if __name__ == "__main__":
    main()
