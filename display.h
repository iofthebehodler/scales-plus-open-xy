#pragma once
#include <opxy/draw.hpp>
namespace scalesplus {
struct DisplayState { opxy::u32 reserved; };
using Frame = opxy::draw::Frame<0,0,222,8,6>;
}
