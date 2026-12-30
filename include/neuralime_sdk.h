/*
 * NeuralIME Core Commercial Engine SDK — Stable C99 Public ABI
 * Copyright (c) 2026 NeuralIME Authors. All Rights Reserved.
 * License: Proprietary Commercial OEM SDK / Dual-License Ready (0% GPL / 0% Copyleft).
 *
 * Supported Targets:
 *   - Huawei HarmonyOS NEXT (ArkTS N-API / Celia Keyboard Engine Plug-in)
 *   - Android AOSP / OEM System Keyboards (arm64-v8a / x86_64 JNI & NDK)
 *   - Aurora OS / Red OS M / Embedded Linux (Maliit / Qt InputMethod C++17)
 *   - iOS Keyboard Extensions (XCFramework C ABI)
 *   - Windows Desktop & Automated Benchmark Runners (neuralime_core.dll)
 */
#ifndef NEURALIME_SDK_H_
#define NEURALIME_SDK_H_

#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
  #if defined(NEURALIME_SDK_BUILD_DLL)
    #define NEURALIME_API __declspec(dllexport)
  #elif defined(NEURALIME_SDK_SHARED)
    #define NEURALIME_API __declspec(dllimport)
  #else
    #define NEURALIME_API
  #endif
#elif defined(__GNUC__) || defined(__clang__)
  #define NEURALIME_API __attribute__((visibility("default")))
#else
  #define NEURALIME_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define NEURALIME_ABI_VERSION 0x00010900u /* v1.9.0 */
#define NEURALIME_MAX_CANDIDATES 8
#define NEURALIME_MAX_WORD_BYTES 96

typedef enum NeuralImeStatus {
    NEURALIME_OK = 0,
    NEURALIME_ERR_INVALID_ARG = -1,
    NEURALIME_ERR_INIT_FAILED = -2,
    NEURALIME_ERR_IO_FAILED = -3,
    NEURALIME_ERR_NOT_READY = -4,
    NEURALIME_ERR_BUFFER_TOO_SMALL = -5,
    NEURALIME_ERR_INTERNAL = -99
} NeuralImeStatus;

typedef enum NeuralImeAutocorrectMode {
    NEURALIME_AC_CONSERVATIVE = 0,
    NEURALIME_AC_BALANCED     = 1,
    NEURALIME_AC_AGGRESSIVE   = 2
} NeuralImeAutocorrectMode;

typedef enum NeuralImeLexiconOp {
    NEURALIME_LEX_ADD_WORD    = 0,
    NEURALIME_LEX_REMOVE_WORD = 1
} NeuralImeLexiconOp;

/** Opaque thread-safe engine instance (supports multiple independent sessions). */
typedef struct NeuralImeHandle NeuralImeHandle;

/**
 * Initialization descriptor.
 * Supports EITHER zero-copy in-memory buffers (ROM / mmap / AAsset / RawFile)
 * OR filesystem paths (if `*_data == NULL` and `*_path != NULL`).
 */
typedef struct NeuralImeConfig {
    uint32_t struct_size;

    const uint8_t* swipe_onnx_data;
    size_t         swipe_onnx_size;
    const char*    swipe_onnx_path;

    const uint8_t* lm_onnx_data;
    size_t         lm_onnx_size;
    const char*    lm_onnx_path;

    const uint8_t* lexicon_bin_data;
    size_t         lexicon_bin_size;
    const char*    lexicon_bin_path;

    const uint8_t* bpe_bin_data;
    size_t         bpe_bin_size;
    const char*    bpe_bin_path;

    /* Optional TapNet v1 INT8 spatial-temporal encoder */
    const uint8_t* tap_onnx_data;
    size_t         tap_onnx_size;
    const char*    tap_onnx_path;

    /* Optional persistent NUP6 personal adaptation capsule path (NULL = ephemeral RAM only) */
    const char*    user_capsule_path;

    /* Optional explicit Stage-2 SwipeCurveTopoAE NTA1 weights path (NULL = disabled under strict CC0) */
    const char*    topo_ae_bin_path;

    /* 1 = strict B2B/OEM CC0 mode: block auto-loading any sibling NC topo_ae_decoder_v1.bin weights */
    int32_t        strict_commercial_cc0;
} NeuralImeConfig;

/** Physical key hitbox geometry (pixels or normalized [0..1] coordinates). */
typedef struct NeuralImeKeyBox {
    int32_t unicode_codepoint;
    float   center_x;
    float   center_y;
    float   radius_x;
    float   radius_y;
} NeuralImeKeyBox;

/** Single touch sample for tap or continuous swipe gesture. */
typedef struct NeuralImeTouchPoint {
    int32_t x;
    int32_t y;
    int32_t t_ms;
} NeuralImeTouchPoint;

/** Runtime policy & privacy controls. */
typedef struct NeuralImePolicy {
    uint32_t struct_size;
    int32_t  autocorrect_mode;       /* NeuralImeAutocorrectMode (0..2) */
    int32_t  enable_ttt_learning;    /* 1 = live on-device Ada-LoRA-TTT & Motor-TTT active */
    int32_t  incognito_mode;         /* 1 = freeze all personal learning & history writes */
    int32_t  enable_dual_layout;     /* 1 = automatic RU<->EN cross-layout decoding without globe */
    int32_t  enable_abstention_gate; /* 1 = calibrated neural abstention gate (FPR < 0.1%) */
    int32_t  prefer_e_over_yo;       /* 1 = conversational 'е' normalization unless contrastive */
    const char* app_package_utf8;    /* Optional host app id for per-app register TTT */
} NeuralImePolicy;

/** Ranked candidate returned by tap or swipe decoder. */
typedef struct NeuralImeCandidate {
    char  word_utf8[NEURALIME_MAX_WORD_BYTES];
    float log_score;
} NeuralImeCandidate;

/** Full decode response including auto-commit decision, retroactive repair, and latency telemetry. */
typedef struct NeuralImeDecodeResult {
    int32_t            num_candidates;
    int32_t            should_auto_correct; /* 1 = commit candidates[0] on Space; 0 = keep literal */
    char               replace_prev_word_utf8[NEURALIME_MAX_WORD_BYTES]; /* Non-empty if retroactive bigram fix triggered */
    double             latency_us;          /* Wall-clock C++17 + INT8 ORT decode time in microseconds */
    NeuralImeCandidate candidates[NEURALIME_MAX_CANDIDATES];
} NeuralImeDecodeResult;

/* --- Lifecycle & Metadata --- */
NEURALIME_API const char* neuralime_version_string(void);
NEURALIME_API uint32_t    neuralime_abi_version(void);

NEURALIME_API NeuralImeStatus neuralime_create(
    const NeuralImeConfig* config,
    NeuralImeHandle** out_handle
);

NEURALIME_API void neuralime_destroy(NeuralImeHandle* handle);

/* --- Layout & Policy Configuration --- */
NEURALIME_API NeuralImeStatus neuralime_set_layout(
    NeuralImeHandle* handle,
    const char* language_utf8,
    float keyboard_width,
    float keyboard_height,
    const NeuralImeKeyBox* keys,
    int32_t num_keys
);

NEURALIME_API NeuralImeStatus neuralime_set_active_language(
    NeuralImeHandle* handle,
    const char* language_utf8
);

NEURALIME_API NeuralImeStatus neuralime_set_policy(
    NeuralImeHandle* handle,
    const NeuralImePolicy* policy
);

/* --- Low-Latency On-Device Decoding (Tap + Continuous Liquid CfC Swipe) --- */
NEURALIME_API NeuralImeStatus neuralime_decode_taps(
    NeuralImeHandle* handle,
    const NeuralImeTouchPoint* taps, /* Optional: NULL if pure character string correction */
    int32_t num_taps,
    const char* typed_word_utf8,
    const char* left_context_utf8,
    NeuralImeDecodeResult* out_result
);

NEURALIME_API NeuralImeStatus neuralime_decode_swipe(
    NeuralImeHandle* handle,
    const NeuralImeTouchPoint* trace,
    int32_t num_points,
    const char* left_context_utf8,
    NeuralImeDecodeResult* out_result
);

/* --- Live On-Device Continual Learning (Ada-LoRA-TTT + Motor-TTT + Gate-TTT) --- */
NEURALIME_API NeuralImeStatus neuralime_commit_word(
    NeuralImeHandle* handle,
    const char* committed_word_utf8,
    const char* left_context_utf8,
    const NeuralImeTouchPoint* taps,
    int32_t num_taps
);

NEURALIME_API NeuralImeStatus neuralime_revert_and_shield(
    NeuralImeHandle* handle,
    const char* original_typed_utf8,
    const char* rejected_autocorrect_utf8
);

NEURALIME_API NeuralImeStatus neuralime_on_backspace(
    NeuralImeHandle* handle,
    const char* cancelled_word_utf8
);

/* --- Enterprise MDM Glossary & NUP6 Cross-OTA Capsule Persistence --- */
NEURALIME_API NeuralImeStatus neuralime_manage_lexicon(
    NeuralImeHandle* handle,
    int32_t op, /* NeuralImeLexiconOp */
    const char* word_utf8,
    int32_t add_immunity_shield
);

NEURALIME_API NeuralImeStatus neuralime_export_capsule(
    NeuralImeHandle* handle,
    const char* dst_path_utf8
);

NEURALIME_API NeuralImeStatus neuralime_import_capsule(
    NeuralImeHandle* handle,
    const char* src_path_utf8,
    int32_t merge_into_current
);

NEURALIME_API NeuralImeStatus neuralime_reset_personal_memory(
    NeuralImeHandle* handle
);

NEURALIME_API NeuralImeStatus neuralime_get_telemetry_json(
    NeuralImeHandle* handle,
    char* out_json_buf,
    size_t buf_capacity,
    size_t* out_written_len
);

/* --- Deterministic SSOT Feature Extraction Bridge (100% Train == Inference Bit-Parity) --- */
#define NEURALIME_TOPO90_DIM 90
#define NEURALIME_TOPO90_MAX_FRAMES 96
#define NEURALIME_CURVE_ARC_PTS 28

NEURALIME_API NeuralImeStatus neuralime_extract_swipe_topo90(
    const char* language_utf8,
    float keyboard_width,
    float keyboard_height,
    const NeuralImeKeyBox* keys, /* Optional: NULL uses canonical default_ru / default_en */
    int32_t num_keys,
    const float* trace_x,
    const float* trace_y,
    const float* trace_t_ms,     /* Optional: NULL synthesizes 16 ms 60Hz steps */
    int32_t num_points,
    float* out_features,         /* Must hold at least max_frames * 90 floats */
    int32_t max_frames,
    int32_t* out_num_frames
);

NEURALIME_API NeuralImeStatus neuralime_extract_curve_tokens_28x8(
    const float* poly_x,
    const float* poly_y,
    int32_t num_points,
    float* out_tokens_28x8,      /* [28 * 8 = 224] floats */
    float* out_raw28_xy,         /* Optional: [28 * 2 = 56] floats (x[0..27], y[0..27]) or NULL */
    float* out_shpd21            /* Optional: [21] SHPD(2) tangent log floats or NULL */
);

#ifdef __cplusplus
}
#endif

#endif /* NEURALIME_SDK_H_ */
