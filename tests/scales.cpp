#include "../player.cpp"
#include "../display.cpp"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace opxy;
using namespace opxy::player;
namespace s=scalesplus;
static i32 centre(u32 i,u32 n){return static_cast<i32>(((2ull*i+1)<<30)/n);}
int main(){
 s::State st={};Controls c={};c.lowest_key=53;c.value[6]=centre(1,3);Plan p={};Update u={};
 assert(s::settings(st,c).fit==4);assert(s::press(st,c,61,90,p)&&p.count==0);s::release(st,61);
 c.shift_turns[2]=-4;s::update(st,c,u);assert(s::settings(st,c).fit==0);
 c.value[3]=centre(9,10);c.value[2]=centre(1,7);assert(s::press(st,c,60,90,p)&&p.count==7);int expected[]={60,64,67,70,74,77,81};for(unsigned i=0;i<7;++i)assert(p.tones[i].pitch==expected[i]);assert(!s::release(st,60));
 u8 saved[2];assert(s::save(st,saved,2)==2);s::State fresh={};assert(s::load(fresh,saved,2));c.shift_turns[2]=0;assert(s::settings(fresh,c).fit==0);s::reset(fresh);assert(s::settings(fresh,c).fit==0);
 c.shift_turns[2]=4;s::update(fresh,c,u);assert(s::settings(fresh,c).fit==4);c.shift_turns[2]=5;s::update(fresh,c,u);assert(s::settings(fresh,c).fit==4);c.shift_turns[2]=4;s::update(fresh,c,u);assert(s::settings(fresh,c).fit==3);
 s::DisplayState ds={};s::Frame f={};draw::Input in={};s::display_reset(ds);s::display(ds,fresh,c,in,f);assert(!strcmp(f.texts[30].chars,"MODE"));c.shift=1;s::display(ds,fresh,c,in,f);assert(!strcmp(f.texts[30].chars,"FIT"));assert(!strcmp(f.texts[26].chars,"MUTE"));in.line=1;s::display(ds,fresh,c,in,f);assert(!strcmp(f.texts[30].chars,"LENGTH"));
 for(auto& n:f.nodes){assert(n.scale>0&&n.shade<6);}for(auto& t:f.texts)assert(t.scale>0);
 for(unsigned key=0;key<12;++key)for(unsigned scale=0;scale<12;++scale)for(unsigned fit=0;fit<5;++fit)for(unsigned quality=0;quality<7;++quality)for(unsigned chord=0;chord<10;++chord)for(int n=0;n<128;++n){s::Settings x={key,scale,fit,chord,quality,0,0,1,1,60};u8 pitches[7];auto count=s::tones(x,n,pitches);assert(count<=7);for(unsigned j=0;j<count;++j)assert(pitches[j]<=127);}
 // Arpeggiator: a seven-tone chord starts queued and advances on the stock clock.
 s::State arp={};Controls ac={};ac.lowest_key=53;ac.value[3]=centre(9,10);ac.value[2]=centre(1,7);ac.value[4]=centre(5,10);ac.value[6]=centre(2,3);
 assert(s::press(arp,ac,60,90,p)&&p.count==1&&p.tones[0].delay==65535);
 s::update(arp,ac,u);assert(s::update(arp,ac,u)&&u.plan.tones[0].pitch==60);s::update(arp,ac,u);
 bool changed=false;for(int i=0;i<60;++i)if(s::update(arp,ac,u)){assert(u.plan.tones[0].pitch==64);changed=true;break;}assert(changed);
 assert(s::release(arp,60));assert(s::update(arp,ac,u)&&u.plan.count==0);
 puts("Scales Plus v3: chord, fit, persistence and display smoke tests passed");
}
