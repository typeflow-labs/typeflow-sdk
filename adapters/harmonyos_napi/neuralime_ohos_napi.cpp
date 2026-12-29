// Copyright (c) 2026 NeuralIME Authors. All Rights Reserved.
// Huawei HarmonyOS NEXT (OpenHarmony / ArkTS N-API) Adapter for Celia Keyboard & OEM System IMEs.
// Zero Android/JVM dependencies — binds `neuralime_sdk.h` directly to ArkTS `InputMethodExtensionAbility`.

#include <napi/native_api.h>
#include "../../include/neuralime_sdk.h"
#include <cstring>
#include <string>
#include <vector>

namespace {
NeuralImeHandle* g_ohos_handle = nullptr;

std::string napi_get_utf8(napi_env env, napi_value val) {
    size_t len = 0;
    napi_get_value_string_utf8(env, val, nullptr, 0, &len);
    std::string out(len, '\0');
    napi_get_value_string_utf8(env, val, &out[0], len + 1, &len);
    return out;
}

napi_value decode_result_to_napi(napi_env env, const NeuralImeDecodeResult& res) {
    napi_value obj = nullptr;
    napi_create_object(env, &obj);

    napi_value ac_val = nullptr;
    napi_get_boolean(env, res.should_auto_correct != 0, &ac_val);
    napi_set_named_property(env, obj, "shouldAutoCorrect", ac_val);

    napi_value lat_val = nullptr;
    napi_create_double(env, res.latency_us / 1000.0, &lat_val);
    napi_set_named_property(env, obj, "latencyMs", lat_val);

    napi_value rp_val = nullptr;
    napi_create_string_utf8(env, res.replace_prev_word_utf8, NAPI_AUTO_LENGTH, &rp_val);
    napi_set_named_property(env, obj, "replacePrevWord", rp_val);

    napi_value arr = nullptr;
    napi_create_array_with_length(env, static_cast<size_t>(res.num_candidates), &arr);
    for (int32_t i = 0; i < res.num_candidates; ++i) {
        napi_value w = nullptr;
        napi_create_string_utf8(env, res.candidates[i].word_utf8, NAPI_AUTO_LENGTH, &w);
        napi_set_element(env, arr, static_cast<uint32_t>(i), w);
    }
    napi_set_named_property(env, obj, "candidates", arr);
    return obj;
}
}  // namespace

static napi_value OhosInitFromPaths(napi_env env, napi_callback_info info) {
    size_t argc = 6;
    napi_value args[6];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    if (argc < 4) return nullptr;

    const std::string sw = napi_get_utf8(env, args[0]);
    const std::string lm = napi_get_utf8(env, args[1]);
    const std::string lx = napi_get_utf8(env, args[2]);
    const std::string bp = napi_get_utf8(env, args[3]);
    const std::string tp = (argc >= 5) ? napi_get_utf8(env, args[4]) : "";
    const std::string cap = (argc >= 6) ? napi_get_utf8(env, args[5]) : "";

    if (g_ohos_handle) {
        neuralime_destroy(g_ohos_handle);
        g_ohos_handle = nullptr;
    }

    NeuralImeConfig cfg{};
    cfg.struct_size = sizeof(NeuralImeConfig);
    cfg.swipe_onnx_path = sw.c_str();
    cfg.lm_onnx_path = lm.c_str();
    cfg.lexicon_bin_path = lx.c_str();
    cfg.bpe_bin_path = bp.c_str();
    cfg.tap_onnx_path = tp.empty() ? nullptr : tp.c_str();
    cfg.user_capsule_path = cap.empty() ? nullptr : cap.c_str();

    const NeuralImeStatus st = neuralime_create(&cfg, &g_ohos_handle);
    napi_value ok_val = nullptr;
    napi_get_boolean(env, st == NEURALIME_OK, &ok_val);
    return ok_val;
}

static napi_value OhosDecodeTaps(napi_env env, napi_callback_info info) {
    size_t argc = 2;
    napi_value args[2];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const std::string typed = (argc >= 1) ? napi_get_utf8(env, args[0]) : "";
    const std::string ctx = (argc >= 2) ? napi_get_utf8(env, args[1]) : "";
    NeuralImeDecodeResult res{};
    neuralime_decode_taps(g_ohos_handle, nullptr, 0, typed.c_str(), ctx.c_str(), &res);
    return decode_result_to_napi(env, res);
}

static napi_value OhosDecodeSwipe(napi_env env, napi_callback_info info) {
    size_t argc = 4;
    napi_value args[4];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    uint32_t n = 0;
    napi_get_array_length(env, args[0], &n);
    std::vector<NeuralImeTouchPoint> pts(n);
    for (uint32_t i = 0; i < n; ++i) {
        napi_value vx, vy, vt;
        napi_get_element(env, args[0], i, &vx);
        napi_get_element(env, args[1], i, &vy);
        napi_get_element(env, args[2], i, &vt);
        napi_get_value_int32(env, vx, &pts[i].x);
        napi_get_value_int32(env, vy, &pts[i].y);
        napi_get_value_int32(env, vt, &pts[i].t_ms);
    }
    const std::string ctx = (argc >= 4) ? napi_get_utf8(env, args[3]) : "";
    NeuralImeDecodeResult res{};
    neuralime_decode_swipe(g_ohos_handle, pts.data(), static_cast<int32_t>(n), ctx.c_str(), &res);
    return decode_result_to_napi(env, res);
}

static napi_value OhosCommitWord(napi_env env, napi_callback_info info) {
    size_t argc = 2;
    napi_value args[2];
    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);
    const std::string word = (argc >= 1) ? napi_get_utf8(env, args[0]) : "";
    const std::string ctx = (argc >= 2) ? napi_get_utf8(env, args[1]) : "";
    neuralime_commit_word(g_ohos_handle, word.c_str(), ctx.c_str(), nullptr, 0);
    return nullptr;
}

EXTERN_C_START
static napi_value RegisterNeuralImeOhosModule(napi_env env, napi_value exports) {
    napi_property_descriptor desc[] = {
        {"initFromPaths", nullptr, OhosInitFromPaths, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"decodeTaps", nullptr, OhosDecodeTaps, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"decodeSwipe", nullptr, OhosDecodeSwipe, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"commitWord", nullptr, OhosCommitWord, nullptr, nullptr, nullptr, napi_default, nullptr},
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}
EXTERN_C_END

static napi_module g_neuralime_ohos_module = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = RegisterNeuralImeOhosModule,
    .nm_modname = "neuralime_ohos",
    .nm_priv = nullptr,
    .reserved = {0},
};

extern "C" __attribute__((constructor)) void RegisterNeuralImeOhos(void) {
    napi_module_register(&g_neuralime_ohos_module);
}
