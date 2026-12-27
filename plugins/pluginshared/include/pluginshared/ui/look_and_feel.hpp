#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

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

// ---------------------------------------- look and feel ----------------------------------------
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

    // Slider textbox
    void drawLabel(juce::Graphics& g, juce::Label& label) override {
        g.setColour(ui::text);

        juce::String label_text = label.getText();
        int width = label.getWidth();
        int height = label.getHeight();
        // g.setFont(juce::Font{juce::FontOptions{static_cast<float>(height)}});
        g.setFont(label.getFont());
        g.drawFittedText(label_text, 0, 0, width, height, label.getJustificationType(), 1);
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
                           const juce::String& item_text, const juce::String& shortcutKeyText, const juce::Drawable* icon,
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
            g.drawFittedText(item_text, r, juce::Justification::centredLeft, 1);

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
    juce::TextLayout LayoutTooltipText(const juce::String& tooltip_text, juce::Colour colour, float max_width) const {
        constexpr float kTooltipFontSize = 13.0f;

        juce::AttributedString s;
        s.setWordWrap(juce::AttributedString::WordWrap::byChar);
        s.setJustification(juce::Justification::left);
        s.append(tooltip_text,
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

    void drawTooltip(juce::Graphics& g, const juce::String& tooltip_text, int width, int height) override {
        juce::Rectangle<int> bounds(width, height);
        auto const cornerSize = 5.0f;

        g.setColour(findColour(juce::TooltipWindow::backgroundColourId));
        g.fillRoundedRectangle(bounds.toFloat(), cornerSize);

        g.setColour(findColour(juce::TooltipWindow::outlineColourId));
        g.drawRoundedRectangle(bounds.toFloat().reduced(0.5f, 0.5f), cornerSize, 1.0f);

        // lay out at the draw area width so the text always wraps and fits
        LayoutTooltipText(tooltip_text, findColour(juce::TooltipWindow::textColourId),
                          static_cast<float>(juce::jmax(width - 8, 50)))
            .draw(g, bounds.reduced(4, 2).toFloat());
    }
};

inline static CustomLookAndFeel* GetLookAndFeel() {
    static CustomLookAndFeel l;
    return &l;
}

// Paints a vertical-drag slider as a flat bar with the value text on top of it.
class FlatSliderLookAndFeel final : public CustomLookAndFeel {
public:
    juce::Slider::SliderLayout getSliderLayout(juce::Slider& slider) override {
        juce::Slider::SliderLayout layout;
        layout.sliderBounds = slider.getLocalBounds().reduced(1);
        layout.textBoxBounds = slider.getLocalBounds();
        return layout;
    }

    juce::Label* createSliderTextBox(juce::Slider& slider) override {
        auto* label = CustomLookAndFeel::createSliderTextBox(slider);
        label->setInterceptsMouseClicks(false, true);
        return label;
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float, float, juce::Slider&) override {
        g.fillAll(inactive_control);

        g.setColour(slider_fill);
        g.fillRect(x, y, juce::roundToInt(static_cast<float>(width) * sliderPos), height);

        g.setColour(ui::text);
        g.drawRect(x, y, width, height);
    }
};

inline static FlatSliderLookAndFeel* GetFlatSliderLookAndFeel() {
    static FlatSliderLookAndFeel l;
    return &l;
}

} // namespace ui
