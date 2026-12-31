#pragma once
// 取景、透镜反光和两处瞳孔使用同一套投影；坐标原点在左上。
namespace sight05m {
inline V2 screen(const Stage& s,V v){
  T a=face(s.eye-s.look,s.up)*RZ(s.bank);
  V d=v-s.eye;
  float k=-.5f/(dot(a.z,d)*tanf(.5f*s.fov*deg));
  V2 u={.5625f*k*dot(d,a.x),-k*dot(d,a.y)};
  // filter.inc 放映镜头的反函数，弥补边缘桶形畸变。
  V2 p=u;
  for(int i=0;i<3;i++){float k=1.f+.01136f*(p.x*p.x+p.y*p.y);p={u.x/k,u.y/k};}
  return {.5f+p.x,.5f+p.y};
}
// 两台原画摄影机只在金线起转前完成取景。#10016 起连取样时刻也锁住。
// 画面在全高全宽之外还留有余量。上、下两张分别按双眼和下巴定构图。
inline void panels(Stage& s,V pin,bool top,float frame){
   float a=ramp(9960.f,10015.f,frame);
   float u=a*a*a*(10.f+a*(6.f*a-15.f));
   float zoom=top?1.543f:1.943f;
   float x=top?.611f:.444f,y=top?.464f:.263f;
   float height=top?1.400625f:9.f;
   V target=pin+V{(x-.5f)*(16.f/9.f)*height,(.5f-y)*height,0};
   float z=.5f*height/(zoom*tanf(s.fov*deg*.5f));
   s.eye=mix(s.eye,target+Z*z,u);s.look=mix(s.look,target,u);
   s.bank*=1-u;s.aperture*=1-u;s.focus=len(s.look-s.eye);
   s.fringe*=1-u;s.ages={u,0,0,5313};
}
// 均为原件像素坐标。屏幕的高度含呼吸，舱内立绘的原点跟 landing.inc 中的网格一致。
inline V irisTarget(T site){
  return (site*altair::cabin()).pt({(1125.5f/1920.f-.5f)*1.264f-.05f,2.136f+(.5f-227.4f/2160.f)*1.422f,.729f});
}
inline V avatarTarget(float t){
  float h=voices::portraitHeight(t);
  return voices::display().pt({.037f+(480.5f-435.f)*(h/1440.f),-1.484f+h*(1.f-405.5f/1440.f),.017f});
}
// 先在真实空间推进并收窄视角。整个过程中焦平面始终通过光斑。
// 视场以对数尺度变化，不重采样已经缩小过的显示器截帧。
inline void approach(Stage& s,V anchor,V normal,float F,bool last){
  float a=last?13562.f:5504.f,b=last?13665.f:5587.f;
  if(F<=a)return;
  float u=ramp(a,b,F),pan=sm(a,last?13627.f:5561.f,F);
  float zoom=sm(u);
  V originalEye=s.eye;
  float span=2.f*tanf(.5f*s.fov*deg)*dot(anchor-s.eye,unit(s.look-s.eye));
  V end=anchor+unit(normal)*(last?.537f:4.42f);
  s.eye=mix(originalEye,end,zoom);
  s.look=mix(s.look,anchor,pan);
  s.bank*=1.f-pan;
  float distance=dot(anchor-s.eye,unit(s.look-s.eye));
  float target=last?.033f:.224f;
  float height=expf(mix(logf(std::max(.001f,span)),logf(target),zoom));
  // 仍取原纹理，在眼睛接近镜头的最后半秒持续缩小取景高度，不停住等转场。
  float into=sm(last?13634.f:5564.f,last?13667.f:5599.f,F);
  height*=expf(-.861f*into);
  s.fov=2.f*atanf(.5f*height/distance)/deg;
  s.focus=distance;s.aperture*=1-pan;s.impact*=1-pan;
  s.bloom*=1-.817f*pan;s.streak*=1-pan;s.fringe*=1-pan;
  s.shafts*=1-pan;s.other.x=0;s.echo*=1-pan;
  s.grain=mix(s.grain,.294f,pan);
  V2 aim=screen(s,anchor);
  s.ages={aim.x,aim.y,F,last?5314.f:5315.f};
}
}
