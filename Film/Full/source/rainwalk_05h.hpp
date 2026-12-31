#pragma once
#include "labstreet.hpp"
#include "weatherplay.hpp"

// 原点与 05g 雨街一致。二层内门之外，转向 −Z 就是同一条窄梯。
namespace season {
namespace route=rain::parasol;
static_assert(route::floor2==blocklab::floor2 && route::sill==blocklab::landing::sill);
static_assert(route::first==blocklab::landing::first && route::steps==blocklab::landing::steps
              && route::tread==blocklab::landing::tread);
constexpr float jamb=blocklab::inner-blocklab::entryX,top=blocklab::floor2;
constexpr float left=4.474f,right=5.516f;
inline T nameplate(){return P(.557f,top+1.347f,4.909f)*RY(-piF*.5f);}
inline void build(Cast& c){
   using namespace blocklab::detail;
   weatherPanel(c);
   // 保留片头整楼的网格。只把隔墙在梯顶处的尾端收短，为通往平台的门洞留出净宽。
   Geo shell=c.all.at(c.names.at("bl36_wetShell")).geo;
   for(auto& v:shell.v)if(fabsf(v.p.z-blocklab::back)<.001f &&
        fabsf(fabsf(v.p.x-blocklab::inner)-.067f)<.001f && v.p.y>=top-.001f)v.p.z=left;
   c.make("rn26_stairShell",std::move(shell));
   Geo g;
   constexpr float back=blocklab::back,ceiling=blocklab::ceiling;
   auto wall=[&](float x,float a,float b,float y){
      g.block({x,.5f*(y+ceiling),.5f*(a+b)},{.132f,ceiling-y,b-a},paint);
   };
   wall(jamb,right,back,top);
   wall(jamb,left,right,top+2.094f);
   wall(.651f,4.443f,back,top);
   for(float z:{left,right}){
      g.block({jamb,top+1.053f,z},{.183f,2.106f,.052f},jade,.004f);
      g.block({jamb-.093f,top+1.053f,z},{.015f,2.104f,.029f},steelBlue,.003f);
   }
   g.block({jamb,top+2.086f,.5f*(left+right)},{.182f,.067f,right-left+.052f},jade,.004f);
   g.block({jamb,top+.004f,.5f*(left+right)},{.163f,.008f,right-left},tin,.002f);
   // 开向平台的门扇。合页在远侧，喇叭锁和小玻璃窗朝向室内。
   T leaf=P(jamb+.044f,top,right-.038f)*RY(-1.537f);
   g.box(leaf*P(0,1.035f,-.475f),{.041f,2.061f,.944f},jade,.004f);
   g.box(leaf*P(-.021f,1.435f,-.482f),{.024f,.834f,.773f},steelBlue,.003f);
   g.box(leaf*P(-.035f,1.435f,-.482f),{.008f,.763f,.711f},Paint{rgb(0x779397),.231f,.338f,.021f},.002f);
   for(float h:{.231f,.943f,1.864f})g.disc(rain::up({jamb+.075f,top+h,right-.041f}),.014f,.136f,brass,14);
   T lock=leaf*P(-.043f,.976f,-.829f)*RY(-.5f*piF);
   g.disc(lock,.061f,.013f,tin,24,.003f);
   g.disc(lock*P(0,0,.032f),.019f,.061f,brass,18);
   g.disc(lock*P(0,0,.072f),.039f,.037f,brass,21,.008f);
   for(int k=0;k<9;k++)g.box(leaf*P(-.023f,.209f+.024f*k,-.479f),{.007f,.012f,.481f},dark);
   // 开门可见梯顶的 2F 门牌，电灯开关仍留在实验室内侧。
   T badge=nameplate();
   g.box(badge*P(0,0,-.015f),{.679f,.157f,.034f},steelBlue,.005f);
   g.box(badge*P(0,0,.003f),{.665f,.142f,.006f},paper,.003f);
   g.box(badge*P(-.264f,0,.007f),{.133f,.138f,.003f},jade);
   for(float x:{-.315f,.315f})bolt(g,badge*P(x,0,.009f),.0057f);
   T lightSwitch=P(jamb-.091f,top+1.157f,left-.117f)*RY(-piF*.5f);
   g.box(lightSwitch*P(0,0,0),{.079f,.139f,.044f},tin,.006f);
   for(float y:{-.0265f,.0265f})g.box(lightSwitch*P(0,y,.023f)*RX(.08f),{.063f,.039f,.009f},white,.004f);
   for(int j=0;j<5;j++)for(int k=0;k<5;k++){
      g.block({-.477f+.235f*j,top+.00073f,4.461f+.231f*k},{.232f,.00145f,.228f},
              mortar.shade(1.02f+.16f*rnd(k+j*5)));
   }
   g.block({.571f,top+.063f,5.29f},{.036f,.126f,1.686f},steelBlue);
   g.block({.575f,top+.592f,5.294f},{.023f,1.179f,1.691f},mortar.shade(.713f));
   g.rod({.554f,top+1.174f,4.443f},{.554f,top+1.174f,6.14f},.008f,tin,10);
   g.block({.539f,top+1.861f,4.925f},{.086f,.235f,.61f},steelBlue,.009f);
   g.block({.491f,top+1.862f,4.926f},{.037f,.194f,.561f},lamp,.009f);
   for(int i=0;i<7;i++)g.block({.467f,top+1.861f,4.68f+.082f*i},{.016f,.21f,.009f},tin);
   c.make("rn26_landing",std::move(g));
   // 三条相距不足一像素的止滑细槽在俯看时并成连续的磨砂防滑面。
   Geo grip;
   for(int i=0;i<blocklab::landing::steps;++i){
      float z=blocklab::landing::first+i*blocklab::landing::tread;
      float y=blocklab::landing::sill+(i+1)*blocklab::landing::rise;
      grip.block({0,y+.00221f,z+.0128f},{1.119f,.00142f,.0221f},mortar.shade(.354f));
   }
   c.make("rn26_tread",std::move(grip));
}
inline void upstairs(Cast& c,float t){
   if(t<33.74f)c.show("rn26_tread");
   if(t>=31.45f)return;
   auto& walls=c.all.at(c.names.at("bl36_wetShell")).inst;
   auto& exit=c.all.at(c.names.at("rn26_stairShell")).inst;
   exit.swap(walls);
   c.show("rn26_landing");
   if(t>=30.612f)return;
   T f=P(-blocklab::entryX,top,0);
   for(auto n:{"bl36_interior","bl36_floor"})c.show(n,f);
   c.show("bl36_storage",f*P(1.431f,0,2.249f)*RY(-.5f*piF));
   T cart=f*P(.892f,0,3.779f)*RY(-.987f);
   c.show("bl36_gear",cart);
   c.show("lab5_scope",cart*P(-.139f,.90888f,-.005f)*S(.053f));
   auto table=f*P(-.941f,0,5.82f)*RY(piF);
   c.show("bl36_kitchen",table);c.show("bl36_microwave",table*P(-.597f,.874f,0));
   letter::put(c,nameplate()*P(-.264f,0,.011f)*S(.102f),U"2F",letter::Milk,.591f);
   letter::put(c,nameplate()*P(.061f,.002f,.008f)*S(.496f),U"未来ガジェット研究所",letter::Paper,.111f);
}
inline void play(Cast& c,Stage& s,float t){
   upstairs(c,t);
   V eye=route::eye(t);
   float see=sm(24.57f,25.111f,t),lower=sm(route::lowerAt,29.365f,t),read=see*(1-lower);
   float entry=sm(28.723f,29.365f,t),away=sm(29.554f,30.345f,t);
   float street=sm(32.68f,34.61f,t),landing=sm(29.881f,31.554f,t);
   // 先看伞篓。伞柄升起来时让它自己穿过画幅，视线只微微抬起，提前转向第一阶。
   constexpr V handle={.049f,.876f,0};
   V hook=route::pose(t).pt(handle);
   V basket=unit(route::pose(route::liftAt).pt(handle)-route::eye(route::liftAt));
   V down=unit(V{.016f,-1.194f,-1.f});
   V head=unit(mix(basket,unit(V{.717f,-.551f,-.731f}),sm(route::liftAt,29.696f,t)));
   if(t<route::lowerAt)head=unit(V{sinf(1.234f),-.309f,-cosf(1.234f)});
   head=unit(mix(head,down,away));
   head=unit(mix(head,unit(V{.076f,-.387f,-1.f}),street));
   float fov=53.f+2.f*entry+9.f*away-7.f*street;
   float roll=-.57f+1.26f*entry-1.19f*away+.32f*sinf(2.47f*t);
   float dist=mix(1.766f,len(hook-eye),lower);
   dist=mix(dist,2.273f,away);
   float near=sm(meteo::selectAt,26.295f,t);
   if(t<29.415f){
      T subject=P(eye)*RY(-1.287f);
      V offset=mix(V{-.112f,-.221f,-.356f},V{-.056f,-.144f,-.302f},see);
      float press=sm(25.859f,meteo::selectAt,t)*(1-sm(meteo::selectAt,26.137f,t));
      offset+=V{.001f,-.004f,-.009f}*press;
      // 向左下移后再收回身侧，俯身看伞时手机已在视锥后方。
      V pocket={-.224f,-.51f,.445f*lower};
      offset+=pocket*lower;
      offset+=V{.003f*sinf(5.42f*t),.0035f*cosf(4.33f*t),.0012f*sinf(6.33f*t)};
      float bank=.077f-.061f*near+.28f*lower+.028f*sinf(3.11f*t)+.022f*press;
      T phone=subject*P(offset)*face(-offset)*RX(-.111f-.375f*lower)*RY(.035f)*RZ(bank)*S(phoneScale);
      forecast(c,phone,t);
      float scan=sm(26.625f,27.465f,t);
      V focus=phone.pt({.041f*sinf(3.14f*t),livecall::y0+.163f*near-.217f*scan,livecall::faceZ});
      V glance=focus-subject.v(pocket)*lower;
      head=unit(mix(head,unit(glance-eye),read));
      fov=mix(fov,22.61f-3.11f*near+.79f*scan,read);
      dist=mix(dist,len(focus-eye),sm(24.517f,25.081f,t)*(1-lower));
      roll=mix(roll,.63f,read);
   }
   float steps=route::stride(t);
   float gait=sinf(piF*route::steps*steps);
   s.cam(eye,eye+head*dist,fov,roll+.305f*gait,.0038f-.0023f*read,dist);
   s.aimShadow=eye+head*mix(.446f,1.793f,away);
   s.span=mix(3.353f,4.717f,away)-2.7f*read;
   s.depth=mix(.019f,.064f,street);s.env=mix(.542f,.713f,street);
   s.shafts=.022f+.089f*street;s.bloom=.061f+.036f*street;
   s.streak=.016f+.025f*street;s.grain=.744f;
   s.keyPower=mix(1.57f,3.08f,street);s.exposed=mix(.839f,.951f,street);
   float mid=sm(30.71f,33.351f,t);
   s.point(0,mix(V{-2.08f,5.437f,4.615f},V{.127f,3.449f,2.807f},landing),
           rgb(0xffc791)*3.84f,mix(2.085f,1.57f,landing));
   s.point(1,mix(V{.19f,4.923f,4.885f},V{-.125f,1.691f,-.712f},landing),
           mix(rgb(0xffc784)*2.96f,rgb(0x9edfff)*3.125f,landing),.896f+1.331f*landing);
   s.point(2,mix(mix(V{-2.417f,4.285f,3.544f},V{-.29f,4.423f,4.178f},entry),
                  V{.215f,2.072f,1.176f},mid),
           mix(rgb(0xa3d3ed)*2.312f,rgb(0xffbb77)*3.31f,landing),1.362f);
}
} // namespace season
