#pragma once
#include "proofsheet.hpp"

// 纸杯采用 EV048A 的造型。在两次曝光里用同一只杯沿定位，绝对单位是一分米。
namespace cafe05l {
constexpr float lip=1.19f,rim=maho::liquidRadius+.0054f+.102f*(lip-.872f)+.006f;
inline T registerCup(){
   return proofsheet::frame()*P(0,0,.001f)*S(.522f/rim)*P(0,0,-lip);
}
inline void build(Cast& c){
   Geo cups,table,window;
   // 两个卷边纸杯的间距取自原图。留出左杯的搅拌棒，前桌留着撕开的奶精。
   T left=P(-2.356f,.038f,0)*RZ(.084f),right=RZ(-.135f);
   maho::model::takeaway(cups,right,false,false,true);
   maho::model::takeaway(cups,left,true);
   maho::model::creamPortion(cups,P(-1.514f,-.509f,.002f)*RZ(-.102f));
   maho::model::creamPortion(cups,P(.222f,-.72f,.002f)*RZ(.154f));
   cups.rod(left.pt({-.254f,-.166f,.854f}),left.pt({-.442f,-.192f,1.643f}),.0163f,maho::card,11);
   // 带封边的浅榉木台面。局部木纹顺着长轴，背面的百叶在俯仰时逐渐离开镜头。
   Paint beech{rgb(0xbe8145),.49f,.043f,0,Rock},honey{rgb(0xdda05f),.472f,.051f,0,Stone};
   T desk=P(-1.43f,1.145f,-.171f);
   table.box(desk,{13.4f,8.82f,.334f},beech,.139f);
   table.box(desk*P(0,0,.142f),{13.31f,8.71f,.052f},honey,.023f);
   for(int i=0;i<442;i++){
      float y=-3.08f+8.4f*rnd(i*32+4),x=-7.582f+11.56f*rnd(i*19+33);
      float spread=.2f+1.155f*rnd(i*29+76);
      V start={x,y,-.00272f};
      table.curve([=](float u){return start+X*(spread*u)+Y*.009f*sinf(3.31f*u+51.f*y);},
                  .00058f+.0025f*rnd(64+i),honey.shade(.78f+.343f*rnd(193+i)),8,4);
   }
   auto ivory=lit(rgb(0xfff9e9),1.427f);
   window.block({0,5.66f,3.1f},{19.2f,.326f,7.71f},ivory);
   for(int j=0;j<37;j++){
      float x=-8.96f+.49f*j;
      window.box(P(x,5.4f,3.6f)*RZ(.827f),{.408f,.061f,7.91f},lit(rgb(0xf3f7f7),.83f+.37f*rnd(67+j)),.009f);
   }
   window.block({2.892f,5.1f,3.2f},{.155f,.202f,6.4f},maho::walnut);
   // 穿过窗框的两束微暖反光。在转到俯视时留给桌面一个横向的运动参照。
   // 低对比度的颜色只改变木面，不叠在人和杯身上。
   for(int i=0;i<2;i++){
     T spot=P(-.99f,.957f+1.03f*i,-.00289f)*RZ(.171f);
     for(int j=0;j<20;j++){
       float f=(j+.5f)/20.f;
       table.box(spot*P(0,(f-.5f)*.943f,0),{9.17f,.0472f,.000095f},
                 honey.shade(1.f+.196f*.5f*(1-cosf(f*tau))),.0f);
     }
   }
   c.make("cf5_cups",std::move(cups));c.make("cf5_table",std::move(table));c.make("cf5_window",std::move(window));
}
inline void expose(Cast& c,Stage& s,float t,Music m){
   c.show("cf5_cups");c.show("cf5_table");c.show("cf5_window");
   // 液面只接住原相片里眼睛的局部，金属般的高光随观察角改变。圆形边界由真实卷唇遮挡。
   // 两杯共用 05m 的相机。左侧原立绘在液面上闭眼，右杯保留 EV048A 的曝光和落点。
   float left=sm(6380,6398,t*60);
   if(left>0)cel::ink(c,P(-2.356f,.038f,.854f)*RZ(-.025f),.799f,.799f,"MAH_AMB",
       306.f/900,343.f/1260,430.f/900,467.f/1260,.937f,8,left);
   float reflection=sm(106.203f,106.806f,t);
   if(reflection>0)cel::ink(c,P(0,0,.496f)*RZ(-.061f),.727f,.727f,"SG0_EV048A",
       .662f,.162f,.76f,.33622f,.773f,6,reflection);
   s=art::bench();s.other.y=1;s.span=4.842f;s.env=.853f;s.depth=.004f;
   s.sky=rgb(0xc6dbe0);s.horizon=rgb(0xffecc6);s.fog=rgb(0xe9c48a);s.accent=rgb(0xffdda6);
   s.key=rgb(0xffecd0);s.keyPower=2.284f;s.sun=unit(V{-.93f,-.163f,1.791f});
   s.env=.941f;s.exposed=1.087f;
   s.bloom=.111f;s.shafts=.064f;s.grain=1.096f;s.contrast=.946f;s.vignette=.341f;
   s.point(0,{-1.233f,2.997f,2.446f},rgb(0xfff4dd)*3.912f,2.731f);
   s.point(1,{.463f,-2.223f,2.14f},rgb(0xffedd2)*2.064f,2.1f);
   s.point(2,{-2.212f,-.244f,3.956f},rgb(0x98dafb)*1.072f,2.459f);
   // 机器从杯身向上绕到杯口，沿同一方向压入桌面。最后相机与演算相机严格配准。
   float u=sm(105.614f,107.203f,t),tilt=mix(.125f,1.24f,u);
   float pan=-.064f+.172f*u,reach=mix(4.294f,4.421f,u);
   float lift=sm(105.757f,106.714f,t);
   V aim={-.735f-.302f*u,.036f-.424f*u,.635f+.31f*u};
   aim-=V{.173f,.309f,-.019f}*(4.f*lift*(1.f-lift));
   V eye=aim+V{sinf(pan)*cosf(tilt),-cosf(pan)*cosf(tilt),sinf(tilt)}*reach;
   T inv=travel::inverse(registerCup());auto shot=proofsheet::lens(t);
   float link=sm(106.439f,107.185f,t);
   V from=mix(eye,inv.pt(shot.eye),link),to=mix(aim,inv.pt(shot.aim),link);
   s.up=unit(mix(Z,unit(inv.v(Y)),link));
   float f=dot(unit(to-from),V{0,-.181f,lip} - from);
   s.cam(from,to,mix(31.67f,shot.fov,link),mix(-1.14f,shot.bank,link),.0061f,f);
   s.aimShadow={-.56f,.042f,.563f};
}
} // namespace cafe05l
