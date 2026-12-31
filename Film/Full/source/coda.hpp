#pragma once
#include "altair.hpp"
#include "letterpress.hpp"

// 只对最后一句唱完以后的动作重排时值。画面采样、音乐和字形均沿用原曲时间。
namespace closing {
// #13729 收屏完成。#13730 落在最后一个重音，#13735 两行可读，之后只剩混响。
constexpr float card=13730.f/60.f;

struct Cue{float t,action,rate;};
inline float storyTime(float t){
   if(t<=220.872f)return t;
   // 抽出的信纸来自机舱铭牌，近景从开封期间就开始求值。
   if(t<223.15f)return t;
   static constexpr Cue keys[]={
      {223.15f,229.281f,.059f},{223.585f,229.307f,.062f},
      {223.885f,229.343f,.276f},{224.244f,229.528f,.875f},
      {224.791f,230.012f,.93f},{225.057f,230.256f,.821f},
      {225.431f,230.568f,.922f},{225.813f,230.899f,.648f},
      {226.111f,231.057f,.393f},{226.603f,231.218f,.288f},
      // 把原来退回门外的行程交给人物特写，不让滑门抢先挡住视线。
      {226.988f,231.291f,.075f},{227.327f,231.312f,0.f},{228.88f,231.312f,0.f}};
   for(int j=1;j<int(std::size(keys));j++)if(t<=keys[j].t){
      auto a=keys[j-1],b=keys[j];
      float h=b.t-a.t,q=(t-a.t)/h;
      return mix(a.action,b.action,sm(q))+h*q*(1-q)*((1-q)*a.rate-q*b.rate);
   }
   return keys[std::size(keys)-1].action;
}
// 曲名采用原声文件的 TITLE 标签。上行用明朝体，下行用 Baskerville。两行独立排字。
inline void build(Cast& c){
   Geo velvet;
   velvet.plane({-16,-14,-1},{16,-14,-1},{16,14,-1},{-16,14,-1},Z,Paint{O,.997f,0,0,Plain});
   c.make("end53_black",std::move(velvet));
}
inline void departure(Cast& c,Stage& s,float t,float story,T loc){
   // 进舱时降低衣服上的反射，保留原画的纹理和面部轮廓。
   float hold=sm(224.75f,225.437f,t);
   float box=sm(223.749f,224.376f,t)*(1-sm(224.78f,225.427f,t));
   if(hold+box>.001f){
     auto &pilot=c.all.at(c.names.at("~cel#SG0_EV083A!pilot")).inst;
     for(auto &i:pilot)i.tint.x=.613f+.208f*hold-.254f*box;
     s.bloom*=1-.635f*box-.127f*hold;
     s.streak*=1-.614f*box-.207f*hold;
     s.fov*=1-.041f*hold;
     s.aimShadow=mix(s.aimShadow,loc.pt(altair::cabin().pt({.017f,2.5f,.26f})),hold*.18f);
   }
}
inline void title(Cast& c,Stage& s,float t){
   s=art::bench();
   s.sky=s.horizon=s.fog=s.key=O;s.skyMode=0;s.env=0;s.keyPower=0;
   s.sun=unit(V{.08f,-.46f,.72f});s.clouds=0;s.shafts=0;s.depth=0;
   s.bloom=.048f;s.streak=.007f;s.exposed=1.0f;s.grain=.207f;
   s.impact=0;s.fringe=0;s.contrast=1.009f;s.vignette=0;s.fade=1.f;
   s.ages={.5f,.5f,t-card,5233};
   s.cam({0,0,9.74f},O,29.24f,0,.0001f);
   c.show("end53_black");
   // 两行从收屏留下的同一点分离。先读清整句，再沿同一个中心展开字距。
   // 曲名在吉他主体消失前完成显影。余音只负责光泽和间距。
   float elapsed=t-card;
   float roll=sm(231.415f,232.182f,t);
   T header=P(0,1.474f*roll,0)*S(1-.366f*roll);
   float rise=sm(-.023f,.158f,elapsed);
   float spread=ramp(card+.065f,231.92f,t);
   spread=.21f*spread+.79f*sm(spread);
   float xstep=.728f+.46f*spread;
   float ybase=.225f+.051f*rise;
   constexpr float kern[]={.013f,0,-.004f,-.009f,-.021f};
   constexpr float base[]={-.013f,-.016f,.011f,-.003f,-.012f};
   for(int j=0;j<letter::songLength;j++){
      float d=float(j-2),start=-.026f+.006f*fabsf(d);
      float hi=sm(start,start+.069f,elapsed);
      float x=d*xstep+kern[j];
      float sy=.826f*(.802f+.198f*hi);
      V tone=mix(rgb(0xffb767),rgb(0xfff3e3),hi);
      c.show("~jp_type",header*P(x,ybase+base[j],0)*S(.826f,sy,1),tone*(1.22f*hi),1,float(j),8,hi,0);
   }
   // 英文从中间的 D 向左右点亮，保留字偶修正，稍晚于片假名开始移动。
   float sub=sm(card+.205f,231.966f,t);
   float step=.319f+.187f*sub;
   constexpr float bearing[]={-.004f,-.007f,.004f,0,-.006f,-.009f,-.009f};
   for(int j=0;j<letter::latinLength;j++){
      float d=float(j-3),start=-.013f+.009f*fabsf(d);
      float q=sm(start,start+.061f,elapsed);
      float x=d*step+bearing[j],y=-.419f+.033f*(1-q);
      V color=mix(rgb(0xfff5db),rgb(0xfcb877),q);
      c.show("~jp_type",header*P(x,y,0)*S(.376f),color*(.894f*q),1,float(j+letter::songLength),8,q,1);
   }
}
}
