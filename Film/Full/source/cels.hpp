#pragma once
#include "letterpress.hpp"
namespace cel {
struct Stock{const char* id;int width,height;};
static constexpr Stock plates[]={
#include "plates.inc"
};
inline const Stock& stock(const string& key){
 for(auto& s:plates)if(s.id==key)return s;
 throw std::runtime_error("画面不在用户提供的源图包内 "+key);
}
inline void build(Cast& c){
 if(c.names.count("~cel#"+string(plates[0].id)))return;
 for(auto f:plates){
   Geo g; V a=X*.5f,b=Y*.5f;
   g.plane(-a-b,a-b,a+b,-a+b,Z,Paint{W,.41f,0,1,45});
   c.make("~cel#"+string(f.id),std::move(g));
 }
}
inline void ink(Cast& c,T center,float w,float h,const string& stem,
      float u0,float v0,float u1,float v1,float power=1.f,float mode=0.f,float opacity=1.f){
  if(opacity<.00001f)return;
  if(!(w>0&&h>0&&u1>u0&&v1>v0&&power>=0&&mode>=0&&opacity<=1.00001f))throw std::runtime_error("贴图尺寸或透明度无效 "+stem);
  auto name="~cel#"+stem;
  if(!c.names.count(name))throw std::runtime_error("找不到原图 "+stem);
  c.show(name,center*S(w,h,1),V{power,mode,sat(opacity)},1,u0,v0,u1,v1);
}
inline void put(Cast& c,T center,float w,float h,const string& stem,float power=1,float mode=0,float opacity=1){
 ink(c,center,w,h,stem,0,0,1,1,power,mode,opacity);
}
}
