#include "PluginEditor.h"
#include "PluginProcessor.h"

#include <algorithm>
#include <cmath>
#include <numbers>

DeepPhaserAudioProcessorEditor::DeepPhaserAudioProcessorEditor(DeepPhaserAudioProcessor& p)
    : AudioProcessorEditor(ui::ColorPresetManager::PrepareEditor(p))
    , p_(p)
    , preset_panel_(*p.preset_manager_) {
    addAndMakeVisible(preset_panel_);

    addAndMakeVisible(allpass_title_);
    addAndMakeVisible(panic_);
    panic_.setButtonText("panic");
    panic_.onClick = [&p] { p.reset(); };

    state_.BindParam(p.params_.state.ptr_);
    addAndMakeVisible(state_);
    drywet_.BindParam(p.params_.drywet.ptr_);
    addAndMakeVisible(drywet_);

    addAndMakeVisible(filter_title_);
    mode_.BindParam(p.params_.mode.ptr_);
    addAndMakeVisible(mode_);
    blend_.BindParam(p.params_.blend.ptr_);
    addAndMakeVisible(blend_);
    for (size_t i = 0; i < slots_.size(); ++i) {
        slots_[i].BindParam(p.params_.Slot(i));
        addAndMakeVisible(slots_[i]);
    }

    addAndMakeVisible(barber_title_);
    barber_enable_.BindParam(p.params_.barber_enable.ptr_);
    addAndMakeVisible(barber_enable_);
    barber_phase_.BindParam(p.params_.barber_phase.ptr_);
    addAndMakeVisible(barber_phase_);
    barber_speed_.BindParam(p.params_.barber_lfo.param_freq);
    addAndMakeVisible(barber_speed_);
    barber_mode_.BindParam(p.params_.barber_lfo.param_type);
    addAndMakeVisible(barber_mode_);
    barber_mode_attach_ = std::make_unique<juce::ParameterAttachment>(
        *p.params_.barber_lfo.param_type, [this](float) {
            auto& lfo = p_.params_.barber_lfo;
            barber_speed_.slider.updateText();
            barber_speed_.slider.setDoubleClickReturnValue(true, lfo.IsTempoSync() ? lfo.GetDefaultTempoVal01()
                                                                                  : lfo.GetDefaultHzVal01());
        });
    barber_stereo_.BindParam(p.params_.barber_stereo.ptr_);
    addAndMakeVisible(barber_stereo_);

    addAndMakeVisible(response_view_);
    RefreshPrototype();

    setSize(780, 540);

    startTimerHz(30);
}

DeepPhaserAudioProcessorEditor::~DeepPhaserAudioProcessorEditor() {}

//==============================================================================
void DeepPhaserAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(ui::chart_background);

    g.setColour(ui::main_background);
    auto b = getLocalBounds();
    g.fillRect(b.removeFromTop(30));
    b.removeFromTop(2);
    g.fillRect(basic_bound_);
    g.fillRect(filter_bound_);
    g.fillRect(barber_bound_);
}

void DeepPhaserAudioProcessorEditor::resized() {
    auto b = getLocalBounds();
    preset_panel_.setBounds(b.removeFromTop(30));
    b.removeFromTop(2);

    // Single control row: basic + filter + barberpole.
    {
        auto topblock = b.removeFromTop(110);
        // --- basic ---
        auto basic_block = topblock.removeFromLeft(190);
        basic_bound_ = basic_block;
        {
            auto blk = basic_block;
            allpass_title_.setBounds(blk.removeFromTop(25));
            state_.setBounds(blk.removeFromLeft(70));
            drywet_.setBounds(blk.removeFromLeft(60));
            panic_.setBounds(blk);
        }
        topblock.removeFromLeft(8);

        // --- filter: mode selector on the title row, the mode's knobs below ---
        filter_bound_ = topblock.removeFromLeft(260);
        {
            auto blk = filter_bound_;
            auto title_row = blk.removeFromTop(25);
            mode_.setBounds(title_row.removeFromRight(120).reduced(0, 2));
            filter_title_.setBounds(title_row);
            int const w = blk.getWidth() / static_cast<int>(visible_slots_ + 1);
            blend_.setBounds(blk.removeFromLeft(w));
            for (size_t i = 0; i < visible_slots_; ++i) {
                slots_[i].setBounds(blk.removeFromLeft(w));
            }
        }
        topblock.removeFromLeft(8);

        // --- barberpole ---
        barber_bound_ = topblock;
        {
            auto blk = barber_bound_;
            auto blk_title = blk.removeFromTop(25);
            barber_enable_.setBounds(blk_title.removeFromRight(70).reduced(2));
            barber_title_.setBounds(blk_title);
            barber_phase_.setBounds(blk.removeFromLeft(70));
            barber_speed_.setBounds(blk.removeFromLeft(70));
            barber_mode_.setBounds(blk.removeFromLeft(66).withSizeKeepingCentre(66, 20));
            barber_stereo_.setBounds(blk.removeFromLeft(70));
        }
    }
    b.removeFromTop(8);

    response_view_.setBounds(b);
}

void DeepPhaserAudioProcessorEditor::RefreshPrototype() {
    last_mode_ = p_.params_.mode.Get();
    last_knobs_ = p_.params_.GetDesignParams();
    ApplyModeDescriptor();

    deepphaser::PrototypeDesign prototype;
    deepphaser::DesignPrototype(last_mode_, last_knobs_, prototype);
    response_view_.SetPrototype(prototype);
}

void DeepPhaserAudioProcessorEditor::ApplyModeDescriptor() {
    auto const mode_index =
        static_cast<size_t>(std::clamp(last_mode_, 0, static_cast<int>(deepphaser::NumModes()) - 1));
    auto const& mode = deepphaser::GetMode(mode_index);

    size_t const used = std::min(mode.params.size(), slots_.size());
    bool const slots_changed = used != visible_slots_;
    visible_slots_ = used;

    for (size_t i = 0; i < slots_.size(); ++i) {
        auto& dial = slots_[i];
        dial.setVisible(i < used);
        if (i >= used) {
            continue;
        }

        auto const& param = mode.params[i];
        auto const range = param.range;
        dial.label.setText(param.name, juce::dontSendNotification);
        dial.slider.textFromValueFunction = [range](double normalized) {
            float const physical = range.snapToLegalValue(range.convertFrom0to1(static_cast<float>(normalized)));
            return juce::String::formatted("%.4g", static_cast<double>(physical));
        };
        dial.slider.valueFromTextFunction = [range](juce::String const& text) {
            return static_cast<double>(range.convertTo0to1(range.snapToLegalValue(text.getFloatValue())));
        };
        dial.slider.setDoubleClickReturnValue(true, static_cast<double>(range.convertTo0to1(param.default_value)));
        dial.slider.updateText();
    }

    if (slots_changed) {
        resized();
    }
}

void DeepPhaserAudioProcessorEditor::timerCallback() {
    bool changed = p_.params_.mode.Get() != last_mode_;
    auto const knobs = p_.params_.GetDesignParams();
    for (size_t i = 0; i < knobs.knobs.size(); ++i) {
        changed = changed || std::abs(knobs.knobs[i] - last_knobs_.knobs[i]) > kRefreshEpsilon;
    }
    if (!changed) {
        return;
    }
    RefreshPrototype();
}
