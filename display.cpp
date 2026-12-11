#include "display.h"
namespace scalesplus {
void display_reset(DisplayState& state){state=DisplayState{};}
static void caption(Frame& frame,u32 slot,int center,int y,const char* str,int glyph){int n=0;while(str[n]&&n<23)++n;opxy::draw::text(frame,slot,(center-n*glyph/2)*1024,y*1024,1024,str);}
void display(DisplayState&,const State& state,const Controls& c,const opxy::draw::Input& input,Frame& frame){
    using namespace opxy::draw;
    const Settings s=settings(state,c);const bool page=input.shown[0]>=4||input.line==1;const bool fit=!page&&c.shift;
    const char* labels[]={"KEY","SCALE","MODE","CHORD","RATE","DIRECTION","LENGTH","RANGE"};
    const char* values[]={flat_names[s.key],musical::scales[s.scale].shortname,fit?fitnames[s.fit]:qualitynames[s.quality],chordnames[s.chord],rates[s.rate],directions[s.direction],lengths[s.length],ranges[s.range-1]};
    for(u32 i=0;i<4;++i){const int center=60+120*i;const u32 index=i+(page?4:0);caption(frame,24+i,center,43,values[index],12);if(i!=2||page)caption(frame,28+i,center,18,labels[index],7);}
    // Two separately authored dim headings; brighten the selected one with the
    // same native-font text at its exact position. Cover them on the arp page.
    if(page)place(frame,24,0,0,unit,0,keep);else {hide(frame,24);text(frame,30,(fit?317:263)*unit,18*unit,unit,fit?"FIT":"MODE");}
    const int white_x=16, width=32;
    int whites=0;
    for(u32 k=0;k<24;++k){
        const int note=static_cast<int>(c.lowest_key)+k;const bool black=white_index(note)==-1000;
        const int x=black?white_x+whites*width-13:white_x+whites*width;
        if(!black)++whites;
        const int out=note>=0&&note<=127?snap(s.key,s.scale,s.fit,note,s.anchor):-1;
        const bool valid_note=out>=0&&out<=127;
        u32 shade_index=!valid_note?0:played_class(state,pc(out))?4:out!=note&&s.fit!=4?(black?5:1):pc(out)==static_cast<int>(s.key)?3:2;
        place(frame,k,0,0,unit,shade_index,fill_and_stroke);
        caption(frame,k,x+(black?13:15),black?125:176,valid_note?flat_names[pc(out)]:"",7);
    }
    for(u32 i=0;i<4;++i)header(frame,i,"");
}
} // namespace scalesplus
