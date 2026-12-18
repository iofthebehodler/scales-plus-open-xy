#include "../player.cpp"
#include "../display.cpp"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace opxy;using namespace opxy::player;namespace s=scalesplus;
static void turn(s::State& st,Controls& c,Update& u,unsigned knob,int delta){
 c.turned[knob]=delta;s::update(st,c,u);c.turned[knob]=0;
}
static void config(s::State& st,unsigned mode,unsigned ch=2,unsigned q=1,unsigned voice=0,unsigned root=0){
 st=s::State{};st.initialized=1;st.config=s::Settings{0,0,1,(u8)ch,(u8)q,(u8)voice,(u8)mode,(u8)root};
}
static void plan(const Plan& p,const int* notes,unsigned count){assert(p.count==count);for(unsigned i=0;i<count;++i)assert(p.tones[i].pitch==notes[i]);}
static bool hidden(const s::Frame& f,unsigned node){return f.nodes[node].x==640*1024&&f.nodes[node].y==320*1024;}
static void draw_page(s::State& st,Controls& c,s::Frame& f){s::DisplayState ds={};draw::Input in={};s::display(ds,st,c,in,f);assert(draw::valid(f));}
static void readout(const s::Frame& f,const char* inv){
 assert(!strcmp(f.texts[7].chars,*inv?"NAME":"PLAY"));
 assert(!strcmp(f.texts[9].chars,inv));
 assert(f.texts[9].y==210*1024);
 assert(f.texts[9].x+(int)strlen(inv)*8*f.texts[9].scale/2==420*1024);
}
int main(){
 s::State st={};Controls c={};c.lowest_key=53;c.note_source=KeyboardNote;Plan p={};Update u={};s::Frame f={};
 assert(sizeof(st)<=2048&&s::settings(st,c).fit==1);
 assert(s::press(st,c,61,90,p)&&p.count==0);assert(s::release(st,61));
 // SCALE still uses encoder 1 for KEY, 2 for SCALE, and 3 for FIT.
 turn(st,c,u,0,1);assert(st.config.key==1&&st.config.fit==1);
 turn(st,c,u,2,-1);assert(st.config.fit==0&&st.config.key==1);
 turn(st,c,u,1,1);assert(st.config.scale==1);
 draw_page(st,c,f);assert(!strcmp(f.texts[0].chars,"Db")&&!strcmp(f.texts[1].chars,"MIN")&&!strcmp(f.texts[2].chars,"MUTE"));
 turn(st,c,u,0,-1);turn(st,c,u,1,-1);turn(st,c,u,2,1);
 turn(st,c,u,3,1);assert(st.config.play==s::TONES_MODE);
 const int ct[]={60,64,67,72,76,79,84},white[]={60,62,64,65,67,69,71};
 for(unsigned i=0;i<7;++i){assert(s::press(st,c,white[i],90,p));plan(p,&ct[i],1);assert(!s::release(st,white[i]));}
 assert(s::press(st,c,61,90,p)&&!p.count);assert(s::release(st,61));
 turn(st,c,u,0,3);assert(st.config.tones_root==3);
 assert(s::press(st,c,60,90,p)&&p.count==1&&p.tones[0].pitch==63);
 turn(st,c,u,0,1);assert(st.roots[60].pitch[0]==63&&!st.roots[60].dirty);s::release(st,60);
 draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"TONES")&&!strcmp(f.texts[4].chars,"ROOT")&&!strcmp(f.texts[0].chars,"E")&&!strcmp(f.texts[6].chars,"CHORD")&&!strcmp(f.texts[2].chars,"TRIAD"));
 // Shared chord controls and last-triggered root.
 turn(st,c,u,2,1);turn(st,c,u,1,3);assert(st.config.chord==3&&st.config.quality==s::QUALITY_HDIM);
 turn(st,c,u,3,1);assert(st.config.play==s::CHORD_MODE&&st.config.quality==s::QUALITY_HDIM);
 draw_page(st,c,f);assert(!strcmp(f.texts[4].chars,"VOICE")&&!strcmp(f.texts[0].chars,"ROOT")&&!strcmp(f.texts[6].chars,"CHORD")&&!strcmp(f.texts[2].chars,"7TH"));
 const int bh[]={59,62,65,69};assert(s::press(st,c,59,90,p));plan(p,bh,4);assert(st.config.tones_root==11);
 assert(s::press(st,c,62,90,p)&&!p.count&&st.config.tones_root==11);assert(s::release(st,62));
 c.turned[0]=1;assert(s::update(st,c,u)&&u.root==59&&u.plan.tones[0].pitch==62);c.turned[0]=0;
 assert(!s::update(st,c,u));s::release(st,59);
 turn(st,c,u,3,-1);assert(st.config.play==s::TONES_MODE&&st.config.tones_root==11&&st.config.voice==1);
 turn(st,c,u,2,-1);assert(st.config.chord==2&&st.config.quality==3); // HDIM contextual
 // Encoder 3 changes chord type and encoder 2 changes quality during a live CHORD.
 config(st,s::CHORD_MODE);
 assert(s::press(st,c,60,90,p)&&p.count==3);
 c.turned[2]=1;assert(s::update(st,c,u)&&u.root==60&&st.config.chord==3&&st.config.voice==0);
 c.turned[2]=0;const int c7[]={60,64,67,70};plan(u.plan,c7,4);
 c.turned[1]=1;assert(s::update(st,c,u)&&st.config.quality==2);
 c.turned[1]=0;const int cm7[]={60,63,67,70};plan(u.plan,cm7,4);
 assert(!s::update(st,c,u));assert(!s::release(st,60));
 // Mode changes preserve held ownership and never regenerate direct tones.
 config(st,s::CHORD_MODE);assert(s::press(st,c,60,90,p)&&p.count==3);
 turn(st,c,u,3,1);assert(st.config.play==s::FIND_MODE&&!st.find_count);
 draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"FIND")&&!strcmp(f.texts[0].chars,"-"));readout(f,"");
 assert(!s::release(st,60));
 const unsigned chord[]={60,64,67,69};
 for(unsigned i=0;i<4;++i){assert(s::press(st,c,chord[i],90,p)&&p.count==1&&p.tones[0].pitch==chord[i]);if(i<2)assert(!st.find_count);}
 assert(st.find_count==2&&st.find_matches[0].root==0);
 draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"C6")&&!strcmp(f.texts[0].chars,"C"));readout(f,"ROOT");
 assert(f.nodes[4].shade==3&&f.nodes[6].shade==6&&f.nodes[224].shade==2&&f.nodes[226].shade==7);
 turn(st,c,u,0,1);draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"Am7")&&f.nodes[9].shade==3&&f.nodes[224].shade==7&&f.nodes[226].shade==2);
 readout(f,"INV 1");assert(st.config.chord==2&&st.config.quality==1&&st.config.tones_root==0);
 turn(st,c,u,2,-1);turn(st,c,u,1,-1);assert(st.config.chord==2&&st.config.quality==1&&st.find_selected==1);
 draw_page(st,c,f);assert(!strcmp(f.texts[0].chars,"A")&&!strcmp(f.texts[2].chars,"7TH")&&!strcmp(f.texts[4].chars,"ROOT")&&!strcmp(f.texts[6].chars,"CHORD"));
 // Octave doubling leaves current interpretation when bass doesn't change.
 assert(s::press(st,c,72,90,p)&&p.count==1&&st.find_selected==1);s::release(st,72);assert(st.find_selected==1);
 for(unsigned n:chord)s::release(st,n);
 draw_page(st,c,f);assert(!st.find_count&&!strcmp(f.texts[3].chars,"FIND")&&hidden(f,224));readout(f,"");
 // Half-diminished and diminished use vector rings (no Unicode runtime dependence).
 for(int n:bh)assert(s::press(st,c,(u32)n,90,p)&&p.count==1);
 draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"B")&&!strcmp(f.texts[8].chars,"7")&&!hidden(f,229)&&!hidden(f,230));
 assert(!strcmp(f.texts[1].chars,"HDIM")&&f.nodes[3].shade==3);
 for(int n:bh)s::release(st,(u32)n);
 const unsigned dim[]={60,63,66,69};for(unsigned n:dim)s::press(st,c,n,90,p);
 draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"C")&&!strcmp(f.texts[8].chars,"7")&&!hidden(f,229)&&hidden(f,230));
 assert(st.find_count==4);for(unsigned n:dim)s::release(st,n);
 // Unique inversion: bass E but harmonic root C.
 const unsigned inv[]={64,67,72};for(unsigned n:inv)s::press(st,c,n,90,p);
 draw_page(st,c,f);assert(st.find_count==1&&!strcmp(f.texts[3].chars,"C")&&f.nodes[11].shade==3&&f.nodes[6].shade==6);
 readout(f,"INV 1");
 for(unsigned n:inv)s::release(st,n);
 // Real held bass updates: all four C major seventh positions, octave doublings
 // and returning from a match to a blank footer.
 const unsigned maj7[4][4]={{60,64,67,71},{64,67,71,72},{67,71,72,76},{71,72,76,79}};
 const char* expected[]={"ROOT","INV 1","INV 2","INV 3"};
 for(unsigned j=0;j<4;++j){
  for(unsigned n:maj7[j])s::press(st,c,n,90,p);
  draw_page(st,c,f);assert(!strcmp(f.texts[3].chars,"CM7"));readout(f,expected[j]);
  s::press(st,c,48,90,p);draw_page(st,c,f);readout(f,"ROOT");
  s::release(st,48);draw_page(st,c,f);readout(f,expected[j]);
  for(unsigned n:maj7[j])s::release(st,n);
  draw_page(st,c,f);readout(f,"");
 }
 // Extended tones follow harmonic degree order; duplicate pitch-class
 // extensions (e.g. sus2 ninth) use their earliest degree.
 assert(!strcmp(s::inversion_caption(s::FindMatch{0,9,1},2),"INV 4"));
 assert(!strcmp(s::inversion_caption(s::FindMatch{0,9,1},5),"INV 5"));
 assert(!strcmp(s::inversion_caption(s::FindMatch{0,9,1},9),"INV 6"));
 assert(!strcmp(s::inversion_caption(s::FindMatch{0,6,5},2),"INV 1"));
 assert(!strcmp(s::inversion_caption(s::FindMatch{0,2,1},1),""));
 // Persistence: migrate v5 CHORD code 1, round trip all four new modes and HDIM.
 const u8 old[]={2,5,4,1,2,2,1,1};s::State fresh={};assert(s::load(fresh,old,8)&&fresh.config.play==s::CHORD_MODE&&fresh.config.voice==1&&fresh.config.tones_root==0);
 for(unsigned m=0;m<4;++m){config(st,m,3,s::QUALITY_HDIM,1,9);u8 bytes[9];assert(s::save(st,bytes,8)==9&&s::save(st,bytes,9)==9);assert(s::load(fresh,bytes,9)&&fresh.config.play==m&&fresh.config.quality==s::QUALITY_HDIM&&fresh.config.tones_root==9);s::reset(fresh);assert(fresh.config.play==m);bytes[4]=2;assert(!s::load(fresh,bytes,9));}
 // Prior keyboard/voice/overflow tests.
 config(st,s::CHORD_MODE,2,1,8);assert(s::press(st,c,53,90,p)&&p.count==4&&p.tones[0].pitch==41);draw_page(st,c,f);
 assert(f.nodes[24].shade==3&&!hidden(f,24)&&hidden(f,25));
 c.note_source=MidiNote;assert(s::press(st,c,57,90,p)&&p.count>0);s::release(st,57);s::release(st,53);draw_page(st,c,f);assert(hidden(f,24));
 for(unsigned k=0;k<24;++k){unsigned v=0;for(unsigned j=0;j<8;++j)if(f.nodes[30+8*k+j].paint==draw::stroke)++v;assert(v==1||v==2);}
 // All mode/quality combinations render with valid node and text indices.
 unsigned frames=0;
 for(unsigned m=0;m<4;++m)for(unsigned r=0;r<12;++r)for(unsigned ch=1;ch<10;++ch)for(unsigned q=1;q<=(ch==3?7u:6u);++q){config(st,m,ch,q,0,r);draw_page(st,c,f);readout(f,"");
 assert(!strcmp(f.texts[4].chars,m==s::SCALE_MODE?"KEY":m==s::CHORD_MODE?"VOICE":"ROOT"));
 assert(!strcmp(f.texts[5].chars,m==s::SCALE_MODE?"SCALE":"QUALITY"));
 assert(!strcmp(f.texts[6].chars,m==s::SCALE_MODE?"FIT":"CHORD"));
 ++frames;for(unsigned i=0;i<f.node_count;++i)assert(f.nodes[i].shade<f.palette_count);}
 // Render every canonical recognized chord name, including longest symbols.
 bool seen[12][10][8]={};unsigned symbols=0,inversions=0; s::FindMatch matches[s::MAX_FIND_MATCHES];
 for(unsigned mask=1;mask<4096;++mask)for(unsigned bass=0;bass<12;++bass)if(mask&(1u<<bass)){
  unsigned count=s::recognize_chords(mask,bass,matches);
  for(unsigned i=0;i<count;++i){
   auto m=matches[i];
   const char* invlabel=s::inversion_caption(m,bass);
   assert(*invlabel&&(!strcmp(invlabel,"ROOT"))==(m.root==bass));
   config(st,s::FIND_MODE);st.find_count=1;st.find_matches[0]=m;st.find_bass=(u8)bass;
   draw_page(st,c,f);readout(f,invlabel);
   assert(!strcmp(f.texts[0].chars,s::flat_names[m.root])&&!strcmp(f.texts[1].chars,s::qualitynames[m.quality])&&!strcmp(f.texts[2].chars,s::chordnames[m.chord]));
   ++inversions;
   if(seen[m.root][m.chord][m.quality])continue;
   seen[m.root][m.chord][m.quality]=true;++symbols;
   config(st,s::FIND_MODE);st.find_count=1;st.find_matches[0]=m;draw_page(st,c,f);
   char text[16];s::chord_symbol(m,text);
   bool special=strchr(text,'h')||strchr(text,'o');
   if(!special)assert(!strcmp(f.texts[3].chars,text)&&hidden(f,229)&&hidden(f,230));
   else assert(!hidden(f,229)&&hidden(f,230)==(strchr(text,'h')==nullptr));
   assert(f.texts[3].x>=360*1024&&f.texts[3].x<=480*1024&&f.texts[3].scale<=1024);
  }
 }
 assert(symbols==516);
 printf("%u matched chord/bass inversion readouts passed\n",inversions);
 printf("%u distinct chord labels render valid frames\n",symbols);
 printf("State %zu bytes; %u display frames; mode/HDIM/TONES/FIND, ambiguity, migration and ownership passed\n",sizeof(st),frames);
}
