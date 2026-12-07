#include "plugin_ui.hpp"

#include "../PluginProcessor.h"

namespace {
constexpr int kDialWidth = 70;
constexpr int kDialHeight = 90;
constexpr int kDialMargin = 2;
constexpr int kModeBoxRatio = 3;
constexpr int kModeBoxHeight = kDialHeight / kModeBoxRatio;
constexpr int kModeBoxWidth = kDialWidth - 2 * kDialMargin;
constexpr int kPresetHeight = 30;
constexpr int kViewWidth = 2 * kDialHeight;
constexpr int kViewHeight = kDialHeight;
constexpr int kViewMargin = 2;

constexpr int kCol0 = 0;
constexpr int kCol1 = kDialWidth;
constexpr int kCol2 = 2 * kDialWidth;
constexpr int kRow0 = kPresetHeight;
constexpr int kRow1 = kRow0 + kDialHeight;
constexpr int kViewX = 3 * kDialWidth;
constexpr int kRightX = kViewX + kViewWidth;
constexpr int kRightCol1 = kRightX + kDialWidth;

// The window follows the components, never the reverse
constexpr int kWidth = kRightCol1 + kDialWidth;
constexpr int kHeight = kPresetHeight + 2 * kDialHeight;
} // namespace

//==============================================================================
// PluginUi
//==============================================================================
PluginUi::PluginUi(VitalChorusAudioProcessor& p)
    : preset_(*p.preset_manager_)
    , p_(p)
    , chorus_view_(p)
    , filter_view_(p)
{
    addAndMakeVisible(preset_);
    preset_.SetDspInstName(p.dsp_->InstName().data());

    auto& apvts = *p.value_tree_;

    lfo_dial_.BindParam(p_.params_.freq.param_freq);
    addAndMakeVisible(lfo_dial_);
    lfo_mode_.BindParam(p_.params_.freq.param_type);
    addAndMakeVisible(lfo_mode_);
    lfo_mode_attach_ = std::make_unique<juce::ParameterAttachment>(
        *p_.params_.freq.param_type, [this](float) {
            auto& lfo = p_.params_.freq;
            lfo_dial_.slider.updateText();
            lfo_dial_.slider.setDoubleClickReturnValue(true, lfo.IsTempoSync() ? lfo.GetDefaultTempoVal01()
                                                                              : lfo.GetDefaultHzVal01());
        });

    depth_.BindParam(apvts, "depth");
    addAndMakeVisible(depth_);
    delay1_.BindParam(apvts, "delay1");
    addAndMakeVisible(delay1_);
    delay2_.BindParam(apvts, "delay2");
    addAndMakeVisible(delay2_);
    feedback_.BindParam(apvts, "feedback");
    addAndMakeVisible(feedback_);
    mix_.BindParam(apvts, "mix");
    addAndMakeVisible(mix_);
    cutoff_.BindParam(apvts, "cutoff");
    cutoff_.slider.onValueChange = [this] {
        filter_view_.repaint();
    };
    addAndMakeVisible(cutoff_);
    spread_.slider.onValueChange = [this] {
        filter_view_.repaint();
    };
    spread_.BindParam(apvts, "spread");
    addAndMakeVisible(spread_);
    num_voices_.BindParam(apvts, "num_voices");
    addAndMakeVisible(num_voices_);

    addAndMakeVisible(chorus_view_);
    addAndMakeVisible(filter_view_);

    setSize(kWidth, kHeight);
}

PluginUi::~PluginUi() = default;

//==============================================================================
void PluginUi::resized() {
    preset_.setBounds(0, 0, kWidth, kPresetHeight);

    auto const dial = [](int x, int y) {
        return juce::Rectangle<int>{x, y, kDialWidth, kDialHeight}.reduced(kDialMargin);
    };

    num_voices_.setBounds(dial(kCol0, kRow0));
    lfo_dial_.setBounds(dial(kCol1, kRow0));
    lfo_mode_.setBounds(kCol2 + kDialMargin, kRow0 + (kDialHeight - kModeBoxHeight) / 2, kModeBoxWidth,
                        kModeBoxHeight);

    depth_.setBounds(dial(kCol0, kRow1));
    delay1_.setBounds(dial(kCol1, kRow1));
    delay2_.setBounds(dial(kCol2, kRow1));

    chorus_view_.setBounds(juce::Rectangle<int>{kViewX, kRow0, kViewWidth, kViewHeight}.reduced(kViewMargin));
    filter_view_.setBounds(
        juce::Rectangle<int>{kViewX, kRow0 + kViewHeight, kViewWidth, kViewHeight}.reduced(kViewMargin));

    feedback_.setBounds(dial(kRightX, kRow0));
    mix_.setBounds(dial(kRightCol1, kRow0));
    cutoff_.setBounds(dial(kRightX, kRow1));
    spread_.setBounds(dial(kRightCol1, kRow1));
}
