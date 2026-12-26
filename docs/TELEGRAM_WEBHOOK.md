# Telegram webhook bridge (Vercel)

## Deployment

Deploy the repository api/ directory as Vercel Python Functions. The function route is POST /api/telegram_webhook. No long-running server or third-party Python package is required.

Configure these Vercel environment variables for Production:

| Variable | Purpose |
|---|---|
| GITHUB_REPOSITORY | Dracko8891/Sino-Mudo-3D- |
| GH_DISPATCH_TOKEN | Fine-grained GitHub token with Contents: Read and write on this repository |
| TELEGRAM_WEBHOOK_SECRET | Random secret (1-256 chars) used by Telegram's webhook header |
| TG_ALLOWED_CHAT_IDS | Comma-separated numeric Telegram chat IDs allowed to issue commands |

The webhook fails closed if the chat allowlist is empty. Do not put tokens in source code, commit history, Telegram messages, or this document.

## Register the Telegram webhook

After deploying, register the HTTPS function URL with Telegram using setWebhook. Supply the same secret configured as TELEGRAM_WEBHOOK_SECRET as the secret_token parameter. Enter the bot token and webhook secret locally as environment variables; do not paste them into a repository file or chat.

Telegram sends X-Telegram-Bot-Api-Secret-Token on each update. The function validates that header, checks the chat ID allowlist, accepts text messages only, and dispatches a telegram-command repository event to GitHub.

## Execution path

1. Telegram sends a message to the Vercel function.
2. The function validates the webhook secret and allowed chat ID.
3. It calls POST /repos/{owner}/{repo}/dispatches with event_type=telegram-command.
4. The default-branch workflow .github/workflows/telegram_bridge.yml calls the reusable workflow from production/unreal-engine-foundation.
5. The reusable workflow checks out the PR branch and runs scripts/router.py; GPU jobs are pushed to a private Kaggle kernel.
6. Kaggle emits kaggle-done; the same default-branch bridge delegates to the reusable callback workflow, which records the result and replies in Telegram.

## Manual fallback

The GitHub Actions page exposes Sino Mudo Telegram Bridge → Run workflow. Enter the command and routing mode. This path does not require Vercel or Telegram.

## Security and operational notes

- Use a dedicated fine-grained token restricted to this repository. GitHub's automatically generated GITHUB_TOKEN is not available inside Vercel; the Vercel secret is intentionally named GH_DISPATCH_TOKEN to avoid that ambiguity.
- Rotate the token if it is exposed. Do not enable public commands by leaving TG_ALLOWED_CHAT_IDS empty.
- The endpoint does not acknowledge delivery in Telegram itself; the existing workflow/router sends task status messages when TG_BOT_TOKEN is configured in GitHub Actions.
- The Kaggle worker remains a separate stage. A GPU reservation alone is not evidence of GPU computation.
