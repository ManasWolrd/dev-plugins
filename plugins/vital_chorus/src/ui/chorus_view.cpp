#include "chorus_view.hpp"
#include <pluginshared/ui/component.hpp>
#include "../PluginProcessor.h"
#include "../global.hpp"

void ChorusView::paint(juce::Graphics& g) {
    g.fillAll(ui::chart_background);
    auto const delay_ms = p_.dsp_->GetDelayMs();
    auto num_voices = static_cast<size_t>(p_.params_.num_voices.Get());
    float const ytop = 0.25f * static_cast<float>(getHeight());
    float const ybottom = 0.75f * static_cast<float>(getHeight());
    float const width = static_cast<float>(getWidth());

    g.setColour(ui::chart_line);
    for (size_t i = 0; i < num_voices; i += 2) {
        float const x = delay_ms[i] / global::kMaxDelayMs * width;
        g.drawVerticalLine(static_cast<int>(x), ytop, ybottom);
    }

    g.setColour(ui::active_control);
    for (size_t i = 1; i < num_voices; i += 2) {
        float const x = delay_ms[i] / global::kMaxDelayMs * width;
        g.drawVerticalLine(static_cast<int>(x), ytop, ybottom);
    }
}
