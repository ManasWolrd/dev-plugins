#include "plugin_ui.hpp"

#include "PluginProcessor.h"

namespace green_vocoder::ui {

PluginUi::PluginUi(AudioPluginAudioProcessor& p)
    : preset_panel_(*p.preset_manager_)
    , pre_fx_(p)
    , vocoder_(p)
    , tracking_(p) {
    addAndMakeVisible(preset_panel_);
    addAndMakeVisible(pre_fx_);
    addAndMakeVisible(vocoder_);
    addAndMakeVisible(tracking_);
    setSize(global::kUiWidth, global::kUiHeight);
}

void PluginUi::paint(juce::Graphics& g) {
    g.fillAll(::ui::chart_background);
    g.setColour(::ui::main_background);
    g.fillRect(preset_panel_.getBounds());
    g.fillRect(pre_fx_.getBounds());
    g.fillRect(vocoder_.getBounds());
    g.fillRect(tracking_.getBounds());
}

void PluginUi::resized() {
    auto b = getLocalBounds();
    preset_panel_.setBounds(b.removeFromTop(30));
    auto left_panel = b.removeFromLeft(260);
    pre_fx_.setBounds(left_panel.removeFromTop(90).reduced(1));
    tracking_.setBounds(left_panel.removeFromTop(90).reduced(1));
    auto right_panel = b;
    vocoder_.setBounds(right_panel.reduced(1));
}

} // namespace green_vocoder::ui
