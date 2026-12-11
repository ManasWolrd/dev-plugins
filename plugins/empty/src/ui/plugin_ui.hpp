#pragma once

#include <pluginshared/ui/component.hpp>
#include <pluginshared/ui/preset_panel.hpp>

class EmptyAudioProcessor;

class PluginUi : public juce::Component {
public:
    static constexpr int kWidth = 480;
    static constexpr int kHeight = 320;

    explicit PluginUi(EmptyAudioProcessor& p);

    void resized() override;

private:
    pluginshared::PresetPanel preset_;
};
