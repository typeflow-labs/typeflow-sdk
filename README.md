# TypeFlow Core SDK (`libneuralime_core`)

Embeddable `C99 / C++17` on-device adaptive typing, continuous swipe, and language modeling engine for mobile OEMs, custom operating systems, and air-gapped enterprise environments.

- **Binary footprint**: `~817 KB` native core library (`.so` / `.dll` / `.xcframework`) + `INT8` quantized weights
- **License boundary**: `0% GPL` / `0% Copyleft` (pure first-party `C++17` + MIT-licensed `ONNX Runtime Mobile`)
- **Privacy guarantee**: `0` network sockets, `100%` local CPU/NPU execution
- **Public ABI**: [`include/neuralime_sdk.h`](include/neuralime_sdk.h) (`ABI 0x00010500`, thread-safe opaque handles)

---

## Target Platforms & Included Adapters

1. **Huawei HarmonyOS NEXT (`ArkTS / N-API`)** — [`adapters/harmonyos_napi/neuralime_ohos_napi.cpp`](adapters/harmonyos_napi/neuralime_ohos_napi.cpp)
   Direct native binding for `InputMethodExtensionAbility` with zero JVM or Android dependencies.
2. **Aurora OS / Embedded Linux (`Qt5 / Qt6 / Maliit`)** — [`adapters/aurora_linux_qt/NeuralImeQtAdapter.hpp`](adapters/aurora_linux_qt/NeuralImeQtAdapter.hpp)
   Header-only RAII wrapper supporting instant enterprise MDM glossary injection (`preloadCorporateGlossary`) with autocorrect immunity shields.
3. **Android AOSP / OEM System Keyboards (`arm64-v8a`, `x86_64`)**
   Zero-copy initialization from `AAssetManager` or memory-mapped ROM partitions (`NeuralImeConfig`). Reference Android integration is available in [`typeflow-labs/typeflow`](https://github.com/typeflow-labs/typeflow).

---

## Core Capabilities

- **984k Clean Bilingual CSR Prefix Trie (`RU + EN`)**: pruned of web-corpus misspellings (`0` leaked dictionary typos), supporting motor-adjacency, phonetic Russian orthography, missing-space compound splitting (`хотябы` -> `хотя бы`), and zero-globe cross-layout recovery (`ghbdtn` -> `привет`, `вщслук` -> `docker`).
- **Continuous-Time Swipe Decoder (`Conformer-Liquid CfC INT8`)**: models physical inter-sample elapsed time `dt` directly in closed-form continuous-time gates to separate fast transit across intermediate keys from micro-dwell pauses on target corners.
- **Live On-Device Continual Learning (`10-Layer DoRA-Ada TTT` + `Motor-TTT`)**: adapts fast rank-decomposed transformer weights and per-finger spatial hitbox offsets directly during typing (`~20 ms` per commit step, `0` background battery drain), with instant contrastive rollback on `Backspace`.
- **Slavic Zero-Shot Morphological Synthesis**: learning a single out-of-vocabulary Russian noun or verb stem automatically enables tap and swipe decoding across productive case and tense inflections.
- **Cross-OTA Memory Continuity (`NUP6` + `GPT-Ada` Rescaling)**: preserves learned user LoRA weights across firmware/model updates via 32-probe orthogonal gradient calibration.

---

## Reproducible Benchmarks

### 1. Live Paired Benchmark vs. Google Gboard `15.1` (`Pixel 8`, `Android 16`, `369` paired cases)

Identical touch coordinates and swipe trajectories replayed against release **Google Gboard `15.1.08.726012951`** (`en-US + ru-RU` Multilingual with downloaded `Delight5 / Glide` packs) and **TypeFlow Core SDK**:

| Evaluation Slice (`369` paired samples) | Google Gboard 15.1 (Commit) | TypeFlow Core SDK (Commit / Top-3) | Delta (Commit) |
| :--- | :---: | :---: | :---: |
| Conversational & IT slang preservation (`N=20`, `0%` corruption target) | `70.00%` | **`100.00%`** (`0%` FPR) | **`+30.00 pp`** |
| Valid dictionary words preservation (`N=50`, `RUSpell / Med / GitHub`) | `96.00%` | **`100.00%`** (`0%` FPR) | **`+4.00 pp`** |
| Zero-Globe cross-layout & `RU <-> EN` code-switch (`N=16`) | `37.50%` | **`100.00%` / `100.00%`** | **`+62.50 pp`** |
| Zero-Shot Russian case inflection of newly learned OOV stems (`N=8`) | `0.00%` | **`87.50%` / `100.00%`** | **`+87.50 pp`** |
| 2-Shot OOV adaptation in base form (`N=8`) | `87.50%` | **`100.00%` / `100.00%`** | **`+12.50 pp`** |
| Missing-space Russian compounds (`N=28`, e.g. `хотябы` -> `хотя бы`) | `46.43%` | **`78.57%` / `85.71%`** | **`+32.14 pp`** |
| Phonetic Russian spelling errors (`N=39`) | `56.41%` | **`66.67%` / `79.49%`** | **`+10.26 pp`** |
| Transpositions, omissions & triple-letter typos (`N=40`) | `72.50%` | **`82.50%` / `87.50%`** | **`+10.00 pp`** |
| Real-word contextual grammar errors (`N=35`) | `34.29%` | **`37.14%` / `77.14%`** | **`+2.85 pp`** |
| Physical Russian swipe trajectories (`NeuroSwipe`, `N=45`) | `80.00%` | **`80.00%` / `86.67%`** | `0.00 pp` (Parity) |
| Adjacent-key motor typos (`N=35`) | **`97.14%`** | `94.29%` / **`97.14%`** | `-2.85 pp` (Top-3 parity) |

### 2. External Multi-Corpus Stress Suite (`4,053` cases via `C99 ABI`)

Tested across `RUSpellRU`, `SocialMediaRU`, `GitHubTypoRU`, `MedSpellcheckerRU`, `GitHubTypoEN`, `NeuroSwipe`, and `FUTO Swipe`:
- **Valid-word preservation (`1,035` in-vocabulary domain words)**: `99.90%` (`FPR = 0.097%`)
- **Physical `EN` swipes (`FUTO Swipe`)**: `91.45%` Top-1 / `95.81%` Top-3
- **Physical `RU` swipes (`NeuroSwipe`)**: `85.11%` Top-1 / `91.59%` Top-3
- **Median CPU decode latency (`P50`)**: `26.5 ms` tap · `24.4 ms` swipe · `20.0 ms` online TTT update

---

## Minimal C99 Integration Example

```c
#include "neuralime_sdk.h"

NeuralImeHandle* engine = NULL;
NeuralImeConfig cfg = { .struct_size = sizeof(NeuralImeConfig) };
cfg.swipe_onnx_path  = "/system/etc/typeflow/swipe_encoder_cfc_int8.onnx";
cfg.lm_onnx_path     = "/system/etc/typeflow/context_reranker_v3_int8.onnx";
cfg.lexicon_bin_path = "/system/etc/typeflow/neural_lexicon_v4.bin";
cfg.bpe_bin_path     = "/system/etc/typeflow/neural_bpe_v4.bin";
cfg.user_capsule_path = "/data/user/0/com.oem.keyboard/files/user_memory.nup";

if (neuralime_create(&cfg, &engine) == NEURALIME_OK) {
    NeuralImeDecodeResult res = {0};
    neuralime_decode_taps(engine, NULL, 0, "привнт", "всем", &res);
    // res.candidates[0].word_utf8 -> "привет", res.should_auto_correct -> 1
}
```

## Commercial Evaluation & Licensing

This repository contains the public C99 header, OS integration adapters, SBOM manifest ([`COMMERCIAL_COMPLIANCE_MANIFEST.json`](COMMERCIAL_COMPLIANCE_MANIFEST.json)), and benchmark summaries. Binary evaluation builds (`arm64-v8a`, `x86_64`, `HarmonyOS NEXT`, `Aurora OS`) and source licensing are provided under commercial evaluation agreements via [TypeFlow Labs](https://github.com/typeflow-labs).
