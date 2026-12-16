#pragma once
#include "player.hpp"
#include <cstring>
namespace opxy {namespace draw {
constexpr i32 unit=1024;enum Paint:u32{keep,stroke,fill_and_stroke};struct Node{i32 x,y,scale,cos,sin;u32 shade;Paint paint;};struct Text{i32 x,y,scale;char chars[24];};struct Input{u8 shown[4];u8 line;};
template<u32 P,u32 Q,u32 N,u32 T,u32 C>struct Frame{static const u32 node_count=N,text_count=T,palette_count=C;Node nodes[N];Text texts[T];char header[4][8];};
template<class F>void place(F& f,u32 n,i32 x,i32 y,i32 s,u32 shade,Paint p){f.nodes[n]={x,y,s,1024,0,shade,p};}
template<class F>void hide(F& f,u32 n){place(f,n,640*1024,320*1024,1024,0,keep);}
inline void copy(char* o,u32 n,const char* s){u32 i=0;for(;i+1<n&&s[i];++i)o[i]=s[i];for(;i<n;++i)o[i]=0;}
template<class F>void text(F& f,u32 n,i32 x,i32 y,i32 s,const char* v){f.texts[n].x=x;f.texts[n].y=y;f.texts[n].scale=s;copy(f.texts[n].chars,24,v);}
template<class F>void header(F& f,u32 n,const char* v){copy(f.header[n],8,v);}
inline bool placement(i32 x,i32 y,i32 scale){return x>=-64*unit&&x<=640*unit&&y>=-64*unit&&y<=320*unit&&scale>0&&scale<=2*unit;}
template<class F>bool valid(const F& f){
 for(u32 i=0;i<F::node_count;++i){const Node& n=f.nodes[i];if(!placement(n.x,n.y,n.scale)||n.shade>=F::palette_count||n.paint>fill_and_stroke)return false;}
 for(u32 i=0;i<F::text_count;++i){const Text& t=f.texts[i];if(!placement(t.x,t.y,t.scale)||!std::memchr(t.chars,0,sizeof(t.chars)))return false;}
 return true;
}
}}
