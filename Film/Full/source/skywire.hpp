#pragma once
#include "letterpress.hpp"
#include "cortex.hpp"
#include "departure.hpp"
#include "travel.hpp"
namespace silverwire {
using namespace waveform;
inline Paint wireDark(){return Paint{rgb(0x171924),.537f,.207f,.003f,Shell};}
inline V wire(float x,int n){
 return V{x,.192f+.134f*n+.32f*sq(x/4.61f)+.019f*x,.018f};
}
inline V cut(int j,int k){
 float x=0;for(int n=0;n<12;n++)x=cutPos(j,wire(x,k).y/4.59f+.5f).x;
 return wire(x,k);
}
inline void build(Cast& c){
 // 旧物件册第 2 项的架空线，仍可独立审查，不上 05b 正片。
 for(int j=0;j<7;j++){
  Geo frame;
  for(int k=0;k<3;k++){
   float a=cut(j,k).x+.017f,b=cut(j+1,k).x-.017f;
   frame.curve([=](float u){return wire(mix(a,b,u),k);},k==0?.0172f:.0096f,wireDark(),39,7);
   if(k==0)for(int i=1;i<7;i++){
      float x=mix(a,b,float(i)/7);
      if(j==4&&i%2)continue;
      V clamp=wire(x,k);
      frame.rod(clamp-Y*.017f,clamp+Y*.018f,.0094f,copper,9);
   }
  }
  if(j==0||j==6){
   float x=j==0?-4.098f:3.904f;
   frame.rod({x,-2.19f,.021f},{x,.991f,.018f},.068f,wireDark(),12,.79f);
   frame.rod({x-.186f,.891f,.051f},{x+.191f,.891f,.051f},.0231f,wireDark(),6);
   for(int h=0;h<3;h++){
    V p=wire(x,h);frame.rod(p-X*.168f,p+X*.179f,.011f,wireDark(),8);
    for(float a:{-.138f,.144f})for(int n=0;n<3;n++)
        frame.disc(P(p+X*a+Y*(.013f+n*.019f))*RX(-piF*.5f),.023f-.003f*n,.011f,plastic,8);
   }
   for(int k=0;k<12;k++)frame.block({x,-2.13f+.19f*k,.064f},{.17f,.013f,.013f},plastic);
  }
  c.make("a02_power"+std::to_string(j),std::move(frame));
 }
 // 传信台固定在屋顶的混凝土墩上，线路直接通往舱内。
 Geo base,coupler;
 const Paint gun{rgb(0x24323a),.38f,.58f,0,Alloy},al{rgb(0x94a4a9),.26f,.76f,0,Alloy},
    back{rgb(0x172021),.59f,.072f,0,Shell},porcelain{rgb(0xf1e5c4),.276f,.16f,0,Porcelain};
 base.block({0,.06f,-.03f},{.47f,.12f,.33f},Paint{rgb(0x9b8872),.78f,.026f,0,Stone},.016f);
 for(float d:{-1.f,1.f}){
   base.block({.167f*d,.609f,-.03f},{.037f,1.012f,.037f},gun,.005f);
   base.block({.167f*d,.134f,-.03f},{.088f,.021f,.129f},al,.005f);
   base.rod({.167f*d,.123f,-.031f},{.167f*d,.535f,-.031f},.025f,back,12);
   base.disc(P(.167f*d,.145f,.017f)*RX(-piF/2),.009f,.012f,gun,7);
 }
 base.block({0,1.211f,-.077f},{.571f,.313f,.063f},gun,.014f);
 base.block({0,1.211f,-.045f},{.553f,.274f,.019f},al,.007f);
 base.curve([](float u){return V{-.171f-.143f*sinf(piF*u),1.198f-u*1.002f,-.031f-.082f*sinf(u*piF)};},
     .0091f,back,49,7);
 c.make("roof23_post",std::move(base));
 coupler.disc({},.044f,.051f,gun,32,.0037f);
 coupler.ring(P(0,0,.026f),.018f,.031f,.007f,al,32);
 coupler.ring(P(0,0,.031f),.015f,.02f,.008f,porcelain,32);
 c.make("roof23_guide",std::move(coupler));
}
#include "rooftop.inc"
} // namespace silverwire
