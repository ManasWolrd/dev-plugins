#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <span>

#include "color_preset.hpp"

namespace ui {

inline const juce::Identifier kPaletteTextColor{"paletteTextColor"};

inline void SetPaletteTextColor(juce::Label& label) {
    label.getProperties().set(kPaletteTextColor, true);
    label.setColour(juce::Label::textColourId, ui::text);
}

inline void RefreshPaletteText(juce::Component& component) {
    if (component.getProperties().contains(kPaletteTextColor)) {
        component.setColour(juce::Label::textColourId, ui::text);
    }
    for (auto* child : component.getChildren()) {
        RefreshPaletteText(*child);
    }
}

// ---------------------------------------- dial ----------------------------------------
class CustomLookAndFeel : public juce::LookAndFeel_V4 {
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
                          const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider& s) override {
        // Radius of knob
        auto radius = juce::jmin(static_cast<float>(width) / 2.0f, static_cast<float>(height) / 2.0f) - 3.0f;
        // Centre point (centreX, centreY) of knob
        auto centreX = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
        auto centreY = static_cast<float>(y) + static_cast<float>(height) * 0.5f + 3.0f;

        auto thickness = std::max(3.0f, 0.1f * radius);

        // current angle of the slider
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Draw path of the slider backgound (in darker background colour)
        juce::Path backgroundArc;
        backgroundArc.addCentredArc(centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(ui::text);
        g.strokePath(backgroundArc,
                     juce::PathStrokeType(thickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        // Draw path of slider foreground (in white)
        juce::Path foregroundArc;
        foregroundArc.addCentredArc(centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(s.isEnabled() ? dial : inactive_control);
        g.strokePath(foregroundArc,
                     juce::PathStrokeType(thickness, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Pointer
        juce::Path p;
        auto pointerLength = radius * 1.f;
        auto pointerThickness = thickness;
        p.addRectangle(-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.setColour(ui::text);
        g.fillPath(p);
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos, float minSliderPos,
                          float maxSliderPos, juce::Slider::SliderStyle style, juce::Slider& s) override {
        if (style == juce::Slider::SliderStyle::LinearBar) {
            g.fillAll(inactive_control);
            juce::Rectangle<int> bound{x, y, width, height};
            g.setColour(slider_fill);
            g.fillRect(bound.removeFromLeft(static_cast<int>(sliderPos)));
            juce::Rectangle<int> bound2{x, y, width, height};
            g.setColour(ui::text);
            g.setColour(ui::text);
            g.drawRect(bound2);
            // g.drawText(s.getTextFromValue(s.getValue()), bound2, juce::Justification::centred);
        }
        else if (style == juce::Slider::SliderStyle::LinearBarVertical) {
        }
        else {
            juce::LookAndFeel_V4::drawLinearSlider(g, x, y, width, height, sliderPos, minSliderPos, maxSliderPos, style,
                                                   s);
        }
    }

    // Slider textbox
    void drawLabel(juce::Graphics& g, juce::Label& label) override {
        g.setColour(ui::text);

        juce::String text = label.getText();
        int width = label.getWidth();
        int height = label.getHeight();
        // g.setFont(juce::Font{juce::FontOptions{static_cast<float>(height)}});
        g.setFont(label.getFont());
        g.drawFittedText(text, 0, 0, width, height, label.getJustificationType(), 1);
    }

    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown, int buttonX, int buttonY,
                      int buttonW, int buttonH, juce::ComboBox& box) override {
        juce::ignoreUnused(width, height, isButtonDown);
        g.fillAll(box.isEnabled() ? ui::control_background : ui::main_background);
        g.setColour(ui::text);
        g.drawRect(g.getClipBounds());
        juce::Rectangle<int> b{buttonX, buttonY, buttonW, buttonH};
        g.drawText(juce::String::fromUTF8("▼"), b, juce::Justification::centred);
    }

    void positionComboBoxText(juce::ComboBox& box, juce::Label& label) override {
        label.setBounds(4, 1, box.getWidth() - 30, box.getHeight() - 2);

        label.setFont(getComboBoxFont(box));
    }

    void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override {
        juce::ignoreUnused(width, height);
        g.fillAll(ui::control_background);
    }

    void drawMenuBarItem(juce::Graphics& g, int width, int height, int itemIndex, const juce::String& itemText,
                         bool isMouseOverItem, bool isMenuOpen, bool /*isMouseOverBar*/,
                         juce::MenuBarComponent& menuBar) override {
        if (!menuBar.isEnabled()) {
            g.setColour(ui::main_background);
        }
        else if (isMenuOpen || isMouseOverItem) {
            g.fillAll(ui::control_background);
            g.setColour(ui::text);
        }
        else {
            g.setColour(ui::text);
        }

        g.setFont(getMenuBarFont(menuBar, itemIndex, itemText));
        g.drawFittedText(itemText, 0, 0, width, height, juce::Justification::centredLeft, 1);
    }

    void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area, const bool isSeparator,
                           const bool isActive, const bool isHighlighted, const bool isTicked, const bool hasSubMenu,
                           const juce::String& text, const juce::String& shortcutKeyText, const juce::Drawable* icon,
                           const juce::Colour* const textColourToUse) override {
        juce::ignoreUnused(textColourToUse);

        if (isSeparator) {
            auto r = area.reduced(4, 0);
            r.removeFromTop(juce::roundToInt(((float)r.getHeight() * 0.5f) - 0.5f));

            g.setColour(ui::text);
            g.fillRect(r.removeFromTop(1));
        }
        else {
            auto r = area.reduced(1);
            auto text_color = ui::text;

            if (isHighlighted && isActive) {
                g.setColour(slider_fill);
                g.fillRect(r);
            }
            else if (!isActive) {
                text_color = inactive_control;
            }

            r.reduce(juce::jmin(5, area.getWidth() / 20), 0);

            auto font = getPopupMenuFont();

            auto maxFontHeight = (float)r.getHeight() / 1.3f;

            if (font.getHeight() > maxFontHeight) font.setHeight(maxFontHeight);

            g.setFont(font);

            auto iconArea = r.removeFromLeft(juce::roundToInt(maxFontHeight)).toFloat();

            if (icon != nullptr) {
                icon->drawWithin(g, iconArea,
                                 juce::RectanglePlacement::centred | juce::RectanglePlacement::onlyReduceInSize, 1.0f);
                r.removeFromLeft(juce::roundToInt(maxFontHeight * 0.5f));
            }
            else if (isTicked) {
                auto tick = getTickShape(1.0f);
                g.setColour(text_color);
                g.fillPath(tick,
                           tick.getTransformToScaleToFit(iconArea.reduced(iconArea.getWidth() / 5, 0).toFloat(), true));
            }

            if (hasSubMenu) {
                auto arrowH = 0.6f * getPopupMenuFont().getAscent();

                auto x = static_cast<float>(r.removeFromRight((int)arrowH).getX());
                auto halfH = static_cast<float>(r.getCentreY());

                juce::Path path;
                path.startNewSubPath(x, halfH - arrowH * 0.5f);
                path.lineTo(x + arrowH * 0.6f, halfH);
                path.lineTo(x, halfH + arrowH * 0.5f);

                g.setColour(text_color);
                g.strokePath(path, juce::PathStrokeType(2.0f));
            }

            r.removeFromRight(3);
            g.setColour(text_color);
            g.drawFittedText(text, r, juce::Justification::centredLeft, 1);

            if (shortcutKeyText.isNotEmpty()) {
                auto f2 = font;
                f2.setHeight(f2.getHeight() * 0.75f);
                f2.setHorizontalScale(0.95f);
                g.setFont(f2);

                g.drawText(shortcutKeyText, r, juce::Justification::centredRight, true);
            }
        }
    }

    /** Build the tooltip text layout — shared by getTooltipBounds (sizing)
        and drawTooltip (drawing). max_width caps the line width; the text
        wraps to fit it. */
    juce::TextLayout LayoutTooltipText(const juce::String& text, juce::Colour colour, float max_width) const {
        constexpr float kTooltipFontSize = 13.0f;

        juce::AttributedString s;
        s.setWordWrap(juce::AttributedString::WordWrap::byChar);
        s.setJustification(juce::Justification::left);
        s.append(text,
                 juce::FontOptions(kTooltipFontSize, juce::Font::FontStyleFlags::plain)
                     .withMetricsKind(getDefaultMetricsKind()),
                 colour);

        juce::TextLayout tl;
        tl.createLayoutWithBalancedLineLengths(s, max_width);
        return tl;
    }

    juce::Rectangle<int> getTooltipBounds(const juce::String& tipText, juce::Point<int> screenPos,
                                          juce::Rectangle<int> parentArea) override {
        // child tooltip windows are clipped to the parent, so wrap at the
        // parent width (capped at 400) instead of assuming a wide screen
        auto const max_w = juce::jmax(juce::jmin(800.0f, static_cast<float>(parentArea.getWidth()) - 8.0f), 50.0f);
        auto const tl = LayoutTooltipText(tipText, findColour(juce::TooltipWindow::textColourId), max_w);
        auto const w = static_cast<int>(tl.getWidth()) + 14;
        auto const h = static_cast<int>(tl.getHeight()) + 6;

        return juce::Rectangle<int>(screenPos.x > parentArea.getCentreX() ? screenPos.x - (w + 12) : screenPos.x + 24,
                                    screenPos.y > parentArea.getCentreY() ? screenPos.y - (h + 6) : screenPos.y + 6, w,
                                    h)
            .constrainedWithin(parentArea);
    }

    void drawTooltip(juce::Graphics& g, const juce::String& text, int width, int height) override {
        juce::Rectangle<int> bounds(width, height);
        auto const cornerSize = 5.0f;

        g.setColour(findColour(juce::TooltipWindow::backgroundColourId));
        g.fillRoundedRectangle(bounds.toFloat(), cornerSize);

        g.setColour(findColour(juce::TooltipWindow::outlineColourId));
        g.drawRoundedRectangle(bounds.toFloat().reduced(0.5f, 0.5f), cornerSize, 1.0f);

        // lay out at the draw area width so the text always wraps and fits
        LayoutTooltipText(text, findColour(juce::TooltipWindow::textColourId),
                          static_cast<float>(juce::jmax(width - 8, 50)))
            .draw(g, bounds.reduced(4, 2).toFloat());
    }
};

inline static CustomLookAndFeel* GetLookAndFeel() {
    static CustomLookAndFeel l;
    return &l;
}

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
// flat numeric box
// ----------------------------------------
class FlatNumericBox : public juce::Component {
public:
    FlatNumericBox()
        : slider_menu_(slider) {
        slider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
        slider.setLookAndFeel(GetLookAndFeel());
        slider.addMouseListener(&slider_menu_, true);
        addAndMakeVisible(slider);
        slider_menu_.menu_.setLookAndFeel(GetLookAndFeel());
    }

    ~FlatNumericBox() override {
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
