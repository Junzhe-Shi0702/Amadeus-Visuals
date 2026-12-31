#pragma once
#include "stage.hpp"
#include "wipe.hpp"
#include "trace.hpp"
#include "street.hpp"
#include "skyline.hpp"
#include "crt.hpp"
#include "chip.hpp"
#include "phone.hpp"
#include "inference.hpp"
#include "causality.hpp"
namespace art {
inline float easeMix(float t,float w=.52f){return mix(sat(t),sm(t),w);}
inline float kick(float x,float center,float release=.14f){
 float u=x-center;
 return u>=0?expf(-u/release)*(1-expf(-u*87.f))*1.35f:0.f;
}
inline float pulse(float x,float start,float end,float fade=.06f){return sm(start,start+fade,x)*(1-sm(end-fade,end,x));}
inline Stage bench(){
 Stage s;s.sky=rgb(0x101d2c);s.horizon=rgb(0x243745);s.fog=rgb(0x335162);s.depth=.016f;
 s.key=rgb(0xffeacb);s.accent=rgb(0x77d5d4);s.sun=unit(V{-.62,.66,.365});s.keyPower=3.08;s.halo=.45;s.env=.89;s.clouds=.83;
 s.bloom=.115;s.streak=.022;s.grain=1.22;s.fringe=.0008;s.contrast=1.019;s.span=5.4;s.aperture=.006;s.vignette=.427;
 s.point(0,V{3,2,-2.9},rgb(0x64dfff)*5.1f,3.51);
 s.point(1,V{-4,2,3},rgb(0xfff2c3)*1.18f,3.3);
 return s;
}
inline Stage winter(float warm,float dark=0){
 Stage s=bench();
 s.skyMode=1;s.clouds=1.f;
 s.sky=mix(rgb(0x172d4a),rgb(0x365987),warm)*(1.f-.74f*dark);
 s.horizon=mix(rgb(0x9fbad1),rgb(0xffc38f),warm)*(1.06f-.76f*dark);
 s.fog=mix(rgb(0x537490),rgb(0xa18697),warm)*(1.f-.64f*dark);
 s.accent=mix(rgb(0x87f5ef),rgb(0xffad95),warm);
 s.key=mix(rgb(0xffe4ce),rgb(0xffb170),warm);
 s.sun=unit(V{-.54f+.39f*warm,.445f-.261f*warm,-.84f});
 s.bloom=.149;s.streak=.061;s.vignette=.39;s.span=42;s.keyPower=3.5f+.7f*warm;
 s.depth=.0165f;s.shafts=.31;s.halo=.83f-.61f*dark;s.env=.84f-.31f*dark;s.brilliance=1.12f;
 s.radiance[0]=s.radiance[1]=O;s.exposed=.948f;
 s.other.z=1;
 return s;
}
inline Stage vault(){
 Stage s=bench();
 s.skyMode=2;s.aimShadow=O;s.span=8.7;s.keyPower=2.1;
 s.env=.76f;s.horizon=rgb(0x24475d);s.sky=rgb(0x071022);s.accent=rgb(0x49c7df);
 s.depth=.036f;s.bloom=.215f;s.fringe=.0015f;s.streak=.052f;s.brilliance=1.15f;
 s.point(0,V{-3.2,-1,-2.6},rgb(0x42d4ff)*7.f,3.7f);
 s.point(1,V{4.3,2.4,1},rgb(0xfb4d2c)*4.7f,3.1f);
 return s;
}
inline void cityBuild(Cast& c){roof::build(c);street::build(c);skyline::build(c);}
inline void city(Cast& c,T root,float t,float power){
 roof::city(c,root,t,power);street::town(c,root,t,power);skyline::district(c,root,t,power);
}
inline void sunOnCity(Stage& s,V eye,V look,float fov,float bank,float brightness=.0f){
 float depth=len(eye-look);
 s.cam(eye,look,fov,bank,.0018f);
 s.aimShadow=mix(eye,look,.55f)-Y*1.6f;
 s.span=std::clamp(12+depth*.68f+std::max(eye.y*.73f,0.f),15.f,66.f);
 s.point(0,eye+V{-3,4,1.8},rgb(0xb6ecff)*(.83f+brightness),6.8f);
 s.point(1,eye+V{3.8,-3,-2.2},rgb(0xff975f)*1.24f,5.4f);
}
inline void rooftop(Cast& c,Stage& s,float t,Music a){
 const bool tail=t>82;
 float cut=tail?sm(96.525f,101.95f,t):0;
 s=winter(tail?mix(.51f,.99f,cut):.11f,tail?0.f:.236f);
 city(c,{},t,tail?.52f:1.f);
 float force=.64f*a.kick+.36f*a.attack;
 if(!tail){
   if(t<71.82f){
    float f=ramp(69.35f,71.82f,t);
    float u=.029f+.63f*(.8f*f+.20f*f*f);
    V eye=roof::fly(u),aim=roof::fly(u+.153f);
    V pos=V{.14,-.09,.025}*force;
    sunOnCity(s,eye+pos,aim+Y*(.692f+1.41f*sm(.5f,1.f,f)),64+f*5.5f-1.32f*force,
          -16.f+30.f*sm(.03f,.49f,f)-27.f*sm(.5f,.975f,f));
    s.echo=.18f*sm(.3f,.99f,f);s.streak=.09;
   }else if(t<72.955f){
    T v=skyline::viaduct();float u=ramp(71.82f,72.955f,t),x=(t-72.345f)*13.f;
    V eye=v.pt(V{x*.52f+mix(9.8f,15.4f,u),mix(6.5f,3.f,u),mix(13.f,6.36f,u)});
    V aim=v.pt(V{x-4.1f,1.99f,0});
    sunOnCity(s,eye,aim,32.62f+2.9f*sm(.6f,1.f,u)-.7f*force,-6.f+9.f*u);
    s.depth=.012f;s.aperture=.0043;s.point(2,skyline::front(t)+V{.23,.43,1.42},rgb(0xffe7b7)*3.2f,3.5);
   }else{
    float u=ramp(72.955f,73.985f,t);
    sunOnCity(s,roof::fly(.91f+.084f*u),V{-4+u*11,3+4*u,-108},59-7*u,5+13*u);
    s.depth=.012f;
   }
 }else{
   float a=ramp(96.525f,101.95f,t);
   float u=mix(.007f,.968f,.29f*a+.71f*sm(a));
   V eye=roof::fly(u);
   V look=u<.75f?roof::fly(u+.146f):mix(roof::fly(std::min(1.f,u+.146f)),V{-5,39,-120},sm(.75f,.977f,u));
   float turn=-17.f+30.f*sm(.03f,.46f,a)-15.f*sm(.62f,1,a);
   sunOnCity(s,eye,look+Y*(.82f+.66f*cut),mix(60.f,49.f,cut),turn);
   s.sun=unit(V{-.315f+.25f*cut,.25f-.204f*cut,-.88f});
   s.depth=.013f;s.keyPower=3.78f;s.halo=.97f;s.streak=.093f;
 }
}
}
