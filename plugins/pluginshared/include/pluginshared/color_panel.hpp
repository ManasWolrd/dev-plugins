#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "color_preset.hpp"

namespace pluginshared {

class ColorPanel final : public juce::DocumentWindow {
public:
    ColorPanel(juce::Component& editor, std::function<void()> refresh)
        : DocumentWindow("Edit Color", juce::Colour(0xff24272c), closeButton, false)
        , original_(ui::ColorPresetManager::GetCurrentColors())
        , refresh_(std::move(refresh)) {
        active_ = this;
        ui::ColorPresetManager::SetPreviewActive(true);
        setUsingNativeTitleBar(true);
        setContentNonOwned(&content_, true);
        content_.SelectColor(0);
        content_.on_change_ = [this] { PreviewColor(); };
        content_.presets_.onChange = [this] { ApplySelectedPreset(); };
        content_.cancel_.onClick = [this] { closeButtonPressed(); };
        content_.save_.onClick = [this] {
            ApplySelectedPreset();
            PreviewColor();
            if (ui::ColorPresetManager::SavePresetToConfig(ui::ColorPresetManager::GetCurrentColors())) {
                Finish();
            }
            else {
                content_.status_.setText("Could not save colors.", juce::dontSendNotification);
            }
        };
        setAssociatedComponent(&editor);
        addToDesktop();
        PositionNextTo(editor);
        setVisible(true);
        toFront(true);
    }

    ~ColorPanel() override {
        if (active_ == this) {
            ui::ColorPresetManager::ApplyPreset(original_);
            ui::ColorPresetManager::SetPreviewActive(false);
            active_ = nullptr;
        }
        clearContentComponent();
    }

    static ColorPanel* GetActive() {
        return active_;
    }

    void closeButtonPressed() override {
        if (active_ != this) {
            return;
        }
        ui::ColorPresetManager::ApplyPreset(original_);
        refresh_();
        Finish();
    }

private:
    void PositionNextTo(juce::Component& editor) {
        const auto anchor = editor.getScreenBounds();
        const auto& displays = juce::Desktop::getInstance().getDisplays();
        if (const auto* display = displays.getDisplayForRect(anchor)) {
            const auto available = display->userBounds.toNearestInt();
            const auto beside = getLocalBounds().withPosition(anchor.getRight() + 8, anchor.getY());
            if (available.contains(beside)) {
                setBounds(beside);
                return;
            }
            const auto left = beside.withX(anchor.getX() - getWidth() - 8);
            if (available.contains(left)) {
                setBounds(left);
                return;
            }
        }
        centreAroundComponent(&editor, getWidth(), getHeight());
    }

    struct Content final : juce::Component, private juce::ChangeListener {
        Content() {
            using Selector = juce::ColourSelector;
            selector_.setColour(Selector::backgroundColourId, juce::Colour(0xff24272c));
            selector_.setColour(Selector::labelTextColourId, juce::Colours::white);
            addAndMakeVisible(selector_);
            presets_.setTextWhenNothingSelected("Color Presets");
            presets_.addItemList(ui::ColorPresetManager::GetPresetNames(), 1);
            addAndMakeVisible(presets_);
            addAndMakeVisible(save_);
            addAndMakeVisible(cancel_);
            addAndMakeVisible(status_);
            for (std::size_t i = 0; i < rows_.size(); ++i) {
                auto& row = rows_[i];
                row.setButtonText(ui::ColorPresetManager::kColorFields[i].label);
                row.setClickingTogglesState(true);
                row.setRadioGroupId(1);
                row.onClick = [this, i] {
                    selector_.dispatchPendingMessages();
                    SelectColor(i);
                };
                addAndMakeVisible(row);
            }
            rows_.front().setToggleState(true, juce::dontSendNotification);
            selector_.addChangeListener(this);
            setSize(556, 476);
        }

        ~Content() override {
            selector_.removeChangeListener(this);
        }

        void SelectColor(std::size_t index) {
            selected_ = index;
            selector_.setCurrentColour(*ui::ColorPresetManager::kColorFields[index].current,
                                       juce::dontSendNotification);
        }

        void paint(juce::Graphics& g) override {
            g.fillAll(juce::Colour(0xff24272c));
        }

        void paintOverChildren(juce::Graphics& g) override {
            for (std::size_t i = 0; i < rows_.size(); ++i) {
                auto swatch = rows_[i].getBounds().reduced(5, 3).withWidth(20);
                g.fillCheckerBoard(swatch.toFloat(), 4.0f, 4.0f, juce::Colours::white, juce::Colours::grey);
                g.setColour(*ui::ColorPresetManager::kColorFields[i].current);
                g.fillRect(swatch);
            }
        }

        void resized() override {
            auto area = getLocalBounds().reduced(12);
            auto footer = area.removeFromBottom(28);
            save_.setBounds(footer.removeFromRight(84));
            footer.removeFromRight(8);
            cancel_.setBounds(footer.removeFromRight(84));
            status_.setBounds(footer);
            area.removeFromBottom(8);
            auto list = area.removeFromLeft(222);
            presets_.setBounds(list.removeFromTop(26));
            list.removeFromTop(6);
            for (auto& row : rows_) {
                row.setBounds(list.removeFromTop(25).reduced(0, 1));
            }
            area.removeFromLeft(12);
            selector_.setBounds(area);
        }

        void changeListenerCallback(juce::ChangeBroadcaster*) override {
            if (on_change_) {
                on_change_();
            }
        }

        juce::ColourSelector selector_{juce::ColourSelector::showAlphaChannel
                                      | juce::ColourSelector::showColourAtTop
                                      | juce::ColourSelector::editableColour
                                      | juce::ColourSelector::showSliders
                                      | juce::ColourSelector::showColourspace};
        juce::ComboBox presets_;
        juce::TextButton save_{"Save"};
        juce::TextButton cancel_{"Cancel"};
        juce::Label status_;
        std::array<juce::TextButton, ui::ColorPresetManager::kColorFields.size()> rows_;
        std::size_t selected_{};
        std::function<void()> on_change_;
    };

    void ApplySelectedPreset() {
        const auto id = content_.presets_.getSelectedId();
        if (active_ != this || id == 0 || id == applied_preset_id_) {
            return;
        }
        applied_preset_id_ = id;
        ui::ColorPresetManager::ApplyPreset(ui::ColorPresetManager::GetPreset(content_.presets_.getText()));
        content_.SelectColor(content_.selected_);
        content_.repaint();
        refresh_();
    }

    void PreviewColor() {
        if (active_ != this) {
            return;
        }
        auto& selected = *ui::ColorPresetManager::kColorFields[content_.selected_].current;
        const auto color = content_.selector_.getCurrentColour();
        if (selected != color) {
            selected = color;
            applied_preset_id_ = 0;
            content_.presets_.setSelectedId(0, juce::dontSendNotification);
            content_.repaint();
            refresh_();
        }
    }

    void Finish() {
        ui::ColorPresetManager::SetPreviewActive(false);
        active_ = nullptr;
        setVisible(false);
        removeFromDesktop();
    }

    inline static ColorPanel* active_{};
    const ui::ColorPreset original_;
    std::function<void()> refresh_;
    int applied_preset_id_{};
    Content content_;
};

} // namespace pluginshared
