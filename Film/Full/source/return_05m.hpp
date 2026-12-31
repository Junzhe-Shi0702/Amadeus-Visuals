#pragma once
#include "voices.hpp"
#include "sight_05m.hpp"
// 摄像头朝向访客的反打。与先前的显示器、会谈桌和麦克风共用同一坐标系，一单位 10 cm。
namespace return05m {
inline void build(Cast& c){
 using namespace voices::model;
 Geo g;
 const Paint frame{rgb(0x69747b),.48f,.34f};
 const Paint deskGreen{rgb(0x526065),.83f,.051f,.084f,Fabric};
 // 四面白墙、桌和取景器共用 voices::desk。此处只添加摄像头实际拍到的两把座椅。
 // 背垫和椅脚用入座后的高度定位。两人身高有别，均由同一张桌子遮住腰线。
 for(int j:{-1,1}){
    T chair=P(j<0?-3.321f:2.889f,0,j<0?6.364f:6.597f)*RY(j*.095f);
    for(float side:{-1.f,1.f}){
      for(float foot:{-1.f,1.f})g.box(chair*P(2.031f*side,-4.727f,1.632f*foot),{.143f,4.902f,.171f},frame,.029f);
      g.box(chair*P(1.831f*side,-.247f,1.699f)*RX(.091f),{.121f,4.429f,.221f},al,.036f);
    }
    g.box(chair*P(0,-2.381f,.022f),{4.131f,.524f,4.04f},deskGreen,.202f);
    T pad=chair*P(0,.882f,1.811f)*RX(.092f);
    g.box(pad,{4.187f,4.069f,.411f},seam,.189f);
    g.box(pad*P(0,0,-.179f),{4.031f,3.911f,.34f},deskGreen,.161f);
 }
 c.make("duet05m_reverse",std::move(g));
}
inline void response(Cast& c,const Stage& s,float F){
  // 输出在机器自己的取景面上。让开最先显影的眼睛，坐着的两个人都能看见。
  float open=sm(5782.f,5794.f,F),leave=sm(5862.f,5876.f,F);
  if(open<=.0001f||leave>=1.f)return;
  float z=2.084f,span=2.f*z*tanf(.5f*s.fov*deg);
  T a=face(s.eye-s.look,s.up)*RZ(s.bank);
  a.p=s.eye-a.z*z;
  T f=a*S(span)*P(0,-.321f-.236f*leave-.071f*(1-open),0);
  float w=.864f;
  auto line=[&](float x,float y,float z,float width,float high,V ink,float gain){
    c.show("~vc40_pixel",f*P(x,y,z)*S(width,high,1),ink,gain);
  };
  line(0,0,0,w,.143f,rgb(0x0a1923),.83f);
  line(-.432f,0,.00076f,.004f,.143f,voices::aqua(),1.f);
  line(-.12f,0,.00078f,.001f,.079f,rgb(0x568d96),.88f);
  voices::type(c,f*P(-.268f,.001f,.001f),U"Amadeus",letter::Tube,.244f,.053f,1.33f,open);
  float reveal=ramp(5786.f,5831.f,F);
  voices::type(c,f*P(.149f,.0f,.001f),U"はじめまして。",letter::Frost,.478f,.071f,1.55f,reveal);
}
inline void room(Cast& c,Stage& s,float t,Music m){
 using namespace voices;
 float F=60*t;
 light(s,t,m);desk(c,t);
 c.show("duet05m_reverse");
 float pace=sm(5752.f,5877.f,F);
 V eye=lens().p+V{-.058f+.13f*pace,-.031f,.128f+.073f*pace};
 V aim={-.08f+.134f*pace,2.515f+.126f*pace,5.543f};
 s.cam(eye,aim,61.837f-2.03f*pace,.0f,.000197f);
 s.aimShadow={0,2.531f,6.191f};s.span=10.684f;
 s.sun=unit(V{-.196f,.949f,-.322f});s.key=rgb(0xecfcff);s.keyPower=1.53f;
 s.point(0,{.12f,12.33f,6.31f},rgb(0xecf6ff)*2.81f,8.2f);
 s.point(1,{1.42f,6.1f,1.43f},rgb(0xe6f6fc)*.89f,5.811f);
 s.point(2,{.234f,3.38f,.25f},rgb(0x8ac4dd)*.97f,4.219f);
 s.sky=rgb(0xc3d6df);s.horizon=rgb(0xc0ccd4);s.env=.691f;s.fog=rgb(0xb4cdd7);s.depth=.0036f;
 s.vignette=.214f;s.grain=.582f;s.fringe=.00011f;s.shafts=.0f;
 s.bloom=.016f;s.streak=.003f;s.exposed=.923f;s.contrast=1.038f;s.other.y=1;
 // 沿用 #05457 的黑西装和浅色开衫。立绘的下边缘埋入桌子背后。
 auto visitor=[&](const char* name,float x,float y,float z,float h,float yaw){
   const auto& art=cel::stock(name);
   T frame=P(x,y-.5f*h,z)*RY(piF+yaw);
   cel::put(c,frame,h*art.width/art.height,h,name,.836f,7);
 };
 visitor("MAH_AMB",2.261f,5.087f,5.446f,6.419f,.146f);
 visitor("OKA_CME",-2.707f,5.814f,5.555f,7.046f,-.079f);
 response(c,s,F);
}
inline void optics(Cast& c,Stage& s,float t,Music m){
 using namespace voices;
 float F=t*60.f;
 light(s,t,m);desk(c,t);
 T glass=camera();
 float out=sm(5861.f,5892.f,F),in=sm(5888.f,5934.f,F);
 float pan=sm(5866.f,5918.f,F);
 float d=.168f+.804f*out-.749f*in;
 V a={-.051f+.233f*out-.203f*in,.027f+.042f*out-.049f*in,d};
 V b={.028f*sinf(piF*out)-.054f*out+.054f*in,-.006f*out+.006f*in,.138f};
 // 到达反光表面后，摄影机只绕实物小幅侧移。镜圈出画的速度跟涟漪接上。
 a.z+=.138f;
 s.cam(glass.pt(a),glass.pt(b),30.91f+.73f*pan,-.43f-5.71f*pan,.00083f);
 s.aimShadow=glass.p;s.span=1.467f;s.bloom=.058f;s.fringe=.00014f;s.grain=.436f;
 s.exposed=.948f;s.vignette=.29f;s.other.y=1;
 s.point(1,glass.pt({.27f,.481f,.936f}),rgb(0xffcb8f)*1.92f,1.094f);
}
inline void locate(Stage& s){
 auto l=voices::camera();
 V2 c=sight05m::screen(s,l.pt({0,0,.146f})),r=sight05m::screen(s,l.pt({.101f,0,.146f})),b=sight05m::screen(s,l.pt({0,-.101f,.146f}));
 s.glow={c.x,c.y,r.x,r.y};s.ages={b.x,b.y,0,0};
}
}
