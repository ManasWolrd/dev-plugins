#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <span>

#include "color_preset.hpp"
#include "look_and_feel.hpp"

namespace ui {

class SliderMenu : public juce::Slider::MouseListener {
public:
    SliderMenu(juce::Slider& slider)
        : slider_(slider) {}

    void mouseDown(const juce::MouseEvent& e) override {
        auto action = [ptr_component = this] {
            auto* editor = new juce::TextEditor;
            editor->setText(ptr_component->slider_.getTextFromValue(ptr_component->slider_.getValue()));
            editor->setSize(200, 50);

            auto area = ptr_component->slider_.getScreenBounds();
            juce::CallOutBox::launchAsynchronously(std::unique_ptr<juce::Component>(editor), area, nullptr);

            editor->onReturnKey = [&slider = ptr_component->slider_, editor] {
                slider.setValue(slider.getValueFromText(editor->getText()),
                                juce::NotificationType::sendNotificationSync);
                if (auto* callout = editor->findParentComponentOfClass<juce::CallOutBox>()) {
                    callout->dismiss();
                }
            };
            juce::MessageManager::callAsync([editor] {
                editor->grabKeyboardFocus();
                editor->selectAll();
            });
        };

        if (e.mods.isPopupMenu()) {
            if (e.mods.isCommandDown()) {
                action();
            }
            else {
                menu_.clear();
                menu_.addItem("enter", action);

                menu_.addItem("reset", [this] { slider_.setValue(slider_.getDoubleClickReturnValue()); });

                if (on_menu_showup) {
                    on_menu_showup(menu_);
                }

                juce::PopupMenu::Options op;
                menu_.showMenuAsync(op.withMousePosition());
            }
        }
    }

    std::function<void(juce::PopupMenu&)> on_menu_showup;
    juce::PopupMenu menu_;
private:
    juce::Slider& slider_;
};

// ----------------------------------------
// flat dial
// ----------------------------------------
class Dial : public juce::Component {
public:
    Dial()
        : Dial("unname") {}

    Dial(juce::StringRef title)
        : slider_menu_(slider) {
        slider.setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
        slider.setLookAndFeel(GetLookAndFeel());
        slider.addMouseListener(&slider_menu_, true);
        addAndMakeVisible(slider);

        label.setText(title, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centredBottom);
        SetPaletteTextColor(label);
        addAndMakeVisible(label);

        slider_menu_.menu_.setLookAndFeel(GetLookAndFeel());
    }

    ~Dial() override {
        slider.setLookAndFeel(nullptr);
        attach_ = nullptr;
        slider_menu_.menu_.setLookAndFeel(nullptr);
    }

    void resized() override {
        auto b = getLocalBounds();
        auto title_h = std::max(16.0f, 0.15f * static_cast<float>(getHeight()));
        auto top = b.removeFromTop(static_cast<int>(title_h));
        label.setFont(juce::Font{juce::FontOptions{title_h}});
        label.setBounds(top);
        slider.setBounds(b);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, true,
                               static_cast<int>(static_cast<float>(getWidth()) * 0.9f), static_cast<int>(title_h));
    }

    void BindParam(juce::AudioProcessorValueTreeState& apvts, juce::StringRef id) {
        BindParam(apvts.getParameter(id));
    }

    void BindParam(juce::RangedAudioParameter* param) {
        jassert(param != nullptr);
        attach_ = nullptr;
        attach_ = std::make_unique<juce::SliderParameterAttachment>(*param, slider);
    }

    std::function<void(juce::PopupMenu&)>& OnMenuShowup() {
        return slider_menu_.on_menu_showup;
    }

    juce::Slider slider;
    juce::Label label; // dial title
private:
    std::unique_ptr<juce::SliderParameterAttachment> attach_;
    SliderMenu slider_menu_;
};

// ----------------------------------------
// 仅左键可更改数值的 Slider
// 右键/中键拖动不会改动数值；双击恢复默认值（沿用 JUCE 默认行为）
// ----------------------------------------
class LeftDragOnlySlider : public juce::Slider {
public:
    using juce::Slider::Slider;

    void mouseDown(const juce::MouseEvent& e) override {
        // 仅纯粹的左键才允许拖动/更改数值
        if (!e.mods.isLeftButtonDown())
            return;
        juce::Slider::mouseDown(e);
    }
};

// ----------------------------------------
// flat slider
// ----------------------------------------
class FlatSlider : public juce::Component {
public:
    FlatSlider()
        : slider_menu_(slider) {
        slider.setSliderStyle(juce::Slider::SliderStyle::LinearBar);
        slider.setLookAndFeel(GetLookAndFeel());
        slider.addMouseListener(&slider_menu_, true);
        slider.setTextBoxIsEditable(false);
        addAndMakeVisible(slider);
        slider_menu_.menu_.setLookAndFeel(GetLookAndFeel());
    }

    ~FlatSlider() override {
        slider.setLookAndFeel(nullptr);
        attach_ = nullptr;
        slider_menu_.menu_.setLookAndFeel(nullptr);
    }

    void resized() override {
        slider.setBounds(getLocalBounds());
    }

    void BindParam(juce::AudioProcessorValueTreeState& apvts, juce::StringRef id) {
        BindParam(apvts.getParameter(id));
    }

    void BindParam(juce::RangedAudioParameter* param) {
        jassert(param != nullptr);
        attach_ = nullptr;
        attach_ = std::make_unique<juce::SliderParameterAttachment>(*param, slider);
    }

    std::function<void(juce::PopupMenu&)>& OnMenuShowup() {
        return slider_menu_.on_menu_showup;
    }

    LeftDragOnlySlider slider;
private:
    std::unique_ptr<juce::SliderParameterAttachment> attach_;
    SliderMenu slider_menu_;
};

// ----------------------------------------
// flat selector
// ----------------------------------------
class FlatSelector : public juce::Component {
public:
    class Choice : public juce::Component {
    public:
        Choice(FlatSelector& parent)
            : parent_(parent) {}
        void paint(juce::Graphics& g) override {
            if (parent_.selecting_ == this) {
                g.fillAll(ui::active_control);
            }
            else {
                g.fillAll(ui::inactive_control);
            }

            g.setColour(ui::text);
            g.drawText(title, getLocalBounds(), juce::Justification::centred);

            g.setColour(ui::text);
            g.drawRect(getLocalBounds());
        }

        int GetTextBound(int _height) const {
            return static_cast<int>(juce::TextLayout::getStringWidth(GetFont(_height), title));
        }

        juce::Font GetFont(int _height) const {
            return juce::Font{juce::FontOptions{}.withHeight(static_cast<float>(_height) * 0.6f)};
        }

        juce::String title;
    private:
        FlatSelector& parent_;
    };

    ~FlatSelector() override {
        attach_ = nullptr;
        cubes_.clear();
    }

    std::span<std::unique_ptr<Choice>> BindParam(juce::AudioProcessorValueTreeState& apvts, juce::StringRef id,
                                                 bool add_choices) {
        auto* param = apvts.getParameter(id);
        return BindParam(static_cast<juce::AudioParameterChoice*>(param), add_choices);
    }

    std::span<std::unique_ptr<Choice>> BindParam(juce::AudioParameterChoice* param, bool add_choices) {
        jassert(param != nullptr);
        attach_ = nullptr;
        attach_ = std::make_unique<juce::ParameterAttachment>(
            *param, [this](float v) { OnValueChanged(static_cast<size_t>(v)); });

        if (!add_choices) {
            return {};
        }

        size_t idx_begin = cubes_.size();
        auto const& choices = param->choices;
        for (auto const& str : choices) {
            auto& cube_item = cubes_.emplace_back(std::make_unique<Choice>(*this));
            cube_item->title = str;
            cube_item->addMouseListener(this, true);
            addAndMakeVisible(*cube_item);
        }

        attach_->sendInitialUpdate();

        return std::span{cubes_}.subspan(idx_begin);
    }

    Choice& AddChoice(juce::StringRef title) {
        auto& cube_item = cubes_.emplace_back(std::make_unique<Choice>(*this));
        cube_item->title = title;
        cube_item->addMouseListener(this, true);
        addAndMakeVisible(*cube_item);
        return *cube_item;
    }

    Choice& GetCube(size_t idx) noexcept {
        return *cubes_[idx];
    }

    std::vector<std::unique_ptr<Choice>>& GetAllCubes() noexcept {
        return cubes_;
    }

    void Set(size_t i) {
        OnValueChanged(i);
    }

    int Get() const {
        for (size_t i = 0; i < cubes_.size(); ++i) {
            if (selecting_ == cubes_[i].get()) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    std::function<void(size_t)> on_value_changed;
private:
    void OnValueChanged(size_t v) {
        size_t idx = static_cast<size_t>(v);
        auto old_one = selecting_;
        selecting_ = cubes_[idx].get();
        if (old_one) old_one->repaint();
        selecting_->repaint();

        if (on_value_changed) {
            on_value_changed(idx);
        }

        if (attach_ != nullptr) {
            attach_->setValueAsCompleteGesture(static_cast<float>(v));
        }
    }

    void mouseDown(juce::MouseEvent const& e) override {
        if (e.originalComponent == this) return;

        for (size_t i = 0; i < cubes_.size(); ++i) {
            if (e.originalComponent == cubes_[i].get()) {
                OnValueChanged(i);
                break;
            }
        }
    }

    std::unique_ptr<juce::ParameterAttachment> attach_;
    Choice* selecting_{};
    std::vector<std::unique_ptr<Choice>> cubes_;
};

// ----------------------------------------
// flat toggle box
// ----------------------------------------
class Switch : public juce::ToggleButton {
public:
    Switch() {
        on_text_ = "on";
        off_text_ = "off";
    }

    Switch(juce::StringRef _text) {
        on_text_ = _text;
        off_text_ = _text;
    }

    Switch(juce::StringRef on_text, juce::StringRef off_text) {
        on_text_ = on_text;
        off_text_ = off_text;
    }

    ~Switch() override {
        attach_ = nullptr;
    }

    void BindParam(juce::AudioProcessorValueTreeState& apvts, juce::StringRef id) {
        auto* param = apvts.getParameter(id);
        BindParam(param);
    }

    void BindParam(juce::RangedAudioParameter* param) {
        jassert(param != nullptr);
        attach_ = nullptr;
        attach_ = std::make_unique<juce::ButtonParameterAttachment>(*param, *this);
    }

    void paint(juce::Graphics& g) override {
        auto color = getToggleState() ? active_control : inactive_control;
        auto b = getLocalBounds();
        g.setColour(color);
        g.fillRect(b);
        g.setColour(ui::text);
        g.drawRect(b);
        g.drawText(getToggleState() ? on_text_ : off_text_, b, juce::Justification::centred);
    }
private:
    juce::String on_text_;
    juce::String off_text_;
    std::unique_ptr<juce::ButtonParameterAttachment> attach_;
};

// ----------------------------------------
// flat button
// ----------------------------------------
class FlatButton : public juce::TextButton {
public:
    FlatButton() {}

    FlatButton(juce::StringRef _text) {
        setButtonText(_text);
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(isDown() || isMouseOver() ? active_control : inactive_control);
        auto b = getLocalBounds();
        auto const fb = b.toFloat();
        g.setColour(ui::text);
        if (isDown()) {
            g.drawHorizontalLine(0, 0, fb.getRight());
            g.drawHorizontalLine(1, 0, fb.getRight());
            g.drawVerticalLine(0, 0, fb.getBottom());
            g.drawVerticalLine(1, 0, fb.getBottom());
        }
        else {
            g.drawRect(b);
        }
        g.setColour(ui::text);
        g.drawText(getButtonText(), b, juce::Justification::centred);
    }
};

// ----------------------------------------
// flat combobox
// ----------------------------------------
class FlatCombobox : public juce::ComboBox {
public:
    FlatCombobox() {
        setLookAndFeel(GetLookAndFeel());
        setJustificationType(juce::Justification::centredLeft);
    }

    ~FlatCombobox() override {
        attach_ = nullptr;
        setLookAndFeel(nullptr);
    }

    void BindParam(juce::AudioProcessorValueTreeState& apvts, juce::StringRef id) {
        auto* param = apvts.getParameter(id);
        BindParam(static_cast<juce::AudioParameterChoice*>(param));
    }

    void BindParam(juce::AudioParameterChoice* param) {
        jassert(param != nullptr);
        attach_ = nullptr;

        clear();
        addItemList(param->choices, 1);
        // combobox_.setSelectedItemIndex(static_cast<juce::AudioParameterChoice*>(param)->getIndex());
        attach_ = std::make_unique<juce::ComboBoxParameterAttachment>(*param, *this);
    }
private:
    std::unique_ptr<juce::ComboBoxParameterAttachment> attach_;
};

} // namespace ui
