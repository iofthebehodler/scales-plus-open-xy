#include "display.h"
namespace scalesplus {
void display_reset(DisplayState& state){state=DisplayState{};}
static void caption(Frame& frame,u32 slot,int center,int y,const char* str,int glyph){int n=0;while(str[n]&&n<23)++n;opxy::draw::text(frame,slot,(center-n*glyph/2)*1024,y*1024,1024,str);}
static const int offsets[]={0,2,4,6,7,9,11,12,14,16,18,19,21,23,1,3,5,8,10,13,15,17,20,22};
static const int letters[]={0,1,1,2,2,3,4,4,5,5,6,6};
static const int centers[]={16,51,85,119,154,188,223,257,292,326,361,395,429,464,33,68,102,171,206,274,309,343,412,447};
void display(DisplayState&,const State& state,const Controls& c,const opxy::draw::Input&,Frame& frame){
 using namespace opxy::draw;
 Settings s=settings(state,c);const char* labels[]={s.play?"CHORD":"KEY",s.play?"QUALITY":"SCALE",s.play?"VOICE":"FIT","PLAY"};
 const char* values[]={s.play?chordnames[s.chord]:flat_names[s.key],s.play?qualitynames[s.quality]:scales[s.scale].shortname,s.play?voicenames[s.voice]:fitnames[s.fit],s.play?"CHORD":"SCALE"};
 for(u32 i=0;i<4;++i){caption(frame,i,60+120*i,43,values[i],12);caption(frame,4+i,60+120*i,18,labels[i],7);header(frame,i,"");}
 u8 active[128],sounding[128];note_states(state,s.play,active,sounding);int low=c.lowest_key;
 for(u32 i=0;i<24;++i){int n=low+offsets[i];int out=n<0||n>127?-1:s.play?n:snap(s.key,s.scale,s.fit,n,low+7);if(out<0||out>127)out=-1;u32 shade=0;if(out>=0){if(s.play)shade=active[out]==2?3:active[out]?2:0;else shade=active[out]?3:pc(out)==s.key?2:1;}
 place(frame,i,0,0,unit,shade,fill_and_stroke);// Each key owns seven letter outlines and one flat sign; only the selected
 // letter and optional flat sign are visible. No text-slot duplication.
 const int pitch=out<0?-1:pc(out);const bool flat=pitch>=0&&flat_names[pitch][1]=='b';
 const int y=i<14?165:78;const int x=centers[i];
 for(u32 g=0;g<8;++g){const u32 node=30+8*i+g;
   if(pitch>=0&&(g==7?flat:g==static_cast<u32>(letters[pitch]))) {
     const int gx=g==7?x+2:x-(flat?7:4);
     place(frame,node,gx*unit,(y-12)*unit,unit,shade?4:5,stroke);
   }else hide(frame,node);
 }}
 unsigned counts[2]={0,0};bool roots[2]={false,false};if(s.play)for(int n=0;n<128;++n)if(sounding[n]&&(n<low||n>low+23)){unsigned side=n<low?0:1;if(counts[side]<3)++counts[side];if(sounding[n]==2)roots[side]=true;}
 for(u32 i=0;i<6;++i){unsigned side=i/3,k=i%3;if(k<counts[side])place(frame,24+i,0,0,unit,k==0&&roots[side]?3:2,fill_and_stroke);else hide(frame,24+i);}
}
}
