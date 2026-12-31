#pragma once
#include "letterpress.hpp"
#include "../../source/film.hpp"
#include "livecall.hpp"
#include "rain.hpp"
namespace shelter {
constexpr float glassZ=livecall::faceZ+.0065f;
static_assert(glassZ-.2025f<.000001f&&.2025f-glassZ<.000001f);
constexpr float change=42.773f,commit=44.933f;
constexpr float strokes[]={42.957f,43.324f,43.822f,44.384f};
constexpr float erasures[]={42.073f,42.203f,42.325f,42.445f,42.562f,42.687f};
inline float pulse(float t,float hit,float attack,float release){
 return sm(hit-attack,hit,t)*(1-sm(hit+.022f,hit+release,t));
}
inline float send(float t){
 float arrive=sm(39.933f,40.577f,t);
 float hesitate=.058f*pulse(t,41.28f,.38f,.294f)+.014f*sinf((t-40.59f)*14.17f)*art::pulse(t,40.60f,41.55f,.139f);
 return sat(arrive-hesitate)*(1-sm(41.486f,41.982f,t));
}
inline float touch(float t){
 return sm(41.642f,42.083f,t)*(1-sm(42.662f,42.813f,t));
}
inline int written(float t){
 int n=0;
 for(float hit:strokes)if(t>=hit)n++;
 return n;
}
inline float tap(float t){
 float press=0;
 for(float hit:strokes)press+=pulse(t,hit,.116f,.131f);
 return press;
}
inline T grid(T ph){
 return ph*P(0,livecall::y0,livecall::faceZ);
}
inline void editor(Cast& c){
 Geo panel,key,bar,cursor;
 Paint paper{rgb(0xb3c6c5),.35f,.11f,.55f,Plain},green{rgb(0x233f46),.451f,.05f,.14f},
      line{rgb(0x648588),.33f,.11f,.23f},entry{rgb(0xe3e4ce),.52f,.06f,.43f};
 panel.block({0,0,.0008f},{2.49f,4.131f,.00137f},paper);
 for(float y:{-1.772f,1.768f})panel.block({0,y,.0018f},{2.49f,.513f,.00052f},green);
 for(float y:{.947f,.391f,-1.47f})panel.block({0,y,.0021f},{2.489f,.011f,.00082f},line);
 panel.block({0,-.12f,.0021f},{2.317f,.763f,.00083f},entry);
 c.make("em28_editor",std::move(panel));
 key.block({0,0,.003f},{1.f,1.f,.00083f},Paint{W,.392f,.061f,.149f,Plain});
 c.make("em28_key",std::move(key));
 bar.block({0,-1.32f,.0024f},{2.49f,1.431f,.00062f},green);
 c.make("em28_kbd",std::move(bar));
 cursor.block(O,{.011f,.217f,.00073f},lit(rgb(0xe46336),1.3f));
 c.make("em28_cursor",std::move(cursor));
}
inline void words(Cast& c,T f,float t){
 c.show("em28_editor",f);
 auto text=[&](float x,float y,float width,const letter::U& word,int style=letter::Paper,float h=.204f){
  letter::put(c,f*P(x,y,.0051f)*S(width),word,style,h);
 };
 auto key=[&](float x,float y,float w,float h,V color){
  c.show("em28_key",f*P(x,y,0)*S(w,h,1),color);
 };
 text(-.68f,1.722f,.7f,U"下書き",letter::Milk,.282f);
 text(.65f,1.72f,.769f,U"Amadeus",letter::Tube,.164f);
 text(-.744f,1.22f,.56f,U"宛先",letter::Paper,.274f);
 text(.37f,1.225f,1.196f,U"牧瀬 紅莉栖");
 text(-.579f,.665f,.886f,U"泣いてる？",letter::Paper,.209f);
 const V dark=rgb(0x233f46),pale=rgb(0x9caaa6);
 if(t<change||t>=commit){
  key(0,-.87f,2.489f,.011f,rgb(0x648588));
  // 光标停在送信键上，停留后退回输入区，不触发发送。
  float linger=send(t);
  if(linger>.001f){
    for(float sign:{-1.f,1.f}){
      key(.791f+.342f*sign,-1.166f,.027f,.414f,mix(pale,rgb(0xeeb651),linger));
      key(.791f,-1.166f+.197f*sign,.674f,.026f,mix(pale,rgb(0xeeb651),linger));
    }
  }
  key(.791f,-1.166f,.647f,.371f,mix(dark,rgb(0x3a655e),linger));
  key(-.70f,-1.166f,.748f,.371f,mix(pale,rgb(0x739896),sm(.934f,.999f,touch(t))));
  text(.783f,-1.159f,.48f,U"送信",letter::Milk,.31f);
  text(-.706f,-1.161f,.489f,U"消去",letter::Paper,.31f);
 }else{
  // 候选栏逐次变更，选中的词先变色再写入草稿。
  c.show("em28_kbd",f);
  const char32_t* labels[4][3]={{U"雨",U"あめ",U"アメ"},{U"の",U"は",U"が"},
    {U"音",U"おと",U"音声"},{U"だよ",U"です",U"かな"}};
  int n=std::min(3,written(t-.084f));
  for(int i=0;i<3;i++){
   float x=.812f*(i-1);
   key(x,-.758f,.803f,.283f,i?pale:mix(rgb(0xe5e3d3),rgb(0xe3b975),tap(t)));
   text(x,-.756f,.559f,labels[n][i],letter::Paper,.264f);
  }
  const char32_t* rows[]={U"QWERTYUIOP",U"ASDFGHJKL",U"ZXCVBNM"};
  for(int r=0;r<3;r++){
   letter::U row=rows[r];float y=-1.082f-.292f*r;
   for(int k=0;k<int(row.size());k++){
    float x=.246f*(k-.5f*(row.size()-1));
    key(x,y,.226f,.257f,rgb(0xafc0be));text(x,y,.189f,letter::U(1,row[k]),letter::Paper,.65f);
   }
  }
  key(0,-1.927f,1.439f,.183f,pale);text(-.978f,-1.926f,.306f,U"123",letter::Milk,.356f);
  text(.962f,-1.923f,.373f,U"確定",letter::Milk,.312f);
 }
 letter::U first=U"君に会いたい",last=U"雨の音だよ";
 int n=first.size();
 for(float hit:erasures)if(t>=hit)n--;
 int typed=written(t);
 letter::U part=t<change?first.substr(0,std::max(n,0)):last.substr(0,typed==4?5:typed);
 // 最后一次确定候选词，整句短暂反白，保留未发送状态。
 if(typed==4 && t<45.416f){
   float glow=sm(44.38f,44.405f,t)*(1-sm(44.942f,45.416f,t));
   key(-.338f,-.117f,1.432f,.406f,mix(rgb(0xf3edcf),rgb(0xffc054),glow));
   key(-.338f,-.319f,1.432f,.024f,mix(rgb(0xddcca5),rgb(0xd28128),glow));
 }
 for(int j=0;j<int(part.size());j++)
   text(-.894f+.276f*j,-.117f,.281f,letter::U(1,part[j]),letter::Paper,.919f);
 float cursor=-.894f+.276f*part.size()-.122f;
 if(frac((t-41.58f)*1.67f)<.59f||(t>41.76f&&t<45.62f))c.show("em28_cursor",f*P(cursor,-.121f,.0053f));
 if(t>=40.24f)text(.641f,.662f,.766f,U"未送信",letter::Oxide,.256f);
}
// 手腕从外套左侧沿弧线抬起。轻微的指尖压力围绕机身下沿转动整台手机。
inline float pickup(float t){return inout(ramp(37.588f,38.998f,t));}
inline T handset(float t){
 float a=pickup(t),arc=sinf(a*piF);
 float ease=sm(38.89f,39.612f,t);
 float breathe=sinf((t-39.382f)*3.19f),weight=cosf((t-39.895f)*2.21f);
 float press=tap(t)+.56f*touch(t);
 V p=mix(V{-.286f,-.648f,-.113f},V{-.071f,-.232f,-.283f},a);
 p.x-=.061f*(1-sm(38.705f,39.993f,t));
 p+=V{-.029f,.028f,-.083f}*arc+V{.025f,.032f,.012f}*ease;
 p+=V{.0031f*weight,.0041f*breathe-.0012f*press,.0032f*cosf((t-38.93f)*3.42f)};
 T rest=P(rain::parasol::eye(t)+p)*face(-p);
 float pitch=-.105f-.672f*(1-a)+.023f*weight-.019f*press;
 float roll=-.112f-.278f*(1-a)+.039f*ease+.017f*breathe+.007f*press;
 return rest*RX(pitch)*RY(-.064f+.032f*breathe)*RZ(roll)*S(.0247f);
}
inline void build(Cast& c){
 editor(c);
 Geo lens,halo;
 Paint water{rgb(0xa9dbed),.084,.16,0,35};
 lens.lathe({},{{1,0},{.996f,.111f},{.959f,.245f},{.883f,.381f},{.731f,.519f},{.57f,.601f},{.39f,.666f},{.21f,.704f},{0,.72f}},water,68,0,tau,true);
 halo.ring({},.93f,1.f,.021f,water,76);
 c.make("~em28_water",std::move(lens));c.make("~em28_ring",std::move(halo));
 Geo bead;
 bead.ball(S(.98f,.97f,1),water,38,21);
 c.make("~em28_bead",std::move(bead));
}
inline void contact(Cast& c,T ph,float t){
 float impact=39.372f,h=t-impact;
 T base=ph*P(-.343f,.047f,glassZ+.00045f);
 if(h<0){
   if(h<-.229f)return;

   float height= -2.68f*h-.5f*9.81f*h*h;
   if(height>.001) c.show("~em28_bead",P(base.p+Y*height)*S(.00228f,.002823f,.00228f));
   return;
 }
 float run=sm(40.52f,41.84f,t),tail=sm(41.84f,44.06f,t);
 float w=.019f*expf(-h*8.11f)*sinf(h*45.f);
 float r=(.151f+.067f*sm(0,.109f,h)+w)*(1-.16f*run);
 float x=.046f*run+.102f*tail,y=-.033f*sm(0,.29f,h)-.798f*run-.504f*tail;
 c.show("~em28_water",base*P(x,y,0)*S(r,r*(1+.53f*run),.231f-sm(0,.123f,h)*.118f-w),W,1,0,0,h);
 for(int k=0;k<4;k++){
   float m=sm(.081f,1.156f,h-.17f*k);
   if(m>.001f)c.show("~em28_water",base*P(x*.147f,-.104f-.135f*k*run,.0007f)*S(.013f,.021f,.013f)*S(m),W,.64f);
 }
 if(h<.284f)c.show("~em28_ring",base*P(0,0,.001f)*S(.077f+.31f*sm(0,.271f,h),.081f+.34f*sm(0,.271f,h),.227f),W,.73f,0,0,h);
}
inline void longTake(Cast& c,Stage& s,float t,Music m){
 rain::light(s,t,m);
 rain::outside(c,t);rain::inside(c,t);rain::weather(c,t);
 if(t<33.712f)return; // 室内机位与灯在 season::play 设置。
 s.point(0,{-.493f,1.493f,-.946f},rgb(0xb8e7ff)*2.64f,1.157f);
 s.point(1,{-1.67f,1.082f,-3.04f},rgb(0xffb66c)*4.14f,1.116f);
 s.point(2,{1.33f,1.29f,-3.173f},rgb(0x8adfff)*3.56f,1.98f);
 float turn=rain::parasol::turn(t);
 float rise=sm(35.265f,36.677f,t);
 float lower=sm(36.732f,37.933f,t);
 float glance=sm(37.779f,38.876f,t);
 V eye=rain::parasol::eye(t);
 float yaw=.091f+.107f*turn-.209f*lower-.108f*glance;
 float pitch=-.403f+.332f*turn+.474f*rise-.461f*lower-.463f*glance;
 V dir=unit(V{cosf(pitch)*sinf(yaw),sinf(pitch),-cosf(pitch)*cosf(yaw)});
 float focus=mix(2.538f,.921f,sm(34.175f,34.963f,t));
 focus=mix(focus,2.772f,lower);
 float fov=57.f+3.5f*turn+4.53f*rise-10.31f*lower;
 float bank=-.57f+.93f*turn+.59f*rise-1.44f*lower;
 float dof=.0042f;
 V aim=eye+dir*focus;
 if(t>=37.552f){
   T ph=handset(t);
   livecall::body(c,ph);c.show("lc01_lcd",ph);
   words(c,grid(ph),t);contact(c,ph,t);
   // 先看完整机身。原稿、送信、退回和候选词都留在同一屏幕平面。
   float lock=sm(38.089f,39.113f,t);
   float near=sm(39.013f,40.611f,t);
   float release=sm(41.456f,42.297f,t),type=sm(42.384f,43.447f,t);
   float read=sm(43.571f,44.386f,t);
   float lift=sm(44.826f,45.593f,t);
   V q=mix(V{-.428f,.256f,4.456f},V{.223f,-.156f,4.095f},release);
   V target=mix(V{.068f,-.314f,glassZ},V{-.083f,-.218f,glassZ},release);
   q=mix(q,V{.239f,-.405f,4.812f},type);
   target=mix(target,V{0,-.337f,glassZ},type);
   q=mix(q,V{-.156f,-.072f,3.779f},read);
   target=mix(target,V{-.163f,-.051f,glassZ},read);
   q=mix(q,V{-.087f,.281f,4.436f},lift);
   target=mix(target,V{-.028f,-.059f,glassZ},lift);
   float tremor=sinf(6.223f*(t-39.405f));
   q+=V{.024f*tremor,.016f*cosf(5.431f*t)-.015f*tap(t),.022f*cosf(4.88f*t)};
   target+=V{.016f*sinf(3.13f*t),.013f*cosf(t*4.031f)+.009f*tap(t),0};
   V reading=ph.pt({.069f+1.563f*(1-sm(39.119f,40.202f,t)),.15f,glassZ});
   float aimRange=mix(focus,len(reading-eye),lock);
   aim=eye+unit(mix(dir,unit(reading-eye),lock))*aimRange;
   eye=mix(eye,ph.pt(q),near);
   aim=mix(aim,ph.pt(target),near);
   s.up=unit(mix(Y,unit(ph.y),near*.843f));
   bank=mix(bank,-2.56f+2.46f*release-1.84f*type+1.46f*read+.56f*tremor,near);
   fov=mix(fov,27.279f,lock);fov=mix(fov,41.87f-.74f*read,near);
   focus=mix(len(aim-eye),dot(unit(aim-eye),ph.pt(target)-eye),sm(38.167f,38.682f,t));
   dof=mix(dof,.0035f,.79f*lock);
   s.span=mix(3.31f,.585f,lock);s.aimShadow=mix(s.aimShadow,ph.p,lock);
   s.exposed=mix(.951f,.779f,lock);
   s.bloom=mix(s.bloom,.051f,lock);
   s.radiance[2]*=1.-.912f*lock;
   s.point(0,mix(s.lamp[0],ph.pt(V{-2.75f,4.4f,3.82f}),lock),
       mix(s.radiance[0],rgb(0x94e1ff)*1.225f,lock),mix(s.lr[0],.152f,lock));
 }
 s.cam(eye,aim,fov,bank,dof,std::max(focus,.028f));
}
}
