# Licences of the tools that made the assets

The licence texts below are the copies pinned for Neon Bulwark (retrieved **2026-11-26** from the sources named at
the top of each file; the same model files made this game's assets). What each model made, with prompts and seeds,
is in [../SOURCES.md](../SOURCES.md).

| Assets | Model / tool | Licence | File |
|---|---|---|---|
| Sprites, backgrounds, grove depth layers (`sprites/`, `backgrounds/`, `groves/`) | Z-Image-Turbo (Tongyi-MAI), weights from the ComfyUI repackage `Comfy-Org/Z-Image-Turbo` (tagged apache-2.0), downloaded 2026-11-17 | Apache 2.0 | [z-image-turbo_LICENSE.txt](z-image-turbo_LICENSE.txt) |
| The Coil head (`sprites/coil_head.png`), edited from the Coil segment | Qwen-Image-Edit-2509 (Qwen team, Alibaba), weights `qwen_image_edit_2509_fp8mixed` from `Comfy-Org/Qwen-Image-Edit_ComfyUI` (tagged apache-2.0), verified 2026-11-27 | Apache 2.0 | [qwen-image-edit-2509_LICENSE.txt](qwen-image-edit-2509_LICENSE.txt) |
| Music loops (`music/*.ogg`) | ACE-Step 1.5 turbo, weights from `Comfy-Org/ACE-Step-1.5` (tagged apache-2.0), downloaded 2026-11-22 | MIT (upstream `ace-step/ACE-Step-1.5`, since 2026-01-16) | [ace-step-1.5_LICENSE.txt](ace-step-1.5_LICENSE.txt) |
| Cut-outs of the grove depth layers (`groves/*_tree_*.png`) | BiRefNet (Peng Zheng et al., github.com/ZhengPeng7/BiRefNet), local `birefnet.safetensors` run through ComfyUI's loader on the CPU, verified 2026-11-28 | MIT | [birefnet_LICENSE.txt](birefnet_LICENSE.txt) |
| 4K upscaling of the backdrops and the grove depth layers (`groves/`) | 4xNomosWebPhoto_RealPLKSR by Philip Hofmann (github.com/Phhofm/models), RealPLKSR architecture | CC BY 4.0 (attribution in THIRD-PARTY-NOTICES.md) | [4xNomosWebPhoto_RealPLKSR.txt](4xNomosWebPhoto_RealPLKSR.txt) |

Sound effects are synthesised in code (`src/audio/sfx.c`); no third-party audio ships. No video model has made a
shipped asset yet (Wan 2.2: its text is pinned when it does). BiRefNet made its first shipped asset on 2026-11-28
(the grove trees, reviewed).
