#pragma once
#include <atomic>

#include "dsp/filter_generator.hpp"
#include "global.hpp"
#include "pluginshared/params/bpm_sync_lfo.hpp"
#include "pluginshared/params/wrap_parameters.hpp"

// ------------------------------------------------------------
// 参数：抽象为 pluginshared 包装 + atomic bool 驱动的系数重建回调
// 采用 steep_flanger 的 atomic bool 模式：UI/参数改动只写原子标志，
// 音频线程在 Update 中消费标志并重建 IIR 系数。
// ------------------------------------------------------------
namespace deepphaser {

// Every knob slot is stored normalized; the mode descriptor maps it.
inline juce::NormalisableRange<float> const kSlotRange{0.0f, 1.0f, 0.001f};

// slot_ptrs_ below lists the knob members one by one.
static_assert(kNumSlots == 3, "update slot_ptrs_ when adding knob slots");

class Params : public juce::AudioProcessorParameter::Listener {
public:
    pluginshared::IntParam state{"state", 1, static_cast<int>(global::kMaxStages), 4};
    pluginshared::FloatParam blend{
        "blend", {0.0f, 1.0f, 0.0001f},
         0.5f
    };
    pluginshared::FloatParam drywet{
        "drywet", {0.0f, 1.0f, 0.001f},
         1.0f
    };

    // -------------------- prototype filter --------------------
    // Generic slots: each mode's descriptor names/ranges them. The APVTS only
    // stores normalized [0, 1]; the defaults mirror the classic phaser mode so
    // a fresh instance starts there.
    pluginshared::ChoiceParam mode{"mode", MakeModeNames(), GetMode(0).name};
    pluginshared::FloatParam param1{"param1", kSlotRange, 0.5f};
    pluginshared::FloatParam param2{"param2", kSlotRange, 0.392f};
    pluginshared::FloatParam param3{"param3", kSlotRange, 0.5f};

    // -------------------- barberpole --------------------
    pluginshared::FloatParam barber_phase{
        "barber_phase", {0.0f, 1.0f, 0.01f},
         0.0f
    };
    pluginshared::FloatParam barber_stereo{
        "barber_stereo", {0.0f, 1.0f, 0.01f},
         0.0f
    };
    pluginshared::BoolParam barber_enable{"barber_enable", true};

    // -------------------- bpm sync lfo --------------------
    pluginshared::BpmSyncLFO barber_lfo{"barber_speed", -10.0f, 10.0f, 0.01f, 0.4f, true, "-1", "1", 0.2f, "2", false};

    // -------------------- IIR 系数重建控制（atomic bool 驱动） --------------------
    std::atomic<bool> should_update_iir_{};

    /** Generic knob slot; index is 0-based, the mode descriptor decides what it means. */
    juce::RangedAudioParameter* Slot(size_t index) noexcept {
        return slot_ptrs_[index]->ptr_;
    }

    /** Current knob values, still normalized. */
    DesignParams GetDesignParams() noexcept {
        DesignParams p;
        for (size_t i = 0; i < kNumSlots; ++i) {
            p.knobs[i] = slot_ptrs_[i]->Get();
        }
        return p;
    }

    void BuildLayout(juce::AudioProcessorValueTreeState::ParameterLayout& layout) {
        barber_lfo += layout;
        layout += state;
        layout += blend;
        layout += drywet;
        layout += mode;
        layout += param1;
        layout += param2;
        layout += param3;
        layout += barber_phase;
        layout += barber_stereo;
        layout += barber_enable;
    }

    void BeginListening() {
        state.ptr_->addListener(this);
        blend.ptr_->addListener(this);
        drywet.ptr_->addListener(this);
        mode.ptr_->addListener(this);
        for (auto* slot : slot_ptrs_) {
            slot->ptr_->addListener(this);
        }
        barber_phase.ptr_->addListener(this);
        barber_stereo.ptr_->addListener(this);
        barber_enable.ptr_->addListener(this);

        state_idx_ = state.ptr_->getParameterIndex();
        mode_idx_ = mode.ptr_->getParameterIndex();
        for (size_t i = 0; i < kNumSlots; ++i) {
            slot_idx_[i] = slot_ptrs_[i]->ptr_->getParameterIndex();
        }
    }

    void EndListening() {
        state.ptr_->removeListener(this);
        blend.ptr_->removeListener(this);
        drywet.ptr_->removeListener(this);
        mode.ptr_->removeListener(this);
        for (auto* slot : slot_ptrs_) {
            slot->ptr_->removeListener(this);
        }
        barber_phase.ptr_->removeListener(this);
        barber_stereo.ptr_->removeListener(this);
        barber_enable.ptr_->removeListener(this);
    }

private:
    void parameterValueChanged(int parameterIndex, float newValue) override {
        juce::ignoreUnused(newValue);
        bool rebuild = parameterIndex == state_idx_ || parameterIndex == mode_idx_;
        for (int idx : slot_idx_) {
            rebuild = rebuild || parameterIndex == idx;
        }
        if (rebuild) {
            should_update_iir_.store(true, std::memory_order_release);
        }
    }

    void parameterGestureChanged(int parameterIndex, bool gestureIsStarting) override {
        juce::ignoreUnused(parameterIndex, gestureIsStarting);
    }

    int state_idx_{-1};
    int mode_idx_{-1};
    std::array<int, kNumSlots> slot_idx_{};
    std::array<pluginshared::FloatParam*, kNumSlots> slot_ptrs_{&param1, &param2, &param3};
};

} // namespace deepphaser
