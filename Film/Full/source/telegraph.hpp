#pragma once
#include "letterpress.hpp"
namespace telegram {
using namespace waveform;
const Paint ink{rgb(0x14222d),.547f,.28f},casework{rgb(0x20333a),.35f,.258f,.024f,Shell},rim{rgb(0x859593),.246f,.73f,.014f,Alloy},
   oxide{rgb(0xa62f1e),.31f,.35f,.02f,Shell},dark{rgb(0x101518),.72f,.06f},
   dial{rgb(0x07202a),.23f,.48f,.077f,Crystal},ivory{rgb(0xe1c89a),.332f,.304f,.068f,Porcelain},
   bronze{rgb(0xc28d4b),.272f,.74f,.014f,Alloy},foil{rgb(0x315558),.225f,.486f,.67f,Alloy},
   blackice{rgb(0x071328),.134f,.489f,.08f,Crystal},glaze{rgb(0x71aecc),.159f,.18f,.02f,24};
inline void screw(Geo& g,T t,float r){
 g.disc(t,r,.024f,dark,15,.004f);
 g.disc(t*P(0,0,.011f),r*.81f,.014f,rim,17,.004f);
 for(int j=0;j<2;j++)g.box(t*P(0,0,.0182f)*RZ(j*piF*.5f),{r*.247f,r*1.04f,.002f},dark);
}
#include "sigmoid.inc"
inline void build(Cast& c){
 activation::make(c);
 Geo g,coat,key,needle,lamp,dock;
 g.block({0,0,-.24f},{5.668f,2.747f,.309f},dark,.123f);
 g.block({0,0,-.078f},{5.558f,2.641f,.172f},rim,.074f);
 g.block({0,0,.012f},{5.511f,2.574f,.108f},casework,.041f);
 g.block({-.614f,0,.075f},{3.733f,1.956f,.075f},dark,.032f);
 g.block({-.614f,0,.114f},{3.649f,1.861f,.037f},rim,.013f);
 g.block({-.614f,0,.136f},{3.586f,1.802f,.028f},dial,.013f);
 g.block({-.614f,.639f,.152f},{3.507f,.385f,.004f},foil);
 for(int j=-2;j<=2;j++)g.block({.778f+j*.09f,.574f+.031f*j,.159f},{.057f,.182f+.061f*j,.005f},lit(calcium,.77f));
 for(int i=0;i<128;i++)g.block({-.614f,-.871f+.01365f*i,.153f},{3.527f,.0024f,.002f},foil);
 g.block({-.614f,.392f,.159f},{3.44f,.006f,.002f},foil);
 g.block({-.61f,-.786f,.159f},{3.44f,.007f,.003f},foil);
 for(float y:{-1.101f,1.101f})for(int j=0;j<3;j++){
   float x=-2.378f+1.725f*j;
   g.block({x+.352f,y,.072f},{.736f,.008f,.008f},rim);
   g.block({x+.352f,y-.041f,.07f},{.736f,.006f,.004f},dark);
   for(int k=0;k<21;k++)g.block({x+k*.034f,y-.021f,.079f},{.006f,k%5?.016f:.032f,.004f},ivory);
 }
 for(float x:{-2.599f,2.581f})for(float y:{-1.076f,1.076f})screw(g,P(x,y,.072f)*RZ(y+x),.071f);
 for(int i=0;i<20;i++)g.block({-2.608f,-.887f+.094f*i,.067f},{.107f,.039f,.022f},dark,.007f);
 for(int j=0;j<4;j++)g.block({2.027f,.925f-.081f*j,.069f},{.695f,.027f,.012f},dark,.004f);
 T port=P(1.98f,.01f,.078f);
 g.disc(port,.553f,.078f,dark,74,.022f);
 g.ring(port*P(0,0,.061f),.471f,.532f,.081f,rim,69,.01f);
 g.disc(port*P(0,0,.058f),.474f,.042f,blackice,66,.01f);
 for(int j=0;j<55;j++){
    float a=2.261f-4.482f*j/54.f;
    T mark=port*RZ(a)*P(0,j%3?.418f:.397f,.087f);
    g.box(mark,{.0094f,j%3?.064f:.104f,.009f},j>=42?oxide:ivory);
 }
 for(int q:{-1,1})screw(g,port*P(q*.331f,-.328f,.081f),.024f);
 g.disc(port*P(0,0,.134f),.071f,.052f,bronze,29,.01f);
 needle.block({0,.171f,.116f},{.021f,.378f,.023f},lit(heat,2.29f),.007f);
 needle.disc(P(0,-.043f,.117f),.036f,.031f,ivory,18);
 coat.lathe(port,{{.453f,.106f},{.405f,.139f},{.224f,.185f},{.05f,.204f},{0,.204f}},glaze,80,0,tau,true);
 T tray=P(1.991f,-.846f,.086f);
 g.box(tray,{1.112f,.338f,.058f},dark,.028f);
 g.box(tray*P(0,0,.031f),{1.052f,.276f,.019f},rim,.006f);
 g.box(tray*P(0,0,.048f),{1.012f,.237f,.022f},dark,.011f);
 key.block(O,{.303f,.221f,.16f},oxide,.049f);
 for(int j=-2;j<3;j++)key.block({.043f*j,0,.081f},{.009f,.146f,.008f},bronze,.002f);
 lamp.block(O,{.072f,.049f,.008f},lit(W,1.84f),.002f);
 for(int i:{-1,1}){
   g.block({i*2.744f,0,-.311f},{.228f,2.893f,.41f},ink,.035f);
   for(int j=0;j<7;j++){
    T f=P(i*2.969f,1.087f-j*.363f,-.189f)*RY(i*piF*.5f);
    g.disc(f,.127f,.311f,rim,23,.031f);
    g.ring(f*P(0,0,.152f),.05f,.115f,.069f,ink,20);
    g.disc(f*P(0,0,.195f),.074f,.042f,bronze,21);
    g.curve([&](float u){
     return f.pt(V{.057f*sinf(piF*u),.21f*sinf(2.4f*u)+u*(j-3)*.129f,.199f+1.079f*u})-Z*(1.211f*sq(u));
    },.037f,j==1?oxide:j==3?ivory:ink,19,8);
   }
 }
 c.make("d24_osc",std::move(g));c.make("~d24_prism",std::move(coat));
 c.make("d24_toggle",std::move(key));c.make("d24_needle",std::move(needle));c.make("d24_status",std::move(lamp));
 // Stamped sheet metal behind the two date windows. No free-floating legends.
 dock.block({0,0,-.293f},{6.976f,4.375f,.209f},casework,.083f);
 dock.block({0,0,-.17f},{6.631f,4.074f,.082f},dark,.033f);
 for(int j:{-1,1}){
   dock.block({0,j*1.722f,.004f},{2.433f,.533f,.089f},rim,.027f);
   dock.block({0,j*1.722f,.047f},{2.371f,.497f,.021f},blackice,.009f);
   for(int k:{-1,1}){
     T edge=P(j*3.211f,k*1.81f,-.053f);
     screw(dock,edge,.057f);
     dock.box(P(j*2.195f,k*1.74f,-.088f),{1.9f,.437f,.023f},dial,.008f);
   }
   for(int k=0;k<43;k++)dock.block({3.243f*j,-1.47f+k*.07f,-.036f},{.214f,.024f,.158f},k%4?rim:bronze,.008f);
 }
 c.make("d24_dock",std::move(dock));
}
inline void receive(Cast& c,Stage& s,float t,Music m,float hit){
 float clear=sm(62.856f,63.55f,t),in=sm(62.964f,63.706f,t),tip=.124f*sm(64.96f,65.801f,t);
 float answer=activation::output(t),click=sm(.448f,.634f,answer);
 s=art::bench();s.other.y=1;s.keyPower=2.07f;s.halo=.52f;s.span=5.73f;s.exposed=.947f;
 c.show("d24_osc");c.show("~d24_prism");
 float q=std::max(0.f,t-activation::crossing);
 c.show("d24_needle",P(1.98f,.01f,.078f)*RZ(1.25f-.12f*clear-2.35f*answer-.183f*sinf(q*37)*expf(-8.35f*q)+.043f*hit));
 c.show("d24_toggle",P(1.659f+.661f*click,-.846f,.213f));
 for(int j=0;j<11;j++){
   float f=sm(j/11.f-.025f,(j+1)/11.f,answer);
   c.show("d24_status",P(-.657f+.086f*j,1.103f,.081f),mix(heat,aquaLight,answer)*(.063f+.86f*f),.062f+f*.94f);
 }
 micro::pcb(c,P(-1.231f,.289f,-1.27f)*S(1.883f),.036f+.68f*clear);
 micro::pcb(c,P(3.445f,-.291f,-2.73f)*S(1.714f),.816f-.55f*clear);
 c.show("m24_RINE",P(-1.523f,.647f,.164f)*S(1.135f),calcium,.74f);
 activation::plot(c,t);
 float a=art::easeMix(ramp(62.924f,65.71f,t));
 V pos=mix(V{-2.61f,1.216f,5.891f},V{-.493f,-.317f,4.842f},in);
 V aim=mix(V{-.636f,.045f,.127f},V{-.587f,-.024f,.122f},a);
 pos=mix(pos,V{2.156f,.126f,.876f},tip)+X*.391f*a;
 aim=mix(aim,V{1.977f,.018f,.208f},tip);
 s.cam(pos,aim,35.65f-4.77f*in+11.4f*tip,12.93f-15.233f*in-8.3f*tip,.0047f);
 s.point(0,V{-2.487f,1.096f,1.011f},rgb(0x8dbac8)*1.29f,1.352f);
 s.point(2,V{2.26f,.029f,.843f},rgb(0xff7d3e)*(.357f+3.34f*answer),.84f);
 if(clear<.982f){
   flow::grains(c,P(0,.03f,2.19f)*S(.662f),1-.89f*clear,.72f*hit,1256);
   for(auto& o:c.all)if(o.name.starts_with("t11"))for(auto&i:o.inst){i.tint.w*=1-clear;i.tint.xyz*=1-clear;}
 }
}
}
