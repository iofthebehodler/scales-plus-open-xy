#include "display.h"
namespace scalesplus {
void display_reset(DisplayState& state){state=DisplayState{};}
static unsigned length(const char* str){unsigned n=0;while(str[n]&&n<23)++n;return n;}
static void caption(Frame& frame,u32 slot,int center,int y,const char* str,int glyph){
 int n=(int)length(str);int scale=(n*glyph>108)?921:1024;
 opxy::draw::text(frame,slot,center*1024-n*glyph*scale/2,y*1024,scale,str);
}
static const int offsets[]={0,2,4,6,7,9,11,12,14,16,18,19,21,23,1,3,5,8,10,13,15,17,20,22};
static const int letters[]={0,1,1,2,2,3,4,4,5,5,6,6};
static const int centers[]={16,51,85,119,154,188,223,257,292,326,361,395,429,464,33,68,102,171,206,274,309,343,412,447};
// Draw native case-sensitive ASCII and use two vector strokes for the degree
// and slashed-degree symbols instead of assuming UTF-8 support in stock fonts.
static void chord_caption(Frame& f,const char* label){
 using namespace opxy::draw;
 unsigned n=length(label),symbol=n;
 for(unsigned i=0;i<n;++i)if(label[i]=='o'||label[i]=='h'){symbol=i;break;}
 hide(f,229);hide(f,230);text(f,8,0,0,unit,"");
 if(symbol==n){caption(f,3,420,43,label,12);return;}
 char pre[16]={},post[16]={};for(unsigned i=0;i<symbol;++i)pre[i]=label[i];for(unsigned i=symbol+1;i<n;++i)post[i-symbol-1]=label[i];
 int scale=n*12>108?921:1024;
 int x=420*unit-(int)n*12*scale/2;
 text(f,3,x,43*unit,scale,pre);
 text(f,8,x+(int)(symbol+1)*12*scale,43*unit,scale,post);
 int sx=x+(int)symbol*12*scale+6*scale;
 // Node paths are centered at origin, small superscript position.
 place(f,229,sx,29*unit,scale,5,keep);
 if(label[symbol]=='h')place(f,230,sx,29*unit,scale,5,keep);
}
// Number inversions by harmonic degree, not sorted pitch class: a ninth
// remains the fifth chord tone even when voiced below the third.
static const char* inversion_caption(const FindMatch& m,unsigned bass){
 static const char* const names[]={"ROOT","INV 1","INV 2","INV 3","INV 4","INV 5","INV 6"};
 if(bass>=12)return "";
 int intervals[MAX_TONES];unsigned n=base_intervals(m.chord,m.quality,intervals);
 for(unsigned i=0;i<n;++i)if(pc((int)m.root+intervals[i])==(int)bass)return names[i];
 return "";
}
void display(DisplayState&,const State& state,const Controls& c,const opxy::draw::Input&,Frame& frame){
 using namespace opxy::draw;
 Settings s=settings(state,c);unsigned mode=s.play;
 bool find=mode==FIND_MODE,chord=mode==CHORD_MODE,quantized=mode==SCALE_MODE;
 bool match=find&&state.find_count&&state.find_count<=MAX_FIND_MATCHES&&state.find_selected<state.find_count;
 const FindMatch m=match?state.find_matches[state.find_selected]:FindMatch{};
 match=match&&m.root<12&&m.chord>=2&&m.chord<10&&m.quality>=1&&m.quality<=QUALITY_HDIM;
 const char* labels[]={quantized?"KEY":"CHORD",quantized?"SCALE":"QUALITY",quantized?"FIT":chord?"VOICE":"ROOT",match?"NAME":"PLAY"};
 const char* values[]={
  quantized?flat_names[s.key]:find?(match?chordnames[m.chord]:"-"):chordnames[s.chord],
  quantized?scales[s.scale].shortname:find?(match?qualitynames[m.quality]:"-"):qualitynames[s.quality],
  quantized?fitnames[s.fit]:chord?voicenames[s.voice]:find?(match?flat_names[m.root]:"-"):flat_names[s.tones_root],
  play_names[mode]};
 for(u32 i=0;i<4;++i){unsigned j=menu_slot(mode,i);caption(frame,i,60+120*i,43,values[j],12);caption(frame,4+i,60+120*i,18,labels[j],7);header(frame,i,"");}
 char symbol[16]={};if(match)chord_symbol(m,symbol);
 chord_caption(frame,match?symbol:values[3]);
 // Baseline 210, aligned to the fourth menu column; blank in every other state.
 caption(frame,9,420,210,match?inversion_caption(m,state.find_bass):"",8);
 u8 active[128],sounding[128];note_states(state,mode,active,sounding);int low=(int)c.lowest_key;
 for(u32 i=0;i<24;++i){
  int n=low+offsets[i],out=mapped_pitch(s,n,low+7);if(out<0||out>127)out=-1;
  u32 shade=0;
  if(out>=0){
   if(chord||find)shade=active[out]==2?3:active[out]?6:0;
   else shade=active[out]?3:pc(out)==(quantized?s.key:s.tones_root)?2:1;
  }
  place(frame,i,0,0,unit,shade,fill_and_stroke);
  const int pitch=out<0?-1:pc(out);const bool flat=pitch>=0&&flat_names[pitch][1]=='b';
  const int y=i<14?165:78;const int x=centers[i];
  for(u32 g=0;g<8;++g){const u32 node=30+8*i+g;
   if(pitch>=0&&(g==7?flat:g==static_cast<u32>(letters[pitch]))){const int gx=g==7?x+2:x-(flat?7:4);place(frame,node,gx*unit,(y-12)*unit,unit,shade?4:5,stroke);}
   else hide(frame,node);
  }
 }
 unsigned counts[2]={0,0};bool roots[2]={false,false};
 if(chord)for(int n=0;n<128;++n)if(sounding[n]&&(n<low||n>low+23)){unsigned side=n<low?0:1;if(counts[side]<3)++counts[side];if(sounding[n]==2)roots[side]=true;}
 for(u32 i=0;i<6;++i){unsigned side=i/3,k=i%3;if(k<counts[side])place(frame,24+i,0,0,unit,k==0&&roots[side]?3:6,fill_and_stroke);else hide(frame,24+i);}
 for(unsigned i=0;i<7;++i){
  unsigned start=match&&state.find_count<=4?4-state.find_count:7;
  bool on=match&&state.find_count>=2&&i>=start&&i<start+2*state.find_count&&!((i-start)&1);
  if(on)place(frame,222+i,0,0,unit,(i-start)/2==state.find_selected?2:7,fill_and_stroke);else hide(frame,222+i);
 }
}
}
