#include "response_view.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <numbers>

#include "pluginshared/ui/color_preset.hpp"

ResponseView::ResponseView() {
    addAndMakeVisible(title_);
}

void ResponseView::SetPrototype(deepphaser::PrototypeDesign const& prototype) {
    db_ = ComputeDb(prototype);
    repaint();
}

std::vector<float> ResponseView::ComputeDb(deepphaser::PrototypeDesign const& prototype) {
    std::vector<std::complex<double>> poles, zeros;
    poles.reserve(prototype.count * 2);
    zeros.reserve(prototype.zero_count);
    for (size_t i = 0; i < prototype.count; ++i) {
        std::complex<double> const pole{prototype.poles[i].real(), prototype.poles[i].imag()};
        poles.push_back(pole);
        poles.push_back(std::conj(pole));
    }
    for (size_t i = 0; i < prototype.zero_count; ++i) {
        zeros.push_back({prototype.zeros[i].real(), prototype.zeros[i].imag()});
    }

    std::vector<float> mags(kGrid, 1.0f);
    if (!poles.empty()) {
        for (size_t i = 0; i < kGrid; ++i) {
            float const x = static_cast<float>(i) / static_cast<float>(kGrid - 1);
            std::complex<double> const q{
                std::cos(std::numbers::pi_v<double> * x),
                -std::sin(std::numbers::pi_v<double> * x)};
            std::complex<double> num{1.0, 0.0};
            std::complex<double> den{1.0, 0.0};
            for (auto const& z : zeros) {
                num *= (1.0 - z * q);
            }
            for (auto const& p : poles) {
                den *= (1.0 - p * q);
            }
            double const m = std::abs(num / den);
            mags[i] = std::isfinite(m) ? static_cast<float>(m) : 0.0f;
        }
    }

    float peak = 0.0f;
    for (float m : mags) {
        peak = std::max(peak, m);
    }

    std::vector<float> db(kGrid);
    if (peak <= 1.0e-12f) {
        std::fill(db.begin(), db.end(), kDbFloor - kDbFloorOvershoot);
    }
    else {
        for (size_t i = 0; i < kGrid; ++i) {
            float const rel = std::max(mags[i] / peak, 1.0e-9f);
            db[i] = std::clamp(20.0f * std::log10(rel), kDbFloor - kDbFloorOvershoot, kDbCeil);
        }
    }
    return db;
}

juce::Rectangle<int> ResponseView::PlotBounds() const {
    auto b = getLocalBounds();
    b.removeFromTop(static_cast<int>(title_.getFont().getHeight() * 1.2f));
    b.reduce(4, 4);
    b.removeFromLeft(kInsetLeft);
    b.removeFromRight(kInsetRight);
    b.removeFromTop(kInsetTop);
    b.removeFromBottom(kInsetBottom);
    return b;
}

float ResponseView::DbToY(juce::Rectangle<float> plot, float db) const {
    float const norm = (db - kDbFloor) / (kDbCeil - kDbFloor);
    return plot.getBottom() - plot.getHeight() * norm;
}

void ResponseView::paint(juce::Graphics& g) {
    auto const b = getLocalBounds();
    g.setColour(ui::chart_background);
    g.fillRect(b);

    auto const plot = PlotBounds();
    auto const pf = plot.toFloat();
    if (db_.empty() || pf.getHeight() <= 0.0f) {
        return;
    }

    // grid: -30 dB reference and 0 dB peak line
    g.setColour(ui::chart_line.withAlpha(0.12f));
    g.drawLine(pf.getX(), DbToY(pf, -30.0f), pf.getRight(), DbToY(pf, -30.0f), 1.0f);
    g.setColour(ui::chart_line.withAlpha(0.30f));
    g.drawLine(pf.getX(), DbToY(pf, 0.0f), pf.getRight(), DbToY(pf, 0.0f), 1.0f);

    g.setFont(juce::Font{juce::FontOptions{10.0f}});
    g.setColour(ui::inactive_control);

    auto const tick_left = [&](float db) {
        float const y = DbToY(pf, db);
        g.drawLine(static_cast<float>(plot.getX()) - 4.0f, y, static_cast<float>(plot.getX()), y, 1.0f);
        juce::String const label = juce::String::formatted("%d", static_cast<int>(db));
        g.drawFittedText(label, {b.getX() + 2, static_cast<int>(y) - 6, plot.getX() - b.getX() - 8, 12},
                         juce::Justification::centredRight, 1);
    };
    tick_left(kDbFloor);
    tick_left(-30.0f);
    tick_left(0.0f);

    auto const tick_bottom = [&](float x) {
        float const px = pf.getX() + pf.getWidth() * x;
        g.drawLine(px, pf.getBottom(), px, pf.getBottom() + 4.0f, 1.0f);
        juce::String const label = juce::String::formatted("%.2g", x);
        g.drawFittedText(label, {static_cast<int>(px) - 20, plot.getBottom() + 2, 40, 12},
                         juce::Justification::centred, 1);
    };
    tick_bottom(0.0f);
    tick_bottom(0.25f);
    tick_bottom(0.5f);
    tick_bottom(0.75f);
    tick_bottom(1.0f);
    g.drawFittedText("rad", {b.getX() + 2, plot.getBottom() + 2, 30, 12}, juce::Justification::centredLeft, 1);

    juce::Path curve;
    for (size_t i = 0; i < kGrid; ++i) {
        float const px = pf.getX() + pf.getWidth() * static_cast<float>(i) / static_cast<float>(kGrid - 1);
        float const py = DbToY(pf, db_[i]);
        if (i == 0) {
            curve.startNewSubPath(px, py);
        }
        else {
            curve.lineTo(px, py);
        }
    }

    juce::Path filled{curve};
    filled.lineTo(pf.getRight(), pf.getBottom());
    filled.lineTo(pf.getX(), pf.getBottom());
    filled.closeSubPath();

    // Curve values below the floor map past the bottom edge; clipping keeps them
    // from being drawn over the axis labels.
    juce::Graphics::ScopedSaveState clip{g};
    g.reduceClipRegion(plot);

    g.setColour(ui::chart_line.withAlpha(0.10f));
    g.fillPath(filled);

    g.setColour(ui::chart_line);
    g.strokePath(curve, juce::PathStrokeType(1.5f));
}

void ResponseView::resized() {
    auto b = getLocalBounds();
    title_.setBounds(b.removeFromTop(static_cast<int>(title_.getFont().getHeight() * 1.2f)));
}
