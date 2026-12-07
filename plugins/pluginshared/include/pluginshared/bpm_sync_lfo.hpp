#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <utility>

namespace pluginshared {
class BpmSyncLFO {
public:
    struct TransportState {
        double bpm{120.0};
        double ppq{0.0};        ///< Quarter notes (beats) since the timeline start
        bool has_ppq{false};
        bool is_playing{false};
    };

    /// The only place the LFO touches juce::AudioPlayHead
    static TransportState GetTransportState(juce::AudioPlayHead* head) {
        TransportState transport{};
        if (head == nullptr) {
            return transport;
        }
        auto const pos = head->getPosition();
        if (!pos) {
            return transport;
        }
        if (auto bpm = pos->getBpm(); bpm) {
            transport.bpm = *bpm;
        }
        if (auto ppq = pos->getPpqPosition(); ppq) {
            transport.ppq = *ppq;
            transport.has_ppq = true;
        }
        transport.is_playing = pos->getIsPlaying();
        return transport;
    }

    /// kFree reinterprets the dial as Hz, every other mode as a tempo division
    enum class SyncMode : int {
        kFree = 0,
        kTempo = 1,
        kTriple = 2,
        kDot = 3,
    };
    static constexpr std::array<const char*, 4> kModeText{"free", "tempo", "triple", "dot"};
    /// Triple is 3/2, dotted 2/3: a longer note means a slower rate
    static constexpr std::array<float, 4> kModeMul{1.0f, 1.0f, 1.5f, 2.0f / 3.0f};

    /// Index-aligned with kBaseRateTextTable, signed, ascending, 0 = freeze.
    /// The label is a note value (1 = whole note = 4 beats), so the rate is
    /// 1 / (4 * note value): "1/64" is 16 cycles/beat, "32" is 1/128.
    static constexpr std::array kBaseRateTable{
        -16.0f,       -8.0f,        -4.0f,        -2.0f,        -1.0f,        -1.0f / 2.0f,
        -1.0f / 4.0f, -1.0f / 8.0f, -1.0f / 16.0f, -1.0f / 32.0f, -1.0f / 64.0f, -1.0f / 128.0f,
        0.0f,
        1.0f / 128.0f, 1.0f / 64.0f, 1.0f / 32.0f, 1.0f / 16.0f, 1.0f / 8.0f, 1.0f / 4.0f,
        1.0f / 2.0f,   1.0f,         2.0f,         4.0f,         8.0f,       16.0f,
    };
    static constexpr std::array<const char*, 25> kBaseRateTextTable{
        "-1/64", "-1/32", "-1/16", "-1/8", "-1/4", "-1/2",
        "-1",    "-2",    "-4",    "-8",   "-16",  "-32",
        "0",
        "32",    "16",    "8",     "4",    "2",    "1",
        "1/2",   "1/4",   "1/8",   "1/16", "1/32", "1/64",
    };
    static constexpr size_t kBaseRateCount = kBaseRateTable.size();
    static constexpr size_t kZeroRateIndex = 12;
    static_assert(kBaseRateCount == kBaseRateTextTable.size());
    static_assert(kBaseRateTable[kZeroRateIndex] == 0.0f);

    static int FindBaseRateIndex(juce::StringRef text) {
        juce::String const name{text};
        if (name == "freeze") {
            return static_cast<int>(kZeroRateIndex);
        }
        for (size_t i = 0; i < kBaseRateCount; ++i) {
            if (name == kBaseRateTextTable[i]) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    static int GetTempoValueIndex(juce::StringRef rate_name) {
        int const index = FindBaseRateIndex(rate_name);
        jassert(index >= 0);
        return index < 0 ? static_cast<int>(kZeroRateIndex) : index;
    }

    BpmSyncLFO() = default;

    BpmSyncLFO(juce::String name, float min_freq, float max_freq, float interval, float warp, bool warpnp,
               juce::StringRef begin_tempo, juce::StringRef end_tempo, float default_hz,
               juce::StringRef default_tempo, bool default_is_free) {
        name_ = std::move(name);
        std::construct_at(&free_freq_range_, min_freq, max_freq, interval, warp, warpnp);
        tempo_begin_idx_ = GetTempoValueIndex(begin_tempo);
        tempo_end_idx_ = GetTempoValueIndex(end_tempo);
        jassert(tempo_begin_idx_ <= tempo_end_idx_);
        default_free_hz_ = default_hz;
        default_tempo_idx_ = GetTempoValueIndex(default_tempo);
        default_is_free_ = default_is_free;
    }

    struct LfoInfo2 {
        float lfo_freq;
        float lfo_phase;
        bool sync_lfo;
    };
    /// sync_lfo is true only while the transport is playing and has a PPQ position
    [[nodiscard]] LfoInfo2 SyncBpm2(TransportState const& transport) const {
        if (!IsTempoSync()) {
            return LfoInfo2{free_freq_range_.convertFrom0to1(param_freq->get()), 0.0f, false};
        }

        float const sync_rate = ComputeSyncRate();
        float sync_phase = sync_rate * static_cast<float>(transport.ppq);
        sync_phase -= std::floor(sync_phase);
        return LfoInfo2{sync_rate * static_cast<float>(transport.bpm) / 60.0f, sync_phase,
                        transport.has_ppq && transport.is_playing};
    }

    [[nodiscard]] float GetFreqHz(TransportState const& transport) const {
        if (!IsTempoSync()) {
            return free_freq_range_.convertFrom0to1(param_freq->get());
        }
        return ComputeSyncRate() * static_cast<float>(transport.bpm) / 60.0f;
    }

    /// Nullopt in free mode, without a PPQ position, or while the transport is stopped
    [[nodiscard]] std::optional<float> GetSyncPhase(TransportState const& transport) const {
        if (!IsTempoSync() || !transport.has_ppq || !transport.is_playing) {
            return std::nullopt;
        }

        float sync_phase = ComputeSyncRate() * static_cast<float>(transport.ppq);
        sync_phase -= std::floor(sync_phase);
        return sync_phase;
    }

    [[nodiscard]] SyncMode GetMode() const {
        return static_cast<SyncMode>(param_type->getIndex());
    }

    void SetMode(SyncMode mode) {
        param_type->setValueNotifyingHost(
            param_type->convertTo0to1(static_cast<float>(static_cast<int>(mode))));
    }

    [[nodiscard]] bool IsTempoSync() const {
        return GetMode() != SyncMode::kFree;
    }

    [[nodiscard]] float ComputeSyncRate() const {
        SyncMode const mode = GetMode();
        if (mode == SyncMode::kFree) {
            return 0.0f;
        }
        size_t const index = static_cast<size_t>(GetSelectedBaseIndex());
        return kBaseRateTable[index] * kModeMul[static_cast<size_t>(mode)];
    }

    [[nodiscard]] int GetSelectedBaseIndex() const {
        return BaseIndexFromValue01(param_freq->get());
    }

    juce::AudioProcessorValueTreeState::ParameterLayout& operator+=(
        juce::AudioProcessorValueTreeState::ParameterLayout& layout) {
        auto [ptype, pfreq] = Build();
        layout.add(std::move(ptype));
        layout.add(std::move(pfreq));
        return layout;
    }

    [[nodiscard]]
    std::pair<std::unique_ptr<juce::AudioParameterChoice>, std::unique_ptr<juce::AudioParameterFloat>> Build() {
        juce::StringArray mode_names;
        for (auto* text : kModeText) {
            mode_names.add(text);
        }
        auto ptype = std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{name_ + "_type", 1}, name_ + "_type", mode_names,
            default_is_free_ ? static_cast<int>(SyncMode::kFree) : static_cast<int>(SyncMode::kTempo));
        param_type = ptype.get();

        auto attr =
            juce::AudioParameterFloatAttributes{}
                .withStringFromValueFunction([this, float_numeric = GetFloatNumericText(free_freq_range_.interval)](
                                                 auto x, auto) -> juce::String {
                    if (!IsTempoSync()) {
                        return juce::String{free_freq_range_.convertFrom0to1(x), float_numeric};
                    }
                    return DivisionText(BaseIndexFromValue01(x));
                })
                .withValueFromStringFunction([this](juce::String x) -> float {
                    if (!IsTempoSync()) {
                        return free_freq_range_.convertTo0to1(x.getFloatValue());
                    }
                    return Value01FromDivisionText(x);
                });
        auto pfreq = std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{name_ + "_freq", 1}, name_ + "_freq", juce::NormalisableRange<float>{0, 1},
            default_is_free_ ? GetDefaultHzVal01() : GetDefaultTempoVal01(), attr);
        param_freq = pfreq.get();

        return {std::move(ptype), std::move(pfreq)};
    }

    [[nodiscard]]
    std::pair<std::unique_ptr<juce::AudioParameterChoice>, std::unique_ptr<juce::AudioParameterFloat>> Build(
        juce::String name, float min_freq, float max_freq, float interval, float warp, bool warpnp,
        juce::StringRef begin_tempo, juce::StringRef end_tempo, float default_hz, juce::StringRef default_tempo,
        bool default_is_free) {
        name_ = std::move(name);
        std::construct_at(&free_freq_range_, min_freq, max_freq, interval, warp, warpnp);
        tempo_begin_idx_ = GetTempoValueIndex(begin_tempo);
        tempo_end_idx_ = GetTempoValueIndex(end_tempo);
        jassert(tempo_begin_idx_ <= tempo_end_idx_);
        default_free_hz_ = default_hz;
        default_tempo_idx_ = GetTempoValueIndex(default_tempo);
        default_is_free_ = default_is_free;
        return Build();
    }

    void ResetToDefaultHz() {
        param_freq->setValueNotifyingHost(free_freq_range_.convertTo0to1(default_free_hz_));
        SetMode(SyncMode::kFree);
    }

    void ResetToDefaultTempo() {
        param_freq->setValueNotifyingHost(GetDefaultTempoVal01());
        SetMode(SyncMode::kTempo);
    }

    [[nodiscard]] float GetDefaultHzVal01() const {
        return free_freq_range_.convertTo0to1(default_free_hz_);
    }

    [[nodiscard]] float GetDefaultTempoVal01() const {
        int const span = tempo_end_idx_ - tempo_begin_idx_;
        int const index = std::clamp(default_tempo_idx_, tempo_begin_idx_, tempo_end_idx_);
        return span > 0 ? static_cast<float>(index - tempo_begin_idx_) / static_cast<float>(span) : 0.0f;
    }

    juce::AudioParameterFloat* param_freq{};
    juce::AudioParameterChoice* param_type{};
private:
    /// Truncating (not rounding) keeps the displayed division and the processed rate identical
    [[nodiscard]] int BaseIndexFromValue01(float val01) const {
        float const findex =
            std::lerp(static_cast<float>(tempo_begin_idx_), static_cast<float>(tempo_end_idx_), val01);
        return std::clamp(static_cast<int>(findex), tempo_begin_idx_, tempo_end_idx_);
    }

    /// Base division only: the T/D modifier is carried by the mode parameter
    [[nodiscard]] juce::String DivisionText(int base_index) const {
        if (base_index == static_cast<int>(kZeroRateIndex)) {
            return "freeze";
        }
        return kBaseRateTextTable[static_cast<size_t>(base_index)];
    }

    [[nodiscard]] float Value01FromDivisionText(juce::String text) const {
        int index = FindBaseRateIndex(text);
        if (index < 0 && text.length() > 1) {
            // Typed input or an old preset may still carry a T/D suffix
            index = FindBaseRateIndex(text.dropLastCharacters(1));
        }
        if (index < 0) {
            return 0.0f;
        }
        int const span = tempo_end_idx_ - tempo_begin_idx_;
        int const clamped = std::clamp(index, tempo_begin_idx_, tempo_end_idx_);
        return span > 0 ? static_cast<float>(clamped - tempo_begin_idx_) / static_cast<float>(span) : 0.0f;
    }

    static int GetFloatNumericText(float interval) {
        float v = 1.0f;
        int num = 0;
        while (v > interval) {
            v /= 10.0f;
            ++num;
        }
        return num;
    }

    juce::String name_;
    juce::NormalisableRange<float> free_freq_range_;
    int tempo_begin_idx_{static_cast<int>(kZeroRateIndex)};
    int tempo_end_idx_{static_cast<int>(kZeroRateIndex)};
    float default_free_hz_{};
    int default_tempo_idx_{static_cast<int>(kZeroRateIndex)};
    bool default_is_free_{};
};
} // namespace pluginshared
