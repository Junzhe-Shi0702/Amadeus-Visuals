#pragma once
#include "departure.hpp"
#include "years.hpp"
#include "cels.hpp"

// 固定在 2036 这一跨的照片。它不会跟随年轮向下一跨移动。
// Outside、Vanish 和 Years 三段调用同一个函数，机位始终在年轨现场。
namespace chronicle {
constexpr float paperW=2.216f,paperH=paperW*9/16,roll=.017f;
constexpr float withdraw=176.592f,readout=yearrun::first;
inline T station(){return yearrun::carriage(yearrun::first);}
inline T print(){return station()*P(-.214f,-.239f,.491f)*RZ(roll);}
inline float distance(){return .928f*.5f*paperH/tanf(35.516f*deg*.5f);}
inline float lensScale(){return distance()/16.68f;}
// 把 E7 原摄影机变换到照片的取景面，前景保持曲面和实物透视。
inline T projection(){
 Stage s;capsule::reference(s);
 T a=face(s.eye-s.look);
 T b{V{a.x.x,a.y.x,a.z.x},V{a.x.y,a.y.y,a.z.y},V{a.x.z,a.y.z,a.z.z}};
 return print()*P(0,0,distance())*S(lensScale())*b*P(-s.eye);
}
#include "chronicle_roof.inc"
inline void build(Cast& c){
 if(!c.names.contains("~cel#BG11E7"))cel::build(c);
 e7::build(c);
 Geo g,rack,shadow;
 using namespace yearrun;
 float w=paperW*.5f,h=paperH*.5f;
 g.block({0,0,-.061f},{paperW+.238f,paperH+.219f,.088f},graphite,.019f);
 g.block({0,0,-.016f},{paperW+.154f,paperH+.149f,.021f},horn.shade(.798f),.009f);
 g.block({0,0,-.005f},{paperW+.009f,paperH+.011f,.007f},tar,.003f);
 for(float side:{-1.f,1.f}){
  g.block({side*(w+.097f),0,-.003f},{.043f,paperH+.207f,.049f},bronze,.006f);
  g.block({0,side*(h+.091f),-.011f},{paperW+.166f,.038f,.033f},steelBlue,.005f);
  for(float q:{-1.f,1.f}){
   T f=P(side*(w+.033f),q*(h+.065f),0)*S(-side,-q,1);
   g.extrude({{-.041f,-.031f},{.031f,-.031f},{.153f,.075f},{.08f,.075f}},f,.011f,yearrun::brass);
   g.extrude({{-.023f,-.024f},{.016f,-.024f},{.118f,.061f},{.079f,.061f}},f*P(0,0,.006f),.003f,bronze);
   capsule::fasten(g,f*P(0,-.011f,.009f),.017f,metal);
   g.box(f*P(.223f,-.027f,.001f),V{.123f,.004f,.003f},yearrun::tan);
  }
  // 承力柱往下落到轨道横梁，照片背面与年轮下护罩之间留有间隙。
  T leg=P(-.214f+.787f*side,-1.673f,.314f);
  rack.box(leg,V{.119f,2.844f,.117f},ink,.014f);
  rack.box(leg*P(0,-.341f,.058f),V{.029f,1.879f,.012f},yearrun::brass,.003f);
  rack.box(leg*P(0,-1.39f,-.091f),V{.295f,.116f,.339f},steelBlue,.015f);
  rack.box(leg*P(0,.947f,.074f),V{.382f,.085f,.098f},bronze,.012f);
  for(float y:{-1.343f,.642f,.84f})capsule::fasten(rack,leg*P(0,y,.061f),.034f);
 }
 for(int j=0;j<26;j++)g.box(P(-.779f+j*.062f,-h-.046f,-.004f),V{.004f,j%5?.014f:.023f,.003f},yearrun::tan);
 c.make("ch38_holder",std::move(g));c.make("ch38_rack",std::move(rack));
 // 由支脚接地点和太阳方向确定半影；这层与四只脚盘共同压在屋面上。
 shadow.patch([](float u,float v){
  float a=tau*u,r=.003f+.997f*v;
  return capsule::axis().pt({1.173f+4.39f*r*cosf(a),.005f,.324f+2.408f*r*sinf(a)});
 },72,10,Paint{W,.83f,.01f,0,43});
 c.make("~ch38_contact",std::move(shadow));
}

inline void play(Cast& c,Stage& s,float t,Music m){
 // 主时间线在入场前可先取外景对位；预卷与正式曝光使用完全相同的布景。
 Stage years;yearrun::play(c,years,t,m);
 // 第一节支架越过摄影机之后，布景原位留在镜后。轨道末端回到原先的世界线。
 if(t>=yearrun::last){s=years;return;}
 T paper=print(),root=station();
 c.show("ch38_holder",paper);c.show("ch38_rack",root);
 float u=inout(ramp(withdraw,readout,t)),loss=depart::phase(t);
 e7::set(c,paper,projection(),t,u,loss);
 // 第一记落齿只廓清焦点，不让相机在一帧中从静止跳到年轮车速。
 if(t<readout+.036f) {
  float recoil=.017f*yearrun::jolt(t)*(1.f-sm(yearrun::strikes[0],readout+.036f,t));
  years.eye-=V{recoil,-recoil,0};
 }
 if(t<readout) {
  auto a=yearrun::camera(readout),b=yearrun::camera(readout+.001f);
  float k=(t-readout)*sm(readout-.231f,readout,t)/.001f;
  years.eye+=(b.eye-a.eye)*k;years.look+=(b.aim-a.aim)*k;
  years.fov+=(b.focal-a.focal)*k;years.bank+=deg*(b.bank-a.bank)*k;
 }
 if(t>=readout){s=years;return;}
 T photo=projection();
 if(loss<1.f){
  c.show("~ch38_contact",photo,W,1,1-loss,0,0,434);
  if(loss<=0.f)depart::assemble(c,photo,t,depart::opening(t),depart::steps(t),.121f);
  else capsule::ghost(c,photo,"d31_phase",loss);
 }
 capsule::sunlight(s,t,depart::opening(t),loss);
 float z=sm(171.82f,173.37f,t)*(1-sm(174.718f,175.815f,t));
 s.point(2,V{.065f,2.354f,1.423f},capsule::blue*(.131f+z*5.317f+sq(sinf(loss*piF))*6.311f),1.461f);
 s.sun=unit(mix(unit(photo.v(s.sun)),years.sun,u));
 s.aimShadow=mix(photo.pt(s.aimShadow),years.aimShadow,u);
 s.span=mix(s.span*lensScale(),years.span,u);
 for(int j=0;j<3;j++){
  s.lamp[j]=mix(photo.pt(s.lamp[j]),years.lamp[j],u);
  s.radiance[j]=mix(s.radiance[j],years.radiance[j],u);
  s.lr[j]=mix(s.lr[j]*lensScale(),years.lr[j],u);
 }
 s.key=mix(s.key,years.key,u);s.keyPower=mix(s.keyPower,years.keyPower,u);
 s.fog=mix(s.fog,years.fog,u);s.sky=mix(s.sky,years.sky,u);
 s.horizon=mix(s.horizon,years.horizon,u);s.accent=mix(s.accent,years.accent,u);
 s.depth=mix(.0124f/lensScale(),years.depth,u);
 s.env=mix(s.env,years.env,u);s.streak=mix(s.streak,years.streak,u);
 s.exposed=mix(.939f,years.exposed,u);s.grain=mix(1.116f,years.grain,u);
 s.brilliance=mix(.991f,years.brilliance,u);s.contrast=mix(1.019f,years.contrast,u);
 s.bloom=mix(.113f+.067f*sq(sinf(piF*loss)),years.bloom,u);
 s.shafts=mix(.08f,years.shafts,u);s.halo=mix(.46f,years.halo,u);
 s.vignette=mix(.32f,years.vignette,u);
 s.skyMode=years.skyMode;
 // 撤离门口时最后靠近一次锁槽。空出屋面后向后上方抬头，绕过照片顶边，正对第一行年字。
 float press=inout(ramp(169.57f,171.639f,t))*(1-inout(ramp(171.728f,173.771f,t)));
 float drift=sm(171.173f,173.432f,t)*(1-sm(174.737f,176.401f,t));
 float settle=sm(172.932f,175.214f,t)*(1-sm(175.214f,176.433f,t));
 float w=sinf(piF*u);w=w*w;
 V eye=paper.pt(V{.211f*press-.081f*drift+.047f*settle,.091f*press+.061f*drift,distance()-.349f*press-.068f*drift});
 V aim=paper.pt(V{.072f*press-.033f*drift,.092f*press+.019f*drift,0});
 V to=mix(eye,years.eye,u)+V{-.264f,-.092f,.137f}*w;
 V at=mix(aim,years.look,u)+V{-.063f,-.184f,.05f}*w;
 float fov=mix(35.516f-1.76f*press,years.fov,u);
 float bank=mix(roll/deg-1.634f*press+.621f*drift-.382f*settle,years.bank/deg,u)-3.081f*w;
 float focus=mix(len(to-at)*(1-.437f*(1-loss)),len(to-at),u);
 s.cam(to,at,fov,bank,mix(.00046f,years.aperture,u),focus);
}
}
