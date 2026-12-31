#pragma once
#include "maho.hpp"

// 两份实验记录仍在桌上。另纸上的入射线、引力偏折和立体焦线共用一个坐标系。
// 106.496–119.12。原 maho::build 后调用 build，play 已包含两人署名。
namespace proofsheet {
constexpr float begin=106.496f,fall=108.025f,curveIn=110.760f,kindle=113.545f,leave=115.640f;
constexpr float sheetRoll=-.018f, radius=.185f;
const Paint page{rgb(0xf7efd8),.82f,.02f,.036f,Stone},ink{rgb(0x18283f),.772f,.01f},
 pencil{rgb(0x56606a),.743f,.012f},blue{rgb(0x2a5d71),.63f,.02f},
 grid{rgb(0xb9c6bb),.84f,.02f},redLead{rgb(0x9b2c24),.63f,.02f},
 ivory{rgb(0xe3d2af),.58f,.01f,.074f};
const V vermilion=rgb(0xd13c24),cyan=rgb(0x63e4ff),honey=rgb(0xffb162);
inline T frame(){return maho::leftRight(1)*P(.006f,-.487f,.023f)*RZ(sheetRoll);}
inline T iris(){return frame()*P(0,0,.134f);}
inline T sheet(float t){
 // #06411 起右页在杯口后显影，纸面随墨迹出现时已经放平。
 float q=std::max(t-fall,0.f);
 float press=.007f*expf(-15.f*q)*fabsf(sinf(39.f*q))*(1-sm(108.24f,108.48f,t));
 return frame()*P(0,0,press);
}
inline V track(float u){
 // 直线与螺旋段在上方切点处具备相同的切向与弧速。
 if(u<.333333f){
  float v=u*3.f;
  return {-.927f*(1-v),.379f-.047f*sq(v)*(3-2*v),0};
 }
 float v=(u-1.f/3.f)*1.5f;
 float a=piF*.5f-5.5843f*v-3.37f*v*v;
 float r=.332f-.046f*sm(0,.418f,v)-.076f*sm(.244f,.863f,v)-.210f*sm(.694f,1.f,v);
 return polar(a)*r;
}
inline void pen(Geo& g,T f,V a,V b,float width,Paint m){
 V n=unit(cross(Z,b-a))*width;
 g.plane(f.pt(a-n),f.pt(b-n),f.pt(b+n),f.pt(a+n),f.z,m);
}
template<class Shape> inline void stroke(Geo& g,T f,Shape fn,Paint m,float r,int n=32,float grain=.07f){
 for(int i=0;i<=n;i++){
  float u=float(i)/n;
  V p=fn(u),d=unit(cross(Z,fn(sat(u+.003f))-fn(sat(u-.003f))));
  float w=r*(.87f+.159f*sinf(3.9f*u)+grain*(rnd(i*73+n)-.5f));
  p+=d*(r*grain*(rnd(43*i+n*17)-.5f));
  auto k=g.vert(f.pt(p-d*w),f.z,m,u,0);g.vert(f.pt(p+d*w),f.z,m,u,1);
  if(i)g.quad(k-2,k,k+1,k-1);
 }
}
inline void arc(Geo& g,T f,float r,float a,float span,Paint m,float width,int n=80){
 stroke(g,f,[=](float u){return polar(a+span*u)*r;},m,width,n);
}
// 以两种笔迹写下手算式，文字均为图内变量。每划压力略有变化，分式按横线对齐。
inline void hand(Geo& g,T f,char ch,Paint m){
 auto sweep=[&](std::initializer_list<V2> pts,float w=.028f){
   V prev{};int j=0;
   for(auto v:pts){
    V p={v.x+.127f*v.y,v.y,0};
    if(j)pen(g,f,prev,p,w*(.818f+.315f*rnd(23*j+ch)),m);
    prev=p;j++;
   }
 };
 switch(ch){
  case 'd':sweep({{.045f,.08f},{.355f,1.01f},{.737f,.035f},{.026f,.028f},{-.031f,.061f}});break;
  case 'p':arc(g,f*P(.334f,.325f,0)*S(.912f,1,1),.287f,.641f,6.52f,m,.032f,30);
    sweep({{.363f,1.f},{.297f,.181f},{.252f,-.256f}},.036f);break;
  case '=':sweep({{0,.555f},{.594f,.604f}});sweep({{-.03f,.302f},{.55f,.338f}});break;
  case '~':for(float v:{.301f,.569f})stroke(g,f,[=](float u){return V{.631f*u,v+.063f*sinf(tau*u)+.052f*u,0};},m,.028f,17);break;
  case '4':sweep({{.445f,.986f},{-.044f,.289f},{.599f,.326f}});
    sweep({{.435f,.742f},{.342f,-.023f}});break;
  case '2':sweep({{-.01f,.781f},{.103f,.975f},{.342f,1.03f},{.57f,.941f},{.575f,.76f},{.381f,.447f},{-.03f,.036f},{.55f,.066f},{.599f,.144f}});break;
  case 'G':arc(g,f*P(.443f,.505f,0)*S(.744f,1,1),.48f,.591f,4.997f,m,.032f,32);
    sweep({{.796f,.066f},{.78f,.47f},{.451f,.422f}});break;
  case 'M':sweep({{-.034f,-.04f},{.101f,1.f},{.39f,.247f},{.779f,1.025f},{.858f,.011f},{.99f,.095f}},.031f);break;
  case 'b':sweep({{.08f,1.059f},{.02f,.062f},{.152f,.378f},{.363f,.602f},{.518f,.614f},{.57f,.445f},{.44f,.191f},{.238f,.006f},{.14f,.042f}});break;
  case 'c':arc(g,f*P(.333f,.33f,0),.285f,.58f,4.891f,m,.035f,26);break;
  case 'r':sweep({{-.006f,.552f},{.06f,.602f},{.013f,.018f},{.203f,.43f},{.34f,.552f},{.452f,.57f}});break;
  case 's':sweep({{.472f,.816f},{.358f,.962f},{.16f,.953f},{.044f,.802f},{.08f,.704f},{.443f,.422f},{.48f,.249f},{.33f,.079f},{.095f,.086f},{.047f,.145f}});break;
 }
}
inline void derivation(Geo& g,T f,bool second,Paint m){
 auto write=[&](float x,float y,float s,char mark){
   hand(g,f*P(x,y,.004f*rnd(int(353*x+317*y)))*RZ((rnd(int(x*110+23))-.5f)*.096f)*S(s),mark,m);
 };
 if(!second){write(0,0,1,'d');write(.882f,.01f,1,'p');}
 else {write(.4f,0,1,'r');write(.995f,-.154f,.505f,'s');}
 write(1.748f,0,.86f,second?'=':'~');write(2.7f,.592f,.716f,second?'2':'4');
 write(3.213f,.605f,.742f,'G');write(3.882f,.614f,.722f,'M');
 pen(g,f,V{2.529f,.426f,0},V{4.743f,.46f,0},.024f,m);
 if(!second)write(3.018f,-.43f,.727f,'b');
 write(second?3.221f:3.549f,-.369f,.83f,'c');
 write(second?3.818f:4.097f,.015f,.387f,'2');
}

// 玻璃底片的接触印样。恒星拖线、星等、边缘散焦的点像和曝光记号都在实物上。
inline void observation(Geo& g,T f){
 using maho::model::sheet;
 g.box(f,V{.584f,.383f,.006f},ivory,.002f);
 T a=f*P(0,.011f,.0035f);
 sheet(g,a,.534f,.323f,Paint{rgb(0x102333),.497f,.088f});
 for(int i=0;i<218;i++){
  float x=rnd(i+888)*.504f-.252f,y=rnd(i*41+577)*.292f-.146f;
  float k=sq(rnd(29*i+5151)),r=.00087f+.00357f*k;
  T b=a*P(x,y,.00013f);
  Paint m=ivory.shade(.17f+.81f*k);
  g.disc(b,r,.00017f,m,6);
  if(i%17==2)pen(g,b,V{-.010f,0,0},V{.010f,0,0},.00054f,m);
 }
 T p=a*P(.022f,-.017f,.00049f);
 for(int j=0;j<12;j++){
  float h=rnd(501+j)*tau;
  arc(g,p,.067f+.012f*rnd(j+101),h,.096f+.782f*rnd(23*j+792),j%2?maho::nickel:ivory,.0012f,19);
 }
 for(float d:{-1.f,1.f}){
  pen(g,p,X*.058f*d,X*.094f*d,.00133f,ivory);
  pen(g,p,Y*.058f*d,Y*.094f*d,.00133f,ivory);
 }
 for(int j=0;j<14;j++)sheet(g,f*P(-.249f+.014f*j,-.17f,.0036f),.0017f,.007f+(j%5==0?.009f:0.f),ink);
 sheet(g,f*P(-.153f,-.177f,.0037f),.203f,.0022f,ink);
 for(float s:{-1.f,1.f}){
  T q=f*P(s*.235f,-s*.102f,.004f)*RZ(.824f);
  g.box(q,V{.221f,.066f,.0019f},maho::linen,.0008f);
  for(int i=0;i<31;i++)sheet(g,q*P(.204f*(rnd(i+274)-.5f),.061f*(rnd(i*5+2)-.5f),.0011f),.018f,.00074f,maho::linen.shade(.76f));
 }
}
inline Geo diagrams(bool paperOnly=false){
 using maho::model::line;
 Geo g;T f;
 // 背衬和纸纤维。格线只印到外框，纵向红线在折痕外侧。
 g.block({0,0,-.0043f},{2.014f,1.876f,.0083f},page,.0021f);
 for(int i=-22;i<=22;i++){
  float d=i*.04f;
  if(abs(i)<=21)line(g,P(0,0,.00013f),0,d,1.888f,i%5?.00082f:.00127f,grid.shade(i%5?1.119f:.977f));
  line(g,P(0,0,.00018f),d,0,i%5?.00082f:.00127f,1.686f,grid.shade(i%5?1.095f:.958f));
 }
 for(float d:{-1.f,1.f}){
  line(g,P(0,0,.00042f),0,d*.848f,1.887f,.0034f,pencil);
  line(g,P(0,0,.00042f),d*.941f,0,.0034f,1.699f,pencil);
  line(g,P(0,0,.00045f),0,d*.855f,1.896f,.0013f,blue);
  for(int i=0;i<4;i++)line(g,P(0,0,.00053f),d*(.94f-i*.03f),.88f,.017f,.0064f,pencil);
 }
 line(g,P(0,0,.00052f),-.902f,0,.0026f,1.7f,maho::stain);
 for(int i=0;i<873;i++){
  T p=P(1.99f*(rnd(351*i+54)-.5f),1.85f*(rnd(411*i+673)-.5f),.00038f)*RZ(1.94f*rnd(123*i+19));
  line(g,p,0,0,.003f+.021f*rnd(817*i),.00086f,page.shade(.65f+.28f*rnd(153*i+85)));
 }
 for(int i=0;i<53;i++){
  V a={.568f+.018f*(rnd(i+907)-.5f),-.86f+i*.031f,.0006f};
  pen(g,{},a,a+Y*.032f,.00142f,page.shade(.846f));
 }
 if(paperOnly)return g;
 // 粗糙圆规线，第二支铅笔的辅助切线及一组光线偏折图。原点在实物中心。
 T p=P(0,0,.001f);
 for(float r:{.522f,.299f,.173f}){
  stroke(g,p,[=](float u){float a=6.394f*u-.345f;
    return polar(a)*(r+.0017f*sinf(a*3+.7f)+.0014f*sinf(13*a));},r==.299f?ink:blue,r==.299f?.00374f:.0022f,224,.477f);
  arc(g,p*P(.0018f,.0032f,.00009f),r,.363f,2.77f,pencil,.00091f,90);
 }
 for(int i=0;i<24;i++)arc(g,p,.407f,i*piF/12,.152f,pencil,.00118f,11);
 // 使用真实弯曲、不同近拱距的光线，手稿右侧保留投影延长线和角平分线。
 for(int k=-3;k<=3;k++)if(k!=0){
  float b=k*.176f;
  stroke(g,p*P(0,0,.0002f),[=](float u){
    float x=-.836f+1.661f*u;
    float d=.5f*(x+sqrtf(x*x+.074f));
    return V{x,b-(.115f/b)*d,0};},k==1?blue:pencil,.00137f,69);
 }
 pen(g,p,V{-.836f,.0f,.0003f},V{.831f,.0f,.0003f},.00146f,blue);
 for(float d:{-1.f,1.f}){
  pen(g,p,Y*(.155f*d),Y*(.586f*d),.0014f,pencil);
  pen(g,p,V{.821f,0,0},V{.78f,.021f*d,0},.00175f,pencil);
  for(int i=0;i<13;i++){
    float x=(i+1)*.055f*d;
    pen(g,p,V{x,-.009f,0},V{x,.009f,0},.0011f,blue);
  }
  for(int k=0;k<21;k++){
   float a=(k*.0134f+.691f)+(d<0?piF:0.f);
   pen(g,p,polar(a)*.304f,polar(a-.041f)*.342f,.00091f,pencil);
  }
 }
 for(int i=0;i<40;i++)pen(g,p,V{-.765f+i*.0395f,.379f,0},V{-.748f+i*.0395f,.379f,0},.00145f,pencil);
 for(int j=0;j<18;j++)pen(g,p,V{.391f+j*.026f,.092f,0},V{.405f+j*.026f,.092f,0},.0011f,pencil);
 arc(g,p*P(.252f,.379f,.00042f),.359f,-.326f,.332f,redLead,.00172f,16);
 arc(g,p*P(.252f,.379f,.00042f),.365f,-.317f,.313f,redLead,.00096f,16);
 hand(g,p*P(.683f,.262f,.00053f)*S(.071f),'p',redLead);
 hand(g,p*P(-.769f,.178f,.00063f)*S(.081f),'b',blue);
 hand(g,p*P(.386f,-.278f,.00063f)*S(.093f),'r',pencil);
 derivation(g,p*P(-.797f,.648f,.00072f)*RZ(.035f)*S(.121f),false,ink);
 derivation(g,p*P(.214f,-.682f,.00073f)*RZ(.051f)*S(.117f),true,redLead);
 stroke(g,p,[](float u){return V{.211f+.605f*u,-.796f+.044f*u+.007f*sinf(3.17f*u),.00083f};},redLead,.00263f,29,.41f);
 // 荧光针和胶片均压紧在纸上。右上角与左下角保留两次不同曝光的取样。
 observation(g,P(-.632f,-.616f,.0048f)*RZ(-.161f));
 T sample=P(.565f,.647f,.0012f)*RZ(.046f);
 for(int j=0;j<3;j++){
  T eye=sample*P((j-1)*.188f,0,0);
  g.disc(eye,.087f,.0006f,ink,42);
  for(int i=0;i<33;i++){
    V a=polar(tau*rnd(i+72))*sqrtf(rnd(i+12))*.081f;
    g.disc(eye*P(a+Z*.00053f),.00085f+.00149f*rnd(i*74),.00019f,ivory,6);
  }
  T q=eye*P(0,0,.00067f);
  arc(g,q,.045f,.28f+j*.71f,.69f+j*1.12f,ivory,.0031f,34);
  arc(g,q,.042f,3.46f+j*.41f,.34f+j*.21f,ivory,.0021f,20);
  g.disc(q*P(.041f-j*.018f,.024f,.00019f),.0041f,.00014f,maho::card,8);
 }
 g.disc(P(0,0,.0025f),.0271f,.00104f,ink,27);
 return g;
}
// 纸上每一个轴向采样点对应立体焦线上的一个落脚点。没有全屏滤片。
// 弧线从接近纸面的远端以掠射角弯到近轴处，焦散靠近轴时自然变密。
inline V caustic(float a,float r){
 float q=std::max(r-.185f,0.f);
 float z=.229f/(1+12.1f*q+44.f*q*q);
 z+=.019f*sinf(a-.43f)*expf(-13.f*q);
 return V{cosf(a)*r,sinf(a)*r,z};
}
inline float birth(float t){return inout(ramp(112.722f,114.247f,t));}
inline T field(float t){
 float b=birth(t);return frame()*P(0,0,.009f)*S(1,1,.001f+.999f*b);
}
inline V bend(float u,float bias){
 // 从笔尖画过的切线起，沿同一条弯线拾起光路。
 V q=track(u*.814f);
 float a=atan2f(q.y,q.x),r=std::max(.197f,len(q)+bias);
 V p=caustic(a,r);
 p.z+=.006f+.013f*sinf(piF*u);
 return p;
}
inline void optics(Cast& c){
 Geo relief,threads,light,post,core;
 Paint film{rgb(0x476880),.187f,.127f,.032f,24};
 relief.patch([=](float u,float v){
  return caustic(tau*u,.186f+.289f*(.045f*v+.955f*v*v));},136,36,film);
 for(auto& v:relief.v)v.m.w=.051f+.416f*sq(1-v.n.w);
 c.make("~pf_refraction",std::move(relief));
 // 同一折射面旁的两道强焦散。宽色带接住细丝透过的光，边缘保留背面的方格。
 Geo curve,corona;
 Paint ribbon{W,.183f,.064f,0,24};
 for(int j=0;j<6;j++){
  auto start=corona.v.size();
  float a=j*piF/3+.09f*sinf(j*13.1f);
  corona.patch([=](float u,float v){
   float phi=a+u*(j%2?1.718f:1.581f);
   float width=(j%3?.013f:.021f)*sinf(piF*u);
   float r=.191f+.097f*sq(1-u)+.009f*sq(sinf(2.16f*phi))+width*(v-.28f);
   return caustic(phi,r)+Z*(.016f+.015f*u+.018f*(j%2));
  },121,9,ribbon);
  for(size_t k=start;k<corona.v.size();k++){
   auto& v=corona.v[k];float u=v.p.w,x=v.n.w;
   float e=expf(-sq((x-.417f)*4.78f));
   V cool=mix(rgb(0x125dd7),rgb(0x92eaff),e),warm=mix(rgb(0xf33d0e),rgb(0xffc575),e);
   float strength=sq(sinf(piF*u))*(.636f+.27f*sinf(u*12+j*7)+.109f*sinf(u*71));
   v.c.xyz=j%2?cool:warm;v.m.z=strength*(.664f*sinf(piF*x)+1.89f*e);v.m.w=.128f;
  }
 }
 c.make("~pf_corona",std::move(corona));
 for(int i=0;i<6;i++){
  auto start=curve.v.size();
  curve.patch([=](float u,float v){
   float d=i?.004f+i*.0041f:0;
   V a=bend(u,d);
   float w=(i?.00063f:.00227f)*(2*v-1);
   V n=unit(cross(Z,bend(sat(u+.002f),d)-bend(sat(u-.002f),d)));
   return a+n*w+Z*(.0041f*i*sinf(piF*u));
  },203,3,ribbon);
  for(size_t k=start;k<curve.v.size();k++){
   auto& v=curve.v[k];float u=v.p.w,w=v.n.w;
   v.c.xyz=mix(vermilion,i<3?honey:cyan,sm(.05f,.811f,u));
   v.m.z=(i==0?2.58f:1.311f)*sinf(w*piF)*(.19f+sm(0,.91f,u));
   v.m.w=.061f;
  }
 }
 c.make("~pf_deflection",std::move(curve));
 // 让与印相对应的恒星光线构成固定曲率场，分布在焦线外侧，不扫过圆心。
 for(int j=0;j<63;j++){
  float a=tau*j/63+.016f*rnd(j+781),wide=.386f+.49f*rnd(j+451);
  float lean=.206f+.601f*rnd(46*j+323),h=.00033f+.00064f*sq(rnd(j+389));
  V col=j%4?rgb(0x3f91af):rgb(0xc78e62);
  auto start=threads.v.size();
  threads.patch([=](float u,float v){
    float r=.186f+wide*sq(u);
    return caustic(a+lean*(1-u)*expf(-2.f*u)+(.5f-v)*h/r,r);
  },58,1,lit(col,.77f));
  for(size_t k=start;k<threads.v.size();k++){
   auto& v=threads.v[k];float u=v.p.w;
   v.c.xyz*=.126f+.873f*sq(1-u);
   v.m.z=.148f+.698f*sq(1-u);
  }
 }
 c.make("~pf_rays",std::move(threads));
 // 同一摄影机能看到光线的内缘、蓝侧散射与外缘余辉。外层的线在纸上落回实点。
 for(int group=0;group<5;group++){
  Geo rays;
  for(int j=0;j<29;j++){
   int tag=j+73*group;
   float a=6.283f*rnd(39+17*tag),sweep=.35f+3.67f*sq(rnd(41+tag*17));
   float gap=.00071f+.177f*sq(sq(rnd(24*tag+98)));
   float thickness=.00026f+.00172f*sq(rnd(tag+592));
   float phase=3.1f*rnd(7*tag),height=.0024f+.012f*rnd(12*tag+712);
   V col=mix(group%2?rgb(0x3870cc):rgb(0xeb4d19),group%2?cyan:honey,rnd(tag+199));
   float exposure=.391f+1.18f*rnd(tag*3+731);
   auto start=rays.v.size();
   rays.patch([=](float u,float v){
    float b=a+sweep*u,delta=(2*v-1)*thickness*(.02f+.98f*sinf(piF*u));
    float r=.187f+gap*(.4f+1.31f*sq(1-u))+.009f*sq(sinf(b*1.22f+phase))+delta;
    V p=caustic(b,r);p.z+=height*(.43f+.6f*cosf(b+phase));
    return p;
   },54,2,lit(col,exposure));
   for(size_t k=start;k<rays.v.size();k++){
    auto& v=rays.v[k];float u=v.p.w,t=v.n.w;
    float power=(.195f+.805f*sq(sinf(piF*u)))*(.52f+1.1f*sq(sinf(u*8.7f+phase)));
    v.c.xyz*=power*(.91f+.09f*sinf(13.2f*u))*(.29f+.71f*sinf(piF*t));
   }
  }
  c.make("~pf_arc"+std::to_string(group),std::move(rays));
 }
 // 暖白的主弧把曲率读成一条不断的线。各点的横断面有不同的发射强度。
 for(int j=0;j<3;j++){
  auto start=core.v.size();
  core.patch([=](float u,float v){
   float a=tau*u;
   float r=.188f+.0045f*j+.0028f*sq(sinf(a*1.5f))+.0022f*(v-.5f);
   return caustic(a,r)+Z*(.014f+j*.002f);
  },200,4,lit(W,1.f));
  for(size_t k=start;k<core.v.size();k++){
   auto& v=core.v[k];float u=v.p.w;
   float hot=sm(-.37f,.52f,sinf(tau*u-.563f));
   v.c.xyz=mix(cyan,honey,hot);
   float intensity=(.33f+1.57f*sq(cosf(tau*u+.559f)))*(.094f+.906f*sq(sinf(piF*v.n.w)));
   v.m.z=intensity*(j==0?3.167f:j==1?1.19f:.71f);
  }
 }
 c.make("~pf_limb",std::move(core));
 light.ball({},lit(W,1.f),8,5);c.make("~pf_mote",std::move(light));
 post.disc({},1,1,lit(W,1.f),7);c.make("~pf_tick",std::move(post));
}
inline void build(Cast& c){
 c.make("pf_dual",diagrams());
 Geo g,h;g.disc({},1,1,Paint{W,.51f,.085f},9);
 c.make("pf_pen",std::move(g));
 h.ball({},Paint{W,.247f,.126f},22,14);
 c.make("pf_ink",std::move(h));optics(c);
}
inline float progress(float t){
 float v=.183f*ramp(108.084f,113.337f,t)+.266f*sm(108.084f,110.57f,t)+.551f*sm(109.91f,113.329f,t);
 return sat(v);
}
inline void write(Cast& c,T f,float t){
 float progressNow=progress(t);
 if(t<108.028f)return;
 float glow=sm(111.974f,113.014f,t);
 constexpr int n=321;
 for(int i=0;i<n;i++){
  float u=float(i)/n;if(progressNow<=u)break;
  float d=std::min(float(i+1)/n,progressNow);
  V a=track(u),b=track(d);
  if(len(a-b)<.000014f)continue;
  float width=.0039f+.00098f*sinf(u*16.21f)+.00072f*rnd(177+i*71);
  T line=between(a,b,width)*S(1,1,1.14f);
  c.show("pf_pen",f*P(0,0,.00416f)*S(1,1,.38f)*line,vermilion*(.591f+.201f*rnd(i*13+4)));
  float age=progressNow-u;
  if(glow>0&&age<.293f&&t<113.669f){
   float k=(1-sm(.05f,.293f,age))*(1-sm(113.3f,113.669f,t));
   c.show("~pf_tick",f*P(0,0,.0061f)*S(1,1,.71f)*line,mix(vermilion,honey,k),k*glow*1.29f);
  }
 }
 float press=sm(108.028f,108.273f,t)*(1-sm(113.329f,113.566f,t));
 if(press>.001f){
  V p=track(progressNow);
  c.show("pf_ink",f*P(p+Z*.006f)*S(.021f,.021f,.0082f)*S(press),redLead.c);
  c.show("~pf_mote",f*P(p+Z*.011f)*S(.0151f,.0151f,.0077f)*S(press),mix(vermilion,honey,glow),.611f+glow*2.414f);
 }
}
inline void expose(Cast& c,float t,Music m){
 float start=sm(112.527f,113.473f,t),b=birth(t);
 float ign=sm(112.907f,113.248f,t)*(1-sm(113.358f,113.901f,t));
 if(ign>.001f)c.show("~pf_mote",frame()*P(0,0,.018f)*S(.026f*ign),rgb(0xffcf78),2.19f+1.78f*ign);
 if(start<.0005f)return;
 float open=sm(112.975f,113.641f,t);
 float tempo=(t-112.527f)*.437f+sm(112.79f,114.498f,t)*1.933f;
 float energy=.94f+.12f*m.lead+.042f*m.attack;
 T p=field(t)*S(.009f+.991f*open,.009f+.991f*open,1);
 c.show("~pf_deflection",field(t),W,1.214f*start*energy);
 float spark=sm(112.61f,114.693f,t);
 if(spark>0&&spark<1){
  for(int j=0;j<11;j++){
   float u=spark-j*.0043f;if(u<=0)continue;
   float w=.0079f*sinf(piF*u)*(1-.075f*j);
   if(w>.00013f)c.show("~pf_mote",field(t)*P(bend(u,0)+.005f*Z)*S(w),honey,2.86f*energy);
  }
 }
 if(open>.008f){
  c.show("~pf_refraction",p);
  c.show("~pf_rays",p,W*open,.116f+b*1.114f);
  c.show("~pf_limb",p*RZ(-tempo*.786f),W*open,energy*(.716f+b*.883f));
  c.show("~pf_corona",p*RZ(-.583f*tempo),W,energy*(.67f+1.68f*b));
  for(int k=0;k<5;k++){
   float w=tempo*(k%2?.626f:-.941f)*(1+.306f*k)+k*.37f;
   c.show("~pf_arc"+std::to_string(k),p*RZ(w),W*open,energy*(.33f+1.36f*b));
  }
 }
 // 暗场粒子在焦面上加速、弯折，保留中间的实物成像空间。
 for(int j=0;j<309;j++){
  float v=rnd(2417+j),speed=.088f+.148f*rnd(103+j);
  float u=frac(1+v-(t-kindle)*speed);
  float a=6.283f*rnd(123*j+219)-tempo*.217f+1.95f*sq(1-u);
  float r=.196f+(.273f+.368f*rnd(333+j))*sq(u);
  float k=sm(0,.139f,u)*(1-sm(.767f,1.f,u))*open;
  if(k<.016f)continue;
  float wide=(.00038f+.00211f*sq(rnd(j*17+11)))*k;
  V pos=caustic(a,r);
  pos.z+=.067f*sq(rnd(71*j+482))+.008f;
  V col=mix(honey,cyan,sm(.28f,.692f,rnd(22*j+1)));
  T loc=p*P(pos)*RZ(a);
  c.show("~pf_mote",loc*S(wide,wide*(.94f+6.26f*sq(1-u)),wide),col,(.11f+1.42f*b)*k);
 }
}
inline maho::Approach lens(float t){
 const maho::Approach poses[]={
  {106.496f,{-.469f,-1.08f,5.074f},{-1.06f,1.65f,.262f},40.26f,1.76f,.0105f},
  {107.14f,{-1.15f,-1.239f,4.955f},{-1.116f,.739f,.016f},37.426f,.861f,.0097f},
  {108.025f,{-1.328f,-.535f,4.39f},{-1.014f,.47f,.031f},35.697f,.267f,.0072f},
  {108.764f,{-1.016f,-.711f,3.612f},{-.671f,.393f,.018f},34.082f,-1.447f,.0053f},
  {109.69f,{-1.038f,-.758f,2.53f},{-.284f,.17f,.013f},34.416f,-3.431f,.0047f},
  {110.76f,{-.324f,-.551f,2.22f},{.048f,.057f,.006f},35.78f,1.841f,.0039f},
  {111.615f,{.549f,-.421f,1.846f},{.138f,-.114f,.008f},35.54f,5.822f,.0033f},
  {112.443f,{.612f,.166f,1.455f},{-.024f,-.077f,.012f},36.84f,3.037f,.00263f},
  {113.053f,{.311f,.383f,1.541f},{-.043f,.071f,.025f},38.42f,-.917f,.00294f},
  {113.545f,{.108f,.351f,1.876f},{-.024f,.023f,.095f},42.04f,-4.787f,.0037f},
  {114.182f,{-.342f,.201f,1.533f},{.003f,.037f,.183f},42.947f,-8.297f,.0031f},
  {114.887f,{-.264f,-.057f,1.038f},{.027f,.021f,.185f},43.817f,-4.804f,.00201f},
  {115.64f,{0,-.04f,.72f},{0,0,.16f},43.f,0.f,.00113f},
  {116.328f,{.016f,-.018f,.604f},{.007f,.003f,.144f},42.53f,1.152f,.00087f},
  {117.833f,{-.017f,.002f,.492f},{-.004f,.003f,.134f},41.07f,2.779f,.00066f},
  {119.12f,{.001f,.01f,.378f},{0,0,.134f},39.31f,4.299f,.00058f}
 };
 int n=std::size(poses),i=0;while(i<n-2&&t>poses[i+1].time)i++;
 auto a=poses[std::max(i-1,0)],b=poses[i],d=poses[i+1],e=poses[std::min(n-1,i+2)];
 float u=ramp(b.time,d.time,t),h=d.time-b.time;
 auto interp=[&](auto A,auto B,auto D,auto E){
  auto left=(D-A)*(h/(d.time-a.time)),right=(E-B)*(h/(e.time-b.time));
  return mix(B,D,sm(u))+left*(u*sq(1-u))-right*(sq(u)*(1-u));
 };
 T f=frame();
 return {t,f.pt(interp(a.eye,b.eye,d.eye,e.eye)),f.pt(interp(a.aim,b.aim,d.aim,e.aim)),
         interp(a.fov,b.fov,d.fov,e.fov),interp(a.bank,b.bank,d.bank,e.bank)+(-.058f+sheetRoll)/deg,
         interp(a.aperture,b.aperture,d.aperture,e.aperture)};
}
inline void play(Cast& c,Stage& s,float t,Music m){
 maho::play(c,s,t,m);
 letter::put(c,maho::heading(t),U"神経科学会",letter::Paper,.156f);
 for(int i=0;i<2;i++)letter::put(c,maho::name(i,t),i?U"牧瀬 紅莉栖":U"比屋定 真帆",letter::Paper,.155f);
 if(t<begin)return;
 T page=sheet(t);c.show("pf_dual",page);write(c,page,t);expose(c,t,m);
 auto cam=lens(t);float blend=inout(ramp(begin,107.127f,t));
 s.cam(mix(s.eye,cam.eye,blend),mix(s.look,cam.aim,blend),mix(s.fov,cam.fov,blend),
   mix(s.bank/deg,cam.bank,blend),mix(s.aperture,cam.aperture,blend));
 float press=sm(107.343f,110.625f,t),dim=sm(111.67f,114.701f,t);
 float charge=sm(112.381f,113.487f,t)*(1-sm(113.604f,114.229f,t));
 s.aimShadow=s.look;
 s.span=mix(s.span,2.611f,press);
 s.key=mix(s.key,rgb(0x85adcd),dim);s.accent=mix(s.accent,cyan,dim);
 s.keyPower*=1-.924f*dim;s.env*=1-.788f*dim;
 s.radiance[0]*=1-.872f*dim;s.radiance[1]*=1-.961f*dim;
 float rise=sm(112.918f,114.395f,t),direction=2.73f-.327f*(t-kindle);
 for(int i=0;i<2;i++){
  V aim=frame().pt(polar(direction+i*piF)*.221f+Z*.084f);
  s.point(i,mix(s.lamp[i],aim,rise),mix(s.radiance[i],i?honey*.831f:cyan*1.27f,rise),mix(s.lr[i],.145f,rise));
 }
 float lift=sm(109.277f,111.976f,t);
 V anchor=page.pt(track(progress(t))+Z*.222f);
 anchor=mix(anchor,frame().pt({.138f,-.04f,.286f}),sm(113.516f,114.447f,t));
 s.point(2,mix(s.lamp[2],anchor,lift),mix(s.radiance[2],honey*(.161f+charge*.866f+.19f*dim),lift),mix(s.lr[2],.121f,lift));
 s.sky=mix(s.sky,rgb(0x0e1c39),dim);s.horizon=mix(s.horizon,rgb(0x29374e),dim);
 s.depth*=1-.71f*dim;s.bloom+=.033f*charge+.052f*dim;s.exposed*=1-.174f*dim;
 s.vignette+=.166f*dim;s.streak+=.036f*dim;
}
} // namespace proofsheet
