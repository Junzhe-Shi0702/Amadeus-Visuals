#pragma once
#include "weatherplay.hpp"
#include "travel.hpp"
namespace port {
// RJ45 节距 16 mm。设备靠边放在左侧木台上，端口朝机背走线槽。
constexpr float pitch=.016f/lab::work::pitch;
inline T bay(){return P(-1.274f,.862f,.272f)*S(pitch);}
// 2010 年前已有双 LED 的屏蔽 RJ45。右边的灯就是随后透出门厅的这一颗。
inline T transmit(){return bay()*P(lab::work::jack+V{.467f,.554f,.104f});}
inline void receiver(Cast& c){
  Geo lens;
  Paint nickel{rgb(0x869190),.344f,.632f,0,Alloy};
  Paint green{rgb(0x42ca99),.224f,.174f,.42f},bright{rgb(0x93ffd0),.338f,.128f,1.07f};
  // 灯罩宽约 2.34 毫米。浅棱沿长边排开，顶部有一条压模亮边。
  for(int k=-10;k<=10;k++){
    T strip=P(.0097f*k,0,.0117f);
    lens.box(strip*P(0,0,.0007f),{.0024f,.065f,.0019f},green,.0004f);
    lens.box(strip*P(.0018f,0,.0003f),{.0012f,.063f,.0011f},bright);
  }
  lens.block({0,.033f,.012f},{.195f,.0023f,.0018f},bright);
  for(float side:{-1.f,1.f})lens.block({.119f*side,0,-.003f},{.008f,.078f,.016f},nickel,.0018f);
  c.make("link26_lens",std::move(lens));

}
inline void response(Cast& c,float t){
  auto& lamps=c.all.at(c.names.at("lab7_traffic")).inst;
  float select=sm(23.735f,24.067f,t);
  auto pulse=[](float x){return expf(-sq(x/.079f))+.41f*expf(-sq((x-.154f)/.044f));};
  for(int j=0;j<4;j++){
    float light=j==1?.73f+.62f*pulse(t-24.117f):.28f;
    lamps[j].tint=mix(lamps[j].tint,to4(W*light,light),select);
  }
  float lit=std::min(1.f,lamps[1].tint.w);
  c.show("link26_lens",transmit(),W*lit,lit);
}
// 一次插接只点亮有插头的那个口。两根导光柱的颜色从第一次入画开始保持一致。
inline void traffic(Cast& c){
  auto& lamps=c.all.at(c.names.at("lab7_traffic")).inst;
  for(size_t j=0;j<lamps.size();++j){
    if(!(j%2))lamps[j].tint.xyz*=V{5.23f,.61f,.042f};
    if(j%4>=2)lamps[j].tint*=.059f;
  }
}
inline void build(Cast& c){
  receiver(c);
  Geo g;
  Paint anthracite{rgb(0x21272b),.652f,.12f,.0f,Shell},grey{rgb(0x42454b),.39f,.64f,.0f,Alloy};
  Paint rim{rgb(0x6b767a),.29f,.62f,.0f,Alloy},black{rgb(0x162128),.6f,.121f,.0f,Shell};
  Paint wood{rgb(0x81573d),.52f,.07f,0,Rock};
  T desk=P(0,-2.87f,-5.31f);
  g.box(desk,{49.f,2.f,30.6f},wood,.26f);
  g.box(desk*P(0,-.03f,15.23f),{48.72f,1.57f,.34f},black,.114f);
  g.box(desk*P(0,.57f,15.39f),{48.69f,.103f,.079f},rim);
  for(float side:{-1.f,1.f}){
    T foot=desk*P(20.f*side,-1.f,-14.6f);
    g.box(foot*P(0,-10.f,0),{2.f,20.f,1.12f},grey,.091f);
    g.box(foot*P(0,-.52f,12.f),{2.f,1.04f,24.f},grey,.091f);
    g.rod(foot.pt(-Y*16.f),foot.pt(Z*18.f),.613f,grey,14);
    for(float y:{-5.f,-16.f})rain::form::screw(g,foot*P(0,y,.59f),.428f);
  }
  g.block({0,.002f,-5.30f},{7.135f,2.752f,7.55f},anthracite,.117f);
  for(float side:{-1.f,1.f}){
    for(float z:{-.667f,-8.18f}){
      g.block({2.835f*side,-1.687f,z},{.709f,.366f,.709f},black,.057f);
      rain::form::screw(g,P(3.14f*side,1.383f,z)*RX(-piF*.5f),.129f);
    }
    for(int i=0;i<17;i++){
      g.block({1.573f*side,1.382f,-2.219f-.306f*i},{2.34f,.018f,.119f},black,.017f);
      g.block({1.573f*side,1.391f,-2.262f-.306f*i},{2.34f,.016f,.021f},grey);
    }
  }
  V jack=lab::tip(1.f)+V{3.125f,-1.616f,2.518f};
  // 蓝线顺着水晶头护套的末段切线转回线槽。光纤各接一只独立护圈。
  g.curve([&](float u){
    V b=jack+V{3.24f,0,-.277f},d={8.4f,-1.46f,2.283f},e={8.4f,-1.69f,.15f};
    float h=1-u;
    return jack*(h*h*h)+b*(3*h*h*u)+d*(3*h*u*u)+e*(u*u*u);
  },.13f,lab::work::blueCable,42,14);
  for(float side:{-1.f,1.f}){
    V tip={-2.036f,-1.60f,2.287f};
    g.curve([&](float u){return tip+V{side*.194f*sm(u),-.269f*u,0};},.068f,lab::work::orange,12,8);
    T feed=P(-2.036f+.194f*side,-1.861f,2.287f);
    g.disc(feed*RX(-piF*.5f),.146f,.061f,black,18);
  }
  T duct=P(8.4f,-1.838f,.15f)*RX(-piF*.5f);
  g.disc(duct,.624f,.094f,grey,24,.031f);
  g.disc(duct*P(0,0,.048f),.472f,.043f,black,24);
  g.disc(duct*P(0,0,.127f),.136f,.161f,lab::work::blueCable,16);
  g.curve([](float u){
    return V{8.4f+1.37f*sm(u),-3.82f-8.f*u,.15f-20.8f*sm(u)};
  },.138f,lab::work::blueCable,42,9);
  for(float side:{-1.f,1.f}){
    rain::form::screw(g,P(21.6f*side,-1.851f,7.751f)*RX(-piF*.5f),.354f);
    g.rod({21.f*side,-2.968f,-19.78f},{21.f*side,-2.968f,-25.76f},.843f,grey,16);
  }
  c.make("link26_back",std::move(g));
}
}
