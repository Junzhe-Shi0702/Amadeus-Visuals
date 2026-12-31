#pragma once
#include "letterpress.hpp"
namespace broadcast {
using waveform::heat;
const Paint burgundy={rgb(0x8d2c22),.336f,.47f,.006f,Shell},red={rgb(0xde351c),.283f,.27f,.068f,Crystal},insulator={rgb(0xe8d8b3),.418f,.054f,.047f,Porcelain},ink={rgb(0x151e23),.395f,.41f,.01f,Shell},gray={rgb(0x788188),.381f,.69f,.008f,Alloy},bright={rgb(0xbac4bd),.251f,.76f,.015f,Alloy},seal={rgb(0x231c19),.811f,.038f,.0f},prism={rgb(0xff5d21),.185f,.14f,.06f,24};
inline void build(Cast& c){
 Geo lamp,glass,truss,flash,waves;
 auto h=[](float y){return P(0,y,0)*RX(-piF*.5f);};
 for(int j=0;j<2;j++){
   float d=j?.142f:-.131f;
   lamp.disc(h(d),j?.179f:.208f,.027f,ink,68,.004f);
   lamp.ring(h(d+(j?.012f:-.014f)),.128f,.174f,.021f,gray,76,.004f);
   lamp.ring(h(d+(j?-.013f:.013f)),.161f,.177f,.008f,seal,76,.002f);
   for(int i=0;i<8;i++){
     float a=tau*(i+.125f*j)/8;
     T t=RY(a)*P(0,d+(j?.021f:-.023f),j?.151f:.188f)*RX(-piF*.5f);
     lamp.disc(t,.009f,.015f,bright,6,.0011f);
     lamp.box(t*P(0,0,.00762f)*RZ(2*a),{.011f,.0021f,.0007f},ink);
   }
 }
 lamp.disc(h(.169f),.106f,.032f,burgundy,68,.011f);
 for(float r:{.035f,.047f,.076f,.087f})lamp.ring(h(.186f),r,r+.004f,.004f,bright,52,.001f);
 for(int i=0;i<4;i++){
   T p=RY(i*piF*.5f+.231f)*P(0,.003f,.178f);
   lamp.rod(p.pt(Y*-.119f),p.pt(Y*.128f),.0063f,gray,11);
   for(float a:{-.111f,.114f}){
     lamp.disc(p*P(0,a,0)*RX(-piF*.5),.012f,.018f,ink,11,.002f);
   }
 }
 for(int i=0;i<13;i++){
   float q=i*.0172f-.103f,r=.165f+(.011f*sq(cosf(i*.164f+.53f)));
   glass.lathe(h(q),{{.155f,-.0084f},{r,-.0069f},{r+.0022f,-.004f},{r,.0024f},{.155f,.0084f}},prism,88,0,tau,true);
   lamp.ring(h(q),.1541f,.1556f,.0016f,i%3==0?red:burgundy,80);
 }
 lamp.disc(h(-.193f),.113f,.086f,gray,54,.004f);
 for(int k=0;k<8;k++)lamp.ring(h(-.253f-.031f*k),.071f,.115f-.015f*(k%2),.023f,insulator,53,.006f);
 for(int j=0;j<7;j++){
   float a=j*tau/7;
   lamp.rod(RY(a).v(V{0,-.181f,.087f}),RY(a).v(V{0,-.144f,.187f}),.011f,bright,8);
 }
 for(int k=0;k<4;k++){
  T axis=RY(k*piF/2);
  for(int h=1;h<=5;h++){
    float d=2.f*h-11.84f,w=1.011f-.078f*(2*h);
    T z=axis*P(0,d,w+.039f);
    truss.box(z,{2*w+.146f,.146f,.014f},h%2?gray:burgundy,.004f);
    for(float x:{-w,w}){
      truss.box(z*P(x,0,.013f),{.124f,.209f,.02f},gray,.003f);
      for(float f:{-.063f,.063f})truss.disc(z*P(x,f,.03f),.015f,.016f,bright,6,.003f);
    }
  }
  T pole=axis*P(0,-3.16f,.457f)*RX(-piF*.5f);
  truss.rod(pole.pt(O),pole.pt(Z*2.415f),.019f,gray,10);
  truss.disc(pole*P(0,0,1.71f),.058f,.892f,insulator,19,.01f);
  truss.disc(pole*P(0,0,2.134f),.06f,.039f,burgundy,19,.005f);
  for(float y:{.71f,1.21f}){
   truss.rod(pole.pt(Z*y),pole.pt(Z*y-Y*.445f),.028f,bright,9);
   truss.disc(pole*P(0,0,y),.054f,.081f,ink,16,.006f);
  }
  truss.curve([&](float u){return pole.pt(V{.097f*sinf(piF*u),-.319f*sq(u),1.31f-4.626f*u});},.012f,ink,24,7);
 }
 for(int k=0;k<34;k++){
    float y=-11.79f+k*.293f;
    float z=1.151f-.078f*(y+11.84f);
    truss.rod({-.22f,y,z},{.22f,y,z},.013f,bright,8);
    for(float s:{-1.f,1.f}){
      if(k%5==0)truss.rod({s*.19f,y,z},{s*.19f,y,z-.169f},.016f,ink,8);
      truss.rod({s*.205f,y,z},{s*.205f,y+.293f,z-.022854f},.012f,gray,9);
    }
 }
 flash.disc(RX(-piF*.5f),.1538f,.2485f,lit(rgb(0xff4927),3.6f),71,.012f);
 // At broadcast only, bins of the final vocal arc around the tower. The
 // crest is a real three-dimensional ribbon with the antenna as its origin.
 for(int j=0;j<512;j++){
   float u=j/512.f,x=tau*u,op=.03f+.092f*waveform::env(u,j%7);
   if(j%64==63)continue;
   float sin=sinf(x),cos=cosf(x);
   V a={sin,0,cos};
   float b=x+tau/512;
   V next={sinf(b),0,cosf(b)};
   float vol=.026f+.215f*waveform::env(u,-1);
   waves.rod(a,next,.0011f,lit(rgb(0xffc676),.88f),5);
   waves.rod(a-Y*(op*.19f),a+Y*vol,.00093f,lit(j%6?rgb(0xffd590):rgb(0x80eafa),j%6?1.79f:2.39f),4,.224f);
 }
 c.make("city9_broadcast",std::move(lamp));c.make("city9_ladder",std::move(truss));
 c.make("city9_lantern",std::move(flash));c.make("~city9_fresnel",std::move(glass));
 c.make("city9_spectrum",std::move(waves));
}
inline void mast(Cast& c,float t,float v){
 T origin=P(roof::beacon);
 c.show("city9_broadcast",origin);c.show("city9_ladder",origin);
 c.show("~city9_fresnel",origin);
 c.all[c.names.at("city9_warning")].inst.clear();
 c.show("city9_lantern",origin,W*(.066f+.87f*v),.02f+v*1.71f);
}
inline void flyBy(Cast& c,Stage& s,float t,Music m,float beat){
  float v=std::min(.877f,.015f+.105f*(t-217.097f)+.047f*sm(217.147f,218.826f,t));
  float enter=inout(ramp(222.742f,224.721f,t)),sun=sm(217.06f,220.83f,t);
  float u=sm(223.979f,225.906f,t),u2=sm(225.117f,226.532f,t),u3=inout(ramp(226.247f,228.989f,t));
  float ang=-.477f-.246f*u-.993f*u2-4.892f*u3;
  float fly=sm(226.614f,229.038f,t);
  float r=15.11f-10.411f*u-3.763f*u2+14.48f*fly*fly;
  float h=-6.121f+4.644f*u+1.481f*u2+6.07f*fly;
  V tower=roof::beacon;
  V orbit=tower+V{r*sinf(ang),h,r*cosf(ang)};
  V approach=roof::fly(v);
  V aim=mix(roof::fly(std::min(.99f,v+.156f))+Y*.729f,tower+V{0,-2.192f,0},sm(221.982f,223.733f,t));
  V eye=mix(approach,orbit,enter);
  V view=mix(aim, tower+V{.192f*(1-u),-1.667f*(1-u2),.042f*(1-u)},enter)+V{2.636f,-2.831f,-3.891f}*fly;
  float bank=-12.7f+22.8f*sm(217.766f,220.606f,t)-26.4f*sm(221.482f,224.11f,t)+29.19f*u2-36.8f*fly;
  float peak=0;
  for(float p:{223.06f,224.415f,225.8f,226.784f,227.97f,228.5f})peak+=art::kick(t,p,.19f);
  float hot=.25f+.71f*sm(.18f,.984f,cosf(9.26f*(t-225.849f)))+.57f*peak;
  s=art::winter(.337f+.495f*sun,.124f*(1-sun));s.other.y=1;
  art::sunOnCity(s,eye,view,64.7f-10.11f*sun-10.8f*u+10.38f*fly,bank);
  s.sun=unit(V{.136f-.2f*u,.126f+.114f*sun,-.916f});
  s.depth=.017f-.0071f*sun+.001f*fly;s.halo=.441f+.427f*sun+.077f*fly;
  s.keyPower=3.47f+.414f*sun;s.shafts=.335f;s.streak=.046f+.014f*peak;
  s.exposed=.882f+.081f*sun-.055f*u;s.echo=.061f*u;
  s.aperture=.0021f+.0031f*u2*(1-fly);
  s.point(2,tower+Y*.04f,heat*(.4f+hot*2.173f),.415f);
  s.aimShadow=mix(s.aimShadow,tower,enter);
  s.span=mix(s.span,2.137f+fly*12.f,u2);
  mast(c,t,hot);
  for(int j=0;j<3;j++){
    float age=t-(225.786f+.518f*j);
    if(age<=0||age>2.31f)continue;
    float amp=.61f*(1-sm(.94f,2.295f,age))*sm(.021f,.273f,age);
    if(amp<.003)continue;
    float scale=.276f+age*6.31f;
    T xf=P(tower-Y*.413f)*RY(age*.38f)*S(scale,scale*(.24f+.66f*amp),scale);
    c.show("city9_spectrum",xf,W*amp,amp*(1.41f+.26f*m.lead));
  }
}
}
