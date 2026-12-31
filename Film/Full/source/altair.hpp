#pragma once
#include "departure.hpp"
#include "letterpress.hpp"

// 42　带给两个人的行李。复用出发屋面的坐标，另造单座 C193 和非供电的行李滑架。
namespace altair {
constexpr float begin=228.835f,end=238.0147f;
const Paint tin{rgb(0xaeb4ad),.31f,.72f,0,Alloy},nickel{rgb(0x74736e),.34f,.69f,0,Alloy},
 anod{rgb(0x394344),.331f,.62f,0,Alloy},carbon{rgb(0x232b30),.4f,.433f,0,Fabric},
 black{rgb(0x11171f),.715f,.041f,0,Rock},teal{rgb(0x1c5059),.414f,.269f,0,Shell},
 brick{rgb(0xa6381e),.56f,.095f,0,Shell},saffron{rgb(0xeb933a),.421f,.291f,0,Shell},
 paper{rgb(0xf4dda5),.773f,.03f},bone{rgb(0xe8dfc7),.456f,.217f,0,Shell},
 sack{rgb(0x415154),.668f,.06f,0,Fabric},copper{rgb(0xbb7649),.331f,.68f,0,Alloy},
 canopy{rgb(0x789da1),.146f,.116f,0,24};
const V amberLight=rgb(0xff9a3f),cyanLight=rgb(0x7fe5ed),sodium=rgb(0xffcb80);
inline T up(V p){return depart::vertical(p);}
inline void bolt(Geo& g,T t,float r=.012f){
 g.disc(t,r,.48f*r,tin,6,.071f*r);
 g.disc(t*P(0,0,.252f*r),.437f*r,.059f*r,black,6);
}
inline void word(Cast& c,T p,const char32_t* txt,float w,float h,int mode=letter::Paper,float gain=1){
 letter::put(c,p*S(w),txt,mode,h/w,1,gain);
}
inline T cabin(){return S(.953f,.963f,.953f);}
inline float stow(float t){return inout((t-229.229f)/.939f);}
inline float lock(float t){return sm(230.139f,230.366f,t);}
inline float live(float t){return sm(230.411f,230.634f,t);}
inline float gap(float t){return 1-inout(ramp(231.495f,232.275f,t));}
inline float jump(float t){return sm(232.684f,234.272f,t);}
inline T trunk(float t){return P(0,1.897f,mix(2.318f,.928f,stow(t)))*S(.736f);}
inline T seal(){return P(.002f,-.109f,.2245f)*RZ(.032f);}
inline T typeplate(){return capsule::radialAt(.331f,1.239f,1.702f);}
inline T latch(float side,float t){
 return P(side*.341f,1.706f,1.116f)*RZ(1.089f*side*(lock(t)-1.f))*S(.736f*side,.736f,.736f);
}
inline void battery(Cast& c){
 Geo g,tray,catcher,rail;
 // 暖白的便携电池，封闭的极柱带护盖和封签。搬运架只有导轨，没有触点。
 g.block(O,V{.796f,.409f,.41f},teal,.037f);
 g.block(V{0,.18f,0},V{.811f,.086f,.419f},black,.016f);
 g.block(V{0,.193f,0},V{.814f,.036f,.422f},saffron,.009f);
 g.block(V{0,.216f,0},V{.782f,.026f,.393f},nickel,.006f);
 g.block(V{0,-.197f,0},V{.824f,.052f,.428f},carbon,.009f);
 g.block(V{0,.046f,.206f},V{.637f,.157f,.016f},bone,.008f);
 g.block(V{-.028f,.046f,.2148f},V{.0027f,.117f,.0021f},nickel);
 for(float side:{-1.f,1.f}){
  float x=.356f*side;
  for(float dz:{-.158f,.158f}){
   g.block(V{x,0,dz},V{.09f,.383f,.121f},anod,.019f);
   for(int i=0;i<5;i++)g.block(V{x+.048f*side,.086f-i*.051f,dz},V{.019f,.023f,.094f},carbon,.003f);
  }
  for(float y:{-.131f,.11f})bolt(g,P(x,y,.219f),.011f);
  for(int i=0;i<5;i++)g.block(V{x,.039f-.015f*i,.22f},V{.027f,.005f,.007f},nickel);
  g.block(V{x,-.142f,.224f},V{.04f,.063f,.014f},nickel,.003f);
  T cap=up(V{side*.299f,.229f,-.022f});
  g.disc(cap,.068f,.049f,black,24,.004f);
  g.disc(cap*P(0,0,.037f),.059f,.045f,side<0?brick:anod,22,.004f);
  g.box(cap*P(0,0,.061f),V{.056f,.009f,.004f},bone);
  if(side<0)g.box(cap*P(0,0,.061f),V{.009f,.052f,.004f},bone);
  for(int j=0;j<20;j++)g.box(cap*RZ(j*tau/20)*P(.059f,0,.035f),V{.004f,.006f,.026f},side<0?brick:anod);
  g.curve([=](float u){
   return V{side*(.326f+.069f*sinf(u*2.565f)),.268f-.095f*u+.017f*sinf(u*piF),-.043f-.121f*u};
  },.008f,black,12,6);
  // 转轴和钢提梁下端穿进端盖，握柄的弧面留出手指空间。
  T joint=P(.202f*side,.239f,.013f);
  g.box(joint,V{.062f,.059f,.078f},anod,.011f);
  g.disc(joint*P(0,.008f,.041f),.022f,.014f,tin,14);
  bolt(g,joint*P(0,.008f,.05f),.012f);
  g.rod(joint.p,V{.202f*side,.359f,.013f},.017f,anod,10);
  g.curve([=](float u){return V{side*(.159f+.043f*cosf(u*piF*.5f)),.359f+.043f*sinf(u*piF*.5f),.013f};},.017f,tin,11,10);
  g.rod(V{side*.159f,.402f,.013f},V{side*.121f,.402f,.013f},.017f,tin,9);
 }
 g.disc(P(0,.402f,.013f)*RY(piF*.5f),.028f,.289f,black,18,.004f);
 for(int k=-11;k<=11;k++)g.disc(P(.012f*k,.402f,.013f)*RY(piF*.5f),.0298f,.004f,k%11?anod:tin,16);
 // 电量始终满格。纸签属于随行货物，近景可以同时读清收件人和机型。
 g.box(seal()*P(0,0,-.015f),V{.6f,.108f,.014f},carbon,.003f);
 g.box(seal()*P(0,0,-.006f),V{.585f,.095f,.006f},paper,.002f);
 g.box(seal()*P(-.26f,0,-.002f),V{.008f,.09f,.003f},brick);
 for(float d:{-1.f,1.f})g.box(seal()*P(d*.272f,0,-.002f)*RZ(-.19f*d),V{.021f,.106f,.003f},paper.shade(.685f));
 g.block(V{-.011f,-.042f,.211f},V{.58f,.024f,.009f},black,.003f);
 for(int i=0;i<8;i++)g.block(V{-.25f+.067f*i,-.042f,.219f},V{.058f,.012f,.009f},lit(rgb(0x93eab7),1.27f),.002f);
 g.block(V{.264f,-.042f,.219f},V{.008f,.013f,.006f},tin);
 g.block(V{.003f,-.198f,.215f},V{.519f,.012f,.006f},saffron);
 depart::metalwork::wear(g,P(.012f,.114f,.2146f),.572f,.0028f,14,781);
 // 双节拖架。每节一直搭在下一节上，回缩时电池箱底始终落在托盘里。
 tray.block(V{0,-.253f,0},V{.85f,.061f,.481f},nickel,.011f);
 tray.block(V{0,-.255f,.24f},V{.755f,.046f,.028f},anod,.008f);
 for(int j=-3;j<=3;j++)tray.box(P(.062f*j,-.254f,.256f)*RZ(-.39f),V{.028f,.031f,.007f},saffron);
 for(float sign:{-1.f,1.f}){
  tray.block(V{.385f*sign,-.296f,-.268f},V{.057f,.048f,.957f},tin,.007f);
  tray.block(V{.29f*sign,-.243f,.237f},V{.081f,.057f,.043f},black,.005f);
  bolt(tray,P(.29f*sign,-.242f,.26f));
  rail.block(V{.385f*sign,-.343f,-.249f},V{.073f,.052f,1.017f},anod,.009f);
  for(int i=0;i<8;i++)
    rail.disc(P(.423f*sign,-.331f,.193f-.114f*i)*RY(piF*.5f),.021f,.017f,tin,10);
 }
 catcher.block(V{0,.063f,0},V{.054f,.156f,.027f},anod,.007f);
 catcher.disc({},.037f,.041f,nickel,14,.003f);bolt(catcher,P(0,0,.024f),.014f);
 catcher.block(V{-.049f,.126f,-.008f},V{.146f,.042f,.041f},saffron,.008f);
 catcher.block(V{-.104f,.126f,-.021f},V{.023f,.05f,.033f},black,.004f);
 c.make("a42_cell",std::move(g));c.make("a42_tray",std::move(tray));c.make("a42_stop",std::move(catcher));c.make("a42_rail",std::move(rail));
}


inline void bay(Cast& c){
 Geo mark,seat,lights;
 // C193 沿用同一副压力壳。窄门里只有一副靠背，门槛下的梯盒改为绝缘行李滑架。
 for(float d:{-1.f,1.f}){
  seat.block(V{d*.2834f,1.627f,.979f},V{.085f,.035f,1.324f},anod,.006f);
  seat.block(V{d*.337f,1.672f,1.074f},V{.054f,.117f,.07f},carbon,.007f);
  seat.rod(V{d*.434f,1.612f,-.577f},V{d*.441f,2.894f,-.659f},.041f,nickel,10);
  for(int j=0;j<8;j++)seat.block(V{d*.513f,1.787f+.131f*j,-.586f},V{.109f,.092f,.119f},anod,.008f);
 }
 T f=typeplate();
 for(float s:{-1.f,1.f}){
  mark.box(f*P(.302f*s,0,-.06f),V{.039f,.269f,.179f},anod,.007f);
  for(float d:{-1.f,1.f})bolt(mark,f*P(.302f*s,d*.086f,.047f),.016f);
  lights.box(f*P(.238f*s,-.112f,.04f),V{.032f,.037f,.017f},lit(W,1.763f),.004f);
 }
 mark.box(f*P(0,0,-.005f),V{.624f,.313f,.066f},anod,.026f);
 mark.box(f*P(0,.047f,.031f),V{.533f,.182f,.018f},bone,.007f);
 mark.box(f*P(0,-.109f,.031f),V{.537f,.075f,.014f},black,.005f);
 depart::metalwork::wear(mark,f*P(0,.13f,.0403f),.417f,.0026f,11,113);
 c.make("a42_identifier",std::move(mark));c.make("a42_carriage",std::move(seat));
 c.make("a42_signal",std::move(lights));
}
// C193 滑门沿锥形壳体外侧的两条弧轨运动。原画 B、C 仅作端面结构与光色参照。
inline float pins(float t){return inout(ramp(232.276f,232.493f,t));}
inline float ignition(float t){return sm(232.465f,232.763f,t)*(1-sm(232.852f,233.384f,t));}
inline T skin(float a,float y,float extra){
 return capsule::radialAt(a,y,capsule::shellR(y)+extra)*RX(-.1392f);
}
inline void hatch(Cast& c){
 using capsule::shellR;
 Geo leaf,rail,shaft,bar,coil;
 Paint plate{rgb(0xbac4c1),.354f,.636f,0,43},dark{rgb(0x4b5353),.42f,.578f,0,43};
 // 以门中线为零角，一侧凹槽只占半宽。厚度、槽底及所有立面随门体移动。
 auto area=[&](Geo& g,float a,float b,float lo,float hi,float r,Paint p){
   capsule::cover(g,lo,hi,a,b,shellR(lo)+r,shellR(hi)+r,p,16,6);
 };
 auto bevel=[&](float a,float b,float r0,float r1,float y0,float y1,Paint m){
   leaf.patch([=](float u,float v){
     float h=mix(y0,y1,v);
     return capsule::radial(mix(a,b,u))*(capsule::shellR(h)+mix(r0,r1,u))+h*Y;
   },3,8,m);
 };
 constexpr float low=1.602f,high=3.001f,grooveLo=2.119f,grooveHi=2.639f;
 area(leaf,.001f,.294f,low,high,.034f,dark);
 area(leaf,.023f,.212f,low,high,.109f,plate);
 area(leaf,.004f,.023f,low,grooveLo,.109f,plate);
 area(leaf,.004f,.023f,grooveHi,high,.109f,plate);
 area(leaf,.001f,.019f,grooveLo,grooveHi,.068f,dark);
 bevel(.019f,.023f,.068f,.109f,grooveLo,grooveHi,nickel);
 bevel(.001f,.004f,.037f,.109f,low,grooveLo,anod);
 bevel(.001f,.004f,.037f,.109f,grooveHi,high,anod);
 bevel(.212f,.274f,.109f,.058f,low,high,dark);
 bevel(.274f,.294f,.058f,.034f,low,high,anod);
 for(float y:{grooveLo,grooveHi})leaf.box(skin(.011f,y,.082f),{.036f,.009f,.051f},nickel,.002f);
 leaf.box(skin(.002f,2.301f,.05f),{.007f,1.413f,.042f},black,.002f);
 for(float y:{low+.006f,high-.006f}){
   leaf.ring(up(V{0,y,0}),shellR(y)+.034f,shellR(y)+.11f,.011f,dark,19,.002f,-piF*.5f+.002f,.213f);
 }
 // 钢制上、下导轨，限位端和带凹槽的导轮。
 for(float y:{1.641f,2.958f}){
   float r=shellR(y)+.122f;
   rail.ring(up(V{0,y,0}),r-.069f,r+.014f,.052f,anod,54,.006f,-piF*.5f-.607f,1.214f);
   rail.ring(up(V{0,y,0}),r+.013f,r+.023f,.018f,tin,54,.003f,-piF*.5f-.607f,1.214f);
   for(float side:{-1.f,1.f}){
     T end=skin(.589f*side,y,.069f);
     rail.box(end,{.049f,.129f,.161f},dark,.008f);
     bolt(rail,end*P(0,0,.084f),.014f);
   }
   T shoe=skin(.162f,y,.157f);
   leaf.box(shoe,{.116f,.164f,.019f},dark,.011f);
   for(float d:{-1.f,1.f}){
     T roller=shoe*P(0,d*.053f,-.017f);
     leaf.disc(roller,.029f,.042f,nickel,22,.004f);
     leaf.disc(roller*P(0,0,.023f),.021f,.013f,tin,20,.002f);
     bolt(leaf,roller*P(0,0,.031f),.012f);
   }
 }
 // 双侧液压缸的耳座。两端中心与下方动态推杆共用位置。
 for(float a:{-.765f,.765f}){
   T foot=skin(a,2.344f,.051f);
   rail.box(foot,{.148f,.195f,.128f},dark,.015f);
   for(float dy:{-.071f,.071f}){
     rail.box(foot*P(0,dy,.083f),{.089f,.024f,.178f},nickel,.005f);
     bolt(rail,foot*P(0,dy,.177f),.01f);
   }
   rail.disc(up(capsule::radial(a)*(shellR(2.344f)+.198f)+Y*2.344f),.036f,.219f,tin,20,.005f);
 }
 T clevis=skin(.2f,2.344f,.131f);
 leaf.box(clevis,{.135f,.161f,.094f},dark,.016f);
 for(float dy:{-.059f,.059f}){
   leaf.box(clevis*P(0,dy,.052f),{.105f,.021f,.088f},tin,.004f);
   bolt(leaf,clevis*P(0,dy,.099f),.012f);
 }
 leaf.disc(up(capsule::radial(.2f)*(shellR(2.344f)+.198f)+Y*2.344f),.029f,.169f,nickel,22,.004f);
 // 活塞杆本体使用单位行程。缸套、油封、铰头保持真实长度。
 shaft.disc({},.021f,1,tin,20);
 Geo cylinder;
 cylinder.disc(P(0,0,.146f),.047f,.24f,anod,28,.008f);
 cylinder.disc(P(0,0,.143f),.048f,.166f,dark,28,.002f);
 for(float z:{.045f,.067f,.224f,.257f})cylinder.ring(P(0,0,z),.044f,.052f,.013f,nickel,24,.002f);
 cylinder.disc(P(0,0,.273f),.037f,.022f,black,24,.004f);
 cylinder.disc(P(0,0,.286f),.031f,.006f,copper,24);
 // 两只错向横闩在门缝压紧之后才伸出，分别插入对侧的承口。
 for(float y:{2.028f,2.729f}){
   T seat=skin(.061f,y,.116f);
   leaf.box(seat,{.118f,.111f,.021f},dark,.006f);
   leaf.box(seat*P(0,0,.031f),{.087f,.067f,.049f},nickel,.008f);
   for(float d:{-1.f,1.f})bolt(leaf,seat*P(0,d*.043f,.014f),.009f);
   leaf.disc(seat*P(0,0,.055f)*RY(piF*.5f),.034f,.108f,anod,18,.004f);
   for(float x:{-.049f,.049f})leaf.ring(seat*P(x,0,.055f)*RY(piF*.5f),.021f,.035f,.012f,tin,18,.002f);
 }
 bar.disc(RY(piF*.5f),.019f,.197f,tin,18,.003f);
 bar.disc(P(.087f,0,0)*RY(piF*.5f),.021f,.014f,copper,18,.002f);
 for(int j=0;j<6;j++)bar.ring(P(-.076f+.008f*j,0,0)*RY(piF*.5f),.018f,.02f,.003f,anod,18);
 // 舱口内侧两列控制盒与扶手，全部位于门扇行程之后。
 for(float d:{-1.f,1.f}){
   T rib=P(.39f*d,2.342f,1.22f)*RY(-.26f*d);
   rail.box(rib,{.126f,1.318f,.149f},dark,.018f);
   for(float h:{-.42f,-.244f,.331f,.502f}){
     T pad=rib*P(0,h,.083f);
     rail.box(pad,{.091f,.135f,.036f},anod,.009f);
     for(float i:{-.034f,.034f})for(float j:{-.052f,.052f})bolt(rail,pad*P(i,j,.022f),.005f);
   }
   for(float h:{-.063f,.103f}){
     T roller=rib*P(0,h,.116f);
     rail.disc(roller,.059f,.091f,black,28,.008f);
     rail.disc(roller*P(0,0,.051f),.045f,.035f,nickel,28,.005f);
     rail.disc(roller*P(0,0,.071f),.032f,.011f,dark,22,.003f);
   }
   for(float h:{2.408f,2.759f})rail.rod(V{.407f*d,h,.682f},V{.407f*d,h,.888f},.014f,nickel,12);
   rail.rod(V{.407f*d,2.408f,.682f},V{.407f*d,2.759f,.682f},.015f,tin,14);
 }
 coil.block(O,{.007f,1,.005f},lit(W,3.4f));
 c.make("a42_slide",std::move(leaf));c.make("a42_jamb",std::move(rail));
 c.make("a42_hydraulic",std::move(cylinder));c.make("a42_rod",std::move(shaft));
 c.make("a42_bolt",std::move(bar));c.make("a42_ignition",std::move(coil));
}
inline void sliding(Cast& c,float t){
 T f=cabin();
 c.show("a42_jamb",f);
 for(float d:{-1.f,1.f}){
   c.show("a42_slide",f*capsule::gate(d,gap(t)));
   float r=capsule::shellR(2.344f)+.198f;
   V a=capsule::radial(d*.765f)*r+Y*2.344f;
   V b=capsule::radial(d*(.2f+.281f*gap(t)))*r+Y*2.344f;
   c.show("a42_hydraulic",f*P(a)*face(b-a));
   c.show("a42_rod",f*between(a,b));
   float y=d<0?2.028f:2.729f;
   T boltAt=f*capsule::gate(d,gap(t))*skin(0,y,.17f);
   c.show("a42_bolt",boltAt*P(.144f-.145f*pins(t),0,0));
 }
}
inline void frame(Cast& c,float t){
 float on=live(t);
 // 共享壳体和舱内件，撤去本次 shell 调用附带的 C204 门窗，换用 C193 压力门。
 auto& oldDoor=c.all.at(c.names.at("d31_door")).inst;
 auto& oldPort=c.all.at(c.names.at("~d31_port")).inst;
 auto nDoor=oldDoor.size(),nPort=oldPort.size();
 capsule::shell(c,cabin(),gap(t),0,.491f,true);
 oldDoor.resize(nDoor);oldPort.resize(nPort);
 sliding(c,t);
 depart::straps(c,cabin()*RY(.091f)*P(-.422f,0,0),1,t);
 c.show("a42_identifier",cabin());c.show("a42_carriage",cabin());
 c.show("a42_signal",cabin(),cyanLight*(.07f+.927f*on),on);
 T b=cabin()*trunk(t);
 c.show("a42_cell",b);c.show("a42_tray",b);
 c.show("a42_rail",cabin()*P(0,1.897f,mix(1.644f,.925f,stow(t)))*S(.736f));
 for(float d:{-1.f,1.f})c.show("a42_stop",cabin()*latch(d,t));
}
inline void build(Cast& c){
 battery(c);bay(c);hatch(c);
 // 以关严后的舱门烘焙。frame 已含 cabin 尺度，显影时不能再次缩放。
 capsule::capture(c,"~a42_phase",[&](){frame(c,232.68f);});
}

inline void vehicle(Cast& c,float t){
 float q=jump(t),p=live(t);
 if(q<=0)frame(c,t);else capsule::ghost(c,{},"~a42_phase",q);
 // 导光槽沿真实门缝通电。启动时，光条和舱体共用同一相位偏移。
 float flash=ignition(t);
 if(flash>0){
   float drift=sinf(q*piF);
   T shell=P(.014f*drift*sinf(q*23.f),.014f*drift,0)*RY(.015f*drift)*cabin();
   float travel=sm(232.465f,232.781f,t);
   for(float d:{-1.f,1.f}){
     T seam=shell*skin(d*.003f,2.379f,.073f);
     c.show("a42_ignition",seam*S(1,.509f*travel+.001f,1),rgb(0xb3f5ff)*flash,1.22f*flash);
   }
 }
 if(t<232.221f){
  T b=cabin()*trunk(t);
  word(c,b*P(-.169f,.045f,.216f),U"C204",.247f,.104f);
  word(c,b*P(.146f,.046f,.216f),U"予備電源",.292f,.073f);
  word(c,b*seal(),U"まゆり・鈴羽 宛",.491f,.069f);
 }
 T f=cabin()*typeplate();
 if(q<.24f){
  word(c,f*P(0,.047f,.042f),U"C193",.431f,.166f);
  word(c,f*P(0,-.109f,.039f),U"ALTAIR",.338f,.069f,letter::Tube,.1f+p*.93f);
 }
}
inline void roof(Cast& c,float t){
 capsule::sky(c,1-jump(t));
}
inline depart::View orbit(float t){
 static constexpr depart::View keys[]={
  {228.79f,{.309f,2.238f,3.213f},{.003f,1.895f,2.316f},32.571f,-4.315f},
  {229.194f,{.133f,2.026f,3.148f},{.001f,1.888f,2.305f},32.243f,-2.13f},
  {229.445f,{.044f,1.971f,3.038f},{0,1.886f,2.168f},33.21f,-.524f},
  {229.866f,{-.057f,1.938f,2.616f},{.02f,1.891f,1.247f},36.441f,.944f},
  {230.245f,{-.079f,1.88f,2.417f},{.037f,1.82f,1.136f},35.73f,1.971f},
  {230.536f,{.407f,1.694f,2.76f},{.263f,1.553f,1.386f},40.747f,.693f},
  {230.994f,{1.16f,1.569f,3.384f},{.468f,1.331f,1.36f},37.87f,-1.83f}};
 // 先从封签抬头，再随舱门后退。机身消失后抬高视点，落在脚盘原先压住的屋面。
     static constexpr depart::View camera[]={
       {230.282f,{-.062f,1.939f,2.592f},{.031f,1.827f,1.146f},37.13f,.6f},
       {230.573f,{.112f,2.193f,2.384f},{-.017f,2.385f,.903f},39.09f,1.04f},
       {230.899f,{.018f,2.619f,2.21f},{.033f,2.633f,.574f},26.22f,-1.76f},
       {231.365f,{-.019f,2.599f,1.982f},{.043f,2.542f,.859f},25.6f,-1.126f},
       {231.823f,{.023f,2.593f,2.056f},{.039f,2.414f,.683f},30.23f,.84f},
       {232.228f,{.055f,2.464f,2.437f},{.016f,2.267f,1.378f},36.31f,2.08f},
       {232.679f,{.38f,2.31f,3.428f},{0.f,2.193f,1.458f},41.97f,2.431f},
       {233.542f,{.893f,2.111f,5.744f},{-.112f,1.892f,.034f},49.16f,-.978f},
       {234.271f,{.739f,2.768f,6.276f},{-.084f,1.162f,.121f},44.411f,-.491f},
       {235.49f,{.233f,3.634f,6.263f},{-.026f,.655f,.211f},41.553f,-.097f},
       {238.097f,{.09f,3.926f,6.196f},{0,.568f,.231f},41.314f,0}};
 auto v=depart::dolly(camera,t);
 if(t>=230.541f)return v;
 auto b=depart::dolly(keys,t);
 float f=inout(ramp(230.235f,230.541f,t));
 return {t,mix(b.eye,v.eye,f),mix(b.look,v.look,f),mix(b.fov,v.fov,f),mix(b.bank,v.bank,f)};
}
inline void play(Cast& c,Stage& s,float t,Music m){
 float q=jump(t),u=sm(230.583f,231.847f,t);
 auto v=orbit(t);
 // 贴着门槛横移。左边门梁比远处的肩先移动，视线只经过画心一次。
 float reach=sm(230.563f,231.593f,t),finish=sm(231.612f,232.258f,t);
 float blade=reach*(1.f-finish);
 v.eye+=V{-.132f,.033f,.018f}*blade;v.look+=V{.025f,.012f,-.022f}*blade;
 roof(c,t);vehicle(c,t);
 capsule::sunlight(s,t,gap(t),q);
 s.point(0,mix(V{-.391f,2.414f,2.95f},s.lamp[0],u),mix(sodium*2.993f,s.radiance[0],u),mix(.718f,s.lr[0],u));
 s.point(1,mix(V{.796f,1.351f,2.246f},s.lamp[1],u),mix(rgb(0x9cc6df)*1.327f,s.radiance[1],u),mix(.879f,s.lr[1],u));
 s.aimShadow=mix(V{0,1.844f,1.732f},s.aimShadow,u);s.span=mix(3.018f,s.span,u);
 // 冷光由凹槽向上掠过金属肩，延续到原有舱体衍射。关门前保持环境光。
 float flash=ignition(t);
 if(flash>0){
   V rim=V{-.264f,mix(2.029f,3.247f,sm(232.468f,233.127f,t)),2.43f};
   s.point(1,mix(s.lamp[1],rim,flash),mix(s.radiance[1],rgb(0xbfeaff)*8.3f,flash),mix(s.lr[1],1.135f,flash));
   s.point(2,mix(s.lamp[2],V{.17f,2.36f,1.928f},flash),mix(s.radiance[2],rgb(0xcafbff)*5.41f,flash),mix(s.lr[2],.568f,flash));
 }
 float iris=mix(.0021f,.00164f,sm(230.19f,230.35f,t));
 // 焦平面由关上的舱门回到空屋面，栏杆后的城区仍有可辨轮廓。
 float settle=sm(233.542f,235.49f,t);
 float focus=dot(unit(v.look-v.eye),mix(v.look,V{0,0,.26f},settle)-v.eye);
 s.cam(v.eye,v.look,v.fov,v.bank,iris+.0014f*settle,focus);
}
}
