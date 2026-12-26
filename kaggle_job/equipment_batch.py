"""Kaggle CUDA equipment PBR batch with secure repository_dispatch callback."""
from __future__ import annotations
import json, os, pathlib, random
import numpy as np
from PIL import Image
ROOT=pathlib.Path("/kaggle/working")
def secret(name):
    if os.environ.get(name): return os.environ[name]
    try:
        from kaggle_secrets import UserSecretsClient
        return UserSecretsClient().get_secret(name)
    except Exception: return ""
def main():
    plan_path=pathlib.Path("task_plan.json")
    if not plan_path.is_file():
        candidates=list(pathlib.Path("/kaggle/input").rglob("task_plan.json"))
        if not candidates: raise FileNotFoundError("task_plan.json was not mounted into the Kaggle kernel.")
        plan_path=candidates[0]
    plan=json.loads(plan_path.read_text(encoding="utf-8"))
    size=int(plan.get("resolution",512))
    if size!=512: raise ValueError("PBR maps must be 512x512.")
    ROOT.mkdir(parents=True,exist_ok=True)
    try:
        import torch
        cuda=torch.cuda.is_available()
    except Exception: torch=None; cuda=False
    materials={"aged_steel":(112,132,148),"oxidized_copper":(116,75,52),"gothic_sapphire":(38,68,142)}
    result={}
    for i,(name,rgb) in enumerate(materials.items()):
        out=ROOT/"equipment_pbr"/name; out.mkdir(parents=True,exist_ok=True)
        if cuda:
            g=torch.Generator(device="cuda").manual_seed(260126+i)
            noise=(torch.rand((size,size),device="cuda",generator=g)*16-8).cpu().numpy().astype(np.int16)
        else:
            rng=random.Random(260126+i)
            noise=np.array([[rng.randrange(-8,9) for _ in range(size)] for _ in range(size)],dtype=np.int16)
        arrays={
          "basecolor":np.stack([np.clip(noise+c,0,255) for c in rgb],axis=2),
          "normal":np.stack([np.clip(128+noise,0,255),np.clip(128-noise,0,255),np.full_like(noise,250)],axis=2),
          "orm":np.stack([np.full_like(noise,255),np.clip(128+noise,0,255),np.full_like(noise,32)],axis=2)}
        for kind,arr in arrays.items(): Image.fromarray(arr.astype(np.uint8),"RGB").save(out/(kind+".png"),optimize=True)
        result[name]=[str(p.relative_to(ROOT)) for p in sorted(out.glob("*.png"))]
    report={"status":"completed","cuda":cuda,"resolution":size,"materials":result}
    (ROOT/"manifest.json").write_text(json.dumps(report,indent=2)+"\n")
    token=secret("GH_CALLBACK_TOKEN")
    if not token: raise RuntimeError("Configure GH_CALLBACK_TOKEN as a Kaggle Secret.")
    import requests
    payload={"event_type":"equipment-assets-ready","client_payload":{"kernel_id":plan["kernel_id"],"branch":plan["branch"],"resolution":size}}
    r=requests.post("https://api.github.com/repos/Dracko8891/Sino-Mudo-3D-/dispatches",
      headers={"Authorization":"Bearer "+token,"Accept":"application/vnd.github+json","X-GitHub-Api-Version":"2022-11-28"},
      json=payload,timeout=30)
    r.raise_for_status()
    print(json.dumps({"status":"callback_sent","cuda":cuda,"kernel_id":plan["kernel_id"]}))
if __name__=="__main__": main()
