#pragma once
#include "../../source/look.hpp"
#include "cels.hpp"
#include "livecall.hpp"
#include "labstreet.hpp"
#include "maho.hpp"
#include "travel.hpp"

// 05b 与片头共用房间、转椅、红色手机。桌面坐标的一格为 5 cm。
// 玻璃上表面的 y 与 lastdrop::cover 相同，落点下方是报告的署名栏。
namespace puzzle {
constexpr float start=46.452f,end=57.213f,desk=.424f,top=.605f;
inline T report(){return P(-.814f,.546f,.477f)*RY(.094f)*RX(-piF*.5f);}
inline T chart(){return P(3.553f,desk+.067f,.857f)*RY(-.107f)*RX(-piF*.5f);}
inline T dock(){return P(.221f,desk+.014f,-2.224f)*RY(-.153f);}
inline T pane(float){return dock()*P(0,1.826f,.041f)*RX(-.191f)*S(.537f);}
inline T roomSet(){
 return P(.571f,desk-14.5325f,-12.374f)*RY(piF+.617f)*S(20)*P(2.398f,0,-1.695f);
}
inline T officeChair(){return roomSet()*P(-2.398f,0,1.695f)*RY(.241f);}
inline T table(){return P(0,0,-5.13f)*roomSet()*P(blocklab::deskX,.726625f,.74225f)*S(.05f);}
inline void build(Cast& c){
 Geo notes,glass,holder,tea;
 const Paint page{rgb(0xf2e8cc),.767f,.014f,.021f,Stone},ink{rgb(0x244652),.55f,.017f},
   blue{rgb(0x176078),.49f,.102f,0,Shell},carbon{rgb(0x162229),.477f,.168f,0,Shell},
   nickel{rgb(0x9da7a3),.264f,.74f,0,Alloy},red{rgb(0x9d3630),.493f,.07f,0,Shell};
 const T a=report(),b=chart();
 // 活页资料与玻璃压片。装订孔沿左边，不挡摘要、图号和姓名。
 for(int i=0;i<7;i++){
   notes.box(a*P(-.04f+.013f*i,.007f*(i%3),-.111f+i*.016f)*RZ(.007f*(i-6)),
      {4.251f,3.443f,.014f},i==0?blue:page.shade(.68f+.05f*i),.003f);
 }
 notes.box(a*P(0,0,-.008f),{4.194f,3.378f,.014f},page,.003f);
 notes.box(a*P(-1.713f,0,.0003f),{.012f,3.341f,.001f},red);
 for(int k=-4;k<=4;k++){
   T hole=a*P(-1.902f,.333f*k,0);
   notes.disc(hole,.055f,.005f,carbon,20);
   notes.ring(hole*P(0,0,.002f),.05f,.068f,.004f,nickel,24);
 }
 for(float y:{1.353f,.457f,-.576f})notes.box(a*P(.136f,y,.001f),{3.381f,.014f,.001f},ink);
 // 下端是两列摘要与右栏实验波形。近看仍能读清页眉和署名。
 for(int row=0;row<2;row++)for(int j=0;j<6;j++){
   float w=.541f+.119f*rnd(7*row+j);
   float y=-.894f-j*.088f;
   for(int n=0;n<16;n++){
     float x=-1.555f+.852f*row+.045f*n;
     if(x>-1.555f+.852f*row+w)continue;
     notes.box(a*P(x,y,.0008f),{.027f+.013f*rnd(n+j),.015f+.023f*rnd(n+j*13),.001f},ink.shade(.864f));
   }
 }
 for(int row=0;row<4;row++){
   notes.box(a*P(1.006f,-.898f-.148f*row,.0008f),{1.32f,.005f,.001f},ink.shade(1.63f));
   for(int j=0;j<65;j++){
     float p=j/65.f;
     float peak=.009f+.099f*expf(-sq((p-.29f-.086f*row)/.116f));
     float y=-.892f-.148f*row+peak*(rnd(492+j+row*67)-.5f);
     notes.box(a*P(.365f+p*1.296f,y,.0021f),{.0195f,.013f+.011f*rnd(j),.001f},row==1?red:ink);
   }
 }
 for(int j=0;j<3;j++)notes.box(b*P(.014f*j,-.011f*j,-.059f+j*.019f)*RZ(-.013f*j),
   {4.221f,3.618f,.018f},j?page:blue,.004f);
 notes.box(b*P(0,0,-.008f),{4.161f,3.526f,.014f},page,.003f);
 notes.box(b*P(-1.873f,0,.001f),{.013f,3.522f,.001f},red);
 notes.box(b*P(.021f,1.139f,.001f),{3.52f,.012f,.001f},ink);
 notes.box(b*P(.021f,-1.24f,.001f),{3.52f,.018f,.001f},ink);
 // 玻璃下没有第二层发光屏。仅让窗光在玻璃边缘经过。
 glass.box(a*P(0,0,.033f),{4.084f,3.202f,.052f},Paint{rgb(0xc7e1df),.074f,.023f,0,24},.024f);
 for(auto& v:glass.v)v.m.w=.045f;
 // 折叠座背板、止滑垫和两只短钩在手机外壳的侧边承重。
 T ph=pane(0);
 holder.box(dock()*P(0,.054f,-.114f),{1.621f,.108f,1.528f},carbon,.042f);
 holder.box(dock()*P(0,.124f,-.114f),{1.527f,.057f,1.438f},nickel,.018f);
 holder.box(ph*P(0,-.97f,-.344f),{2.124f,3.758f,.149f},carbon,.051f);
 for(float d:{-1.f,1.f}){
   T p=ph*P(.962f*d,-2.829f,0);
   holder.box(p,{.418f,.112f,.903f},carbon,.019f);
   holder.box(p*P(0,.105f,.364f),{.382f,.278f,.159f},nickel,.039f);
   holder.rod(dock().pt({.459f*d,.113f,-.716f}),ph.pt({.862f*d,-.53f,-.39f}),.058f,nickel,12);
   holder.disc(ph*P(1.05f*d,-.598f,-.379f)*RY(piF/2),.122f,.124f,nickel,22,.012f);
 }
 // 成对瓷杯中的米白色那一只。后面真帆的合影会再次交代它的来处。
 maho::model::mug(tea,P(-2.786f,desk+.013f,-2.347f)*RX(-piF*.5f)*RZ(2.973f)*S(2.016f),false);
 c.make("lab29_paper",std::move(notes));c.make("~lab29_cover",std::move(glass));
 c.make("lab29_cradle",std::move(holder));c.make("lab29_cup",std::move(tea));
}
#include "opticalbox.inc"
} // namespace puzzle
