#pragma once
#include <cstdint>
namespace opxy {using u8=uint8_t;using u16=uint16_t;using u32=uint32_t;using i32=int32_t;namespace player {
constexpr unsigned max_tones=8,state_bytes=2048;
struct Tone{u8 pitch,velocity;u16 delay;};struct Plan{u32 count;Tone tones[8];};enum UpdateMode{Replace,Add};struct Update{u32 root;UpdateMode mode;Plan plan;};
enum NoteSource : u32 {SequencedNote,KeyboardNote,MidiNote,OtherNote};struct Controls{i32 value[8];u32 lowest_key,bpm_x10,shift;i32 shift_value[8],shift_turns[8];u8 clicks[4];i32 turns[8],turned[8];u32 note_source;};
inline u32 choice(i32 value,u32 choices){if(choices<2)return 0;u32 bucket=((static_cast<u32>(value<0?0:value)>>16)*choices)>>15;return bucket<choices?bucket:choices-1;}
}}
