#pragma once
#include "look.hpp"
#include "transport.hpp"
#include "room.hpp"
#include "receiver.hpp"
namespace art {
struct Event{float time,level;int step,band,dominant;};
#include "notes.inc"
inline float musical(float t,int band=-1,float decay=.115f){
 float x=0;
 for(const auto& n:notes){
  if(n.time>t+.006f)break;
  if(n.time<t-1.33f || (n.band!=band&&band>=0))continue;
  float d=std::max(0.f,t-n.time+.005f);
  x=std::max(x,n.level*expf(-d/decay));
 }
 return x;
}
inline void timing(Stage& s,float t,Music a){
 // Limited to the rhythm sections. No motor on the vocal phrases.
 float p=0;
 for(auto sec:{12.62f,12.785f,12.96f,13.475f,13.645f,15.060f,16.185f,17.705f,18.39f,20.42f,21.365f,22.28f,
   45.335f,48.555f,54.655f,57.37f,60.08f,62.795f,66.015f,67.375f,69.40f,71.1f,72.35f,73.985f,76.695f,79.39f,82.12f,84.83f,87.535f,91.09f,93.64f,96.525f,99.405f,101.95f}){
  float u=t-sec;
  if(u>=-.03f&&u<.37f)p+=sin((u+.03f)*25.5f)*expf(-std::max(u,0.f)*14.7f)*sm(-.03f,.02f,u);
 }
 s.fov*=1-.034f*p;
 s.bank+=.0054f*p;
 s.streak+=.024f*fabsf(p);
 s.bloom+=.024f*std::max(0.f,p);
 s.impact=.071f*std::max(0.f,p);
 if(t<.50f)s.fade=sm(.003f,.43f,t);
 if(t>102.4f)s.fade=1-sm(102.4f,103.28f,t);
}
inline void printExposure(Stage& s,float t){
 // These are contacts on short attacks. No strobe train on sustained vocal notes.
 struct Signal{float a,b,x,y,full;};
 constexpr Signal list[]={
  {12.617f,12.933f,-1,.28f,.89f},{13.476f,13.635f,1,-.36f,.84f},
  {15.06f,15.295f,-1,.35f,.77f},{16.173f,16.48f,1,-.44f,.92f},
  {21.389f,21.823f,-1,-.12f,.77f},{23.233f,23.443f,1,.18f,.88f},
  {35.675f,36.44f,-1,.29f,.57f},{45.335f,45.97f,1,-.36f,.72f},
  {51.86f,52.28f,-1,.37f,.65f},{54.655f,54.986f,1,-.16f,.79f},
  {57.37f,57.707f,-1,-.31f,.86f},{59.71f,60.08f,1,.35f,.98f},
  {62.77f,63.093f,1,-.24f,.81f},{69.25f,69.55f,1,.16f,.95f},
  {71.70f,71.996f,-1,-.24f,.73f},{73.985f,74.439f,-1,.47f,.82f},
  {76.68f,77.25f,1,.17f,.78f},{82.071f,82.525f,-1,.31f,.87f},
  {84.81f,85.237f,1,-.45f,.79f},{93.61f,94.044f,-1,.26f,.69f},
  {96.44f,96.8f,1,-.24f,.85f}};
 for(auto& k:list)if(t>k.a&&t<k.b){
   float u=ramp(k.a,k.b,t);
   s.other.x=k.full*sm(0,.085f,u)*(1-sm(.87f,1.f,u));
   s.drums={k.x,k.y,mix(1.55f,.018f,u),.175f+.195f*sinf(piF*u)};
 }
}
static constexpr const char* names[]={"混音波形","天空切片","通话手机","摄像头模组","双通道示波器","双路信号线","交换机和跳线","两代存储介质","秋叶原街区与高架","显像管点阵字","离散采样粒子","冬季天光","旧工作站和实验桌","主板与总线","裸片与键合丝","晶体管剖面","记忆采样架","神经网络","因果注意力","相对论光钟","光锥和同时面","引力透镜示意","世界线与收束","跨年消息","世界线读数器"};
struct Film {
 Cast c;Sound sound;Stage surface;
 void build(){
   cityBuild(c);
   lab::build(c);terminal::build(c);mobile::build(c);micro::build(c);infer::build(c);causality::build(c);room::build(c);
   waveform::build(c);flow::build(c);discharge::build(c);correspondence::buildLabels(c);
   for(auto& obj:c.all)if(obj.name=="crt13_case"||obj.name=="crt13_monitor"){
     for(auto& v:obj.geo.v)if(v.m.x<.26f&&v.m.y>.20f&&v.c.x<.01f)v.c.w=27;
   }
 }
 void labLight(Stage& s,float power,float dawn=0){
   s=bench();s.sky=rgb(0x1c2b35);s.horizon=rgb(0x628486);
   s.key=mix(rgb(0xbfeedf),rgb(0xffcf9a),dawn);s.accent=rgb(0x96cabc);s.fog=rgb(0x364d50);
   s.sun=unit(V{-.443,.51,-.84});s.span=17.5f;s.aimShadow=V{0,2.18,1.37};s.keyPower=3.44f+1.62f*dawn;
   s.env=.76f+.16f*power;s.shafts=.54f;s.depth=.016f;s.halo=.78f+.47f*dawn;
   s.bloom=.14f;s.streak=.035f;s.contrast=1.055f;s.grain=1.64f;s.fringe=.00082f;s.vignette=.45f;s.brilliance=1.08f;
   s.point(0,V{6.8f,6.26f,3.38f},rgb(0x6bc5ec)*3.77f,5.47);
   s.point(1,V{-5.37f,5.46f,6.78f},rgb(0xffc488)*(2.33f+.53f*power),4.66f);
   s.point(2,V{1.53f,1.98f,2.52f},rgb(0x98f5bc)*(.437f+1.11f*power),3.62f);
 }
 void desk(float t,Music a,bool reflected,float call,float phase,float title=-1,float hand=-1,float press=0,bool haveDisk=true,bool includePhone=true){
   room::set(c,{},t,.32f+.68f*a.flow);
   if(haveDisk)c.show("lab8_disk",room::diskRig());
   terminal::computer(c,room::terminalRig(),press,.53f+.45f*sm(16.2,17.75,t));
   if(title>=0)terminal::text(c,room::terminalRig(),title,.82f+.3f*a.lead);
   lab::scope(c,room::scopeRig(),t,.17f+.83f*sat(a.lead+a.attack*.37f),.012f+.92f*phase*(.28f+.72f*a.flow),phase);
   if(!includePhone)return;
   T p=room::phoneRig();
   float hz=hand>=0?hand:ramp(0,10,t);
   mobile::phone(c,p,hz,call,reflected,waveform::wave(t),t<38.385f?0:std::max(0.f,t-39.21f));
   if(reflected)c.show("~m3_city",p);
   else {
     if(call<.66f){for(const auto& name:{"m3_timer","m3_colon"})c.all[c.names.at(name)].inst.clear();}
     correspondence::info(c,p,call);
   }
 }
 void reflection(Stage& s,float t,float a,float mixWeight,float warm){
   // A second, full resolution render of the physical street is sampled ONLY by cover glass.
   s.other.y=2;
   s.glow={mixWeight,1-ramp(0,2.92f,t),.77f*a-.28f,0};
   surface=winter(warm,t>90?.09f:.7f);
   V eye=roof::fly(.017f+.221f*a);
   V aim=roof::fly(.171f+.221f*a)+Y*(.4f-.61f*a);
   sunOnCity(surface,eye,aim,51.f+9.f*a,-8.6f-13.f*a);
   surface.env*=.7f;surface.keyPower*=.63f;surface.halo*=.54f;
   surface.clouds=.73f;surface.depth=.017f;
   surface.sky*=.54f;
   city(c,{},t,.92f);
 }
 void cameraPhone(Stage& s,V from,V to,float vfov,float roll,float fstop){
   T p=room::phoneRig();s.up=unit(p.y);s.cam(p.pt(from),p.pt(to),vfov,roll+11.6f,fstop);
 }
 void evidence(Stage& s,float t,float a,float b,float progress,float intensity,float turn=0){
   s=vault();s.other.y=1;s.depth=.028;s.sky=rgb(0x101b22);s.horizon=rgb(0x325658);s.accent=rgb(0x437e97);
   s.fog=rgb(0x446372);s.bloom=.109;s.keyPower=2.82;s.aimShadow=O;
   flow::record(c,P(0,-.24,-8.6)*S(3.08f,4.22f,.414f),.84f,.043f,false);
   for(auto& o:c.all)if(o.name.starts_with("t24_"))for(auto& v:o.inst){v.tint.xyz*=.079f;v.tint.w*=.11f;}
   flow::dust(c,{},373,6.7f,1.61f+t*.09f,.68f);
   waveform::render(c,{},progress,intensity,.78f);
   for(int k=0;k<2;k++){
     T xf=P(-3.6f,k?3.77f:-3.88f,-2.36f)*RY(-1.55f)*S(.64f);
     c.show("t06_strands"+std::to_string(k),xf,W*.49f,.64f);
   }
   // Wide bridge, short approach, and a shared stop position before the orbit.
   float u=ramp(a,b,t);
   V pre=V{-.73f*(1-u),.34f*(1-u),8.f+1.74f*(1-u)};
   float r=8.f-2.8f*sm(.58f,1.0f,turn);
   V side=V{1.37f*sm(.16f,.91f,turn),-r*sinf(turn*1.24f),r*cosf(turn*1.24f)};
   V eye=turn>.001f?side:pre;
   s.cam(eye,V{.74f*turn,0,0},35.8f+3.29f*turn,-6.f*(1-u)+turn*15.9f,.006f);
   s.point(1,signalTarget(progress)+V{0,.7f,.51f},waveform::heat*1.3f,1.21f);
 }
 V signalTarget(float a){return waveform::signalPoint(a);}
 void aperture(Stage& s,float t,Music m,int id,float p,float energy){
   auto frame=[&](float a,float b){return ramp(a,b,t);};
   auto span=[&](float a,float b){return easeMix(frame(a,b));};
   T ph=room::phoneRig();
   if(id==cut::Wake||id==cut::Ring){
     float u=frame(.26f,6.365f),pull=sm(.36f,4.12f,t),f=span(.27f,5.94f);
     bool reflect=t<3.107f;
     desk(t,m,reflect,0,0,-1,sat(.15f*(t-3.105f)));
     labLight(s,.38f);
     if(reflect)reflection(s,t,sm(0,3.105f,t),1-.94f*sm(1.69f,3.10f,t),.023f);
     float r=mix(1.09f,7.58f,pull)+1.91f*sm(4.1f,6.37f,t);
     V from=V{-.055f-1.42f*f,-.158f-.733f*f,r};
     V aim=V{-.03f-.066f*f,.19f+.57f*sm(3.7f,6.365f,t),0};
     cameraPhone(s,from,aim,39.5f+3.5f*f,mix(5.f,9.f,f),.004f+.013f*f);
     s.span=6.1;s.aimShadow=ph.p;s.point(2,ph.pt(V{.94,2.36,.42}),waveform::heat*(.07f+.697f*energy),.32f);
     s.exposed=1.08f;s.bloom=.107f;
     if(t>3.106f)s.impact=.087f*kick(t,3.105f);
     return;
   }
   if(id==cut::Glass){
    desk(t,m,true,0,0);labLight(s,.4f);reflection(s,t,.41f+.47f*p,.31f+.61f*p,.07f);
    cameraPhone(s,mix(V{-2.25f,-3.4f,6.49f},V{.02f,-.22f,1.46f},easeMix(p)),V{0,.45f-.34f*p,0},42,20-28*sm(p),.006f);
    return;
   }
   if(id==cut::Break){
    float q=frame(9.045f,11.510f);
    evidence(s,9.045f+2.46f*q,9.045f,11.505f,.041f+.398f*sm(q),.41f+energy*.49f);
    s.fov-=8.4f*sm(11.52f,11.87f,t);
    return;
   }
   if(id==cut::Lock||id==cut::Lens){
    s=bench();float u=ramp(11.805f,13.645f,t);
    float expand=.062f+.35f*sm(12.415f,12.664f,t)+.59f*sm(12.71f,13.13f,t);
    mobile::lens(c,{},sat(expand),u);
    micro::pcb(c,P(0,0,-5.9f)*S(1.6f),u);
    s.other.y=1;s.keyPower=3.28f;s.bloom=.13f;
    s.point(2,V{0,-.41f,-3.2f},waveform::aquaLight*(1.2f+energy*3.f),2.9f);
    V a=V{2.64,1.58,3.952f},b=V{5.47,1.6,6.19},d=V{.002,.005,-2.6};
    float turn=sm(12.586f,13.338f,t);
    V cam=mix(mix(a,b,sm(11.805f,12.632f,t)),V{.07f,.006f,5.6f},turn);
    cam=mix(cam,d,sm(13.289f,13.712f,t));
    s.cam(cam,mix(V{0,.03,.49},V{0,0,-5.55},sm(.52f,.931f,u)),40+12*u,-17+37*u,.005f);
    return;
   }
   if(id==cut::Board){
    s=bench();
    micro::pcb(c,{},p);micro::pcb(c,P(-7.98,2.1f,-.558f)*RZ(-.17f),.57f);
    micro::pcb(c,P(1.123f,5.04f,-.18f)*RZ(.071f),.39f);
    flow::signal(c,P(1.74,-3.15,-.21)*S(.58f)*RY(-1.64),p,.2,false);
    float u=easeMix(p,.32f);
    V aim=mix(V{-3.46f,-.91f,.32f},V{.237f,.24f,.3f},u);
    s.cam(aim+mix(V{-.8f,-2.44f,3.38f},V{-1.1f,-.7f,1.6f},sm(p)),aim,59-9*u,11-24*u,.018f);
    s.point(2,aim+V{-.08f,.12f,.32f},waveform::heat*1.81f,.56f);return;
   }
   if(id==cut::Die){
    s=bench();micro::package(c,{},.86f+.14f*sm(.013f,.43f,p),p);
    micro::substrate(c,P(-2.34f,-.36f,-.15f)*S(3.f),.852f);
    s.point(1,V{1.4f,-2.4f,4.9f},rgb(0xfff2dc)*4.6f,2.9f);
    V q=mix(V{-2.53f,-.27f,.71f},V{-.055f,.17f,.77f},p);
    s.cam(q+mix(V{-1.81f,-2.414f,4.14f},V{.033f,-.22f,.67f},p),q,47-10*sm(p),-11+24*p,.015f);
    return;
   }
   if(id==cut::Gate){
    s=bench();float u=easeMix(p,.32f);
    micro::fet(c,{},sm(.10f,.74f,u));for(int j=-3;j<=3;j++)if(j!=0)micro::fet(c,P(7.76f*j,0,-.31f),.42f+.53f*rnd(j+4));
    micro::pcb(c,P(0,0,-4.67)*S(3.91f),u);
    V look=mix(V{-1.61f,.17f,-.13f},V{2.611f,.24f,-.14f},u);
    s.cam(look+mix(V{2.9f,3.5f,7.0f},V{-2.91f,.94f,3.19f},sm(u)),look,43,-11+27*u,.012f);
    return;
   }
   if(id==cut::Strike||id==cut::Name||id==cut::Raster){
    float u=frame(17.705f,18.7f),d=sm(17.87f,18.112f,t)*(1-sm(18.16f,18.367f,t));
    float name=sm(18.024f,19.066f,t);desk(t,m,false,0,.14f,name,.4f,d);labLight(s,.87f);
    s.other.w=1;s.point(2,V{-.66f,4.23f,1.045f},rgb(0x88c6a9)*.825f,1.97f);
    V eye=mix(V{2.43f,1.76f,3.91f},V{2.16f,5.56f,10.88f},inout(u));
    V target=mix(V{.92f,-3.42f,1.83f}+room::terminalRig().p,V{0,4.03f,0},sm(17.731f,18.774f,t));
    float advance=span(18.7f,21.62f),q=span(21.365f,23.435f);
    eye=mix(eye,V{-.51f,4.06f,6.8f},advance);
    eye=mix(eye,V{1.93f,3.927f,.187f},q);
    target=mix(target,V{1.826f,3.886f,-.112f},q);
    s.cam(eye,target,34.f+m.bass*.61f-4.8f*q,mix(-7.f,1.3f,advance)-q*17,.006f+.018f*q);
    s.keyPower=4.41f;s.streak=.035f;s.bloom=.126f;s.exposed=1.02f;
   }
 }
 #include "second.inc"
 #include "assets.inc"
 Stage shoot(float t,float center,int force=-1){
   c.reset();Music a=sound.at(center);
   int slot=force<0?cut::which(lroundf(center*60)):force;
   float start=cut::cuts[slot]/60.f,end=cut::cuts[slot+1]/60.f;
   float p=ramp(start,end,t);
   float energy=sat(.292f*a.attack+.264f*a.kick+.69f*musical(t));
   Stage s=bench();
   if(slot<=cut::Raster)aperture(s,t,a,slot,p,energy);
   else sequence(s,t,a,slot,p,energy);
   timing(s,t,a);printExposure(s,t);
   return s;
 }
};
}
