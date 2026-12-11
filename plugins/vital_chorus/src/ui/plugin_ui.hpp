#pragma once

#include <pluginshared/ui/component.hpp>
#include <pluginshared/ui/preset_panel.hpp>

#include "chorus_view.hpp"
#include "filter_view.hpp"

class VitalChorusAudioProcessor;

class PluginUi : public juce::Component {
public:
    explicit PluginUi(VitalChorusAudioProcessor& p);
    ~PluginUi() override;

    void resized() override;

private:
    pluginshared::PresetPanel preset_;
    VitalChorusAudioProcessor& p_;

    ui::Dial lfo_dial_{"rate"};
    ui::FlatCombobox lfo_mode_;
    std::unique_ptr<juce::ParameterAttachment> lfo_mode_attach_;
    ui::Dial depth_{"depth"};
    ui::Dial delay1_{"delay1"};
    ui::Dial delay2_{"delay2"};
    ui::Dial feedback_{"feedback"};
    ui::Dial mix_{"mix"};
    ui::Dial cutoff_{"cutoff"};
    ui::Dial spread_{"spread"};
    ui::Dial num_voices_{"voices"};

    ChorusView chorus_view_;
    FilterView filter_view_;
};
