#pragma once
#include "../../source/look.hpp"
#include "cels.hpp"
#include "travel.hpp"
#include "../../source/lab.hpp"

// 30 号。单位约为一分米。第一次俯看桌面，第二次平视柜里的纪念盒。
// 两个场景的 +Z 都朝向观看者，所有印字都附着在实体上。
namespace maho {
constexpr float first=102.70f, leaf=108.025f, erase=110.76f;
constexpr float archive=123.91f, back=126.28f, divide=129.16f, empty=131.66f, cutaway=134.82f;
const Paint dark{rgb(0x111f26),.43f,.18f,0,Shell},ironBlue{rgb(0x3a5664),.31f,.61f,0,Alloy},
  nickel{rgb(0x98a6a4),.26f,.84f,0,Alloy},brassEdge{rgb(0xc2945b),.30f,.76f,0,Alloy},
  amber{rgb(0xa35536),.55f,.05f,0,Fabric},teal{rgb(0x296369),.44f,.21f,0,Shell},
  benchTop{rgb(0x375058),.55f,.15f,0,Shell},walnut{rgb(0x673930),.53f,.08f,0,Rock},
  cloth{rgb(0x2a3c46),.71f,.03f,0,Fabric},linen{rgb(0xb4a182),.73f,.04f,0,Fabric},
  stock{rgb(0xe2d8b8),.74f,.018f,0,Stone},card{rgb(0xfcf0d2),.68f,.025f,.075f,Stone},
  ink{rgb(0x2c3740),.56f,.04f,0,Plain},faded{rgb(0x827666),.68f,.03f,0,Plain},
  stain{rgb(0x80513e),.47f,.045f},carmine{rgb(0x9b3527),.38f,.12f,0,Shell},
  acetate{rgb(0xd2f1eb),.16f,.085f,0,24},sepia{rgb(0x986e4d),.68f,.015f};
inline float phase(float t,float a,float b){return inout(ramp(a,b,t));}
inline T ledger(){return P(.028f,-.10f,.015f)*RZ(-.058f);}
inline T leftRight(int i){return ledger()*P(i?1.164f:-1.164f,0,.155f);}
inline T name(int i,float /*t*/){
 return leftRight(i)*P(0,.739f,.016f)*S(1.43f);
}
inline T overlay(float t){
 // 先沿桌沿绕开右侧杯身和奶球，进入两只杯子之间后才转向书页。
 // 末端斜角与纸面间隙沿用原定位，不能把覆盖位置连同入场轨迹一起移走。
 float d=1-phase(t,105.69f,108.135f);
 float age=std::max(t-108.096f,0.f);
 float tap=.027f*expf(-8.f*age)*fabsf(sinf(26.f*age));
 return leftRight(1)*P(3.8f*d,-.67f*d-1.67f*d*(1-d),.031f+.94f*d+tap)*RZ(.019f-.37f*d)*RY(-.30f*d);
}
// 上胶后的窄修正条沿着橡胶辊展开，尾端保留两道褐色压痕。
inline T correction(){return P(.881f,.739f,.018f);}
inline float exposedLength(float t){
 // 到最后一个字前慢下来，余下的一小截要到第二次才压平。稍停，全部收回。
 float f=.72f*phase(t,erase,111.28f)+.28f*phase(t,111.36f,111.74f);
 // 先收紧一小段纸，再放松。第一次行程在姓名右沿之外。
 float take=.041f*phase(t,108.655f,109.15f)*(1-phase(t,109.495f,109.835f));
 return .063f+take+1.683f*f*(1-phase(t,112.17f,112.96f));
}
inline T mask(float t){
 float w=exposedLength(t);
 return overlay(t)*correction()*P(-w*.5f,0,0)*S(w,1,1);
}
inline T reel(float t){
 float w=exposedLength(t),u=(w-.063f)/1.683f;
 float r=sqrtf(.126f*.126f-u*(.126f*.126f-.063f*.063f));
 return overlay(t)*correction()*P(-w,0,r+.002f)*RX(1.5708f)*RZ(-2.f*(w-.063f)/(.126f+r))*S(r,r,1);
}
inline T memoryBox(){return P(0,-.064f,.12f)*RZ(.0135f);}
inline T panel(int i,float t){
 float s=i?1.f:-1.f;
 float apart=phase(t,128.75f,131.94f);
 float open=1-phase(t,i?124.41f:124.07f,i?125.935f:125.43f);
 float angle=(i?.102f:.086f)+.284f*apart+(i?.22f:.207f)*open;
 return memoryBox()*P(.045f*s,.033f,.09f)*RY(-s*angle)*P(s*1.267f,0,0);
}
// 纸边上的签名不随护套离开。整张合影绕上沿朝外翻起，露出背后的瓷杯。
inline T contact(){return P(.011f,.08f,.089f)*P(-.012f,.082f,.032f)*RZ(.025f);}
constexpr float photoWidth=1.541f,photoHeight=.802f,axisHeight=.416f;
inline float flapAngle(float t){
 float preload=phase(t,127.12f,127.67f);
 float swing=phase(t,127.587f,128.485f);
 float a=std::max(0.f,t-128.455f);
 return .103f*preload+2.892f*swing+.113f*expf(-13.7f*a)*sinf(34.f*a);
}
inline T flap(float t){
 return panel(0,t)*contact()*P(0,axisHeight,.052f)*RX(-flapAngle(t))*P(0,-axisHeight,0);
}
inline T coffeePhoto(float t){return flap(t)*P(0,0,.0094f);}
inline void original(Cast& c,float t){
 // 保持原始长宽比，保留画顶、两个人和纸杯，只舍掉相片最下沿的桌脚。
 constexpr float dv=photoHeight/photoWidth*(16.f/9.f);
 cel::ink(c,coffeePhoto(t),photoWidth,photoHeight,"SG0_EV048A",0,.011f,1,.011f+dv,1.31f,1,1);
}

inline T albumFront(){return memoryBox()*P(0,-1.429f,1.271f);}
inline T partition(float t){
 // 隔片从盒脊升起，绕开相片，末尾只让透明边经过镜头。
 return memoryBox()*P(0,0,.245f)*RY(1.073f*(1-phase(t,127.44f,129.14f)));
}
// 名称印在会议资料左上角、旧盒前面的小铜框内。不要把歌词写入这些道具。
inline T heading(float t){
 if(t<archive)return leftRight(0)*P(-.048f,1.272f,.015f)*S(1.747f);
 return albumFront()*P(-.826f,0,.048f)*S(1.787f);
}

// 98.82—102.70：先看杯中同心波，越过杯沿后，记录本与另一只杯才入画。
constexpr float intro=98.82f,rimTime=100.111f;
constexpr float coffeeLift=.34f;
inline bool printedCups(float t){return t*60.f>=5928.5f;}
constexpr V tea={-3.12f,1.245f,.514f};
constexpr int annuli=138;
constexpr float liquidRadius=.4038f;
inline float level(float r,float t){
  float height=.0216f*expf(104.f*(r-liquidRadius));
  auto pulse=[=](float trigger,float w,float velocity){
    float age=t-trigger;if(age<0.f||age>1.61f)return 0.f;
    float x=(r-age*velocity)/.077f;
    float reflected=(2*liquidRadius-r-age*velocity)/.077f;
    auto ripple=[](float u){return expf(-.55f*u*u)*cosf(4.14f*u);};
    float damp=sm(0,.036f,age)*expf(-1.69f*age)*(1-sm(1.42f,1.61f,age));
    return w*damp*(ripple(x)+.42f*ripple(reflected))*(1-sm(.361f,.404f,r));
  };
  return height+pulse(98.789f,.0088f,.631f)+pulse(99.153f,.0067f,.578f)+pulse(99.666f,.0044f,.605f);
}
inline void makeLiquid(Cast& c){
  Paint coffee{rgb(0x3e2017),.207f,.133f,.023f,Crystal};
  Geo still;
  for(int i=0;i<annuli;i++){
    float a=liquidRadius*i/annuli,b=liquidRadius*(i+1)/annuli;
    Geo ring;
    ring.lathe({},{{a,0},{b,1}},coffee,148);
    // 扰动源偏离杯心。波峰向壁面靠近时，半径递进到杯内的真实轮廓。
    for(auto& v:ring.v){
      V xy={v.p.x,v.p.y,0};
      float r=len(xy)/liquidRadius,angle=atan2f(xy.y,xy.x);
      V offset=V{.046f,-.017f,0}*(1.f-r*r);
      v.p.xyz+=offset+xy*(.056f*sinf(3*angle+.56f*r)+.031f*cosf(5*angle-1.73f*r))*r*(1-r);
    }
    float lo=level(a,first),hi=level(b,first);
    still.add(ring,P(tea+Z*lo)*S(1,1,std::max(hi-lo,1.e-8f)));
    c.make("mh30_wave"+std::to_string(i),std::move(ring));
  }
  c.make("mh30_still",std::move(still));
}
inline void pour(Cast& c,float t){
  float lift=printedCups(t)?coffeeLift:0.f;
  if(t>101.28f){c.show("mh30_still",P(0,0,lift));return;}
  float prev=level(0,t);
  for(int i=0;i<annuli;i++){
    float h=level(liquidRadius*(i+1)/annuli,t);
    float slope=h-prev;
    if(fabsf(slope)<1.e-8f)slope=copysignf(1.e-8f,slope);
    c.show("mh30_wave"+std::to_string(i),P(tea+Z*(prev+lift))*S(1,1,slope));
    prev=h;
  }
}
struct Approach{float time;V eye,aim;float fov,bank,aperture;};
inline Approach closeup(float t){
  constexpr Approach keys[]={
    {intro,{-3.138f,1.094f,1.293f},{-3.115f,1.246f,.514f},36.8f,-6.13f,.00155f},
    {99.424f,{-3.212f,1.010f,1.36f},{-3.112f,1.189f,.514f},38.7f,-2.61f,.00145f},
    {99.827f,{-3.171f,.89f,1.413f},{-3.087f,1.051f,.598f},39.1f,.96f,.00164f},
    {rimTime,{-3.04f,.784f,1.353f},{-3.097f,.867f,.812f},41.52f,2.13f,.00116f},
    {100.49f,{-2.96f,-.086f,1.307f},{-3.119f,1.11f,.491f},41.1f,3.56f,.0036f},
    {100.855f,{-2.531f,-.981f,1.545f},{-2.736f,.866f,.372f},44.27f,3.17f,.0054f},
    {101.37f,{-1.67f,-2.54f,2.504f},{-1.278f,.784f,.203f},42.91f,-1.411f,.0092f},
    {101.912f,{-1.101f,-4.788f,4.672f},{-.212f,.871f,.382f},45.51f,-4.11f,.0135f},
    {first,{-1.248f,-5.62f,5.29f},{-.15f,.934f,.42f},44.f,-4.5f,.018f}};
  constexpr int n=int(std::size(keys));
  int j=0;while(j<n-2&&t>keys[j+1].time)j++;
  auto a=keys[std::max(0,j-1)],b=keys[j],d=keys[j+1],e=keys[std::min(n-1,j+2)];
  float h=d.time-b.time,u=ramp(b.time,d.time,t);
  auto blend=[&](auto A,auto B,auto D,auto E,auto after){
    auto l=(D-A)*(h/(d.time-a.time)),r=(E-B)*(h/(e.time-b.time));
    if(j==n-2)r=after*(h/(leaf-first));
    return B+(D-B)*sm(u)+l*(u*sq(1-u))+r*(sq(u)*(u-1));
  };
  return {t,blend(a.eye,b.eye,d.eye,e.eye,(V{.69f,-2.63f,6.04f}-keys[n-1].eye)*.48f),
    blend(a.aim,b.aim,d.aim,e.aim,V{.17f,.428f,.15f}-keys[n-1].aim),
    blend(a.fov,b.fov,d.fov,e.fov,-6.f),blend(a.bank,b.bank,d.bank,e.bank,2.69f),
    blend(a.aperture,b.aperture,d.aperture,e.aperture,-.009f)};
}
inline void cupLight(Stage& s,float t,Music m){
  auto cam=closeup(t);
  // 纸杯比书桌瓷杯高 34 毫米，镜头与液面一起升高，经过卷口再回到原机位。
  if(printedCups(t)){
     V lift=Z*coffeeLift*(1-phase(t,100.405f,102.540f));
     cam.eye+=lift;cam.aim+=lift;
  }
  float near=1-sm(100.28f,102.57f,t);
  float back=sm(99.13f,99.66f,t)*(1-sm(100.21f,101.74f,t));
  s.aimShadow=cam.aim;s.span=mix(6.44f,1.384f,near);
  s.bloom+=near*(.012f+.021f*m.air);
  s.key=mix(s.key,rgb(0xffc48b),near*.47f);
  s.point(1,mix(s.lamp[1],V{-3.033f,1.893f,2.869f},near),
      mix(s.radiance[1],rgb(0xffc17d)*(1.007f+.11f*m.kick),near),mix(s.lr[1],1.51f,near));
  s.point(2,mix(s.lamp[2],V{-2.728f,-.341f,.851f},near),
      mix(s.radiance[2],rgb(0x91c3d3)*(1.684f+2.39f*back),near),mix(s.lr[2],1.225f,near));
  s.cam(cam.eye,cam.aim,cam.fov,cam.bank,cam.aperture);
}
namespace model {
inline void sheet(Geo& g,T p,float w,float h,Paint m){
 V x=p.x*(.5f*w),y=p.y*(.5f*h);
 g.plane(p.p-x-y,p.p+x-y,p.p+x+y,p.p-x+y,p.z,m);
}
inline void line(Geo& g,T t,float x,float y,float w,float h,Paint m){
 sheet(g,t*P(x,y,0),w,h,m);
}
inline void screw(Geo& g,T t,float r){
 g.disc(t,r,.020f,nickel,20,.004f);
 g.box(t*P(0,0,.0103f)*RZ(-.36f),{r*1.56f,r*.24f,.002f},dark);
}
inline void scuffs(Geo& g,T t,float w,float h,int count,Paint m){
 for(int k=0;k<count;k++){
   T q=t*P(w*(rnd(k+241)-.5f),h*(rnd(k*3+211)-.5f),.0003f*k/count)*RZ((rnd(k+536)-.5f)*.37f);
   sheet(g,q,.023f+.195f*sq(rnd(88+k)),.002f+.004f*rnd(k*19+3),m.shade(.6f+.57f*rnd(356+k)));
 }
}
inline void ferrule(Geo& g,T t,float w,float h,Paint tone){
 g.box(t,{w+.095f,h+.082f,.044f},tone,.018f);
 g.box(t*P(0,0,.027f),{w,h,.014f},card,.005f);
 for(float s:{-1.f,1.f}){
   g.box(t*P(s*(w*.5f-.026f),0,.038f),{.053f,h+.028f,.012f},tone,.004f);
   screw(g,t*P(s*(w*.5f-.024f),0,.048f),.015f);
 }
}
inline void chair(Geo& g,T t,bool left){
 Paint vinyl=left?teal:amber;
 g.box(t*P(0,0,-2.49f),{3.75f,3.37f,.56f},vinyl,.216f);
 g.box(t*P(0,0,-2.78f),{3.5f,3.1f,.23f},dark,.082f);
 for(float s:{-1.f,1.f}){
   V u=t.pt({1.21f*s,1.14f,-2.74f}),v=t.pt({1.21f*s,1.83f,1.12f});
   g.rod(u,v,.081f,nickel,16);g.bead(v,.082f,nickel,16,8);
   g.rod(t.pt({1.27f*s,-1.13f,-2.84f}),t.pt({1.54f*s,-1.43f,-7.86f}),.082f,nickel,12);
 }
 T q=t*P(0,1.53f,1.1f)*RX(-.138f);
 g.box(q,{3.78f,.44f,2.02f},dark,.168f);
 g.box(q*P(0,-.137f,0),{3.65f,.356f,1.87f},vinyl,.132f);
 for(float s:{-1.f,1.f}){
   g.rod(q.pt({s*1.51f,-.31f,-.73f}),q.pt({s*1.51f,-.31f,.73f}),.011f,vinyl.shade(.51f),7);
   screw(g,q*P(s*1.62f,-.305f,-.68f)*RX(1.571f),.052f);
 }
}
inline void mug(Geo& g,T t,bool left,bool liquid=false){
 Paint glaze=left?Paint{rgb(0x246b70),.256f,.082f,0,Porcelain}:Paint{rgb(0xe9dbbd),.302f,.045f,.106f,Porcelain};
 Paint ceramic{rgb(0xe7d7b6),.30f,.044f,left?.0f:.084f,Porcelain};
 float r=left?.468f:.406f,h=left?.850f:1.038f;
 float foot=r*(left?.76f:.73f);
 g.lathe(t,{{foot-.04f,0},{foot,0},{foot,.052f},{r-.081f,.067f},{r-.023f,.124f},{r,.20f},{r,h-.040f},{r-.005f,h-.014f},{r-.020f,h}},glaze,96,0,tau,true);
 g.lathe(t,{{r-.020f,h},{r-.037f,h},{r-.058f,h-.018f},{r-.064f,h-.043f},{r-.064f,.191f},{r-.12f,.140f},{0,.14f}},ceramic,96,0,tau,true);
 g.ring(t*P(0,0,h-.085f),r-.002f,r+.002f,.014f,left?brassEdge:teal,96);
 if(!left)g.ring(t*P(0,0,h-.132f),r-.002f,r+.002f,.026f,teal,96);
 // 旧液痕的边缘沿釉面断开，只有几滴在内壁留下短小的竖迹。
 for(int k=0;k<3;k++){
   float z=h-.150f-.052f*k;
   auto boundary=[=](float a){return z+.0038f*sinf(7*a+k)+.0021f*cosf(13*a+k*.351f);};
   for(int n=0;n<7;n++){
     float start=.29f*k+.898f*n;
     float length=.24f+.627f*rnd(k*77+n+61);
     g.patch([=](float u,float v){
       float a=start+length*u;
       float w=(.0029f+.003f*sq(sinf(11.f*a)))*(.08f+.92f*sinf(piF*u));
       return t.pt(polar(a)*(r-.065f)+Z*(boundary(a)+w*v));
     },28,1,stain.shade(1.31f+.52f*rnd(k*226+n)));
     for(int i=0;i<4;i++){
       float a=start+length*rnd(341+n*47+i);
       float h=.0029f+.0076f*rnd(k*223+n*3+i);
       g.ball(t*P(polar(a)*(r-.0648f)+Z*(boundary(a)-.53f*h))*RZ(a)*S(.00045f,.0013f+.0031f*rnd(287+i),h),stain.shade(1.31f),10,5);
     }
   }
 }
 // 杯唇最窄的平面只在 r-.037 到 r-.020 之间。淡色渍从瓷口向内壁晕开。
 const float origin=left?1.177f:4.954f;
 size_t lip=g.v.size();
 for(int j=0;j<3;j++){
   float at=origin+(j==0?-.093f:j==1?.102f:.187f);
   float span=j==0?.204f:j==1?.084f:.023f;
   auto edge=[=](float u,float v,float z){
     float a=at+span*(u-.5f);
     float n=.024f*sinf(97*u+3*j)+.021f*cosf(169*u+j);
     float o=.36f+.096f*sinf(u*7+j)+.038f*sinf(21*u+j);
     float w=sqrtf(std::max(.00005f,sinf(piF*u)))*(.247f+.038f*sinf(u*19)+n);
     return t.pt(polar(a)*(r-.0358f+.0149f*(o+w*(1-2*v)))+Z*(h+z));
   };
   g.patch([=](float u,float v){return edge(u,v,.00042f);},88,2,
           Paint{rgb(0xc88f5e),.401f,.024f,.069f,Porcelain});
   for(int e=0;e<2;e++){
     for(int k=0;k<4;k++){
       float lo=(.246f*k+.014f*rnd(k*70+3)),span=.118f+.13f*rnd(k*17+123+j);
       g.patch([=](float u,float v){
         float w=sinf(u*piF)*(.128f+.04f*sinf(17*u));
         return edge(lo+span*u,e+(1-e*2)*w*v,.00072f);
       },19,1,stain.shade(1.28f+.78f*rnd(186+j*32+k)).light(.217f));
     }
   }
 }
 // 细窄附着层按下方杯唇平面的法线受光，避免接近零的切向量造成黑边。
 for(size_t k=lip;k<g.v.size();++k)g.v[k].n=to4(unit(t.z));
 for(int j=0;j<37;j++){
   float a=origin+.473f*(rnd(177+j*4)-.5f),r1=r-.035f+.011f*rnd(319+j);
   float q=.00038f+.00128f*sq(rnd(67*j+443));
   g.ball(t*P(polar(a)*r1+Z*(h+.00061f))*RZ(a)*S(q,q*(.577f+2.984f*rnd(j+31)),.00036f),
          stain.shade(1.3f+.99f*rnd(j*5+151)),8,4);
 }
 float fill=left?.51f:.184f;
 Paint coffee{rgb(left?0x321b16:0x804324),.124f,.32f,0,Crystal};
 if(!liquid)g.lathe(t,{{r-.064f,fill+.022f},{r-.079f,fill+.003f},{r-.147f,fill},{0,fill}},coffee,96,0,tau,true);
 for(int i=0;i<(liquid?64:17);i++){
   float center=left?(.904f+(i%3)*1.937f):2.783f;
   float theta=center+.249f*(rnd(i+413)+rnd(i*11+279)-1);
   float a=.0025f+.0092f*sq(rnd(222+i));
   float radius=r-.073f-.038f*rnd(i+17);
   float rise=liquid?level(radius,102.70f):.002f;
   T p=t*P(polar(theta)*radius+Z*(fill+rise+.0006f));
   Paint foam{rgb(0x91643d),.207f,.084f,.039f,Crystal};
   g.ball(p*S(a,a,.437f*a),foam.shade(.629f+.34f*rnd(i+144)),16,8);
   if(liquid)g.ring(p*P(0,0,.001f),a*.811f,a,.0011f,foam.shade(1.82f),16);
 }
 auto handle=[=](float u){float theta=(u-.5f)*piF;
   return t.pt({r+.027f+(left?.327f:.293f)*cosf(theta),0,h*(.535f+.307f*sinf(theta))});};
 g.curve(handle,left?.079f:.062f,glaze,56,16);
 // 接头在壁厚内收口；内沿不得穿过 r-.064 的白瓷表面。
 for(float a:{0.f,1.f})g.ball(P(handle(a))*S(.086f,.086f,.103f),glaze,28,14);
 for(int i=0;i<(left?65:21);i++){
   float angle=tau*rnd(i*5+316),rad=.004f+.007f*rnd(i*9+557);
   V p=polar(angle)*r+Z*(.231f+rnd(i*2+36)*(h-.4f));
   g.ball(t*P(p)*RZ(angle)*S(.0019f,rad,rad),glaze.shade(.49f),5,3);
 }
}
#include "paper.inc"
inline void scope(Geo& g,T t){
 Paint bone{rgb(0xc0b799),.44f,.13f,0,Shell};
 g.box(t*P(0,0,.107f),{1.46f,1.67f,.202f},bone,.078f);
 g.disc(t*P(0,-.20f,.254f),.38f,.137f,dark,40,.021f);
 g.disc(t*P(0,-.20f,.323f),.254f,.007f,lit(rgb(0x88ede5),1.21f),40);
 g.curve([=](float u){float a=(u-.5f)*piF;return t.pt({0,.36f+.39f*cosf(a),1.32f+1.19f*sinf(a)});},.198f,bone,38,14);
 g.box(t*P(0,-.20f,.78f),{1.35f,1.11f,.14f},dark,.032f);
 g.box(t*P(.10f,-.19f,.866f),{.80f,.27f,.019f},ironBlue,.006f);
 for(float s:{-1.f,1.f}){
   g.rod(t.pt({.28f*s,.24f,.874f}),t.pt({.23f*s,-.22f,.88f}),.021f,nickel,10);
   T dial=t*P(s*.31f,.60f,1.15f)*RY(s*1.5708f);
   g.disc(dial,.27f,.35f,dark,36,.027f);
   g.disc(dial*P(0,0,.185f),.172f,.11f,nickel,40,.012f);
   for(int k=0;k<32;k++)g.box(dial*RZ(tau*k/32)*P(.27f,0,0),{.012f,.019f,.275f},ironBlue);
 }
 g.rod(t.pt({0,.34f,2.41f}),t.pt({0,-.20f,2.41f}),.22f,bone,24);
 g.disc(t*P(0,-.20f,2.23f),.259f,.57f,bone,36,.031f);
 g.disc(t*P(0,-.20f,1.90f),.372f,.151f,dark,36,.021f);
 for(int i=0;i<3;i++){
   T obj=t*P(0,-.20f,1.869f)*RZ(tau*i/3)*P(.19f,0,0)*RY(-i*.13f);
   g.disc(obj*P(0,0,-.232f),.116f,.461f,nickel,24,.011f);
   g.disc(obj*P(0,0,-.36f),.119f,.042f,i?teal:carmine,24);
   g.disc(obj*P(0,0,-.51f),.085f,.13f,dark,20);
 }
 T tube=t*P(0,-.20f,2.49f)*RX(.51f);
 g.disc(tube*P(0,0,.345f),.162f,.719f,dark,32,.025f);
 g.disc(tube*P(0,0,.695f),.19f,.163f,ironBlue,32,.02f);
 g.ring(tube*P(0,0,.78f),.09f,.19f,.057f,dark,32,.01f);
 g.disc(tube*P(0,0,.789f),.09f,.022f,gem(rgb(0x26676d),.17f),26);
}
inline Geo room(){
 Geo g;
 g.block({0,-.02f,-.221f},{15.45f,6.71f,.41f},walnut,.097f);
 g.block({0,0,-.026f},{15.32f,6.58f,.052f},benchTop,.024f);
 scuffs(g,P(0,0,.0008f),14,6,530,benchTop.shade(.72f));
 for(float s:{-1.f,1.f}){
   g.block({s*6.13f,0,-3.64f},{.39f,5.14f,6.55f},ironBlue,.09f);
   g.block({s*3.65f,3.23f,.045f},{7.23f,.09f,.086f},nickel,.017f);
   g.block({s*3.65f,-3.29f,-.24f},{7.25f,.013f,.046f},brassEdge);
 }
 chair(g,P(-2.70f,4.91f,0)*RZ(.18f),true);
 chair(g,P(2.98f,5.64f,0)*RZ(-.31f),false);
 g.block({0,5,-7.65f},{30,24,.27f},benchTop);
 g.block({0,9,2.5f},{28,.4f,23},dark,.03f);
 for(int k=-8;k<=8;k++){
   g.block({1.39f*k,8.65f,2.61f},{.133f,.32f,19.f},ironBlue,.026f);
   for(int i=0;i<17;i++){
     T t=P(1.39f*k+.70f,8.66f,-1.1f+i*.41f)*RX(1.571f);
     g.box(t,{1.28f,.32f,.051f},i<5?teal:lit(rgb(0x81abaf),.59f+.13f*rnd(k+3)),.019f);
   }
 }
 scope(g,P(-4.98f,1.70f,.007f)*RZ(-.22f));
 for(int i=0;i<2;i++){
   float s=i?1.f:-1.f;
   T q=P(s*3.12f,i?.744f:1.245f,.004f);
   for(int a=0;a<3;a++){
     T p=q*P(s*(.32f+a*.015f),-.46f+a*.026f,0);
     for(int k=0;k<11;k++){
       float u=.4f+1.19f*a+.124f*k;
       if(rnd(k*132+a)>.849f)continue;
       float w=.0023f+.0091f*rnd(a*67+k);
       g.ring(p*P(0,0,.0002f*k),.327f-w,.327f+w*.67f,.001f,stain.shade(.431f+.384f*rnd(84+k)),8,0,u,.039f+.101f*rnd(k*19+a));
       g.disc(p*P(polar(u)*(.291f+.053f*rnd(64+k))),.004f+.009f*rnd(297+k),.0012f,stain,10);
     }
   }
   // 纸杯单独注册，便于保留进入回忆前的取景。
 }
 // 右上旧资料、夹笔和一束从灯座出去的线。
 for(int j=0;j<4;j++){
   T b=P(5.11f,.88f,.080f+.154f*j)*RZ(.066f*j);
   g.box(b,{1.88f,2.47f,.13f},stock.shade(.68f+.042f*j),.016f);
   g.box(b*P(0,0,.068f),{1.939f,2.511f,.022f},j%2?cloth:amber,.007f);
   g.box(b*P(-.961f,0,0),{.062f,2.52f,.165f},j%2?cloth:amber,.017f);
 }
 T pen=P(-2.989f,-.872f,.069f)*RZ(-.17f)*RX(1.571f);
 g.disc(pen,.065f,1.318f,dark,32,.013f);
 g.disc(pen*P(0,0,.568f),.068f,.045f,brassEdge,32);
 g.rod(pen.pt({0,0,.646f}),pen.pt({0,0,.875f}),.063f,nickel,24,.11f);
 g.box(pen*P(.075f,0,-.401f),{.016f,.044f,.452f},nickel,.006f);
 g.curve([](float u){return V{-4.97f-1.74f*sinf(piF*u),1.95f+u*1.61f,.036f};},.034f,dark,52,10);
 return g;
}
inline void paperBlock(Geo& g,T p,int n,float w,float step){
 for(int k=0;k<n;k++){
   float width=w*(k==n-1?.48f+.31f*rnd(35+n):.91f+.09f*rnd(887+k));
   float start=-w*.5f;
   int n=5+int(5*rnd(k+43));
   for(int j=0;j<n;j++){
     float a=rnd(k*12+j+19);
     float f=width/n;
     line(g,p,start+(j+.5f)*f,-step*k,f*(.58f+.345f*a),.005f+.007f*a,faded.shade(.39f+.56f*a));
   }
 }
}
inline void micrograph(Geo& g,T t){
 // 显微图的取景圆、细胞轮廓与重叠的焦面。仅作画面图示。
 g.disc(t,.318f,.0018f,ink,72);
 g.ring(t*P(0,0,.0017f),.298f,.302f,.001f,linen,60);
 for(int i=0;i<38;i++){
   V pos=polar(tau*rnd(i+253))*sqrtf(rnd(561+i))*.243f;
   T q=t*P(pos+Z*(.0021f+i*.000065f))*RZ(6.f*rnd(831+i))*S(.66f+.74f*rnd(i+2),.60f,1);
   float r=.018f+.026f*rnd(379+i);
   g.ring(q,r*.69f,r,.0004f,linen.shade(.29f+.55f*rnd(i+11)),13);
   g.disc(q*P(r*.08f,r*.07f,0),.33f*r,.0003f,linen.shade(.57f),9);
 }
}
inline Geo ledgerPages(int half=-1){
 Geo g;
 auto root=ledger();
 if(half<0)g.box(root*P(0,0,.031f),{4.75f,3.36f,.057f},cloth,.021f);
 else if(half==0)g.box(root*P(-1.1875f,0,.031f),{2.375f,3.36f,.057f},cloth,.021f);
 for(int i=0;i<2;i++){
   if(half>=0&&i!=half)continue;
   T p=leftRight(i);
   for(int k=0;k<9;k++){
     T q=p*P(.013f*rnd(k*15+31),.011f*rnd(k*18+2),-.085f+.010f*k)*RZ(.007f*(rnd(k+6)-.5f));
     g.box(q,{2.197f,3.167f,.0098f},k==8?stock:stock.shade(.631f+.341f*rnd(k+12)),.002f);
   }
   T n=p*P(0,.739f,.003f);
   sheet(g,n,1.96f,.385f,card);
   for(float s:{-1.f,1.f})line(g,n*P(0,0,.001f),0,s*.189f,1.96f,.008f,teal);
   line(g,n*P(0,0,.002f),-.943f,0,.063f,.369f,i?carmine:teal);
   micrograph(g,p*P(-.596f,.10f,.006f)*RZ(i?.776f:0.f));
   paperBlock(g,p*P(.381f,.397f,.005f),11,1.118f,.046f);
   line(g,p,.379f,.46f,1.083f,.027f,ink);
   line(g,p,0,-.302f,1.955f,.009f,ink);
   // 同相与反相的示意曲线，修正条只遮住右页这一行。
   for(int j=0;j<2;j++)g.curve([=](float u){
     float y=(j?-.072f:.072f)*sinf(6.f*piF*u)*sinf(piF*u);
     return p.pt({(u-.5f)*1.65f,-.442f+y,.006f});},.0068f,j?carmine:ink,80,5);
   for(int j=0;j<2;j++)paperBlock(g,p*P(j?.501f:-.482f,-.717f,.006f),15,.898f,.046f);
   line(g,p,-.656f,-1.471f,.594f,.032f,faded);
   line(g,p,.913f,-1.471f,.092f,.032f,ink);
   g.box(p*P(i?1.112f:-1.112f,-.502f,.002f),{.139f,.341f,.014f},i?carmine:teal,.006f);
 }
 if(half!=1)for(int k=0;k<12;k++){
   T q=root*P(0,-1.382f+.205f*k,.132f)*RX(1.5708f);
   g.torus(q,.104f,.013f,nickel,24,7,.04f,piF-.08f);
   for(float s:{-1.f,1.f})g.disc(q*P(s*.104f,.025f,0)*RX(-1.571f),.027f,.003f,dark,14);
 }
 if(half!=1){
 T a=leftRight(0)*P(-.048f,1.272f,.003f);
 for(float sign:{-1.f,1.f})line(g,a,0,sign*.184f,1.82f,.008f,ironBlue);
 line(g,a,-.431f,.231f,.944f,.014f,teal);
 }
 if(half!=0){
 T r=leftRight(1)*P(0,1.272f,.006f);
 paperBlock(g,r*P(-.273f,.153f,0),7,1.414f,.052f);
 for(int k=0;k<2;k++){
   T seal=r*P(.765f,0,.002f)*RZ(-.135f);
   float rad=k?.149f:.184f;
   g.ring(seal,rad-.01f,rad,.001f,carmine.shade(1.28f),56,0,.3f,6.038f);
   for(float sign:{-1.f,1.f})line(g,seal,0,sign*.044f,.227f,.009f,carmine);
 }
 }
 if(half==1)return g;
 // 卷宗被翻过无数次，回形针穿过封面，露出弯回的内脚。
 T clip=leftRight(0)*P(.857f,1.449f,.011f)*RZ(-.224f);
 g.curve([=](float u){return clip.pt({.086f*cosf(u*piF),.13f+.086f*sinf(u*piF),0});},.009f,nickel,26,7);
 g.rod(clip.pt({.086f,.13f,0}),clip.pt({.086f,-.229f,0}),.009f,nickel,7);
 g.rod(clip.pt({-.086f,.13f,0}),clip.pt({-.086f,-.165f,0}),.009f,nickel,7);
 g.curve([=](float u){return clip.pt({-.014f+.072f*cosf(u*piF),-.167f-.072f*sinf(u*piF),0});},.009f,nickel,26,7);
 g.rod(clip.pt({.058f,-.167f,0}),clip.pt({.058f,.065f,0}),.009f,nickel,7);
 return g;
}
inline Geo acetatePrint(){
 Geo g;
 // 透明片覆在原纸上的两条反相曲线；不在演算层上重印原稿。
 for(float side:{-1.f,1.f}){
   g.block({side*1.014f,-.36f,.003f},{.008f,1.807f,.006f},ironBlue);
   g.block({0,-.36f+side*.91f,.003f},{2.039f,.009f,.006f},ironBlue);
   g.ring(P(side*.951f,.479f,.002f),.032f,.052f,.009f,nickel,20);
 }
 T p=P(-.599f,.109f,.006f);
 g.curve([=](float u){float a=tau*(u+.126f);return p.pt({.229f*cosf(a),.174f*sinf(a),0});},.0046f,carmine,66,5);
 g.rod(p.pt({.114f,.141f,0}),p.pt({.438f,.278f,0}),.005f,carmine,6);
 g.rod({-.176f,.387f,.006f},{.512f,.387f,.006f},.005f,carmine,6);
 // 光学干涉的合成项。两条记录反相，合成的振幅在零位。
 g.rod({-.867f,-.443f,.008f},{.867f,-.443f,.008f},.006f,carmine,7);
 for(float x:{-.821f,.821f})g.ring(P(x,-.443f,.006f),.028f,.035f,.004f,ink,24);
 for(int i=0;i<2;i++){
   T q=P(-.091f,-.984f,.005f)*RZ(.065f);
   g.curve([=](float u){return q.pt({(u-.5f)*1.41f,.116f*sinf(u*piF*4.f+i*piF),0});},.0051f,i?teal:carmine,74,5);
 }
 // 两个纸扣固定修正带的一端。轨迹上方留空，保留下面的署名。
 for(float side:{-1.f,1.f}){
   T q=correction()*P(.011f,.146f*side,.001f);
   g.box(q,{.112f,.044f,.023f},nickel,.006f);
   g.box(q*P(.042f,-.117f*side,-.011f),{.028f,.263f,.022f},ironBlue,.006f);
   screw(g,q*P(.012f,0,.013f),.012f);
 }
 g.box(correction()*P(-.013f,0,.004f),{.010f,.282f,.004f},amber);
 g.box(correction()*P(-.038f,0,.004f),{.006f,.282f,.004f},amber);
 return g;
}
inline Geo makeMask(){
 Geo g;g.block(O,{1,.288f,.006f},card,.002f);return g;
}
inline Geo cartridge(){
 Geo g;
 g.ring({},.37f,1.f,.293f,stock,48,.004f);
 g.ring({},.29f,.376f,.296f,ironBlue,36,.003f);
 for(float s:{-1.f,1.f}){
   for(int i=0;i<5;i++){
     float r=.44f+i*.114f;
     g.ring(P(0,0,s*.147f),r,r+.019f,.0014f,faded,44);
   }
   g.disc(P(0,0,s*.152f),.27f,.017f,brassEdge,24,.005f);
 }
 g.rod({.977f,0,-.128f},{.977f,0,.128f},.009f,sepia,6);
 return g;
}
inline Geo locker(){
 Geo g;
 Paint steel{rgb(0x556963),.46f,.33f,0,Shell};
 g.block({0,0,-2.312f},{20,15,.17f},steel.shade(.49f),.04f);
 g.block({0,-2.058f,-.14f},{20,.156f,4.36f},steel,.027f);
 for(float s:{-1.f,1.f}){
   float x=s*3.505f;
   g.block({x,0,-.14f},{.102f,15,4.36f},steel,.032f);
   g.block({x,0,1.989f},{.164f,15,.089f},ironBlue,.03f);
   g.block({x+s*2.88f,0,1.821f},{5.51f,14,.176f},steel,.053f);
   for(int i=-4;i<5;i++){
     T q=P(x+s*2.61f,1.31f+.214f*i,1.922f);
     g.box(q,{3.12f,.125f,.039f},dark,.019f);
     g.box(q*P(0,.041f,.063f)*RX(-.21f),{3.19f,.089f,.177f},steel,.029f);
   }
   g.box(P(x+s*.427f,-.27f,1.946f),{.481f,.967f,.094f},ironBlue,.04f);
   g.ring(P(x+s*.427f,-.27f,2.03f),.03f,.162f,.118f,nickel,26,.016f);
   for(int i=0;i<7;i++)screw(g,P(x,1.811f-.533f*i,2.043f),.041f);
   scuffs(g,P(x+s*.667f,-.931f,1.912f),.99f,.33f,31,steel.shade(.59f));
 }
 // 柜底有旧纸箱、泡棉和褪色的包边，挡住边角的耀光。
 T b=memoryBox();
 g.box(b*P(0,-1.814f,-.082f),{5.887f,.162f,2.715f},walnut,.054f);
 g.box(b*P(0,-1.712f,-.082f),{5.722f,.066f,2.604f},linen,.027f);
 g.box(b*P(0,-.192f,-1.361f),{5.886f,3.676f,.096f},cloth,.04f);
 for(float s:{-1.f,1.f}){
   g.box(b*P(s*2.88f,-1.139f,-.07f),{.107f,1.355f,2.61f},cloth,.025f);
   g.box(b*P(s*2.87f,-.457f,-.07f),{.148f,.043f,2.608f},linen,.014f);
   for(int i=0;i<7;i++){
     T file=b*P(s*(2.155f+.071f*i),-.615f,-.803f+i*.094f)*RZ(-s*(.09f+.011f*i));
     g.box(file,{.493f,2.838f,.064f},i%3==0?linen:stock.shade(.65f+.05f*i),.014f);
   }
 }
 T rail=albumFront();
 g.box(rail*P(0,0,-.068f),{5.797f,.956f,.11f},cloth,.034f);
 g.box(rail*P(0,.474f,-.066f),{5.805f,.037f,.112f},linen,.013f);
 ferrule(g,rail*P(-.826f,0,0),2.106f,.452f,brassEdge);
 scuffs(g,rail*P(1.186f,.036f,-.011f),1.74f,.526f,34,cloth.shade(1.41f));
 // 缝制的提手，压扁的黄铜护耳各有两颗固定铆钉。
 for(float sign:{-1.f,1.f}){
   T grip=rail*P(1.226f+sign*.624f,0,.014f);
   g.box(grip,{.187f,.358f,.053f},brassEdge,.014f);
   for(float y:{-.114f,.114f})screw(g,grip*P(0,y,.035f),.029f);
 }
 g.patch([=](float u,float v){return rail.pt({.62f+1.212f*u,(v-.5f)*.17f,.06f+.207f*sinf(piF*u)});},38,3,walnut);
 for(float y:{-.085f,.085f})g.curve([=](float u){return rail.pt({.62f+1.212f*u,y,.06f+.207f*sinf(piF*u)});},.016f,amber,32,7);
 for(float s:{-1.f,1.f}){
   g.box(rail*P(2.695f*s,0,.001f),{.19f,.912f,.041f},brassEdge,.015f);
   for(float y:{.304f,-.304f})screw(g,rail*P(2.7f*s,y,.029f),.038f);
 }
 for(int k=0;k<9;k++){
   T p=b*P(0,1.21f-.311f*k,.075f)*RX(1.571f);
   g.disc(p,.045f,.294f,k%2?brassEdge:ironBlue,18,.006f);
 }
 return g;
}
inline void corner(Geo& g,T t,float sign,float flip,Paint m){
 T q=t*S(sign,flip,1);
 g.extrude({{0,0},{-.346f,0},{0,-.346f}},q,.015f,m);
 g.extrude({{-.043f,-.046f},{-.242f,-.046f},{-.043f,-.242f}},q*P(0,0,.009f),.003f,m.shade(.62f));
 g.rod(q.pt({-.323f,.003f,.008f}),q.pt({.003f,-.323f,.008f}),.007f,brassEdge,8);
}
// 一次留下的蓝黑墨水笔迹。笔宽随落笔和收笔变化，字迹与相纸一起转动。
inline void penName(Geo& g,T t){
 const Paint dye{rgb(0x233142),.695f,.052f};
 int n=0;
 auto curve=[&](V2 a,V2 b,V2 c,V2 d,float p,float q){
  auto path=[&](float s){
   float r=1-s;
   return V{r*r*r*a.x+3*r*r*s*b.x+3*r*s*s*c.x+s*s*s*d.x,
            r*r*r*a.y+3*r*r*s*b.y+3*r*s*s*c.y+s*s*s*d.y,0};
  };
  ++n;
  g.patch([&](float u,float w){
   V v=path(u);
   V orth=unit(cross(Z,path(u+.001f)-path(u-.001f)));
   float pressure=mix(p,q,sm(u))*(1+.113f*sinf(14*u+n*3));
   v+=orth*(2*w-1)*pressure;
   return t.pt(v+Z*(.000021f*n));
  },20,1,dye.shade(.937f+.18f*rnd(122+n)));
 };
 curve({.896f,.705f},{1.205f,1.184f},{.508f,1.101f},{.268f,.851f},.009f,.037f);
 curve({.268f,.851f},{-.175f,.412f},{1.132f,.509f},{.701f,.154f},.037f,.041f);
 curve({.701f,.154f},{.425f,-.082f},{-.185f,-.007f},{.115f,.273f},.041f,.013f);
 curve({1.375f,.413f},{1.236f,.715f},{.893f,.279f},{.949f,.079f},.021f,.041f);
 curve({.949f,.079f},{1.03f,-.113f},{1.325f,.272f},{1.416f,.558f},.041f,.018f);
 curve({1.416f,.558f},{1.352f,.332f},{1.169f,-.129f},{1.532f,.128f},.032f,.019f);
 curve({1.532f,.128f},{1.91f,.396f},{2.245f,1.172f},{2.026f,.988f},.019f,.015f);
 curve({2.026f,.988f},{1.751f,.764f},{1.593f,-.047f},{1.839f,.052f},.015f,.042f);
 curve({1.839f,.052f},{1.993f,.089f},{2.104f,.282f},{2.262f,.502f},.042f,.013f);
 curve({2.262f,.502f},{2.237f,.346f},{2.015f,-.092f},{2.332f,.077f},.034f,.024f);
 curve({2.332f,.077f},{2.515f,.169f},{2.745f,.632f},{2.854f,.47f},.024f,.02f);
 curve({2.854f,.47f},{2.908f,.31f},{2.565f,.18f},{2.529f,.25f},.02f,.015f);
 curve({2.529f,.25f},{2.453f,.037f},{2.626f,-.048f},{2.911f,.148f},.037f,.017f);
 curve({2.911f,.148f},{3.021f,.233f},{3.097f,.421f},{3.095f,.516f},.017f,.017f);
 curve({3.095f,.516f},{3.162f,.444f},{3.024f,.151f},{3.005f,.019f},.027f,.04f);
 curve({3.005f,.019f},{3.117f,.297f},{3.224f,.622f},{3.496f,.413f},.033f,.013f);
 curve({3.496f,.413f},{3.555f,.385f},{3.704f,.417f},{3.739f,.523f},.013f,.02f);
 curve({3.739f,.523f},{3.697f,.286f},{3.423f,-.074f},{3.817f,.045f},.046f,.02f);
 curve({3.817f,.045f},{4.132f,.138f},{4.236f,.338f},{4.529f,.324f},.02f,.004f);
 for(float x:{2.369f,3.829f})g.disc(t*P(x,.747f,.00046f)*S(.81f,1,1),.055f,.0001f,dye,12);
}

// 小样和桌上共用两只纸杯的轮廓与印花。侧光和磨损模拟这张相片的第二次曝光。
inline void contactPrint(Geo& g,T t){
 g.box(t,{1.593f,.848f,.007f},stock,.002f);
 // 当年的窗子在桌沿投下一块斜光，光路连着两杯之间的纸页。
 for(int j=0;j<30;j++)for(int k=0;k<17;k++){
   float x=(j+.5f)/30.f-.5f,y=(k+.5f)/17.f-.5f;
   float a=1.f-.813f*(x*x+y*y)+.147f*sm(-.46f,.19f,y-x)+.031f*rnd(j*197+k*27);
   line(g,t*P(0,0,.005f),1.522f*x,.779f*y,1.522f/30.f,.779f/17.f,benchTop.shade(1.512f*a).light(.219f));
 }
 T leaf=t*P(.018f,.014f,.0086f)*RZ(-.159f);
 sheet(g,leaf,.336f,.202f,stock.shade(.683f));
 for(int k=0;k<5;k++)line(g,leaf*P(0,0,.0005f),-.055f,.057f-.027f*k,.16f-.035f*rnd(k*77),.006f,faded);
 g.ring(leaf*P(.074f,0,.0007f),.038f,.048f,.0004f,faded,18);
 g.disc(leaf*P(.074f,0,.0008f),.032f,.0004f,cloth,18);
 for(int k=0;k<5;k++){
   line(g,t*P(0,0,.006f),0,.35f-.028f*k,1.51f,.024f,linen.shade(.596f+.09f*rnd(17*k)).light(.17f));
 }
 for(int i=0;i<2;i++){
   float x=i?.276f:-.295f;
   Paint seat=i?amber:teal;
   line(g,t*P(0,0,.008f),x,.232f,.456f,.174f,seat.shade(1.004f).light(.33f));
   for(float s:{-1.f,1.f})line(g,t*P(0,0,.009f),x+s*.207f,.202f,.011f,.154f,linen.shade(.51f));
   line(g,t*P(0,0,.009f),x,.31f,.423f,.008f,seat.shade(1.558f));
   for(int k=0;k<24;k++)line(g,t*P(0,0,.009f),x+(k-11.5f)*.015f,.288f,.006f,.002f,seat.shade(.82f));
   for(int k=0;k<13;k++){
     float d=k/12.f;
     Paint shadow=benchTop.shade(1.319f-.923f*sm(d)).light(.211f);
     g.disc(t*P(x+.061f*(1-.86f*d),-.178f-.014f*d,.009f+.00021f*k)*S(1.25f,.41f,1),.247f-.115f*d,.0001f,shadow,44);
   }
   for(int k=0;k<13;k++){
     float a=3.382f+.202f*k;
     if((k+2*i)%8==0)continue;
     g.ring(t*P(x+.106f,-.229f,.0124f)*S(1.f,.536f,1),.153f,.154f+.006f*rnd(k*7+185),.0004f,stain.shade(.839f),7,0,a,.04f+.166f*rnd(k*46+i));
   }
   Geo print;
   takeaway(print,P(x/.425f,0,0)*RZ(i?-.178f:.134f),!i);
   T cam=RX(-1.078f);
   for(auto& pt:print.v){
     V p=cam.pt(pt.p.xyz);
     V normal=unit(pt.n.xyz);
     float l=.506f+.527f*sat(dot(normal,unit(V{-.704f,-.36f,.825f})));
     V tint=pt.c.xyz;
     float spec=.197f*powf(sat(dot(normal,unit(V{-.30f,-.95f,.092f}))),42.f);
     float edge=.061f*sq(1.f-sat(dot(normal,V{0,-.882f,.472f})));
     V tone=mix(tint,rgb(0xcda674),.095f)*l+rgb(0xffdfb1)*(spec+edge);
     pt.p=to4(V{p.x*.425f,p.y*.391f-.215f,.022f+p.z*.009f});
     pt.n=to4(Z);pt.c=to4(tone,Stone);pt.m=Q{.59f,.033f,.284f,0};
   }
   g.add(print,t);
 }
 for(int k=0;k<36;k++){
   float x=rnd(k+647),y=rnd(k+734);
   T mark=t*P((x-.5f)*1.421f,(y-.5f)*.704f,.038f)*RZ(.19f);
   sheet(g,mark,.006f+.013f*rnd(838+k),.002f,linen.shade(.68f));
 }
}
// 两枚夹口装在隔页两侧。先与各自的照片相接，翻页后落在相同的高度，
// 中间仍隔着整片塑料。夹背的釉色对应两份资料的索引色。
inline Geo catchPlate(int i){
 Geo g;Paint dye=i?carmine.light(.24f):teal.shade(1.28f).light(.295f);
 g.box(P(0,0,0),{.043f,.284f,.165f},nickel,.013f);
 g.box(P(0,0,.093f),{.058f,.193f,.053f},dye,.021f);
 for(float y:{-.099f,.099f}){
   g.disc(P(0,y,.086f),.026f,.038f,brassEdge,20,.005f);
   g.rod({-.024f,y,-.041f},{.024f,y,-.041f},.019f,ironBlue,10);
 }
 for(float s:{-1.f,1.f}){
   auto path=[=](float q){return V{.033f+.052f*sinf(piF*q),s*(.089f+.074f*sinf(piF*q)),.065f-.32f*q};};
   g.curve(path,.011f,nickel,20,7);
 }
 g.rod({.033f,-.089f,-.255f},{.033f,.089f,-.255f},.011f,nickel,8);
 return g;
}
inline void printHinge(Geo& g,T p){
 for(float side:{-1.f,1.f}){
  T pivot=p*P(side*.591f,axisHeight,.052f);
  g.box(pivot*P(0,.016f,-.025f),{.157f,.064f,.049f},nickel,.009f);
  g.disc(pivot*RY(piF*.5f),.022f,.066f,brassEdge,22,.004f);
  g.rod(pivot.pt({-.101f,0,0}),pivot.pt({.101f,0,0}),.008f,ironBlue,12);
 }
}
inline Geo sleeve(){
 Geo g;
 // 旧照片和背纸共用一副法线，正面只比字面低一点，反面遮住镜字。
 g.block(O,{1.578f,.821f,.009f},card,.003f);
 sheet(g,P(0,0,-.0049f)*RY(piF),1.553f,.805f,stock.shade(.869f));
 scuffs(g,P(0,0,-.0051f)*RY(piF),1.304f,.637f,47,linen.shade(.891f));
 for(float side:{-1.f,1.f}){
  g.block({side*.788f,0,.0004f},{.010f,.839f,.015f},nickel,.002f);
  g.block({0,side*.411f,.0004f},{1.573f,.010f,.012f},nickel,.002f);
  for(float d:{-1.f,1.f}){
   T edge=P(side*.591f+d*.064f,axisHeight,0)*RY(piF*.5f);
   g.ring(edge,.0084f,.0204f,.052f,nickel,18,.003f);
  }
 }
 T tape=P(-.291f,.373f,.0101f)*RZ(-.071f);
 sheet(g,tape,.336f,.074f,linen);
 for(int j=0;j<20;j++)line(g,tape*P(0,0,.0004f),-.159f+.0164f*j,-.036f,.012f,.017f*rnd(j+26),linen);
 return g;
}
inline Geo protector(){
 Geo g;
 // 套边向外伸出少许，掀开时先看见沿短边移动的反光。
 g.block(O,{1.602f,.842f,.0168f},acetate,.004f);
 for(auto& v:g.v)v.m.w=.058f;
 return g;
}

inline Geo pocket(int i){
 Geo g;
 Paint dyed=i?Paint{rgb(0x53493b),.7f,.04f,0,Fabric}:cloth;
 g.block(O,{2.488f,3.188f,.125f},dyed,.039f);
 g.block({0,.01f,.069f},{2.399f,3.071f,.024f},linen.shade(i?.65f:.83f),.008f);
 for(float s:{-1.f,1.f}){
   for(int k=0;k<42;k++)g.block({1.157f*s,1.475f-.071f*k,.085f},{.009f,.036f,.003f},stock.shade(.80f));
   for(int k=0;k<32;k++)g.block({1.124f-.072f*k,1.473f*s,.085f},{.039f,.009f,.003f},stock.shade(.76f));
 }
 T q=P(.011f,.08f,.089f);
 g.box(q,{2.127f,1.26f,.011f},sepia.shade(.54f),.004f);
 if(i==0){
   // 两只瓷杯的实验桌小样留在签名相纸上，上面另有一张带转轴的合影。
   g.box(q*P(0,0,.015f),{2.087f,1.226f,.017f},stock,.006f);
   sheet(g,q*P(0,0,.025f),2.028f,1.18f,card);
   contactPrint(g,contact());printHinge(g,contact());
   penName(g,q*P(-.726f,-.55f,.028f)*RZ(.012f)*S(.211f,.159f,1));
   for(int j=0;j<2;j++){
     T p=P(0,j?.984f:-.865f,.089f);line(g,p,0,0,1.862f,.008f,ink);
     for(int k=0;k<3;k++)line(g,p,-.629f,.069f+.042f*k,.573f-.054f*k,.009f,faded);
   }
 }else{
   // 同样的四只卡角，右边只有一块没晒褪的底绒和两截残胶。
   sheet(g,q*P(0,0,.007f),2.077f,1.207f,cloth.shade(1.33f));
   scuffs(g,q*P(0,0,.008f),1.69f,.84f,28,cloth.shade(1.56f));
   for(float s:{-1.f,1.f}){
     T a=q*P(s*.566f,s*.549f,.011f)*RZ(.066f);
     sheet(g,a,.325f,.155f,sepia.shade(.92f));
     for(int k=0;k<19;k++)line(g,a*P(0,0,.001f),-.15f+.016f*k,-.072f,.014f,.043f*rnd(211+k),linen.shade(.72f));
   }
   // 绒布上留两条旧的压痕和卸下别针后的孔，空位不放题签。
   for(int k=0;k<2;k++){
     T p=P(0,k?.972f:-.866f,.085f);
     g.ring(p*P(-.886f,0,.004f),.021f,.032f,.006f,brassEdge,20);
     g.disc(p*P(-.886f,0,.003f),.021f,.005f,dark,15);
     line(g,p,.007f,-.043f,.81f,.010f,sepia.shade(.69f));
     line(g,p,.018f,-.055f,.79f,.009f,linen);
   }
 }
 for(float s:{-1.f,1.f})for(float f:{-1.f,1.f})
   corner(g,q*P(1.056f*s,.635f*f,.041f),s,f,dark);
 return g;
}
inline Geo divider(bool clear){
 Geo g;
 if(clear){
   g.box(P(0,.177f,.510f),{.032f,2.146f,1.011f},acetate,.01f);
   for(auto& p:g.v)p.m.w=.56f;
 }else{
   g.rod({0,-.896f,1.021f},{0,1.25f,1.021f},.014f,nickel,12);
   for(float y:{-.896f,1.25f})g.rod({0,y,.008f},{0,y,1.021f},.013f,ironBlue,10);
   g.rod({0,-1.29f,0},{0,1.29f,0},.028f,brassEdge,12);
 }
 return g;
}
} // namespace model
} // namespace maho

#include "reminiscence.hpp"

namespace maho {
inline void build(Cast& c){
 makeLiquid(c);reminiscence::build(c);model::placeCups(c);
 c.make("mh30_lab",model::room());c.make("mh30_ledger",model::ledgerPages());
 Geo film;film.block({0,-.36f,0},{2.063f,1.86f,.008f},acetate,.0024f);
 for(auto& v:film.v)v.m.w=.115f;
 c.make("~mh30_sheet",std::move(film));c.make("mh30_print",model::acetatePrint());
 c.make("mh30_correction",model::makeMask());c.make("mh30_reel",model::cartridge());
 c.make("mh30_locker",model::locker());c.make("mh30_verso",model::pocket(0));c.make("mh30_void",model::pocket(1));
 c.make("mh30_sleeve",model::sleeve());c.make("~mh30_protector",model::protector());
 c.make("mh30_claspA",model::catchPlate(0));c.make("mh30_claspB",model::catchPlate(1));
 c.make("mh30_rail",model::divider(false));c.make("~mh30_partition",model::divider(true));
}
inline void play(Cast& c,Stage& s,float t,Music m){
 s=art::bench();s.other.y=1;s.span=6.44f;s.depth=.009f;s.env=.68f;s.bloom=.103f;
 s.fringe=.00041f;s.shafts=.08f;s.exposed=1.03f;s.vignette=.345f;
 if(t<archive){
   float a=ramp(first,leaf,t),turn=phase(t,106.29f,108.459f);
   c.show("mh30_lab");c.show(printedCups(t)?"mh30_rolled":"mh30_beforeCup");
   c.show("mh30_ledger");pour(c,t);reminiscence::display(c);
   // 106.496 起由演算页接手。右页的姓名始终留在原纸上。
   if(t>105.69f&&t<106.496f){
     T p=overlay(t);
     c.show("~mh30_sheet",p);c.show("mh30_print",p);c.show("mh30_correction",mask(t));c.show("mh30_reel",reel(t));
   }
   s.sun=unit(V{-.604f,.512f,.834f});s.key=rgb(0xffe1b1);s.keyPower=1.78f;
   s.sky=rgb(0x355361);s.horizon=rgb(0x938677);s.fog=rgb(0x403b43);s.accent=rgb(0x7fb6c3);
   s.point(0,{-3.76f,2.48f,2.98f},rgb(0x72d3ef)*2.24f,2.78f);
   float nearCup=phase(t,103.98f,106.565f)*(1-phase(t,108.11f,109.61f));
   s.point(1,mix(V{2.981f,-.50f,3.57f},V{3.818f,-.971f,2.377f},nearCup),
      rgb(0xffdea7)*(1.98f+.19f*m.lead+.411f*nearCup),2.41f);
   s.point(2,{.36f,5.11f,1.692f},rgb(0x9ad9fc)*3.87f,2.66f);
   if(t<first){cupLight(s,t,m);return;}
   V eye=mix(V{-1.248f,-5.62f,5.29f},V{.69f,-2.63f,6.04f},art::easeMix(a));
   V aim=mix(V{-.15f,.934f,.42f},V{.17f,.428f,.15f},a);
   eye=mix(eye,V{1.648f,-1.06f,4.98f},turn);
   aim=mix(aim,V{1.12f,.233f,.149f},turn);
   Approach cam{t,eye,aim,44.f-6.f*a-5.f*turn,-4.5f+2.69f*a-1.57f*turn,.009f+.009f*(1-a)};
   if(t<107.12f){
     auto visit=reminiscence::inspect(t);
     float joint=phase(t,106.44f,107.12f);
     cam={t,mix(visit.eye,cam.eye,joint),mix(visit.aim,cam.aim,joint),mix(visit.fov,cam.fov,joint),
           mix(visit.bank,cam.bank,joint),mix(visit.aperture,cam.aperture,joint)};
     reminiscence::illuminate(s,t);
   }
   s.aimShadow=cam.aim;s.cam(cam.eye,cam.aim,cam.fov,cam.bank,cam.aperture);
 }else{
   c.show("mh30_locker");c.show("mh30_verso",panel(0,t));c.show("mh30_void",panel(1,t));
   c.show("mh30_sleeve",flap(t));original(c,t);c.show("~mh30_protector",flap(t));
   c.show("mh30_rail",partition(t));c.show("~mh30_partition",partition(t));
   for(int i=0;i<2;i++){
     float side=i?1.f:-1.f;
     float together=phase(t,divide-.12f+.13f*i,130.14f+.244f*i);
     float pull=phase(t,130.86f,empty+.24f);
     float y=.08f+side*(.712f*(1-together)+(i?.665f:.42f)*pull);
     c.show(i?"mh30_claspB":"mh30_claspA",partition(t)*P(.047f*side,y,.651f)*S(side,1,1));
   }
   float open=.26f*ramp(archive,back,t)+.74f*phase(t,125.59f,127.12f),across=phase(t,128.403f,130.475f);
   float look=phase(t,130.64f,132.347f);
   // 从第二次全画幅回忆回来时镜头已沿着实物隔片滑行，最后贴着透明棱边离开。
   float pass=.431f*phase(t,133.22f,134.45f)+.569f*phase(t,134.15f,cutaway);
   // 相片靠近时让开柜框的阴影。两枚夹口隔片相遇时，影子在空位里相交。
   float study=phase(t,125.702f,126.974f)*(1-phase(t,128.471f,129.91f));
   float touch=phase(t,128.616f,130.51f)*(1-phase(t,130.871f,133.22f));
   float glow=art::kick(t,127.12f,.5f)*.126f+art::kick(t,130.51f,.33f)*.191f;
   s.sun=unit(mix(V{-.328f,.512f,.853f},V{-.936f,.161f,.626f},touch+.431f*look));
   s.key=rgb(0xf7e3c2);s.keyPower=1.343f+.314f*study+.774f*touch+glow;
   s.sky=rgb(0x21435b);s.fog=rgb(0x3c4e56);s.horizon=rgb(0x63533f);s.accent=rgb(0x8bbacc);
   s.point(0,{-2.731f,2.111f,2.18f},rgb(0xffd5a0)*(2.722f-.741f*look),2.57f);
   s.point(1,{2.47f,.835f,3.11f},rgb(0x94cedd)*(1.926f+1.331f*across-.864f*touch),2.89f);
   s.point(2,{.25f,.44f,-.812f},rgb(0xffac6a)*2.25f,1.49f);
   V eye=mix(V{-2.336f,.947f,7.49f},V{-1.70f,.336f,5.18f},open);
   V aim=mix(V{.037f,-.561f,.401f},V{-1.114f,-.154f,.26f},open);
   float drift=sm(126.174f,129.05f,t);
   eye=mix(eye,V{-1.872f+.482f*drift,.261f-.171f*drift,3.472f-.321f*drift},study);
   aim=mix(aim,V{-1.423f+.177f*drift,.068f-.094f*drift+.055f*phase(t,126.41f,127.3f)*(1-phase(t,127.59f,128.757f)),.355f},study);
   eye=mix(eye,V{1.824f,.567f,5.51f},across);
   aim=mix(aim,V{1.048f,-.158f,.468f},across);
   eye=mix(eye,V{2.775f,.39f,5.093f},look);
   aim=mix(aim,V{.813f,.183f,.711f},look);
   aim.x-=.286f*phase(t,130.72f,131.86f)*(1-phase(t,132.46f,133.69f));
   eye=mix(eye,V{-.112f,.194f,1.537f},pass);
   aim=mix(aim,V{.014f,.168f,1.221f},pass);
   float pause=phase(t,128.66f,129.826f)*(1-phase(t,130.55f,131.865f));
   eye=mix(eye,V{-.001f,.193f,2.592f},pause);
   aim=mix(aim,V{-.001f,.054f,.824f},pause);
   s.aimShadow=aim;s.span=6.44f-2.318f*study-2.844f*pause;
   float fov=39.27f-6.05f*open+4.11f*sinf(piF*across)+1.51f*across-2.49f*look+12.3f*pass-4.31f*pause;
   s.cam(eye,aim,fov,4.81f-5.84f*open+1.77f*across+1.89f*look,.013f-.007f*pass-.009f*pause-.007f*study-.002f*sm(123.94f,126.f,t));
 }
}
}
