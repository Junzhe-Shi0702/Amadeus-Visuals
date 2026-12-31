#pragma once
#include "cels.hpp"
#include "clockwork.hpp"
#include "audio.hpp"
namespace vignette {
using namespace longplay;
using waveform::calcium;
inline void build(Cast& c){
 Geo rain,fleck,ray,plate;
 rain.disc({},1.f,1.f,lit(rgb(0xdda88c),1.37f),5);
 fleck.ball({},lit(W,1),8,5);
 ray.disc({},1,1,lit(W,1),6);
 c.make("film_rain",std::move(rain));c.make("film_fleck",std::move(fleck));c.make("film_ray",std::move(ray));
}
inline void floaters(Cast& c,float t,float amount,float lift,bool ember=false){
 for(int j=0;j<128;j++){
    float d=rnd(j+8983),s=.001f+.014f*sq(rnd(j+46));
    V pos={14.01f*(rnd(j+199)-.5f)+.38f*sinf(t*.669f+j),8.9f*(frac(rnd(j+899)-t*lift*(.6f+.4f*d))-.5f),.53f+6.11f*d};
    V ink=(ember?mix(rgb(0xff865f),rgb(0xffefd5),rnd(j+118)):mix(rgb(0x7c93b7),rgb(0xf9eac4),rnd(j+33)));
    float light=amount*(.197f+.803f*sq(sinf(t*1.71f+j*7.125f)))*.75f;
    c.show("film_fleck",P(pos)*S(s),ink*light,1.52f);
 }
}
inline void railRain(Cast& c,float t){
 for(int j=0;j<164;j++){
   float z=.314f+5.776f*rnd(j+440);
   float y=11.74f*(.5f-frac(t*(.379f+.374f*rnd(j+341))+rnd(j+104)));
   V a={18.5f*(rnd(j+403)-.5f)+.113f*y,y,z};
   float w=.0011f+.0031f*rnd(j+180);
   V b=a-V{.11f,1,0}*(.043f+.163f*rnd(j+351));
   c.show("film_rain",between(a,b)*S(w,w,1),W*(.321f+.612f*rnd(j+221)),.781f);
 }
}
// A fixed-size photographic image occupies a well-defined depth in the set.
// X/Y locations below refer to landmarks inside the images, not screen wipes.
struct View {
 float x=.5f,y=.5f,size=1.08f,tilt=0,parallax=0,focus=0;
};
inline View mixView(View a, View b, float p){
 return {mix(a.x,b.x,p),mix(a.y,b.y,p),mix(a.size,b.size,p),mix(a.tilt,b.tilt,p),mix(a.parallax,b.parallax,p),mix(a.focus,b.focus,p)};
}
inline void camera(Stage& s,const string& key,View v,float power=1){
 const auto& data=cel::stock(key);
 float w=16.f,h=w*data.height/data.width;
 V target={(v.x-.5f)*w,(.5f-v.y)*h,0};
 float distance=12.681f/v.size;
 V eye=target+V{v.parallax,.174f*v.parallax,distance};
 s.cam(eye,target,39.071f,v.tilt,.009f,len(eye-target)+v.focus);
 s.exposed*=power;s.span=12.f;
}
inline void imagePlate(Cast& c,const string& key,float level=1,float z=0,float weight=1,int material=3){
 const auto& data=cel::stock(key);
 cel::put(c,P(0,0,z),16,16.f*data.height/data.width,key,level,material,weight);
}
inline void scene(Cast& c,Stage& s,int k,float t,float u,Music m,float beat){
 float p=art::easeMix(u,.468f);
 s=art::bench();s.sun=unit(V{-.41f,.163f,-.68f});s.shafts=.01f;s.env=.41f;s.depth=.0f;
 s.exposed=.976f;s.bloom=.051f;s.vignette=.222f;s.grain=.817f;s.fringe=.00035f;s.streak=.021f;
 s.other.w=1.f;s.contrast=1.01f;
 // 未登记的镜头必须报出，避免意外使用上一版的头盔近景。
 throw std::runtime_error("未登记的剪辑 "+std::to_string(k));
}
}
