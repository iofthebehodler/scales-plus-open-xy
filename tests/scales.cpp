#include "../player.cpp"
#include "../display.cpp"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace opxy;using namespace opxy::player;namespace s=scalesplus;
int main(){s::State st={};Controls c={};c.lowest_key=53;c.note_source=KeyboardNote;Plan p={};Update u={};assert(s::settings(st,c).fit==1);assert(s::press(st,c,61,90,p)&&p.count==0);s::release(st,61);
c.turned[3]=1;s::update(st,c,u);c.turned[3]=0;assert(s::press(st,c,60,90,p)&&p.count==3&&p.tones[1].pitch==64);assert(s::press(st,c,64,90,p)&&!p.count);assert(s::release(st,64));c.turned[2]=1;assert(s::update(st,c,u)&&u.root==60&&u.plan.tones[0].pitch==64);c.turned[2]=0;assert(!s::update(st,c,u));s::release(st,60);
u8 bytes[8];assert(s::save(st,bytes,8)==8);s::State fresh={};assert(s::load(fresh,bytes,8));assert(fresh.config.voice==1);s::reset(fresh);assert(fresh.config.voice==1);
s::DisplayState ds={};s::Frame f={};draw::Input in={};s::display(ds,fresh,c,in,f);assert(!strcmp(f.texts[5].chars,"QUALITY"));assert(!strcmp(f.texts[6].chars,"VOICE"));
// Every chromatic pitch maps to a visible letter and optional flat sign.
 for(unsigned k=0;k<24;++k){unsigned visible=0;for(unsigned j=0;j<8;++j)if(f.nodes[30+8*k+j].paint==draw::stroke)++visible;assert(visible==1||visible==2);}
 // Out-of-range and MIDI behavior: a physical trigger at the edge, plus a bass root.
 s::State edge={};edge.initialized=1;edge.config=s::Settings{0,0,1,2,1,8,1};c.note_source=KeyboardNote;
 assert(s::press(edge,c,53,90,p)&&p.count==4&&p.tones[0].pitch==41);s::display(ds,edge,c,in,f);assert(f.nodes[24].shade==3&&f.nodes[24].x==0);assert(f.nodes[25].x!=0);
 c.note_source=MidiNote;assert(s::press(edge,c,57,90,p)&&p.count>0);s::release(edge,57);s::release(edge,53);s::display(ds,edge,c,in,f);assert(f.nodes[24].x!=0);
 unsigned total=0;for(unsigned key=0;key<12;++key)for(unsigned scale=0;scale<12;++scale)for(unsigned fit=0;fit<2;++fit)for(int n=0;n<128;++n){s::Settings x={(u8)key,(u8)scale,(u8)fit,2,1,0,0};u8 out[8];assert(s::tones(x,n,60,out)<=1);++total;}
for(unsigned ch=1;ch<10;++ch)for(unsigned q=1;q<7;++q)for(unsigned v=0;v<15;++v)if(s::voice_available(ch,q,v))for(int n=0;n<128;++n){s::Settings x={0,0,1,(u8)ch,(u8)q,(u8)v,1};u8 out[8];auto count=s::tones(x,n,60,out);assert(count<=8);for(unsigned i=0;i<count;++i)assert(out[i]<=127);++total;}
printf("Passed %u engine cases plus encoder, tutor, persistence and display smoke tests\n",total);}
