#pragma once

#include "pluginshared/ui/component.hpp"
#include "pluginshared/ui/preset_panel.hpp"

#include "params.hpp"
#include "ui/response_view.hpp"

class DeepPhaserAudioProcessor;

//==============================================================================
class DeepPhaserAudioProcessorEditor final
    : public juce::AudioProcessorEditor
    , public juce::Timer {
public:
    explicit DeepPhaserAudioProcessorEditor(DeepPhaserAudioProcessor&);
    ~DeepPhaserAudioProcessorEditor() override;

    //==============================================================================
    void paint(juce::Graphics&) override;
    void resized() override;

    void timerCallback() override;
private:
    void RefreshPrototype();
    void ApplyModeDescriptor();

    DeepPhaserAudioProcessor& p_;
    pluginshared::PresetPanel preset_panel_;

    // control section
    juce::Rectangle<int> basic_bound_;
    juce::Label allpass_title_{"basic", "basic"};
    ui::Dial state_{"state"};
    ui::Dial drywet_{"drywet"};
    ui::FlatButton panic_;

    // filter: prototype mode + the shared knob slots named by the mode descriptor
    juce::Rectangle<int> filter_bound_;
    juce::Label filter_title_{"", "filter"};
    ui::FlatCombobox mode_;
    ui::Dial blend_{"blend"};
    std::array<ui::Dial, deepphaser::kNumSlots> slots_;
    size_t visible_slots_{0};

    // barberpole
    juce::Rectangle<int> barber_bound_;
    juce::Label barber_title_{"barberpole", "barberpole"};
    ui::Switch barber_enable_{"enable"};
    ui::Dial barber_phase_{"phase"};
    ui::Dial barber_speed_{"speed"};
    ui::FlatCombobox barber_mode_;
    ui::Dial barber_stereo_{"stereo"};
    std::unique_ptr<juce::ParameterAttachment> barber_mode_attach_;

    ResponseView response_view_;
    int last_mode_{-1};
    deepphaser::DesignParams last_knobs_{};
    static constexpr float kRefreshEpsilon = 1.0e-6f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeepPhaserAudioProcessorEditor)
};
