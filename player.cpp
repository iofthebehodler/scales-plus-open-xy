#include <opxy/player.hpp>
namespace musical {
#include "scale_engine.h"
}
namespace scalesplus {
using namespace musical;
using opxy::u8; using opxy::u32; using opxy::i32;
using opxy::player::Controls; using opxy::player::Plan; using opxy::player::Tone; using opxy::player::Update;
static_assert(MAX_TONES<=opxy::player::max_tones,"SDK tone capacity");
static const char* const flat_names[]={"C","Db","D","Eb","E","F","Gb","G","Ab","A","Bb","B"};
struct Settings {u8 key,scale,fit,chord,quality,voice,play;};
struct Root {u8 held,keyboard,chord,velocity,count,dirty,pitch[MAX_TONES];};
struct State {Root roots[128];Settings config;u8 initialized;};
static_assert(sizeof(State)<=opxy::player::state_bytes,"player state budget");
static Settings settings(const State& st,const Controls&){return st.initialized?st.config:Settings{0,0,1,2,1,0,0};}
static int clamp(int x,int hi){return x<0?0:x>hi?hi:x;}
static u32 tones(const Settings& s,int note,int anchor,u8* pitch){
 if(!s.play){int n=snap(s.key,s.scale,s.fit,note,anchor);if(n<0)return 0;pitch[0]=n;return 1;}
 u8 out[MAX_TONES];u32 n=voiced_tones(s.chord,s.quality,s.voice,note,out);for(u32 i=0;i<n;++i)pitch[i]=out[i]-1;return n;
}
static void plan_for(const Root& r,Plan& p){p.count=r.count;for(u32 j=0;j<r.count;++j)p.tones[j]=Tone{r.pitch[j],r.velocity,0};}
u32 turns_only(const State&,const Controls&){return 15;}
static void sync(State& st,const Controls& c){
 Settings old=settings(st,c),s=old;
 if(old.play){s.chord=1+clamp((int)s.chord-1+c.turned[0],8);s.quality=1+clamp((int)s.quality-1+c.turned[1],5);s.voice=normalize_voice(s.chord,s.quality,s.voice);s.voice=step_voice(s.chord,s.quality,s.voice,c.turned[2]);}
 else{s.key=clamp(s.key+c.turned[0],11);s.scale=clamp(s.scale+c.turned[1],11);s.fit=clamp(s.fit+c.turned[2],1);}
 s.play=clamp(s.play+c.turned[3],1);st.config=s;st.initialized=1;
 if(old.play&&(old.chord!=s.chord||old.quality!=s.quality||old.voice!=s.voice))for(int n=0;n<128;++n){Root& r=st.roots[n];if(r.held&&r.chord){Settings chord=s;chord.play=1;r.count=tones(chord,n,0,r.pitch);r.dirty=1;}}
}
bool press(State& st,const Controls& c,u32 note,u32 velocity,Plan& p){
 sync(st,c);p.count=0;if(note>127||!velocity||velocity>127)return true;Root& r=st.roots[note];Settings s=st.config;
 bool keyboard=c.note_source==opxy::player::KeyboardNote;
 if(!r.held&&keyboard&&s.play){for(const Root& other:st.roots)if(other.held&&other.chord)for(u32 j=0;j<other.count;++j)if(other.pitch[j]==note){r=Root{};r.held=1;r.keyboard=1;return true;}}
 r=Root{};r.held=1;r.keyboard=keyboard;r.chord=s.play;r.velocity=velocity;r.count=tones(s,note,(int)c.lowest_key+7,r.pitch);plan_for(r,p);return true;
}
bool release(State& st,u32 note){if(note>127)return true;Root gone=st.roots[note];st.roots[note]=Root{};if(!gone.count)return true;for(Root& other:st.roots)if(other.held)for(u32 i=0;i<other.count;++i)for(u32 j=0;j<gone.count;++j)if(other.pitch[i]==gone.pitch[j])other.dirty=1;return false;}
bool update(State& st,const Controls& c,Update& u){sync(st,c);for(u32 n=0;n<128;++n){Root& r=st.roots[n];if(r.held&&r.dirty){r.dirty=0;u.root=n;u.mode=opxy::player::Replace;plan_for(r,u.plan);return true;}}return false;}
void reset(State& st){Settings s=settings(st,Controls{});st=State{};st.config=s;st.initialized=1;}
u32 save(const State& st,u8* out,u32 cap){if(cap<8)return 8;Settings s=settings(st,Controls{});out[0]=2;out[1]=s.key;out[2]=s.scale;out[3]=s.fit;out[4]=s.chord;out[5]=s.quality;out[6]=s.voice;out[7]=s.play;return 8;}
bool load(State& st,const u8* in,u32 size){if(size!=8||in[0]!=2||in[1]>11||in[2]>11||in[3]>1||in[4]<1||in[4]>9||in[5]<1||in[5]>6||in[6]>=VOICE_COUNT||in[7]>1)return false;st=State{};st.initialized=1;st.config=Settings{in[1],in[2],in[3],in[4],in[5],(u8)normalize_voice(in[4],in[5],in[6]),in[7]};return true;}
static void note_states(const State& st,bool chord,u8* active,u8* sounding){for(int n=0;n<128;++n){active[n]=sounding[n]=0;}for(int n=0;n<128;++n){const Root& r=st.roots[n];if(!r.held)continue;for(u32 j=0;j<r.count&&j<MAX_TONES;++j){u32 p=r.pitch[j];if(p>127)continue;u8 v=chord&&r.chord&&pc(p)==pc(n)?2:1;if(v>sounding[p])sounding[p]=v;if(v>active[p])active[p]=v;}if(chord&&r.keyboard)active[n]=2;}}
}
