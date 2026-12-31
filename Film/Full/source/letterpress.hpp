#pragma once
#include "../../source/look.hpp"
#include <set>
namespace letter {
// 与原曲文件的 TITLE 保持一致。单独排印，常规终端字库不改。
inline constexpr char16_t songName[]=u"アマデウス";
inline constexpr int songLength=int(std::size(songName))-1;
inline constexpr char16_t songLatin[]=u"AMADEUS";
inline constexpr int latinLength=int(std::size(songLatin))-1;
static_assert(songLength==5&&latinLength==7);
using U=std::u32string;
struct Line {float a,b;const char32_t* text;};
#include "verse.inc"
enum Flavor {Frost=0,Amber=1,Paper=2,Etch=3,Dotboard=4,Milk=5,Tube=6,Oxide=7};
constexpr int total=sizeof(lines)/sizeof(Line);
struct Audit{int id=-1,mode=-1;float head=0,tail=0;V start{},end{};T t{};int glyphs=0;float height=0,width=0;bool vertical=false;};
inline Audit audit;
inline int segment(float t){for(int j=0;j<total;j++)if(t>=lines[j].a&&t<lines[j].b)return j;return -1;}
inline float advance(char32_t c){if(c==32||c==0x3000)return .47f;return c<128||c==U'ü'?.60f:1.f;}
inline const std::map<char32_t,int> table=[](){
 std::map<char32_t,int> r;
 for(int i=0;codes[i];i++)r.emplace(codes[i],i);
 return r;
}();
inline void build(Cast& c){
 Geo g;auto material=Paint{W,.6f,.015f,0,32};
 V x=X*.5f,y=Y*.5f;g.plane(-x-y,x-y,x+y,-x+y,Z,material);c.make("~jp_type",std::move(g));
}
inline V tint(int mode){
 switch(mode){
 case Paper:return rgb(0x221e24);
 case Oxide:return rgb(0xa7251a);
 case Amber:return rgb(0xff8934);
 case Dotboard:return rgb(0xffac54);
 case Tube:return rgb(0xb9f8dd);
 case Etch:return rgb(0xe7f9ff);
 case Milk:return rgb(0xf3deb8);
 default:return rgb(0xe4f7f4);
 }
}
inline void put(Cast& c,T t,const U& str,int mode=Frost,float maxHeight=.135f,float progress=1,float gain=1.f,bool vert=false,int id=-1,float bend=0){
 if(str.empty())return;float n=0;for(auto ch:str)n+=vert?1.f:advance(ch);
 float size=std::min(.973f/n,maxHeight);
 float pos=-n*.5f;
 int item=c.names.at("~jp_type");
 if(id!=-1){
  float l=size*n;
  audit={id,mode,lines[id].a,lines[id].b,t.pt((vert?Y:X)*(-.5f*l)),t.pt((vert?Y:X)*(.5f*l)),t,int(str.size()),size,l,vert};
 }
 int ix=0;
 for(char32_t ch:str){
  float dx=vert?1:advance(ch);float x=size*(pos+.5f*dx);pos+=dx;
  if(ch==' '||ch==0x3000){ix++;continue;}
  auto it=table.find(ch);if(it==table.end())throw std::runtime_error("未登记字形 "+std::to_string((int)ch));
  float progressAt=sat(progress*(str.size()+1.2f)-ix);++ix;
  if(progressAt<=.001f)continue;
  T xf=vert?P(0,-x,-bend*x*x):P(x,0,-bend*x*x)*RY(2*bend*x);
  c.show(item,t*xf*S(size),tint(mode)*gain,1,float(it->second),float(mode),progressAt,0);
 }
}
inline void sing(Cast& c,T t,float absolute,int mode=Frost,float maxHeight=.134f,bool vertical=false,float gain=1.f,float bend=0){
 int id=segment(absolute);if(id<0)return;
 auto& s=lines[id];
 float pr=mode==Dotboard||mode==Tube?sm(s.a-.025f,s.a+.132f,absolute):sm(s.a-.017f,s.a+.07f,absolute);
 put(c,t,s.text,mode,maxHeight,pr,gain,vertical,id,bend);
}
}
