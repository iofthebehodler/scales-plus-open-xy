#include <opxy/player.hpp>
namespace musical {
#include "scale_engine.h"
}
// OP-XY player routing and arpeggiator adapted from MartinfraDD/scales,
// commit 47986121f401f7c95722626f5eae591918002d92 (MIT).
namespace scalesplus {
using namespace musical;
using opxy::u8; using opxy::u16; using opxy::u32; using opxy::i32;
using opxy::player::Controls; using opxy::player::Plan; using opxy::player::Tone; using opxy::player::Update;
const u32 kMaxRoots=8, kMaxTones=MAX_TONES, kQueued=65535, kDrain=8;
static_assert(kMaxTones<=opxy::player::max_tones,"SDK chord capacity");
const u8 periods[]={0,240,160,120,80,60,40,30,20,15};
const u8 gates[]={25,55,100};
const char* const flat_names[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
const char* const rates[]={"OFF","1/4","1/4T","1/8","1/8T","1/16","1/16T","1/32","1/32T","1/64"};
const char* const directions[]={"UP","DOWN","UP/DN","U/R/D","RAND","ORDER"};
const char* const lengths[]={"STAC","NORM","LEG"};
const char* const ranges[]={"1 OCT","2 OCT","3 OCT","4 OCT"};
struct Root {u8 note,velocity,count,pitch[kMaxTones],resound,arp;};
struct Arp {u8 running,carrier,stop,falling,audible;u16 rest;u32 wait,position;Tone tone;};
struct State {Root roots[kMaxRoots];u32 silent[4];Arp arp;u32 seed;u8 input,calls,fit_code;u32 last_shift;};
static_assert(sizeof(State)<=opxy::player::state_bytes,"player state budget");
struct Settings {u32 key,scale,fit,chord,quality,rate,direction,length,range; i32 anchor;};
// Zeroed state means WHITE. Shift detents are relative, so a saved FIT is
// independent of the unsaved SDK shift-value bucket after a project reload.
static u32 fit_now(const State& state,const Controls& c){
    const u32 code=state.fit_code<=4?state.fit_code:0;
    const i32 current=(code+4)%5;
    const i32 delta=static_cast<i32>(static_cast<u32>(c.shift_turns[2])-state.last_shift);
    if(delta>4-current)return 4;
    if(delta< -current)return 0;
    return current+delta;
}
static void sync_fit(State& state,const Controls& c){state.fit_code=(fit_now(state,c)+1)%5;state.last_shift=static_cast<u32>(c.shift_turns[2]);}
static Settings settings(const State& state,const Controls& c){
    using opxy::player::choice;
    return {choice(c.value[0],12),choice(c.value[1],12),fit_now(state,c),choice(c.value[3],10),choice(c.value[2],7),choice(c.value[4],10),choice(c.value[5],6),choice(c.value[6],3),1+choice(c.value[7],4),static_cast<i32>(c.lowest_key)+7};
}
static u32 tones(const Settings& s,u32 note,u8* pitches){
    unsigned char out[MAX_TONES];const u32 n=chord_tones(s.key,s.scale,s.fit,s.chord,note,s.anchor,out,s.quality);
    for(u32 i=0;i<n;++i)pitches[i]=out[i]-1;
    return n;
}
static void plan_for(const Root& root,Plan& plan){plan.count=root.count;for(u32 i=0;i<root.count;++i)plan.tones[i]=Tone{root.pitch[i],root.velocity,0};}
static Root* held(State& state,u32 note){for(auto& r:state.roots)if(r.note==note+1)return &r;return nullptr;}
static Root* vacant(State& state){for(auto& r:state.roots)if(!r.note)return &r;return nullptr;}
static void drop(State& state,Root* r){Root* last=state.roots+kMaxRoots-1;for(;r<last;++r)*r=r[1];*last=Root{};}
static bool arpeggiated(const State& state){for(const auto& r:state.roots)if(r.note&&r.arp)return true;return false;}
static bool share_pitch(const Root& a,const Root& b){for(u32 i=0;i<a.count;++i)for(u32 j=0;j<b.count;++j)if(a.pitch[i]==b.pitch[j])return true;return false;}
static bool test_bit(const u32* bits,u32 n){return (bits[n/32]>>(n%32))&1u;}
static void set_bit(u32* bits,u32 n,bool on){u32 mask=1u<<(n%32);if(on)bits[n/32]|=mask;else bits[n/32]&=~mask;}
// Preserve upstream's root order, pitch deduplication and stock carrier logic.
static u32 gather(const State& state,bool sorted,Tone* pool){
    u32 count=0;for(const auto& r:state.roots){if(!r.note||!r.arp)continue;
        for(u32 i=0;i<r.count;++i){u8 pitch=r.pitch[i];bool known=false;for(u32 j=0;j<count;++j)known|=pool[j].pitch==pitch;if(known)continue;
            u32 at=count++;for(;sorted&&at&&pool[at-1].pitch>pitch;--at)pool[at]=pool[at-1];pool[at]=Tone{pitch,r.velocity,0};}}
    return count;
}
static bool repeated(const Tone* pool,u32 count,u32 i,u32 octave){for(u32 j=0;j<count;++j)for(u32 d=1;d<=octave;++d)if(pool[j].pitch==pool[i].pitch+12*d)return true;return false;}
static u32 spread(const Tone* pool,u32 count,u32 range,u32 wanted,Tone& out){u32 n=0;for(u32 octave=0;octave<range;++octave)for(u32 i=0;i<count;++i){u32 pitch=pool[i].pitch+12*octave;if(pitch>127||repeated(pool,count,i,octave))continue;if(n++==wanted)out=Tone{static_cast<u8>(pitch),pool[i].velocity,0};}return n;}
static bool beyond(const Tone* pool,u32 count,u32 range,i32 from,bool down,Tone& out){bool found=false;for(u32 octave=0;octave<range;++octave)for(u32 i=0;i<count;++i){i32 p=pool[i].pitch+12*static_cast<i32>(octave);if(p>127||(down?p>=from:p<=from))continue;if(found&&(down?p<=out.pitch:p>=out.pitch))continue;out=Tone{static_cast<u8>(p),pool[i].velocity,0};found=true;}return found;}
static Tone end(const Tone* pool,u32 count,u32 range,bool top){Tone out={};beyond(pool,count,range,top?128:-1,top,out);return out;}
static Tone next_in_order(Arp& arp,u32 direction,const Tone* pool,u32 count,u32 range){
    Tone out={};i32 last=arp.tone.pitch;if(!arp.position++){arp.falling=0;return end(pool,count,range,direction==1);}
    if(direction==0)return beyond(pool,count,range,last,false,out)?out:end(pool,count,range,false);
    if(direction==1)return beyond(pool,count,range,last,true,out)?out:end(pool,count,range,true);
    if(beyond(pool,count,range,last,arp.falling,out))return out;
    arp.falling=!arp.falling;if(direction==3)return end(pool,count,range,arp.falling);
    return beyond(pool,count,range,last,arp.falling,out)?out:end(pool,count,range,false);
}
static Tone next_tone(State& state,const Settings& s){
    Tone pool[kMaxRoots*kMaxTones];const u32 count=gather(state,s.direction!=5,pool);if(!count)return Tone{};
    if(s.direction!=5&&s.direction!=4)return next_in_order(state.arp,s.direction,pool,count,s.range);
    Tone tone={};const u32 n=spread(pool,count,s.range,~0u,tone);if(!n)return tone;
    u32 i=state.arp.position++%n;if(s.direction==4){state.seed=state.seed*1664525u+1013904223u;i=(state.seed>>16)%n;}spread(pool,count,s.range,i,tone);return tone;
}
static u32 pace(Arp& arp,const Settings& s){u32 steps=periods[s.rate],gate=steps*gates[s.length]/100;arp.rest=static_cast<u16>(steps-gate);return gate;}
static void start(State& state,const Root& root,Plan& plan){Arp& arp=state.arp;arp=Arp{};arp.running=1;arp.carrier=root.note-1;arp.tone=Tone{root.pitch[0],root.velocity,static_cast<u16>(kQueued)};arp.wait=1;plan.count=1;plan.tones[0]=arp.tone;}
static void halt(Arp& arp){arp.running=0;arp.audible=0;arp.stop=1;}
static bool advance(State& state,const Settings& s,Update& change){
    Arp& arp=state.arp;if(!arp.running)return false;if(!s.rate){halt(arp);return false;}if(--arp.wait)return false;
    change.root=arp.carrier;change.plan.count=1;Tone& tone=change.plan.tones[0];
    if(arp.rest){tone=arp.tone;tone.delay=kQueued;arp.wait=arp.rest;arp.rest=0;arp.audible=0;return true;}
    tone=arp.tone=next_tone(state,s);arp.audible=1;arp.wait=pace(arp,s);return true;
}
static bool pending(State& state,Update& change){change.plan.count=0;if(state.arp.stop){state.arp.stop=0;change.root=state.arp.carrier;return true;}for(auto& r:state.roots){if(!r.note||!r.resound)continue;r.resound=0;change.root=r.note-1u;plan_for(r,change.plan);return true;}return false;}
bool press(State& state,const Controls& controls,u32 note,u32 velocity,Plan& plan){
    sync_fit(state,controls);state.input=1;plan.count=0;if(note>127||velocity>127)return true;Settings s=settings(state,controls);Root next={};next.note=note+1;next.velocity=velocity;next.count=tones(s,note,next.pitch);Root* root=held(state,note);
    if(!next.count){if(!root)set_bit(state.silent,note,true);return true;}
    next.arp=root?root->arp:s.rate!=0;if(!root)root=vacant(state);if(!root)return true;set_bit(state.silent,note,false);*root=next;Arp& arp=state.arp;
    if(root->arp){if(!arp.running&&s.rate)start(state,*root,plan);return true;}
    if(arp.carrier==note){arp.running=0;arp.audible=0;}plan_for(*root,plan);return true;
}
bool release(State& state,u32 note){state.input=1;if(note>127)return true;bool was_silent=test_bit(state.silent,note);set_bit(state.silent,note,false);Arp& arp=state.arp;Root* root=held(state,note);if(!root)return was_silent||(arp.running&&arp.carrier==note);Root gone=*root;drop(state,root);if(gone.arp){if(arp.running&&!arpeggiated(state))halt(arp);return true;}for(auto& other:state.roots)if(other.note&&!other.arp&&share_pitch(other,gone))other.resound=1;return false;}
bool update(State& state,const Controls& controls,Update& change){sync_fit(state,controls);bool step=!state.calls&&!state.input;state.input=0;change.mode=opxy::player::Replace;bool more=(step&&advance(state,settings(state,controls),change))||pending(state,change);state.calls=more&&state.calls+1u<kDrain?state.calls+1u:0;return more;}
void reset(State& state){const u8 fit=state.fit_code;const u32 shift=state.last_shift;state=State{};state.fit_code=fit;state.last_shift=shift;}
u32 save(const State& state,u8* out,u32 capacity){if(capacity<2)return 2;out[0]=1;out[1]=state.fit_code;return 2;}
bool load(State& state,const u8* in,u32 size){if(size!=2||in[0]!=1||in[1]>4)return false;state=State{};state.fit_code=in[1];return true;}
static bool played_class(const State& state,u32 pitch){for(const auto& r:state.roots){if(!r.note||r.arp)continue;const u32 count=r.count<=kMaxTones?r.count:kMaxTones;for(u32 i=0;i<count;++i)if(pc(r.pitch[i])==static_cast<int>(pitch))return true;}return state.arp.running&&state.arp.audible&&pc(state.arp.tone.pitch)==static_cast<int>(pitch);}
} // namespace scalesplus
