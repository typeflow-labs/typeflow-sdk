// Copyright (c) 2026 NeuralIME Authors. All Rights Reserved.
// Aurora OS (ОС Аврора 5.x) / Red OS M / Maliit-Qt5/Qt6 InputMethod Wrapper for Corporate MDM Devices.
// 100% Air-Gapped On-Device Inference & Domain Adaptation (0 network sockets).

#ifndef NEURALIME_QT_ADAPTER_HPP_
#define NEURALIME_QT_ADAPTER_HPP_

#include "../../include/neuralime_sdk.h"
#include <string>
#include <vector>

namespace neuralime_qt {

class AuroraInputEngine {
public:
    AuroraInputEngine() = default;
    ~AuroraInputEngine() {
        if (handle_) neuralime_destroy(handle_);
    }

    AuroraInputEngine(const AuroraInputEngine&) = delete;
    AuroraInputEngine& operator=(const AuroraInputEngine&) = delete;

    bool initialize(
        const std::string& model_dir,
        const std::string& user_capsule_path,
        bool enterprise_airgapped = true
    ) {
        if (handle_) {
            neuralime_destroy(handle_);
            handle_ = nullptr;
        }
        const std::string sw = model_dir + "/swipe_encoder_cfc_int8.onnx";
        const std::string lm = model_dir + "/context_reranker_v3_int8.onnx";
        const std::string lx = model_dir + "/neural_lexicon_v4.bin";
        const std::string bp = model_dir + "/neural_bpe_v4.bin";
        const std::string tp = model_dir + "/tap_encoder_v1_int8.onnx";

        NeuralImeConfig cfg{};
        cfg.struct_size = sizeof(NeuralImeConfig);
        cfg.swipe_onnx_path = sw.c_str();
        cfg.lm_onnx_path = lm.c_str();
        cfg.lexicon_bin_path = lx.c_str();
        cfg.bpe_bin_path = bp.c_str();
        cfg.tap_onnx_path = tp.c_str();
        cfg.user_capsule_path = user_capsule_path.empty() ? nullptr : user_capsule_path.c_str();

        if (neuralime_create(&cfg, &handle_) != NEURALIME_OK) return false;

        NeuralImePolicy pol{};
        pol.struct_size = sizeof(NeuralImePolicy);
        pol.autocorrect_mode = NEURALIME_AC_BALANCED;
        pol.enable_ttt_learning = 1;
        pol.incognito_mode = 0;
        pol.enable_dual_layout = 1;
        pol.enable_abstention_gate = 1;
        pol.prefer_e_over_yo = enterprise_airgapped ? 0 : 1;
        pol.app_package_utf8 = "ru.omp.aurora.enterprise";
        return neuralime_set_policy(handle_, &pol) == NEURALIME_OK;
    }

    /** Push corporate MDM acronyms & domain terms into the Trie with immediate autocorrect immunity. */
    int preloadCorporateGlossary(const std::vector<std::string>& terms) {
        if (!handle_) return 0;
        int added = 0;
        for (const auto& t : terms) {
            if (neuralime_manage_lexicon(handle_, NEURALIME_LEX_ADD_WORD, t.c_str(), /*shield=*/1) == NEURALIME_OK) {
                ++added;
            }
        }
        return added;
    }

    NeuralImeDecodeResult suggestTap(const std::string& typed, const std::string& left_ctx) {
        NeuralImeDecodeResult res{};
        if (handle_) {
            neuralime_decode_taps(handle_, nullptr, 0, typed.c_str(), left_ctx.c_str(), &res);
        }
        return res;
    }

    void commitWord(const std::string& word, const std::string& left_ctx) {
        if (handle_) {
            neuralime_commit_word(handle_, word.c_str(), left_ctx.c_str(), nullptr, 0);
        }
    }

private:
    NeuralImeHandle* handle_ = nullptr;
};

}  // namespace neuralime_qt

#endif  // NEURALIME_QT_ADAPTER_HPP_
