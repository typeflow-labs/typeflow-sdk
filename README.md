# TypeFlow Core SDK (`libneuralime_core` — `v1.9.0`)

Embeddable `C99 / C++17` on-device adaptive typing, topological continuous swipe, and continual language modeling engine for mobile OEMs, custom operating systems, and air-gapped enterprise environments.

- **Release / ABI**: **`v1.9.0`** · [`include/neuralime_sdk.h`](include/neuralime_sdk.h) (**`ABI 0x00010900`**, thread-safe opaque handles)
- **Binary footprint**: `~820 KB` native core library (`.so` / `.dll` / `.xcframework`) + `INT8` quantized weights (`140 KB` Stage-2 `SwipeCurveTopoAE` optional topology module)
- **License & IP hygiene**: **`0% GPL` / `0% Copyleft`** (first-party `C++17` + MIT `ONNX Runtime Mobile 1.20.0`), with explicit runtime **`strict_commercial_cc0`** (`NIME_STRICT_CC0=1`) enforcement preventing accidental loading of research-only non-commercial weights
- **Privacy guarantee**: **`0`** network sockets, **`100%`** local CPU/NPU execution

---

## Target Platforms & Included Adapters

1. **Huawei HarmonyOS NEXT (`ArkTS / OpenHarmony N-API`)** — [`adapters/harmonyos_napi/neuralime_ohos_napi.cpp`](adapters/harmonyos_napi/neuralime_ohos_napi.cpp)
   Direct native binding for `InputMethodExtensionAbility` with zero JVM or Android dependencies (verified in CI against [`ci/stubs/napi/native_api.h`](ci/stubs/napi/native_api.h)).
2. **Aurora OS / Embedded Linux (`Qt5 / Qt6 / Maliit`)** — [`adapters/aurora_linux_qt/NeuralImeQtAdapter.hpp`](adapters/aurora_linux_qt/NeuralImeQtAdapter.hpp)
   Header-only RAII wrapper supporting instant enterprise MDM glossary injection (`preloadCorporateGlossary`) with autocorrect immunity shields.
3. **Android AOSP / OEM System Keyboards (`arm64-v8a`, `x86_64`)**
   Zero-copy initialization from `AAssetManager` or memory-mapped ROM partitions (`NeuralImeConfig`). Reference open-source Android UI shell & signed APK releases are published at [`typeflow-labs/typeflow`](https://github.com/typeflow-labs/typeflow).

---

## `v1.9.0` Capabilities & C99 ABI Additions

- **90-Channel Topological Swipe Representation (`Topo90` + `SwipeCurveTopoAE`)**:
  Combines continuous-time `Conformer-Liquid CfC INT8` gesture dynamics with 90-channel biomechanical key-field geometry (`NEURALIME_TOPO90_DIM = 90`, `NEURALIME_TOPO90_MAX_FRAMES = 96`) and a `140 KB` 28-point arc-length curve topology encoder (`NEURALIME_CURVE_ARC_PTS = 28`, Lévy signed area & Morse turning invariants) to separate mirror-ambiguous trajectories.
- **Deterministic C-ABI Feature Extractors (`100% Train == Inference` Bit-Parity)**:
  - `neuralime_extract_swipe_topo90(...)` — deterministic `C99` extraction of `[T, 90]` topological swipe frames directly from raw `(x, y, t_ms)` touch streams and physical `NeuralImeKeyBox` layouts.
  - `neuralime_extract_curve_tokens_28x8(...)` — deterministic `C99` extraction of `[28, 8]` arc-length curve tokens, normalized `[28, 2]` polyline points, and `21`-dim `SHPD(2)` tangent descriptors.
- **Strict Commercial `CC0` Guard (`strict_commercial_cc0`)**:
  Setting `cfg.strict_commercial_cc0 = 1` in `NeuralImeConfig` (or `NIME_STRICT_CC0=1` in the host environment) enforces strict commercial-clean asset loading (`0` implicit sibling `CC-BY-NC` decoder auto-discovery), while explicit `cfg.topo_ae_bin_path` supports first-party OEM topology bundles.
- **984k Clean Bilingual CSR Prefix Trie (`RU + EN`)**: pruned of web-corpus misspellings (`0.0%` valid-word corruption on Gboard-369), supporting motor-adjacency, phonetic Russian orthography, missing-space compound splitting (`хотябы` -> `хотя бы`), and zero-globe cross-layout recovery (`ghbdtn` -> `привет`, `вщслук` -> `docker`).
- **Live On-Device Continual Learning (`10-Layer DoRA-Ada TTT` + `Motor-TTT` + `NUP6`)**: adapts fast rank-decomposed transformer weights and per-finger spatial hitbox offsets directly during typing (`~20 ms` per commit, `0` background drain, instant `Backspace` rollback, `11 / 11` `SSS-Bench` suites passed), with cross-OTA memory preservation (`NUP6`).

---

## Verified `v1.9.0` Benchmarks (`Zero-Env` C99 ABI Oracles)

### 1. Paired Head-to-Head Suite vs. Google Gboard `15.1` (`369` paired cases)

- **Overall exact commit accuracy (`Gboard-369`)**: **`314 / 369` (`85.10%`)**
- **Valid in-vocabulary preservation (`N=50`, `RUSpell / Med / GitHub`)**: **`100.00%`** (`0.0%` FPR vs. Gboard `4.0%` FPR)
- **Conversational & IT slang preservation (`N=20`)**: **`100.00%`** (`0.0%` FPR vs. Gboard `30.0%` FPR)
- **Zero-Globe cross-layout & `RU <-> EN` code-switch (`N=16`)**: **`100.00%`** Commit / **`100.00%`** Top-3 (vs. Gboard `37.50%`)
- **Zero-Shot Russian case inflection of newly learned OOV stems (`N=8`)**: **`87.50%`** Commit / **`100.00%`** Top-3 (vs. Gboard `0.00%`)

### 2. External Multi-Corpus Stress Suite (`Stress-4080`: `4,080` real-world cases via `C99 ABI`)

Tested across `RUSpellRU`, `SocialMediaRU`, `GitHubTypoRU`, `MedSpellcheckerRU`, `GitHubTypoEN`, `NeuroSwipe` (`RU`), and `FUTO Swipe` (`EN`):
- **Combined `Stress-4080` total accuracy**: **`3,338 / 4,080` (`81.81%`)**
- **Real-world tap decoding (`Stress-2580`)**: **`2,030 / 2,580`** exact commits (`<= 0.10%` false autocorrect on `1,035` valid domain words)
- **Physical human swipe trajectories (`Stress-1500`, `RU + EN`)**: **`1,308 / 1,500` (`87.20%`) Top-1** · **`1,386 / 1,500` (`92.40%`) Top-3**
- **Continual learning & safety (`SSS-Bench`)**: **`11 / 11` suites passed** (`Omni-TTT`, `Ada-LoRA`, `NUP6`, `Backspace` unlearn, `SwipeCurveTopoAE`)

---

## Minimal C99 Integration Example (`ABI 0x00010900`)

```c
#include "neuralime_sdk.h"

NeuralImeHandle* engine = NULL;
NeuralImeConfig cfg = { .struct_size = sizeof(NeuralImeConfig) };
cfg.swipe_onnx_path      = "/system/etc/typeflow/swipe_encoder_cfc_int8.onnx";
cfg.lm_onnx_path         = "/system/etc/typeflow/context_reranker_v3_int8.onnx";
cfg.lexicon_bin_path     = "/system/etc/typeflow/neural_lexicon_v4.bin";
cfg.bpe_bin_path         = "/system/etc/typeflow/neural_bpe_v4.bin";
cfg.user_capsule_path    = "/data/user/0/com.oem.keyboard/files/user_memory.nup";
cfg.topo_ae_bin_path     = NULL; /* Optional first-party SwipeCurveTopoAE bundle */
cfg.strict_commercial_cc0 = 1;   /* Enforce 100% CC0/commercial asset boundary */

if (neuralime_create(&cfg, &engine) == NEURALIME_OK) {
    NeuralImeDecodeResult res = {0};
    neuralime_decode_taps(engine, NULL, 0, "привнт", "всем", &res);
    /* res.candidates[0].word_utf8 -> "привет", res.should_auto_correct -> 1 */
}
```

## Commercial Evaluation & Licensing

This repository publishes the canonical `C99` ABI header, OS integration adapters, CI contract checks (`.github/workflows/sdk-contract-ci.yml`), SBOM compliance manifest ([`COMMERCIAL_COMPLIANCE_MANIFEST.json`](COMMERCIAL_COMPLIANCE_MANIFEST.json)), and benchmark summaries. Binary evaluation builds (`arm64-v8a`, `x86_64`, `HarmonyOS NEXT`, `Aurora OS`) and source licensing are provided under commercial evaluation agreements via [TypeFlow Labs](https://github.com/typeflow-labs).
