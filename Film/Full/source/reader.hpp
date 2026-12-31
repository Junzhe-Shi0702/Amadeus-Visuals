#pragma once
#include "voices.hpp"
#include "travel.hpp"
namespace reader {
static T desk(){return P(-3.812f,.231f,3.671f)*RY(.027f)*RX(-1.496f)*S(.10f);}
static T large(){return P(0,1.716f,-32.524f);}
// 水晶片从通道归位后只点亮一次。两只接点共同给一张记录供电。
static float power(float t){return inout(ramp(79.582f,80.569f,t));}
static void build(Cast& c){
 Geo casework,light,lamp;
 Paint dark{rgb(0x101821),.44f,.32f,0,Shell},eng{rgb(0x31383a),.33f,.672f,0,Alloy},rim{rgb(0x777c78),.27f,.68f,0,Alloy},
  copper{rgb(0x98532d),.356f,.73f,0,Alloy},lcd{rgb(0x061826),.191f,.43f,.013f,Alloy},leather{rgb(0x142a34),.683f,.017f,0,Fabric};
 casework.block({0,0,-.61f},{12.49f,7.613f,.878f},leather,.229f);
 casework.block({0,0,-.281f},{12.671f,7.432f,.448f},eng,.064f);
 casework.block({0,0,-.037f},{12.519f,7.261f,.133f},rim,.034f);
 casework.block({0,0,.039f},{12.389f,7.161f,.102f},dark,.03f);
 casework.block({.0f,.383f,.091f},{11.374f,5.851f,.031f},eng,.009f);
 casework.block({.0f,.386f,.119f},{11.218f,5.698f,.032f},lcd,.009f);
 casework.block({-1.768f,.386f,.141f},{.022f,5.492f,.007f},rim);
 casework.block({1.905f,-.614f,.141f},{6.491f,.013f,.007f},rim);
 for(int s:{-1,1}){
    for(float d:{-1.f,1.f}){
       T p=P(s*5.987f,3.062f*d,.102f);
       casework.disc(p,.136f,.038f,dark,22,.009f);
       casework.disc(p*P(0,0,.019f),.102f,.051f,rim,19,.007f);
       for(int i:{-1,1})casework.box(p*RZ(i*.7854f)*P(0,0,.046f),{.144f,.024f,.006f},dark);
    }
    for(int j=-6;j<=6;j++){
       casework.block({5.993f*s,.358f*j,0.106f},{.236f,.089f,.038f},eng,.013f);
       casework.block({5.993f*s,.358f*j,0.126f},{.218f,.064f,.019f},dark,.007f);
    }
    for(int k=0;k<6;k++){
       casework.block({s*(2.139f+.62f*k),-3.039f,.134f},{.583f,.176f,.069f},eng,.02f);
       casework.block({s*(2.139f+.62f*k),-3.039f,.17f},{.451f,.081f,.017f},copper,.006f);
    }
    casework.disc(P(1.116f*s,-3.217f,.089f),.387f,.107f,eng,48,.023f);
    casework.ring(P(1.116f*s,-3.217f,.178f),.21f,.278f,.062f,copper,52,.011f);
 }
 for(int j=0;j<16;j++)casework.block({-.951f+.38f*j,-1.923f,.142f},{.319f,.142f,.012f},dark,.004f);
 light.block({0,0,0},{.312f,.104f,.009f},lit(W,1),.004f);
 lamp.disc({},.193f,.029f,lit(W,1),36,.006f);
 c.make("am_memory",std::move(casework));c.make("am_sync",std::move(light));c.make("am_light",std::move(lamp));
}
// 两端的读头在同一行相遇。失读只发生一次，电源和已存好的姓名一直亮着。
inline float dropout(float t){
 return sm(81.19f,81.695f,t)*(1-sm(82.64f,83.26f,t));
}
inline void archive(Cast& c,T panel,float t,float wake){
 const T still=panel*P(-3.694f,.39f,0);
 constexpr float w=3.515f,h=5.625f;
 constexpr auto key="CRS_JLD_01_0";
 float gap=dropout(t),write=sm(79.845f,80.85f,t);
 if(t<79.67f||(gap<=.001f&&write>=.999f)){
    cel::put(c,still,w,h,key,.93f*wake);return;
 }
 // 同一张肖像按原 UV 分行读取。行断开时不拉伸或移位人脸。
 constexpr int rows=64;
 for(int j=0;j<rows;j++){
    float v=(j+.5f)/rows,y=(.5f-v)*h;
    float charge=sm(.96f-v,1.01f-v,write);
    float loss=sm(.24f,.04f,fabsf(v-.326f))*(.45f+.55f*rnd(42+j/2));
    float keep=1-sm(.02f,.37f,gap+loss-1)*loss;
    float gain=(.12f+.88f*charge)*(.063f+.937f*keep);
    cel::ink(c,still*P(0,y,0),w,h/rows,key,0,j/float(rows),1,(j+1.f)/rows,.93f*wake*gain);
 }
 auto readHead=[&](float y,float strength,V color){
    if(strength<.001f)return;
    c.show("~vc40_light",still*P(0,y,.016f)*S(w,.034f,1),color,1.16f*strength);
 };
 readHead((write-.5f)*h,4*write*(1-write),waveform::aquaLight);
 if(gap>.001f){
    float span=.113f*gap*(1-.287f*sm(82.045f,82.64f,t));
    readHead((.174f+span)*h,gap,waveform::aquaLight);
    readHead((.174f-span)*h,.81f*gap,waveform::heat);
 }
}
inline void show(Cast& c,T f,float t){
 float wake=power(t);
 c.show("am_memory",f);
 T panel=f*P(0,0,.16f);
 const float form=.036f+.964f*wake;
 cel::put(c,panel*P(3.927f,2.14f,0),1.827f,1.267f,"Amadeus_原标记",.683f*form);
 letter::put(c,panel*P(.956f,2.037f,.009f)*S(3.892f),U"記憶データ",letter::Tube,.134f,1,.62f*form);
 letter::put(c,panel*P(1.918f,.514f,.009f)*S(6.081f),U"牧瀬 紅莉栖",letter::Milk,.161f,1,.926f*form);
 // 一次读取。记忆波形在同一行留下，不显示进度百分比和重连状态。
 for(int j=0;j<16;j++){
    float g=sm(j/16.f,(j+1)/16.f,wake);
    c.show("am_sync",panel*P(-.951f+.38f*j,-1.923f,.012f),waveform::aquaLight*(.044f+.71f*g),.596f);
 }
 for(int sign:{-1,1})c.show("am_light",f*P(1.116f*sign,-3.217f,.227f),sign<0?waveform::aquaLight:waveform::heat,.142f+.791f*wake);
 float gap=dropout(t);
 for(int i=0;i<141;i++){
    float u=i/140.f,contact=sm(u-.048f,u+.011f,sm(79.628f,81.544f,t));
    if(contact<=.001f)continue;
    float h=voices::answer05h::sample(i);
    float dist=fabsf(u-.518f)-.211f*gap;
    float intact=1-gap*(1-sm(-.017f,.012f,dist));
    float head=gap*expf(-sq(dist/.023f));
    V ink=mix(waveform::aquaLight,waveform::heat,head);
    c.show("~vc40_pixel",panel*P(-1.102f+6.06f*u,-1.241f,.018f)*S(.023f,.009f*gap+h*intact,1),ink,(.661f+2.47f*head)*contact);
 }
 if(wake>.0001f){
   // 保存的无声档案只含一张固定肖像，后面的第一次应答发生在另一台设备上。
   archive(c,panel,t,wake);
 }
}
}
