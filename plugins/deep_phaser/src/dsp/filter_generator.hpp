#pragma once
#include <array>
#include <cstddef>
#include <span>

#include <juce_core/juce_core.h>

#include "iir_design.hpp"

// ------------------------------------------------------------
// Prototype filter generators.
//
// A mode only has to fill the prototype pole/zero pairs; everything downstream
// (partial fractions, warping by A(z)^N, barberpole rotation) is shared, so a
// new mode never touches the DSP path.
//
// The APVTS only knows generic knob slots (param1..paramN). A mode's descriptor
// gives them meaning: the label shown on the dial, the normalized→physical
// mapping used both by the generator and by the value readout, and the default
// a Cmd/Ctrl+click resets to.
//
// Only the interface lives here; the mode table itself is in
// filter_generator.cpp so adding a mode rebuilds one translation unit instead of
// every file that includes this header.
// ------------------------------------------------------------
namespace deepphaser {

static constexpr size_t kNumSlots = 3;

// Knob values exactly as stored by the APVTS, i.e. normalized to [0, 1].
struct DesignParams {
    std::array<float, kNumSlots> knobs{};
};

struct ParamDescriptor {
    juce::String name;
    juce::NormalisableRange<float> range;
    float default_value; // in the units of `range`
};

struct ModeDescriptor;

using DesignFn = void (*)(ModeDescriptor const&, DesignParams const&, PrototypeDesign&);

struct ModeDescriptor {
    juce::String name;
    std::span<ParamDescriptor const> params; // fills the leading slots
    DesignFn design;
};

size_t NumModes();

// Out-of-range indices are clamped (and asserted).
ModeDescriptor const& GetMode(size_t index);

// Choice-parameter item list, in mode order; index 0 is the default mode.
juce::StringArray MakeModeNames();

// `mode_index` is the choice parameter value.
void DesignPrototype(int mode_index, DesignParams const& params, PrototypeDesign& out);

} // namespace deepphaser
