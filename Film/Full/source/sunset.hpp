#pragma once
#include "departure.hpp"
#include "rail.hpp"
#include "travel.hpp"

// 从行程票回撤，沿屋顶边缘向站台下降；车窗和列车出口沿用既有计时。
// 列车越过圆门时，眼点向右前方转至舷梯旁的录像监视器，再从机旁跨到梯子上。
namespace sunset {
constexpr float westAngle=piF*.5f-.465f,eastAngle=-piF*.5f;
constexpr float onRoof=143.21f,clock=146.358f,platform=146.608f;
constexpr float lastRail=156.491f,stairs=159.926f,aboard=160.3f;
constexpr float tvWidth=1.016f,tvHeight=tvWidth*9.f/16.f;
inline T west(){return P(4.167f,11.856f,19.486f)*RY(westAngle);}
inline T east(){return P(118.574f,1.347f,9.684f)*RY(eastAngle);}
inline T viewer(){return P(-1.103f,1.262f,3.528f)*RY(-.549f)*RX(-.063f);}
inline T plate(){return viewer()*P(0,0,.012f);}
inline void build(Cast& c){
 using namespace capsule;
 Geo tv;
 // 便携监视器靠在折叠脚上，软线绕到底座，收口与显示面保持足够间隙。
 T f=viewer();
 tv.box(f*P(0,-.021f,-.064f),V{1.123f,.703f,.124f},carbon,.018f);
 tv.box(f*P(0,0,-.008f),V{1.071f,.619f,.026f},lipMetal,.011f);
 tv.box(f*P(0,0,.003f),V{1.04f,.599f,.011f},graphite,.005f);
 for(float sign:{-1.f,1.f}){
  T side=f*P(sign*.545f,-.014f,-.015f);
  tv.box(side,V{.031f,.673f,.049f},watertight,.005f);
  for(float h:{-.287f,.298f})fasten(tv,side*P(0,h,.026f),.0086f);
  tv.disc(side*P(sign*.022f,0,-.038f)*RY(piF*.5f),.067f,.049f,graphite,19);
 }
 T key=f*P(0,-.336f,-.001f);
 for(int i=0;i<7;i++)tv.box(key*P(.046f*i-.141f,0,0),V{.037f,.021f,.006f},watertight,.002f);
 for(int i=0;i<25;i++)tv.box(key*P(-.501f+.011f*i,0,0),V{.004f,.022f,.004f},graphite,.001f);
 tv.disc(key*P(.467f,0,.002f),.018f,.008f,capsule::brass,16);
 tv.disc(key*P(.414f,0,.002f),.007f,.007f,lit(rgb(0xffbc58),1.4f),12);
 tv.box(f*P(0,.347f,-.065f),V{.396f,.023f,.041f},graphite,.008f);
 for(float x:{-.18f,.18f})tv.box(f*P(x,.31f,-.065f),V{.027f,.067f,.041f},lipMetal,.005f);
 V rod=f.pt({0,-.061f,-.206f});
 tv.line(f.pt({0,-.061f,-.099f}),rod,.173f,.156f,watertight);
 tv.rod(rod,V{rod.x,.213f,rod.z},.023f,lipMetal,16);
 tv.rod(V{rod.x,.674f,rod.z},V{rod.x,.122f,rod.z},.029f,carbon,16);
 for(int j=0;j<3;j++){
  float a=j*tau/3+.471f;
  V pad=V{rod.x,.014f,rod.z}+spin(a)*.446f;
  tv.rod(V{rod.x,.631f,rod.z},pad,.018f,watertight,13);
  tv.rod(V{rod.x,.191f,rod.z},mix(V{rod.x,.631f,rod.z},pad,.744f),.009f,lipMetal,8);
  tv.disc(P(pad)*RX(piF*.5f),.041f,.028f,graphite,11);
 }
 tv.curve([=](float u){
  return mix(f.pt({-.322f,-.291f,-.127f}),V{rod.x,.175f,rod.z},u)+V{-.042f*sinf(3*piF*u),-.088f*sinf(piF*u),-.164f*sinf(2*piF*u)};
 },.0054f,graphite,48,6);
 c.make("ss31_monitor",std::move(tv));
 // 东侧天台按高架实际宽度收边，既有地砖、夕照材质和近处支脚坐标都不改变。
 Geo terrace,westWing,cap;
 auto crop=[&](const string& key,Geo& out,auto accept){
   auto& src=c.all.at(c.names.at(key)).geo;
   for(int j=0;j<src.idx.size();j+=3){
    auto a=src.v[src.idx[j]],b=src.v[src.idx[j+1]],d=src.v[src.idx[j+2]];
    if(!accept((a.p.xyz+b.p.xyz+d.p.xyz)/3.f))continue;
    auto k=out.v.size();out.v.push_back(a);out.v.push_back(b);out.v.push_back(d);out.tri(k,k+1,k+2);
   }
 };
 // 沿楼沿切齐地砖和网格，不用三角形重心估计轮廓。西端原接缝正好落在檐口。
 const auto& pad=c.all.at(c.names.at("d31_roof")).geo;
 auto cut=[](vector<Vertex> polygon,V normal,float d){
  vector<Vertex> next;
  if(polygon.empty())return next;
  Vertex a=polygon.back();float u=dot(a.p.xyz,normal)-d;
  for(auto b:polygon){
   float v=dot(b.p.xyz,normal)-d;
   if((u<0)!=(v<0)){
    float q=u/(u-v);
    Vertex w{mix(a.p,b.p,q),mix(a.n,b.n,q),mix(a.c,b.c,q),mix(a.m,b.m,q)};
    next.push_back(w);
   }
   if(v>=0)next.push_back(b);
   a=b;u=v;
  }
  return next;
 };
 for(int j=0;j<pad.idx.size();j+=3){
  vector<Vertex> p{pad.v[pad.idx[j]],pad.v[pad.idx[j+1]],pad.v[pad.idx[j+2]]};
  if(std::max({p[0].p.y,p[1].p.y,p[2].p.y})<-.107f)continue;
  p=cut(std::move(p),X,-5.703f);p=cut(std::move(p),-Z,-5.213f);
  if(p.size()<3)continue;
  auto n=terrace.v.size();terrace.v.insert(terrace.v.end(),p.begin(),p.end());
  for(int k=2;k<p.size();k++)terrace.tri(n,n+k-1,n+k);
 }
 crop("d31_skyline",westWing,[](V p){return p.x< -5.f&&p.z>-14.f;});
 terrace.block({3.114f,-5.334f,-2.90f},{17.628f,10.562f,16.224f},carbon,.009f);
 for(int j=-10;j<=5;j++){
  T face=P(-5.67f,-.198f,j*.992f-.284f);
  terrace.box(face*P(0,-1.21f,0),V{.194f,2.629f,.943f},watertight,.01f);
  terrace.box(face*P(-.101f,-.043f,0),V{.032f,.116f,.932f},lipMetal);
  for(int w=0;w<3;w++){
   T bay=face*P(-.123f,-1.783f-3.263f*w,0)*RY(-piF*.5f);
   terrace.box(bay,V{.93f,2.246f,.064f},graphite);
   terrace.box(bay*P(0,0,.041f),V{.817f,2.084f,.024f},skyline::steel.shade(.31f+.269f*rnd(357+j*4+w)));
   terrace.box(bay*P(0,.588f,.074f),V{.886f,.036f,.04f},carbon);
  }
 }
 terrace.block({3.12f,-.136f,5.194f},{17.645f,.236f,.127f},watertight);
 for(int i=0;i<18;i++)terrace.block({-5.243f+i*.987f,-1.748f,5.204f},{.932f,2.881f,.121f},carbon.shade(.661f+.28f*rnd(i+776)));
 // 站钟正上的屋檐。接缝、滴水边和灯线在快速俯冲时给出屋面尺度。
 for(int i=0;i<38;i++){
  float x=-20.23f+.541f*i;
  cap.block({x,4.613f,4.313f},{.538f,.035f,4.624f},railpass::kit::old.shade(.644f+.17f*rnd(31*i+116)));
  cap.block({x-.258f,4.645f,4.313f},{.023f,.037f,4.608f},railpass::kit::rim,.004f);
  for(int k=0;k<4;k++)cap.block({x-.19f,4.638f,2.134f+1.436f*k},{.023f,.014f,.024f},carbon);
 }
 for(float z:{2.022f,6.601f})cap.block({-10.116f,4.644f,z},{20.78f,.087f,.077f},lipMetal,.012f);
 cap.block({.262f,4.577f,4.318f},{.073f,.135f,4.709f},lipMetal,.008f);
 cap.block({.301f,4.569f,4.318f},{.016f,.023f,4.606f},railpass::kit::hot);
 c.make("ss37_eaves",std::move(cap));
 c.make("ss31_east",std::move(terrace));c.make("ss31_west",std::move(westWing));
}
inline void timetable(Cast& c,float t){
 letter::put(c,depart::dateInk(),U"到着日",letter::Paper,.184f);
 if(t>140.237f)letter::put(c,depart::ticketInk(t),U"片道",letter::Paper,.184f);
}
inline void trim(Cast& c,const travel::Set& section,const string& key){
 int id=c.names.at(key);c.all[id].inst.resize(section.count[id]);
}
// 摄影机与现场使用同一刚性变换。出入站时将原片的屋顶坐标和高架坐标对齐。
inline T coordinates(T site,float angle,float w){
 if(w<=0)return T{};
 T inverse=travel::inverse(skyline::viaduct()*site);
 float a=angle+atanf(.30f);
 return P(inverse.p*w)*RY(-a*w);
}
inline depart::View railEye(float t){
 auto k=railpass::view(t);T lead=P(railpass::front(t),0,0);
 return {t,lead.pt(k.eye),lead.pt(k.aim),k.fov,k.bank};
}
inline depart::View place(T f,depart::View v){
 v.eye=f.pt(v.eye);v.look=f.pt(v.look);return v;
}
inline depart::View descent(float t){
 static const depart::View steps[]={
  place(west(),depart::ticketRide(144.647f)),
  place(west(),depart::ticketRide(144.987f)),
  {145.305f,{11.887f,14.251f,23.872f},{4.629f,13.77f,18.672f},45.23f,-3.18f},
  {145.576f,{12.379f,16.236f,17.604f},{4.28f,12.706f,10.737f},53.16f,-7.23f},
  {145.817f,{9.027f,15.487f,7.041f},{-1.172f,4.3f,3.635f},59.8f,-8.26f},
  {145.968f,{5.861f,10.173f,3.416f},{-2.311f,2.915f,3.68f},54.65f,-5.178f},
  {146.183f,{1.583f,3.874f,2.267f},{-3.918f,2.685f,3.132f},40.17f,2.86f},
  railEye(clock),railEye(146.608f),railEye(146.78f)};
 return depart::dolly(steps,t);
}

inline void toStation(Cast& c,Stage& s,float t,Music m){
 if(t<onRoof){depart::play(c,s,t,m);timetable(c,t);return;}
 T road=skyline::viaduct();travel::Set both(c);
 Stage r,d;railpass::play(c,r,t,m);
 c.show("ss37_eaves",road);
 // 西站实际一排楼顶上的设备挪走，给机身及其斜支脚留净空。
 T ir=travel::inverse(road);
 for(auto& ob:c.all)if(ob.name.starts_with("city9_")&&ob.name!="city9_row_13"){
  std::erase_if(ob.inst,[&](const Item& i){
   V a=ir.pt(i.p.xyz);
   return a.x>-4.f&&a.x<13.f&&a.y>10.f&&a.z>16.f&&a.z<33.f;
  });
 }
 travel::Set roof(c);
 depart::play(c,d,std::min(t,146.45f),m);timetable(c,t);
 // 铁网离开视野前，收住梯脚的最后一段行程。
 if(t>144.369f&&t<145.714f)for(int j=0;j<3;j++){
  string key="d31_stair"+std::to_string(j);
  float h=depart::steps(t+.344f*sm(144.369f,145.293f,t));
  trim(c,roof,key);if(h>.001f)c.show(key,capsule::stairs(j,h));
 }
 trim(c,roof,"d31_skyline");c.show("ss31_west",capsule::axis());
 roof.pose(d,road*west());
 s=travel::track(d,r,ramp(145.074f,146.423f,t),O);
 auto at=place(road,descent(t));
 float u=sm(144.97f,145.18f,t),b=sm(146.332f,146.559f,t);
 auto blend=[&](auto a,auto h,auto z){return mix(mix(a,h,u),z,b);};
 V eye=blend(d.eye,at.eye,r.eye),aim=blend(d.look,at.look,r.look);
 float focus=mix(len(eye-aim),r.focus>0?r.focus:len(r.look-r.eye),sm(146.121f,146.34f,t));
 s.cam(eye,aim,blend(d.fov,at.fov,r.fov),blend(d.bank/deg,at.bank,r.bank/deg),mix(d.aperture,r.aperture,sm(145.99f,146.45f,t)),focus);
 s.aimShadow=mix(mix(d.aimShadow,aim,u),r.aimShadow,b);
 s.span=mix(mix(d.span,18.41f,sm(145.06f,145.56f,t)),r.span,sm(145.822f,146.325f,t));
 both.pose(s,coordinates(west(),westAngle,1-inout(ramp(144.511f,146.46f,t))));
}
inline depart::View film(float t,V eye,V aim,float angle,float bank){
 return place(east()*plate(),depart::View{t,eye,aim,angle,bank});
}
inline depart::View arrival(float t){
 static const depart::View movement[]={
  railEye(156.151f),railEye(lastRail),railEye(156.761f),
  {156.957f,{108.983f,2.436f,2.039f},{115.997f,2.863f,3.428f},45.038f,1.27f},
  {157.119f,{111.713f,2.684f,3.263f},{115.838f,2.615f,7.241f},46.965f,3.546f},
  {157.303f,{113.778f,2.696f,6.927f},{115.021f,2.544f,8.521f},45.349f,2.67f},
  film(157.493f,V{-.049f,-.017f,.722f},V{-.038f,-.011f,0},42.27f,1.186f),
  film(157.864f,V{-.077f,-.047f,.614f},V{-.074f,-.006f,0},40.87f,.176f),
  film(158.346f,V{-.019f,.014f,.647f},V{-.031f,.008f,0},42.179f,-1.178f),
  film(158.88f,V{.051f,.064f,.608f},V{.021f,.039f,0},41.572f,-1.367f),
  film(159.171f,V{.024f,.057f,.619f},V{.029f,.027f,0},42.328f,-.579f),
  film(159.415f,V{.133f,.067f,.955f},V{.184f,-.042f,0},45.932f,1.85f),
  place(east(),{159.682f,{-.52f,1.442f,4.178f},{-.246f,.888f,2.855f},51.83f,2.96f}),
  place(east(),{159.872f,{-.057f,1.482f,3.598f},{-.087f,.621f,2.357f},53.416f,2.267f}),
  place(east(),depart::approach(160.176f)),place(east(),depart::approach(160.374f))};
 return depart::dolly(movement,t);
}
inline void toRoof(Cast& c,Stage& s,float t,Music m){
 T road=skyline::viaduct();
 travel::Set all(c);
 Stage r,d;railpass::play(c,r,t,m);
 T inverse=travel::inverse(road);
 auto& lot=c.all.at(c.names.at("sk09_fringe4")).inst;
 std::erase_if(lot,[&](const Item& i){
   V p=inverse.pt(i.p.xyz);return p.x>118&&p.x<137&&p.z>10&&p.z<27;
 });
 travel::Set roof(c);
 depart::play(c,d,std::max(t,156.37f),m);
 trim(c,roof,"d31_roof");
 c.show("ss31_east",{},W,1,1,0,0,433);
 c.show("ss31_monitor");cel::put(c,plate(),tvWidth,tvHeight,"SG0_EV074A",1.074f,4);
 roof.pose(d,road*east());
 float shield=sm(156.284f,156.938f,t);
 r.exposed*=1-.194f*shield;r.impact*=1-.831f*shield;
 r.halo*=1-.381f*shield;r.shafts*=1-.392f*shield;
 r.fog=mix(r.fog,rgb(0xb06a42),.526f*shield);
 if(t<lastRail){s=r;return;}
 float u=sm(lastRail,156.821f,t),b=sm(stairs,aboard,t);
 s=travel::track(r,d,ramp(156.726f,157.591f,t),O);
 float read=sm(157.21f,157.564f,t)*(1-sm(159.287f,159.823f,t));
 s.exposed=mix(s.exposed,.947f,read);s.bloom=mix(s.bloom,.061f,read);s.streak=mix(s.streak,.061f,read);
 auto at=place(road,arrival(t));
 auto blend=[&](auto a,auto h,auto z){return mix(mix(a,h,u),z,b);};
 V eye=blend(r.eye,at.eye,d.eye),aim=blend(r.look,at.look,d.look);
 float focus=dot((road*east()*plate()).p-eye,unit(aim-eye));
 s.cam(eye,aim,blend(r.fov,at.fov,d.fov),blend(r.bank/deg,at.bank,d.bank/deg),
       blend(r.aperture,.0011f,d.aperture),mix(len(eye-aim),focus,read));
 s.aimShadow=mix(mix(r.aimShadow,aim,u),d.aimShadow,sm(159.52f,160.12f,t));
 s.span=mix(s.span,3.625f,read);
 all.pose(s,coordinates(east(),eastAngle,inout(ramp(156.547f,158.263f,t))));
}
inline void play(Cast& c,Stage& s,float t,Music m){
 if(t<platform)toStation(c,s,t,m);
 else if(t<153.15f)railpass::play(c,s,t,m);
 else if(t<aboard)toRoof(c,s,t,m);
 else depart::play(c,s,t,m);
}
} // namespace sunset
