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
enum Mode { SCALE_MODE, TONES_MODE, CHORD_MODE, FIND_MODE, SILENT_FINGER };
static const char* const play_names[]={"SCALE","TONES","CHORD","FIND"};
struct Settings {u8 key,scale,fit,chord,quality,voice,play,tones_root;};
// Keep per-pitch ownership in the SDK's existing 2048 byte State budget.
struct Root {u8 held,keyboard,mode,velocity,count,dirty,pitch[MAX_TONES];};
struct State {
 Root roots[128];Settings config;u8 initialized;
 u8 find_count,find_selected,find_bass;
 opxy::u16 find_mask;
 FindMatch find_matches[MAX_FIND_MATCHES];
};
static_assert(sizeof(State)<=opxy::player::state_bytes,"player state budget");
static Settings settings(const State& st,const Controls&){return st.initialized?st.config:Settings{0,0,1,2,1,0,SCALE_MODE,0};}
// Shared by input and display: only harmonic pages swap encoders 1 and 3.
static unsigned menu_slot(unsigned mode,unsigned i){return mode!=SCALE_MODE&&(i==0||i==2)?2-i:i;}
static int clamp(int x,int hi){return x<0?0:x>hi?hi:x;}
static int mapped_pitch(const Settings& s,int note,int anchor){
 if(note<0||note>127)return -1;
 if(s.play==SCALE_MODE)return snap(s.key,s.scale,s.fit,note,anchor);
 if(s.play==TONES_MODE)return tone_snap(s.tones_root,s.chord,s.quality,note,anchor);
 return note;
}
static u32 tones(const Settings& s,int note,int anchor,u8* pitch){
 if(s.play!=CHORD_MODE){int n=mapped_pitch(s,note,anchor);if(n<0)return 0;pitch[0]=(u8)n;return 1;}
 u8 out[MAX_TONES];u32 n=voiced_tones(s.chord,s.quality,s.voice,note,out);for(u32 i=0;i<n;++i)pitch[i]=out[i]-1;return n;
}
static void plan_for(const Root& r,Plan& p){p.count=r.count;for(u32 j=0;j<r.count;++j)p.tones[j]=Tone{r.pitch[j],r.velocity,0};}
u32 turns_only(const State&,const Controls&){return 15;}
// Exact pitch-class recognition from FIND-owned held notes only. Bass first,
// then alternative roots in the same order as OP-1 Field v60.
static void refresh_find(State& st,unsigned mode,int delta){
 if(mode!=FIND_MODE){st.find_mask=0;st.find_bass=12;st.find_count=st.find_selected=0;return;}
 unsigned mask=0,bass=12;
 for(unsigned n=0;n<128;++n)if(st.roots[n].held&&st.roots[n].mode==FIND_MODE){
  unsigned p=(unsigned)pc((int)n);if(bass==12)bass=p;mask|=1u<<p;
 }
 if(mask!=st.find_mask||bass!=st.find_bass){
  st.find_mask=(opxy::u16)mask;st.find_bass=(u8)bass;st.find_selected=0;
  st.find_count=(u8)recognize_chords(mask,bass,st.find_matches);
 }
 if(st.find_count){st.find_selected=(u8)clamp((int)st.find_selected+delta,(int)st.find_count-1);}
 else st.find_selected=0;
}
static void sync(State& st,const Controls& c){
 Settings old=settings(st,c),s=old;
 const int turn0=c.turned[menu_slot(old.play,0)],turn2=c.turned[menu_slot(old.play,2)];
 if(old.play==CHORD_MODE||old.play==TONES_MODE){
  s.chord=(u8)(1+clamp((int)s.chord-1+turn0,8));
  s.quality=(u8)step_quality(s.chord,normalize_quality(s.chord,s.quality),c.turned[1]);
  s.voice=(u8)normalize_voice(s.chord,s.quality,s.voice);
  if(old.play==CHORD_MODE)s.voice=(u8)step_voice(s.chord,s.quality,s.voice,turn2);
  else s.tones_root=(u8)clamp((int)s.tones_root+turn2,11);
 }else if(old.play==SCALE_MODE){
  s.key=(u8)clamp(s.key+turn0,11);s.scale=(u8)clamp(s.scale+c.turned[1],11);s.fit=(u8)clamp(s.fit+turn2,1);
 }
 s.play=(u8)clamp(s.play+c.turned[3],FIND_MODE);st.config=s;st.initialized=1;
 if(old.play!=s.play||(s.play==FIND_MODE&&turn2))
  refresh_find(st,s.play,old.play==FIND_MODE&&s.play==FIND_MODE?turn2:0);
 // As in the Field version, only CHORD-page edits regenerate held chords.
 if(old.play==CHORD_MODE&&(old.chord!=s.chord||old.quality!=s.quality||old.voice!=s.voice))
  for(int n=0;n<128;++n){Root& r=st.roots[n];if(r.held&&r.mode==CHORD_MODE){Settings chord=s;chord.play=CHORD_MODE;r.count=(u8)tones(chord,n,0,r.pitch);r.dirty=1;}}
}
bool press(State& st,const Controls& c,u32 note,u32 velocity,Plan& p){
 sync(st,c);p.count=0;if(note>127||!velocity||velocity>127)return true;
 Root& r=st.roots[note];Settings s=st.config;bool keyboard=c.note_source==opxy::player::KeyboardNote;
 if(!r.held&&keyboard&&s.play==CHORD_MODE){
  for(const Root& other:st.roots)if(other.held&&other.mode==CHORD_MODE)for(u32 j=0;j<other.count;++j)if(other.pitch[j]==note){
   r=Root{};r.held=1;r.keyboard=1;r.mode=SILENT_FINGER;return true;
  }
 }
 r=Root{};r.held=1;r.keyboard=(u8)keyboard;r.mode=s.play;r.velocity=(u8)velocity;
 r.count=(u8)tones(s,(int)note,(int)c.lowest_key+7,r.pitch);
 if(s.play==CHORD_MODE)st.config.tones_root=(u8)pc((int)note);
 if(s.play==FIND_MODE)refresh_find(st,s.play,0);
 plan_for(r,p);return true;
}
bool release(State& st,u32 note){
 if(note>127)return true;
 Root gone=st.roots[note];st.roots[note]=Root{};
 if(gone.held&&gone.mode==FIND_MODE)refresh_find(st,settings(st,Controls{}).play,0);
 if(!gone.count)return true;
 // Retain v5's overlap resound policy for shared SDK-owned output pitches.
 for(Root& other:st.roots)if(other.held)for(u32 i=0;i<other.count;++i)for(u32 j=0;j<gone.count;++j)if(other.pitch[i]==gone.pitch[j])other.dirty=1;
 return false;
}
bool update(State& st,const Controls& c,Update& u){
 sync(st,c);for(u32 n=0;n<128;++n){Root& r=st.roots[n];if(r.held&&r.dirty){r.dirty=0;u.root=n;u.mode=opxy::player::Replace;plan_for(r,u.plan);return true;}}return false;
}
void reset(State& st){Settings s=settings(st,Controls{});st=State{};st.config=s;st.initialized=1;}
u32 save(const State& st,u8* out,u32 cap){
 if(cap<9)return 9;
 Settings s=settings(st,Controls{});out[0]=3;out[1]=s.key;out[2]=s.scale;out[3]=s.fit;out[4]=s.chord;out[5]=s.quality;out[6]=s.voice;out[7]=s.play;out[8]=s.tones_root;return 9;
}
bool load(State& st,const u8* in,u32 size){
 bool legacy=size==8&&in[0]==2;
 if(!legacy&&(size!=9||in[0]!=3))return false;
 if(in[1]>11||in[2]>11||in[3]>1||in[4]<1||in[4]>9||in[5]<1||in[5]>(legacy?6:QUALITY_HDIM)||in[6]>=VOICE_COUNT||in[7]>(legacy?1:FIND_MODE)||(!legacy&&in[8]>11))return false;
 if(!legacy&&in[5]==QUALITY_HDIM&&in[4]!=3)return false;
 st=State{};st.initialized=1;
 st.config=Settings{in[1],in[2],in[3],in[4],in[5],(u8)normalize_voice(in[4],in[5],in[6]),(u8)(legacy?(in[7]?(unsigned)CHORD_MODE:(unsigned)SCALE_MODE):(unsigned)in[7]),(u8)(legacy?0:in[8])};
 return true;
}
static void note_states(const State& st,unsigned mode,u8* active,u8* sounding){
 for(int n=0;n<128;++n){active[n]=sounding[n]=0;}
 unsigned root=mode==FIND_MODE&&st.find_count&&st.find_count<=MAX_FIND_MATCHES&&st.find_selected<st.find_count?st.find_matches[st.find_selected].root:12;
 for(int n=0;n<128;++n){
  const Root& r=st.roots[n];if(!r.held||(mode==FIND_MODE&&r.mode!=FIND_MODE))continue;
  for(u32 j=0;j<r.count&&j<MAX_TONES;++j){
   u32 p=r.pitch[j];if(p>127)continue;
   u8 v=((mode==CHORD_MODE&&r.mode==CHORD_MODE&&pc((int)p)==pc(n))||(mode==FIND_MODE&&pc((int)p)==(int)root))?2:1;
   if(v>sounding[p])sounding[p]=v;
   if(v>active[p])active[p]=v;
  }
  if(mode==CHORD_MODE&&r.keyboard&&(r.mode==CHORD_MODE||r.mode==SILENT_FINGER))active[n]=2;
 }
}
}
