#pragma once
#include <opxy/draw.hpp>
namespace scalesplus {
struct DisplayState { opxy::u32 reserved; };
// 222 existing keyboard/dot/letter nodes + 7 centered FIND dots + 2 symbol
// strokes; ninth text slot is the suffix of a chord with a vector ° or ø.
// Tenth text slot is the FIND inversion readout.
using Frame = opxy::draw::Frame<0,0,231,10,8>;
}
