#pragma once
#include <cstddef>
#include <vector>

#include <juce_gui_basics/juce_gui_basics.h>

#include "dsp/iir_design.hpp"

// Magnitude response of the prototype filter, i.e. before the allpass warping
// that replicates it into the audible notches. Peak-normalised to 0 dB.
class ResponseView : public juce::Component {
public:
    ResponseView();

    void SetPrototype(deepphaser::PrototypeDesign const& prototype);

    void paint(juce::Graphics& g) override;
    void resized() override;
private:
    static constexpr float kDbFloor = -60.0f;
    static constexpr float kDbCeil = 3.0f;
    // Nulls deeper than the floor are mapped past the bottom edge and clipped, so
    // they read as a drop through the axis instead of a line lying on it.
    static constexpr float kDbFloorOvershoot = 12.0f;
    static constexpr size_t kGrid = 256;
    static constexpr int kInsetLeft = 30;   // dB ticks
    static constexpr int kInsetRight = 8;
    static constexpr int kInsetTop = 8;
    static constexpr int kInsetBottom = 16; // ω/π ticks

    static std::vector<float> ComputeDb(deepphaser::PrototypeDesign const& prototype);

    juce::Rectangle<int> PlotBounds() const;
    float DbToY(juce::Rectangle<float> plot, float db) const;

    juce::Label title_{"", "prototype response"};
    std::vector<float> db_;
};
