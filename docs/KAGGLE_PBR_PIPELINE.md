# Sino Mudo — CUDA PBR material generation on Kaggle

## Implemented GPU workload

The Kaggle worker now supports one explicit GPU operation: generate_pbr_materials. It creates original, deterministic, tileable procedural PBR texture sets for the three architectural material families in docs/VISUAL_IDENTITY_BIBLE.md:

- basalt_absorptive — matte porous basalt, palette based on #20272A.
- slate_conductive — cold slate with subtle directional grooves, palette based on #40545A.
- aged_copper — oxidized copper/patina, palette based on #315B56.

This is a procedural art starting point, not a scanned or physically calibrated material. The generated roughness, normal, height and AO maps are synthetic estimates and must pass visual review in Unreal before production use.

## Task plan

The router must send an explicit operation. The worker rejects any other GPU operation instead of silently running a placeholder.

Example inputs:

    {
      "operation": "generate_pbr_materials",
      "resolution": 1024,
      "materials": [
        "basalt_absorptive",
        "slate_conductive",
        "aged_copper"
      ],
      "seed": 260126
    }

Supported resolutions: 256, 512, 1024 and 2048. The default is 1024. Unknown material IDs, duplicate IDs, invalid seeds and unsupported operations are rejected.

## CUDA and reporting

- Requires PyTorch CUDA and a visible device at cuda:0.
- There is deliberately no CPU fallback. If torch.cuda.is_available() is false, the worker fails and reports that CUDA was unavailable.
- The report records the actual CUDA device name, torch.cuda.memory_allocated(), torch.cuda.max_memory_allocated(), output file count, resolution, material count and elapsed time.
- VRAM values are read from the CUDA runtime after real tensor generation; the worker does not allocate dummy buffers to fake GPU usage.
- The worker uses the GPU for periodic procedural noise, material height/color/roughness construction, normal derivation and ambient-occlusion estimation.

## Outputs

For each material, the kernel writes:

- base_color.png
- roughness.png
- metallic.png
- normal.png
- height.png
- ao.png

It also writes sino_mudo_pbr/manifest.json, output_result.json and worker_report.json. The dispatch workflow downloads Kaggle outputs and publishes them as a GitHub Actions artifact named sino-mudo-pbr-JOB_ID.

Generated files are not automatically copied into the Unreal project. Review tiling seams, channel interpretation, roughness response, normal orientation, visual scale, texture memory and target-hardware performance before import.

## NVIDIA Nemotron

After successful generation, the worker optionally sends only aggregate runtime metadata (not the texture pixels or private Unreal assets) to:

- Endpoint: https://integrate.api.nvidia.com/v1/chat/completions
- Model: nvidia/nemotron-3-ultra-550b-a55b

Configure Kaggle Secret NVIDIA_API_KEY to enable the in-kernel request. The report records connected, missing_secret, http_error or request_error, with HTTP status and latency when available. A missing Kaggle secret does not fabricate a successful API response; it is reported separately from the CUDA generation status.

The Telegram router itself also calls Nemotron using the GitHub Actions secret NVIDIA_API_KEY to create and validate the task plan. GitHub secrets are not forwarded automatically to Kaggle.

## Security and scope

- Kaggle kernel remains private and internet-enabled only for required API/callback traffic.
- GitHub callback credentials are read from Kaggle Secret GH_CALLBACK_TOKEN.
- No competition submission, dataset publication, automatic Unreal import or Unreal build is performed.
- No source assets, maps, binaries or private project files are uploaded to NVIDIA.
