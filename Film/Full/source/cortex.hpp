#pragma once
#include "../../source/film.hpp"
#include "letterpress.hpp"

// 记忆纤维，纵裂，负形，离散，再生。全部时间使用完整版绝对秒。
namespace cortex {
const V frost=rgb(0x99f5ff),sea=rgb(0x28a5c6),indigo=rgb(0x33568c),paper=rgb(0xf6efd7),
 gold=rgb(0xffac54),ember=rgb(0xff4732),signal=rgb(0xff6534);
const Paint shell{rgb(0x4aabc7),.226f,.37f,0,40},carbon{rgb(0x172944),.37f,.42f,0,42},
 pewter{rgb(0x88bac8),.288f,.632f,0,42},foil{rgb(0xc18e55),.341f,.69f,0,42},
 enamel{rgb(0xe4dfc8),.281f,.21f,0,42};
inline float beat(float t,float at,float decay=.16f){
 float u=std::max(0.f,t-at);return (1-expf(-92*u))*expf(-u/decay);
}
inline V curved(V a,V b,V c,V d,float u){
 float k=u*u;
 return b+.5f*((c-a)*u+(2*a-5*b+4*c-d)*k+(-a+3*b-3*c+d)*k*u);
}
inline V path(const vector<V>& pts,float u){
 int n=int(pts.size())-1;
 float a=sat(u)*n;int j=std::min(n-1,int(a));
 return curved(pts[std::max(0,j-1)],pts[j],pts[j+1],pts[std::min(j+2,n)],a-j);
}
inline T half(int side,float t){
 float open=sm(71.495f,72.525f,t);
 return P(side*(.04f+open*1.538f),.082f*side*open,.12f*side*open)*RZ(-.124f*side*open)*RY(.061f*side*open);
}
template<class F>inline void flow(Geo& g,F line,float radius,V tint,float start,float duration,int steps=35,int sides=5,float tap=1.f){
 size_t b=g.v.size();
 g.curve(line,radius,Paint{tint,.283f,.47f,duration,41},steps,sides,tap);
 for(;b<g.v.size();b++)g.v[b].m.w=start-69.06f;
}
inline void send(Cast& c,const string& key,T t,float base,float level=1){
 c.show(key,t,W,1,base,level);
}
namespace anatomy {
// 沿额极到枕极取冠状切片。每个切片的外侧、穹顶、近中线壁分别成形。
// 坐标 s 约为前后弧长，v 沿外侧裂上行，越过顶部后进入内侧。
constexpr int U=236,H=234;
constexpr float ax=4.52f,ay=2.445f,period=tau*ay;
inline int index(int i,int j){return (std::clamp(i,0,U)*H+(j%H+H)%H);}
inline float angleAt(float v){return v/ay;}
struct Fold{
 int side;
 vector<float> depth;
 vector<V> points;
 Fold(int s):side(s),depth((U+1)*H),points((U+1)*H){}
 void stamp(float x,float y,float r,float a){
  int i0=lroundf((x/(piF*ax)+.5f)*U),j0=lroundf(y/period*H);
  int rx=1+int(r*U/(piF*ax)),ry=1+int(r*H/period);
  for(int i=i0-rx;i<=i0+rx;i++){
   if(i<0||i>U)continue;
   float dx=(i/float(U)-.5f)*piF*ax-x;
   for(int j=j0-ry;j<=j0+ry;j++){
    float dy=j/float(H)*period-y,w=(dx*dx+dy*dy)/(r*r);
    if(w>=1)continue;
    float& d=depth[index(i,j)];d=std::max(d,a*sq(1-sqrtf(w*.803f+.009f)));
   }
  }
 }
 void sulcus(float r,float a,std::initializer_list<V2> marks){
  vector<V> k;for(auto p:marks)k.push_back(V{p.x,p.y,0});
  int n=int(k.size()-1)*35;
  for(int j=0;j<=n;j++){
   float u=j/float(n);
   V p=path(k,u);
   float x=p.x,y=p.y;
   float edge=.21f+.79f*sm(0,.119f,u)*sm(1,.881f,u);
   float dx=.134f*sinf(3.3f*y+x*.43f)+.057f*sinf(5.1f*x+y+side)+.038f*cosf(8*y-.7f*side);
   float dy=.142f*sinf(3.51f*x-y*.42f+.31f*side)+.046f*sinf(6.7f*x-1.144f*y);
   stamp(x+dx,y+dy,r*(.66f+.34f*edge),a*edge);
  }
 }
 void grooves(){
  // 外侧裂及其升支，中央沟，中央前、后沟。
  sulcus(.79f,1.56f,{{3.7f,-1.63f},{2.2f,-.99f},{1.26f,-.54f},{-.09f,-.357f},{-1.51f,.13f},{-2.574f,.69f}});
  sulcus(.48f,.9f,{{1.98f,-.91f},{2.27f,-.013f},{2.057f,.472f}});
  sulcus(.63f,1.22f,{{-1.136f,5.521f},{-.857f,4.29f},{-.752f,3.13f},{-.176f,2.333f},{.18f,1.66f},{.618f,.76f},{.875f,-.022f}});
  sulcus(.5f,.9f,{{.087f,4.56f},{.28f,3.51f},{.702f,2.785f},{.926f,2.03f},{1.536f,1.17f},{1.36f,.097f}});
  sulcus(.56f,1.02f,{{-2.15f,4.92f},{-1.74f,3.713f},{-1.38f,2.503f},{-1.113f,1.91f},{-.157f,1.248f},{.041f,.264f}});
  // 额叶的上、中、下回。分歧处保留相接的短沟。
  sulcus(.59f,1.02f,{{.486f,3.095f},{1.871f,3.376f},{2.825f,3.174f},{4.283f,3.64f},{5.376f,3.16f},{6.367f,3.24f}});
  sulcus(.55f,.92f,{{1.179f,1.69f},{2.018f,1.772f},{2.827f,2.195f},{3.837f,2.099f},{4.515f,2.54f},{5.489f,2.008f}});
  sulcus(.51f,.96f,{{1.671f,.556f},{2.622f,.8f},{3.037f,1.102f},{4.274f,.801f},{4.858f,1.222f},{6.252f,.895f}});
  sulcus(.48f,.82f,{{2.42f,-.74f},{3.12f,-.144f},{3.997f,-.278f},{5.253f,-.08f},{6.459f,-.273f}});
  sulcus(.46f,.78f,{{3.423f,2.201f},{3.496f,2.71f},{3.096f,3.01f}});
  sulcus(.44f,.83f,{{4.094f,1.919f},{3.794f,1.472f},{4.127f,.82f}});
  sulcus(.49f,.76f,{{2.119f,-.44f},{2.861f,-.111f},{2.679f,.22f}});
  sulcus(.49f,.88f,{{.66f,4.97f},{2.2f,4.416f},{3.961f,4.623f},{5.9f,4.444f}});
  // 顶叶、枕叶与围绕颞极的两条长沟。
  sulcus(.58f,1.f,{{-1.19f,2.443f},{-2.147f,2.351f},{-3.024f,1.857f},{-4.184f,2.399f},{-5.213f,2.291f}});
  sulcus(.53f,.98f,{{-3.413f,5.642f},{-3.854f,4.434f},{-3.449f,3.353f},{-4.178f,2.736f},{-4.03f,1.767f}});
  sulcus(.48f,.91f,{{-2.684f,2.391f},{-2.347f,3.34f},{-2.769f,4.251f}});
  sulcus(.47f,.86f,{{-1.074f,.494f},{-1.317f,1.103f},{-2.764f,1.437f},{-3.341f,.621f},{-4.414f,1.182f},{-5.243f,.782f}});
  for(int n=0;n<5;n++){
   float y=-1.317f+1.344f*n;
   sulcus(.447f,.83f,{{-4.709f,y},{-5.443f,y+.34f},{-5.894f,y+.041f},{-6.607f,y+.261f}});
  }
  sulcus(.655f,.96f,{{2.94f,-2.077f},{1.913f,-1.726f},{.702f,-1.479f},{-.644f,-1.207f},{-2.05f,-.478f},{-3.53f,-.379f},{-4.11f,.428f}});
  sulcus(.532f,.86f,{{3.114f,-3.191f},{1.221f,-2.692f},{-.1f,-2.368f},{-1.471f,-1.966f},{-3.24f,-1.256f},{-4.628f,-1.572f}});
  sulcus(.439f,.76f,{{-2.51f,-.54f},{-2.284f,-1.063f},{-2.575f,-1.729f}});
  sulcus(.475f,.7f,{{.171f,-2.342f},{-.118f,-1.846f},{.177f,-1.314f}});
  // 内侧面可见的扣带沟与胼胝体上方的弧形边界。
  sulcus(.609f,1.08f,{{-4.093f,7.723f},{-3.212f,6.87f},{-1.48f,6.196f},{.477f,6.044f},{2.151f,6.184f},{3.766f,6.782f},{4.47f,7.986f}});
  sulcus(.714f,1.21f,{{-3.312f,8.237f},{-2.375f,7.436f},{-.73f,7.184f},{1.707f,7.308f},{2.643f,7.839f},{2.617f,8.62f}});
  for(int i=0;i<8;i++){
   float x=-4.826f+1.351f*i;
   sulcus(.437f,.752f,{{x,6.239f},{x-.284f,5.46f},{x+.061f,4.674f}});
   sulcus(.54f,.73f,{{x,8.677f},{x-.351f,9.415f},{x+.214f,10.696f},{x-.388f,11.83f}});
  }
 }
 V position(float x,float v,float& groove)const{
  float a=x/ax,b=angleAt(v),z0=sinf(a),r=std::max(0.f,cosf(a));
  float top=sinf(b),outer=cosf(b);
  float span=powf(r,.717f);
  float wall=powf(.5f+.5f*outer,1.39f);
  float front=sm(.251f,.845f,z0),rear=sm(-.193f,-.823f,z0);
  float lobe=expf(-sq((v+1.627f)/1.111f)-sq((x-.361f)/2.203f));
  float notch=expf(-sq((x-2.971f)/.693f))*sm(.03f,-.721f,top);
  float width=(3.674f-.301f*front-.342f*rear+.149f*top)*wall*span;
  float y=.18f+.381f*z0+.192f*r+
      span*((top>0?2.755f:2.241f)*copysignf(powf(fabsf(top),.831f),top)+front*sm(.063f,-.766f,top)*.53f);
  y+=.477f*notch-.286f*lobe;
  width+=.284f*lobe-.181f*notch;
  float z=4.687f*z0+.231f*r*top-.222f*r*rear+.201f*notch;
  // 环岛沟围成的斜向裂隙，揭开覆盖的额颞盖后，岛内短回向下收拢。
  float h=v+.476f+.284f*x;
  float rho=sqrtf(sq((x-.659f)/1.47f)+sq(h/.579f));
  float insula=sm(1.041f,.69f,rho);
  float ridge=sin(14.3f*(x-.65f)+h*(2.71f*x-4.6f));
  float d=powf(std::max(.0f,groove),.681f);
  float ring=expf(-sq((rho-.86f)*8.56f));
  d=mix(d,.67f+.136f*ridge,insula)+.594f*ring;
  float channels=.032f*sinf(9.31f*x+3.413f*sinf(v*3.7f)+v)
       +.093f*sinf(3.13f*v+1.081f*sinf(3.334f*x)+.782f*x)*cosf(1.81f*x-.36f*side);
  float relief=(.086f+channels-.475f*d)*powf(r,.875f);
  float med=sm(-.374f,-.98f,outer)*r;
  width+=relief*outer*(1-med*.728f)+.178f*med*(.286f+d)+.742f*powf(1-r,2.f);
  y+=relief*top+.098f*r*sinf(a*4.f-.44f*side);
  z+=relief*z0*.843f+.083f*r*sinf(b*3.f+.42f*side);
  groove=sat(.91f*d+.219f*ring);
  return V{side*(.082f+std::max(0.f,width)),y,z};
 }
 V at(float x,float y)const{
  float u=std::clamp((.5f+x/(piF*ax))*U,0.f,U-.001f),v=frac(y/period)*H;
  int i=int(u),j=int(v);
  return mix(mix(points[index(i,j)],points[index(i+1,j)],u-i),mix(points[index(i,j+1)],points[index(i+1,j+1)],u-i),v-j);
 }
 void build(Cast& c){
  grooves();Geo tissue,tract,field,feed,medulla;
  for(int i=0;i<=U;i++)for(int j=0;j<H;j++){
   float x=(i/float(U)-.5f)*piF*ax,y=(j-H/4)/float(H)*period;
   int q=index(i,j-H/4);
   points[q]=position(x,y,depth[q]);
  }
  tissue.v.reserve((U+1)*H);
  for(int i=0;i<=U;i++)for(int j=0;j<H;j++){
   int q=index(i,j);
   V d=points[index(i+1,j)]-points[index(i-1,j)],e=points[index(i,j+1)]-points[index(i,j-1)];
   V p=points[q],norm=unit(cross(e,d))*float(side);
   if(i==0||i==U)norm=i==0?-Z:Z;
   float delay=1.389f+.149f*(4.6f-p.z)+.077f*p.y+.211f*side+.12f*sinf(.959f*p.z+.74f*p.x);
   tissue.vert(p,norm,shell,depth[q],delay);
   if(i)tissue.quad(index(i-1,j),q,index(i,j+1),index(i-1,j+1));
  }
  // 由间脑侧向外扇出的投射纤维；短联络纤维越过每条相邻的沟。
  for(int k=0;k<113;k++){
   float x=-5.78f+11.53f*rnd(413+k),v=-2.03f+6.46f*rnd(917+k);
   V a=at(x,v),b=at(x+.772f+.723f*rnd(k+101),v+.351f);
   V hub={.611f*side,-.736f+.819f*rnd(191+k),x*.374f};
   V bend=mix(hub,a,.451f)+Y*(.68f+.31f*rnd(k+2));
   auto route=[=](float u){return mix(mix(hub,bend,u),mix(bend,a,u),u);};
   float start=70.019f+1.18f*rnd(k+28);
   for(int j=0;j<3;j++){
    V delta={side*.032f*j,.014f*j,.027f*j};
    flow(tract,[=](float u){return route(u*.964f)+delta*sinf(piF*u);},j?.0057f:.015f,
       k%23==0?ember:k%7==1?gold:frost,start+j*.033f,.54f,19,4,.238f);
   }
   flow(tract,[=](float u){return mix(a,b,u)-unit(a-hub)*(.314f*sinf(piF*u));},.008f,sea,start+.497f,.209f,13,4);
  }
  // 软膜表面细线按邻接关系分叉，延迟以母枝上实际接触点为起点。
  for(int k=0;k<38;k++){
   float x=-5.71f+10.733f*rnd(1911+k),v=-2.346f+8.25f*rnd(541+k);
   float h=(k%2==0?1:-1)*(1.1f+1.737f*rnd(k+43));
   auto branch=[&](float u){return at(x+.483f*sinf(4*u+k)+.28f*u,v+h*u);};
   float start=70.343f+.99f*rnd(k+303)+.139f*side;
   flow(field,branch,.0123f,k%8==0?gold:sea,start,.628f,51,4,.177f);
   for(int n=0;n<4;n++){
    float a=.124f+.189f*n;
    auto twig=[&](float u){float p=a+u*.143f;return at(x+.483f*sinf(4*p+k)+.28f*p+u*(n%2?-.751f:.478f),v+h*p);};
    flow(field,twig,.0061f,frost,start+.628f*a,.249f,18,4,.083f);
   }
  }
  // 选中一条传导路线。连续三段接力，主线穿过外侧裂，再向冠面内侧绕行。
  vector<V> marks={V{4.696f,.853f,0},V{3.146f,.611f,0},V{1.843f,-.286f,0},V{.527f,-.562f,0},
    V{-.566f,.023f,0},V{-.749f,1.302f,0},V{-.51f,2.243f,0},V{-1.271f,3.742f,0},V{-1.679f,4.41f,0},V{-.691f,6.384f,0}};
  for(int k=0;k<3;k++){
   auto route=[&](float u){V p=path(marks,(k+u)/3.f);V q=at(p.x,p.y);
    return q+unit(q-V{1.65f*side,.34f,0})*.029f;};
   float start=70.444f+.394f*k+(side==1?.432f:0);
   flow(feed,route,.032f,side<0?ember:gold,start,.411f,109,7);
   field.bead(route(0),.047f,lit(side<0?ember:paper,.861f),9,6);
  }
  // 小脑的横向薄叶与向下收束的脑干，各自独立，避免挡住裂隙的通路。
  for(int k=0;k<23;k++){
   float a=(k-11)/11.48f,r=sqrtf(1-a*a);
   auto fn=[=,this](float u){
    return V{side*(1.017f+1.124f*r*cosf(tau*u)),-1.881f+.827f*a+.105f*sinf(2*tau*u),-2.247f+1.467f*r*sinf(tau*u)};
   };
   medulla.curve(fn,.085f,Paint{mix(indigo,sea,k*.023f),.369f,.45f,.074f,42},46,7);
  }
  medulla.curve([&](float u){return V{side*(.312f+.091f*u),-1.154f-2.33f*u,-.486f-.871f*u};},.396f,carbon,21,17,.421f);
  string n=side>0?"r":"l";
  c.make("~cx_cortex"+n,std::move(tissue));c.make("cx_white"+n,std::move(tract));
  c.make("cx_surface"+n,std::move(field));c.make("cx_feed"+n,std::move(feed));c.make("cx_low"+n,std::move(medulla));
 }
};
}
inline V inlet(float u){
 static const vector<V> line={V{-19.2f,3.27f,20.71f},V{-16.48f,2.18f,17.33f},V{-14.749f,.712f,13.433f},
  V{-12.58f,.097f,9.072f},V{-10.359f,-1.184f,5.745f},V{-6.328f,-2.662f,3.762f},V{-3.511f,-1.974f,3.248f},V{-2.44f,.438f,3.61f}};
 return path(line,u);
}
inline T along(float u){return P(inlet(u))*face(inlet(u+.001f)-inlet(u-.001f));}
inline float travel(float t){
 float a=ramp(69.06f,69.995f,t),b=ramp(69.995f,70.833f,t);
 float joined=.169f+.19f*(.41f*a+.59f*sq(a))+.641f*(1-sq(1-b));
 // 第一下全奏附近用两段曲线原有的端速连接，避免贴住光纤的星点在一帧内跳速。
 constexpr float h=.058f,ta=69.995f-h,tb=69.995f+h;
 if(t<=ta||t>=tb)return joined;
 constexpr float x=(.935f-h)/.935f,y=h/.838f;
 constexpr float begin=.169f+.19f*(.41f*x+.59f*x*x),end=.359f+.641f*(1-(1-y)*(1-y));
 constexpr float va=.19f*(.41f+1.18f*x)/.935f,vb=1.282f*(1-y)/.838f;
 float q=ramp(ta,tb,t);
 return mix(begin,end,sm(q))+2*h*q*(1-q)*((1-q)*va-q*vb);
}
inline void inletMesh(Cast& c){
 Geo filaments,conduit,bindings,remote;
 // 一束纤维在焦平面上交叉，透明包层外还有八股扭转束和两组厚薄不同的髓鞘。
 for(int k=0;k<33;k++){
   float p=tau*rnd(114+k),w=.061f+.213f*rnd(k+51);
   auto strip=[=](float u){
    float a=p+u*(3.61f+.914f*rnd(k+369));
    float r=.007f+.019f*k/33.f+w*(.29f+sm(.28f,.44f,u)*(2.56f+1.4f*sinf(9*u+k)));
    return along(u).pt(polar(a)*r);
   };
   float at=k%4==0?69.53f:69.947f+.36f*rnd(k+193);
   flow(filaments,strip,.004f+.0081f*rnd(74+k),k%5==0?gold:k%3==0?frost:sea,at,.866f,134,5);
 }
 filaments.curve(inlet,.018f,lit(frost,.55f),175,9);
 for(int j=0;j<38;j++){
   float lo=j/38.f,hi=lo+.02374f;
   for(int n=0;n<4;n++){
    float a=tau*n/4+.6f*lo;
    conduit.patch([&](float u,float v){
     float q=mix(lo,hi,v);
     float r=.102f+.037f*sm(.22f,.66f,q)-.013f*sq(2*v-1);
     return along(q).pt(polar(a+1.533f*u)*r);
    },6,7,Paint{rgb(0x87ccdc),.256f,.19f,0,24});
   }
   if(j%3==1){
    auto t=along(lo);
    float r=.105f+.037f*sm(.22f,.66f,lo);
    bindings.ring(t,r-.031f,r,.017f,pewter,22,.004f);
    bindings.ring(t*P(0,0,.036f),r-.027f,r,.009f,foil,22);
   }
 }
 for(auto& v:conduit.v)v.m.w=.167f;
 // 低亮度远景支束从引线下方分出，斜掠过焦点外的空间。
 for(int i=0;i<9;i++){
  float x=5.31f+.729f*i;
  float k=i%2?1.f:-1.f;
  auto trunk=[=](float u){
   return V{x+1.87f*cosf(4*u+i),k*(3.15f+.28f*i+2.57f*cosf(5*u+.391f*i)),-14.1f+28.71f*u};
  };
  for(int j=0;j<4;j++){
    auto route=[=](float u){return trunk(u)+polar(.316f*i+u*5.948f)*(.023f+.157f*j);};
    flow(remote,route,.013f+.0091f*rnd(13*i+j),i==5?gold:sea,69.86f+.158f*i+.017f*j,1.29f,59,4);
  }
  for(int j=0;j<11;j++){
    float u=.174f+.059f*j;
    auto twig=[=](float q){return trunk(u+.049f*q)+V{1.63f*q,k*(.37f*sinf(7.14f*q)+3.18f*q),.1f};};
    flow(remote,twig,.013f,sea,69.86f+.158f*i+u*1.29f,.349f,17,4,.13f);
  }
 }
 c.make("cx_distal",std::move(remote));
 Geo dot,head;
 head.lathe({},{{.001f,-1},{.134f,-.57f},{.432f,-.216f},{.84f,-.052f},{1,.044f},{.694f,.115f},{.001f,.173f}},lit(W,1),10,0,tau,true);
 dot.ball({},lit(W,1.f),10,6);
 c.make("cx_inlet",std::move(filaments));c.make("~cx_tube",std::move(conduit));c.make("cx_cuff",std::move(bindings));
 c.make("cx_head",std::move(head));c.make("cx_soma",std::move(dot));
}
constexpr float gateZ=-.648f;
inline V rim(float a,float r=1,float z=0){
 return V{1.158f*r*cosf(a),2.205f*r*sinf(a),gateZ+z};
}
inline void aperture(Cast& c){
 Geo g,wires,relays;
 // 椭圆开孔贯通前后两面。内壁上七层金属镀线对应七个取样频带。
 T t=P(0,0,gateZ)*S(1.158f,2.205f,1);
 for(int j=0;j<3;j++){
  g.ring(t*P(0,0,-.216f*j),.988f+.016f*j,1.183f+.027f*j,.207f,carbon,117,.017f);
  g.ring(t*P(0,0,-.212f*j+.085f),1.173f,1.201f,.028f,pewter,117,.005f);
 }
 g.ring(t*P(0,0,.123f),.989f,1.058f,.055f,lit(paper,1.51f),117,.012f);
 g.ring(t*P(0,0,.114f),1.071f,1.092f,.029f,foil,117,.007f);
 for(int i=0;i<7;i++){
  float z=.066f-.084f*i;
  g.ring(t*P(0,0,z),.966f,.989f+.016f*i,.019f,i==3?lit(ember,1.3f):i%2?pewter:foil,113,.004f);
  int s=i%2?1:-1;
  flow(relays,[=](float u){return rim(piF*.5f+s*u*tau,.952f,z);},.009f,i==4?ember:frost,72.224f+.07f*i,.663f,111,5);
 }
 for(int j=0;j<48;j++){
  float a=tau*j/48;
  g.ring(t*P(0,0,.121f),1.113f,1.174f,.064f,j%6==0?enamel:pewter,4,.009f,a,.104f);
  g.ring(t*P(0,0,-.257f),1.188f,j%6?1.223f:1.262f,.363f,j%6?carbon:foil,4,.009f,a,.093f);
  for(int f=0;f<4;f++){
    float v=a+.029f*f;
    g.box(P(rim(v,1.145f,.157f))*RZ(atan2f(1.158f*sinf(v),2.205f*cosf(v))),V{f?.026f:.051f,.005f,.01f},f?carbon:lit(paper,1.04f));
  }
 }
 for(int side:{-1,1}){
  for(int k=0;k<101;k++){
   float a=(rnd(k+99)-.5f)*2.976f+(side>0?0:piF);
   V q=rim(a,1.137f,-.21f+.311f*rnd(314+k));
   V b=q+V{(.731f+.712f*rnd(103+k))*side,.82f*sinf(5*a),1.187f+2.312f*rnd(k+7)};
   V h=mix(q,b,.447f)+V{side*(.06f+.223f*rnd(k)),.424f*cosf(a*3),-.74f};
   flow(wires,[=](float u){return mix(mix(b,h,u),mix(h,q,u),u);},.006f+.008f*rnd(k+2),k%9==0?ember:k%4==0?gold:sea,71.749f+.61f*rnd(k+45),.393f,23,4,.62f);
  }
 }
 c.make("cx_cradle",std::move(g));c.make("cx_callosal",std::move(wires));c.make("cx_relay",std::move(relays));
}
inline void conduct(Cast& c,float t){
 float a=travel(t),on=sm(69.06f,69.413f,t),fade=1-sm(70.454f,70.94f,t);
 if(t<72.36f)send(c,"cx_distal",{},.14f,.241f*sm(69.968f,70.303f,t)*(1-sm(71.58f,72.36f,t)));
 if(t<73.35f){
  T tether=half(-1,t)*P(.04f,0,0);
  send(c,"cx_inlet",tether,.027f+.23f*on,.18f+.82f*on);
  c.show("~cx_tube",tether);c.show("cx_cuff",tether,W*(.21f+.79f*on));
  if(fade>.001f){
   float r=.021f+.048f*on+.044f*beat(t,69.995f);
   c.show("cx_head",along(a)*S(r,r,.341f+.521f*on),paper,(3.7f+on)*fade);
   for(int i=0;i<13;i++){
    float u=a-(i+.5f)*.0038f;
    V p=inlet(u-.002f),q=inlet(u+.002f);
    float h=.042f*on*(1-i*.061f)+.003f;
    c.show("cx_soma",between(p,q)*S(h,h,.83f),i?sea:frost,fade*(1.906f-.09f*i));
   }
  }
  // 第一下全奏从光芯切线射出，仍沿同一束纤维回收，镜头可穿过光束之间。
  if(t>69.972f&&t<70.491f){
   for(int j=0;j<112;j++){
    float age=(t-69.972f-.041f*rnd(801+j))/(.281f+.193f*rnd(91+j));
    if(age<=0.f||age>=1.f)continue;
    float amp=sm(0,.071f,age)*(1-sm(.461f,.973f,age));
    if(amp<.002f)continue;
    float a=tau*j/112.f,reach=.274f+2.437f*rnd(297+j);
    auto pos=[&](float s){
     return along(.359f+.544f*s).pt(polar(a+.726f*s)*reach*sinf(piF*s));
    };
    V p=pos(age),b=pos(age+.009f);
    float r=(.0026f+.011f*rnd(904+j))*sqrtf(amp);
    c.show("cx_head",P(p)*face(b-p)*S(r,r,.38f+.714f*rnd(519+j)),j%7==0?gold:j%2?frost:paper,2.9f*amp);
   }
  }
 }
 if(t<74.66f){
  float e=sm(69.68f,70.427f,t),open=sm(71.535f,72.38f,t);
  for(int side:{-1,1}){
   string s=side<0?"l":"r";T f=half(side,t);
   c.show("~cx_cortex"+s,f);send(c,"cx_white"+s,f,.092f+.117f*e,e);
   send(c,"cx_surface"+s,f,.066f,e);c.show("cx_feed"+s,f,W,1,.364f,e,1);
   c.show("cx_low"+s,f,W*(.18f+.82f*e),e);
  }
  T f=S(.059f+.941f*open,.381f+.619f*open,1);
  c.show("cx_cradle",f,W*(.039f+.961f*open),open);
  send(c,"cx_callosal",f,.176f,open);send(c,"cx_relay",f,.124f,open);
 }
}
// 镜头轨迹按第一遍副歌的物理落点定时。速度在相邻段落的交接处连续。
struct FramePose {float at;V eye,look;float fov,roll,focus;};
inline FramePose glide(float t){
 static constexpr FramePose keys[]={
 {69.06f,{-17.38f,2.324f,16.899f},{-16.108f,1.917f,16.634f},39.8f,-9.41f,.016f},
 {69.396f,{-16.92f,1.968f,15.596f},{-15.584f,1.458f,15.598f},35.76f,-5.29f,.016f},
 {69.76f,{-16.385f,1.334f,14.314f},{-14.682f,.726f,13.22f},41.91f,11.74f,.012f},
 {69.995f,{-14.824f,1.113f,12.254f},{-13.643f,.392f,11.155f},48.72f,22.96f,.008f},
 {70.175f,{-13.279f,.774f,7.735f},{-6.284f,-.318f,3.786f},63.42f,19.13f,.007f},
 {70.452f,{-11.933f,1.827f,2.27f},{-.314f,-.217f,.189f},43.76f,6.53f,.006f},
 {70.874f,{-10.878f,4.027f,2.684f},{-.343f,-.038f,-.113f},39.51f,-5.18f,.006f},
 {71.337f,{-8.161f,6.917f,7.411f},{-.193f,.17f,-.215f},37.83f,-12.43f,.007f},
 {71.793f,{-3.212f,5.662f,9.04f},{-.068f,.22f,-.296f},43.31f,-8.74f,.008f},
 {72.145f,{-.568f,1.991f,7.554f},{.016f,.267f,-.457f},49.28f,-3.74f,.007f},
 {72.49f,{.019f,.134f,5.672f},{.011f,.011f,-.54f},52.86f,.46f,.004f},
 {72.88f,{.12f,-.131f,3.128f},{.188f,.133f,-.912f},60.44f,6.176f,.004f},
 {73.267f,{.043f,-.211f,-.731f},{-.184f,.123f,-5.474f},67.71f,14.43f,.002f},
 {73.725f,{-.923f,.627f,-4.228f},{-.344f,.388f,-10.502f},58.12f,11.67f,.004f},
 {74.532f,{-2.675f,1.279f,-7.71f},{-.551f,.239f,-14.236f},49.244f,-3.22f,.007f},
 {75.406f,{-.927f,-.401f,-9.612f},{-.487f,.16f,-14.132f},49.35f,-11.28f,.006f},
 {75.968f,{1.436f,-1.143f,-11.483f},{-.421f,.483f,-14.652f},65.2f,-23.76f,.006f},
 {76.53f,{1.992f,1.023f,-14.998f},{.339f,.19f,-19.061f},68.031f,-11.79f,.004f},
 {77.196f,{-.831f,1.922f,-16.934f},{.068f,.233f,-22.877f},60.31f,12.52f,.006f},
 {77.966f,{-1.216f,.642f,-19.636f},{.116f,-.713f,-24.664f},51.73f,7.51f,.004f},
 {78.614f,{.618f,-.161f,-23.471f},{.253f,-1.192f,-28.633f},56.15f,-8.27f,.004f},
 {79.255f,{.724f,.297f,-27.319f},{.046f,-1.69f,-32.291f},46.79f,-7.32f,.005f},
 {79.697f,{.014f,.087f,-29.279f},{.011f,-1.453f,-32.697f},38.73f,-.41f,.005f}};
 int n=sizeof(keys)/sizeof(*keys),i=0;
 if(t<=keys[0].at)return keys[0];if(t>=keys[n-1].at)return keys[n-1];
 while(i<n-2&&keys[i+1].at<t)i++;
 FramePose a=keys[std::max(0,i-1)],b=keys[i],d=keys[i+1],e=keys[std::min(n-1,i+2)];
 float dt=d.at-b.at,u=(t-b.at)/dt;
 auto x=[&](auto p,auto q,auto r,auto w){return mix(q,r,sm(u))+(r-p)*(u*sq(1-u)*dt/(d.at-a.at))-(w-q)*(sq(u)*(1-u)*dt/(e.at-b.at));};
 return {t,x(a.eye,b.eye,d.eye,e.eye),x(a.look,b.look,d.look,e.look),x(a.fov,b.fov,d.fov,e.fov),x(a.roll,b.roll,d.roll,e.roll),x(a.focus,b.focus,d.focus,e.focus)};
}
inline void lighting(Stage& s,float t,Music m){
 FramePose p=glide(t);
 float rise=sm(69.7f,70.174f,t),drive=m.attack*.58f+m.kick*.39f;
 float zero=beat(t,72.49f,.24f),scatter=beat(t,75.406f,.28f),reply=beat(t,77.966f,.23f);
 float hit=beat(t,69.995f,.22f)+zero+scatter+reply;
 s=art::vault();s.other.y=t<74.66f?1:0;s.skyMode=0;
 s.sky=rgb(0x030819);s.horizon=mix(rgb(0x142938),rgb(0x142856),rise)*(.36f+.84f*rise);
 s.fog=mix(rgb(0x070f24),rgb(0x263c5a),sm(69.061f,69.418f,t));s.accent=rgb(0x509abc);s.key=rgb(0xf4e4bc);
 s.depth=.018f+.15f*(1-rise)+.027f*sm(72.06f,74.f,t)-.019f*sm(76.07f,77.94f,t);
 s.aimShadow=p.look;s.span=6.3f;s.shafts=.096f;s.env=.73f;
 s.keyPower=1.51f+.77f*rise;s.bloom=.141f+.049f*hit;s.streak=.037f+.031f*hit;
 s.fringe=.0011f+.00046f*hit;s.echo=.023f+.075f*hit;s.exposed=.913f+.091f*hit;s.grain=1.18f;
 s.vignette=.398f;s.sun=unit(V{-.59f,.631f,-.76f});
 s.ages={t-69.06f,drive,hit,0};s.glow={0,.066f+.934f*rise,0,0};
 s.point(0,p.look+V{-2.842f,.615f,-2.174f},frost*3.86f,3.381f);
 s.point(1,p.look+V{2.116f,2.519f,1.376f},signal*2.984f,2.47f);
 if(t<70.87f)s.point(2,inlet(travel(t))+Y*.021f,paper*(.19f+2.41f*sm(69.06f,69.83f,t)),.421f);
 else s.point(2,p.look+V{.23f,-1.076f,1.251f},gold*(.72f+1.79f*hit),1.83f);
 s.cam(p.eye,p.look,p.fov,p.roll,p.focus);
}
namespace memory {
constexpr V centre={-.473f,.173f,-14.091f};
inline V channel(int side,float u){
 float k=sm(.087f,.657f,u);
 return V{side*(1.116f+.279f*(1-k)*sinf(6.73f*u))+.076f*(1-k),
    -1.501f+(1-k)*(.761f+side*.456f*cosf(4.68f*u)),-20.684f-11.673f*u};
}
struct Segment {V at,axis,color,loose,target,tangent;float l,w,seed,when,launch,receive;int sign;};
inline vector<Segment> segments;
inline void piece(V a,V b,float r,V col,float trigger){
 int i=int(segments.size());float k=rnd(i*3+72),p=rnd(12117+i),q=rnd(61019+i);
 int sign=rnd(14202+i)<.5f?-1:1;
 V mid=(a+b)*.5f;
 float a0=tau*rnd(i+355),w=.128f*sqrtf(rnd(i+1127));
 V fibre=channel(sign,p)+polar(a0)*w*(1-.68f*sm(.37f,.98f,p));
 V drift={6.191f*cosf(a0)*(.147f+.966f*k),4.878f*sinf(a0)*(.14f+.97f*k),-17.968f+5.404f*(q-.5f)*2};
 float a1=q*4.412f-1.77f;
 V stream={3.886f*sinf(a1)*sign+1.69f*cosf(a0),1.73f*cosf(a1)*sign+1.33f*sinf(a0),drift.z};
 drift=mix(drift,stream,.906f*(1.f-k*k));
 V goal=unit(channel(sign,p+.001f)-channel(sign,p-.001f)-.0024f*polar(a0+piF*.5f));
 float release=75.406f+.073f*q+.041f*std::min(6.6f,len(mid-centre));
 float receive=(sign<0?77.96f:78.277f)+p*.639f+.153f*q;
 segments.push_back({mid,unit(b-a),col,drift,fibre,goal,len(a-b),r,k,trigger,release,receive,sign});
}
// 每条光脉由共用端点的镀膜棱柱组成。解体时每段沿独立方向翻转，最后落到一根芯线上。
template<class F>inline void branch(F fn,float w,int n,V tint,float t0,float delay,float end=.127f){
 V a=fn(0);
 for(int i=0;i<n;i++){
  float u=(i+1)/float(n);V b=fn(u);
  piece(a,b,w*mix(1.f,end,u),tint,t0+u*delay);a=b;
 }
}
inline void arbor(Cast& c){
 segments.clear();segments.reserve(6200);
 // 从门后进入的轴突，各自以不同曲率延伸到同一棵树突上。
 for(int k=0;k<28;k++){
  float a=tau*(k+.31f)/28;
  float amp=.692f+.663f*rnd(48+k);
  V a0=rim(a,1.142f,-.48f);
  auto afferent=[=](float u){
   float theta=a+.906f*sinf(piF*u)+1.243f*u;
   float wide=amp*sinf(piF*u)*(2.143f+.523f*cosf(a));
   V p=mix(a0,centre+polar(a)*.307f,u);
   p+=V{1.271f*cosf(theta),sinf(theta),0}*wide;
   p+=polar(theta+4.1f*u)*(.07f*sinf(12.f*u+a));
   return p;
  };
  branch(afferent,.009f+.009f*(k%7==0),51,k%7==0?ember:k%3==1?gold:frost,72.806f+.29f*rnd(k+119),1.457f,.462f);
 }
 // 倾斜的主干和三次分枝。尖端有短回折，中间的髓鞘向远端变薄。
 const V limbs[]={V{-5.94f,.684f,.77f},V{-3.821f,2.92f,-1.567f},V{-.943f,4.22f,-2.649f},
  V{1.367f,2.683f,1.822f},V{5.079f,2.011f,.954f},V{6.44f,.417f,-1.877f},V{3.83f,-2.676f,-1.741f},
  V{1.261f,-3.821f,.582f},V{-1.014f,-3.671f,-4.422f},V{-3.847f,-2.066f,1.386f},V{.324f,1.827f,-6.73f}};
 for(int k=0;k<11;k++){
  V d=limbs[k],h=unit(cross(d,Z)),norm=unit(cross(d,h));
  float t=74.226f+.337f*rnd(817+k);
  V tint=k%4==1?signal:k%4==2?gold:k%2==0?frost:sea;
  auto trunk=[=](float u){
   return centre+(.042f+.958f*u)*d+h*(.338f*sinf(6.42f*u+.647f*k)+.061f*sinf(17.698f*u))+
     norm*(.412f*sinf(4.82f*u)+.15f*sinf(12.528f*u))*u;
  };
  branch(trunk,.057f,39,tint,t,.776f);
  for(int i=0;i<5;i++){
   float s=i%2?-1.f:1.f,u0=.122f+.161f*i+.071f*rnd(k*81+i);
   V start=trunk(u0);
   V dir=unit(d)*(.331f+1.274f*rnd(k*43+i))+s*h*(.691f+.74f*rnd(81+i))+norm*(1.82f*rnd(101+k*19+i)-.781f);
   auto twig=[=](float u){return start+dir*u+unit(d)*(.241f*sinf(7.6f*u))+
        h*(.056f*sinf(17*u)+.15f*sinf(4.71f*u));};
   float at=t+.776f*u0;
   branch(twig,.026f,19,i%2?tint:paper,at,.416f);
   for(int j:{0,1}){
    float u0=.339f+j*.353f;V b=twig(u0);
    V axis=.286f*dir+unit(d)*(.29f-j*.68f)+norm*(.686f*rnd(k*19+i+j)-.293f);
    branch([=](float u){return b+axis*u+h*(.082f*sinf(6.492f*u));},.0117f,10,i%3?tint:frost,at+.416f*u0,.186f);
   }
  }
 }
 for(int k=0;k<18;k++){
  int side=k%2?-1:1;
  V end=channel(side,0);
  auto axon=[=](float u){
   float a=tau*k/18.f+2.119f*u;
   return mix(centre,end,u)+polar(a)*(.14f+1.75f*sinf(piF*u))+
          V{1.021f*sinf(6.29f*u),.714f*sinf(9.42f*u),0};
  };
  branch(axon,.021f,36,k%2?frost:signal,74.463f+.082f*rnd(k+165),.866f);
 }
 // 镂空的胞体由密集偏心的子午线构成，内部留一枚随脉冲收缩的光核。
 for(int j=0;j<47;j++){
  float a=tau*j/47;
  auto meridian=[=](float u){
   float m=a+1.46f*u,phi=piF*(u-.5f),r=cosf(phi)*(.568f+.097f*cosf(4*m+u)+.074f*sinf(8*m));
   return centre+V{r*cosf(m)*1.344f,r*sinf(m),.547f*sinf(phi)};
  };
  branch(meridian,.021f,18,j%4==1?gold:j%3?frost:paper,74.086f+.412f*rnd(199+j),.337f,.394f);
 }
 Geo pieceMesh;
 for(int j=0;j<4;j++){
   V a=polar(j*tau/4),b=polar((j+1)*tau/4);
  V p=.57f*a-Z*.5f,q=.57f*b-Z*.5f,r=.311f*b+Z*.5f,s=.311f*a+Z*.5f;
  V h=a-Z*.117f,k=b-Z*.117f;
  pieceMesh.plane(p,q,k,h,unit(cross(q-p,k-p)),Paint{W,.147f,.681f,j%2?.964f:.148f,Crystal});
  pieceMesh.plane(h,k,r,s,unit(cross(k-h,r-h)),Paint{W,.171f,.647f,j%2?.177f:.92f,Crystal});
  pieceMesh.facet(p,q,Z*(-.5f),lit(W,.675f),-Z);
  pieceMesh.facet(s,r,Z*.5f,lit(W,1.43f),Z);
 }
 c.make("cx_piece",std::move(pieceMesh));
}
inline void scatter(Cast& c,float t,Music m){
 if(t<72.706f)return;
 int key=c.names.at("cx_piece");
 float begin=sm(72.71f,73.498f,t);
 V eye=glide(t).eye;
 int index=0;
 for(auto& v:segments){
  bool guide=index++<28*51;
  float d=t-v.when;
  float flare=expf(-sq(d/.067f)),live=sm(-.066f,.039f,d);
  float impact=beat(t,v.launch,.274f);
  float out=inout((t-v.launch)/(.934f+.248f*v.seed));
  float k=sm(76.135f+.67f*v.seed,v.receive,t),roll=out*(1-k);
  V q=mix(v.at,v.loose,out);
  q=RZ((.414f+v.seed*.811f)*sinf(piF*out)+roll*.72f).v(q);
  q=k>=1.f?v.target:mix(q,v.target,k);
  float fine=v.seed*v.seed*v.seed;
  float r=mix(mix(v.w,.004f+.025f*fine,out),.0062f+.011f*v.seed,k);
  float l=mix(mix(v.l*1.074f,.019f+.121f*fine,out),.096f+.193f*v.seed,k);
  float dist=len(q-eye);
  l=std::min(l,.286f*dist+.003f);r=std::min(r,.042f*dist+.001f);
  V spin=RY((2.111f+v.seed*4.743f)*out).v(v.axis);
  V dir=unit(mix(RZ(roll*4.017f).v(spin),v.tangent,k));
  V color=mix(v.color,v.sign<0?frost:signal,k*.912f);
  color=mix(color,mix(frost,paper,v.seed),sm(.043f,.45f,roll)*.646f*(1-k));
  color=mix(color,paper,.63f*flare+.5f*impact);
  float fade=begin*(.064f+.936f*sm(-.59f,.048f,d)+.71f*flare);
  if(guide){
   float quiet=sm(74.03f,74.943f,t)*(1-out);
   fade*=1-.956f*quiet;r*=1-.741f*quiet;
  }
  float energy=(.17f+live*.33f+2.61f*flare+1.92f*impact+roll*.303f+.263f*m.attack);
  energy=mix(energy,.188f+.173f*v.seed,k);
  c.show(key,P(q)*face(dir)*RZ(roll*6.633f)*S(r,.849f*r,l),color*fade,energy);
 }
 float pulse=sm(73.776f,74.462f,t)*(1-sm(75.418f,75.742f,t));
 if(pulse>.001f){
  float r=(.288f+.089f*m.lead+.138f*beat(t,75.406f))*pulse;
  c.show("cx_soma",P(centre)*S(1.22f*r,r,.971f*r),mix(gold,paper,.26f),2.61f);
 }
}
inline void board(Cast& c){
 Geo base,etch,led,frame;
 const Paint resist{rgb(0x163f46),.359f,.46f,0,42},mask{rgb(0x0c1721),.42f,.18f};
 const Paint copper{rgb(0x805037),.325f,.65f,0,Alloy};
 base.block(V{0,-2.193f,-32.634f},V{18.68f,.437f,20.218f},resist,.081f);
 base.block(V{0,-2.416f,-32.634f},V{18.688f,.028f,20.22f},foil);
 base.block(V{0,-2.595f,-32.634f},V{18.68f,.309f,20.218f},carbon,.047f);
 // 主板嵌在更深的槽体内。板边有排针、分层回流片和承托架。
 frame.block(V{0,-4.036f,-38.46f},V{44.4f,.432f,41.523f},carbon,.092f);
 for(int k=0;k<48;k++){
  float x=(k-23.5f)*.346f;
  frame.block(V{x,-2.401f,-22.455f},V{.141f,.366f,.128f},foil,.012f);
  frame.block(V{x,-3.067f,-22.405f},V{.103f,1.419f,.089f},pewter);
  frame.block(V{x,-3.768f,-21.541f},V{.088f,.047f,1.817f},copper);
 }
 for(int s:{-1,1}){
  V col=s<0?frost:gold;
  for(int n=0;n<28;n++){
   float z=-22.83f-n*1.101f;
   float x=(8.251f+2.4f*rnd(301+n))*s,h=1.751f+3.193f*rnd(107+n);
   frame.block(V{x,h*.5f-2.318f,z},V{.608f,h,.91f},carbon,.068f);
   frame.block(V{x,h-2.3f,z},V{.466f,.067f,.784f},pewter,.013f);
   for(int i=-1;i<2;i++){
    frame.block(V{x-.309f*s,-2.291f+h*.45f,z+.164f*i},V{.021f,h*.743f,.049f},i?foil:lit(col,.272f));
   }
   frame.block(V{6.742f*s,-1.987f,z},V{.208f,.118f,.925f},mask,.025f);
   frame.block(V{6.742f*s,-1.914f,z},V{.058f,.029f,.391f},lit(col,.57f));
  }
  for(int n=0;n<13;n++){
    float x=s*(.156f+n*.141f),z=-36.388f-.247f*n;
    frame.line(V{x,-1.952f,-33.898f},V{x,-1.952f,z},.042f,.017f,copper);
    frame.line(V{x,-1.952f,z},V{x+1.216f*s,-1.952f,z-1.216f},.042f,.017f,pewter);
    frame.ring(P(x,-1.928f,-34.16f)*RX(-piF*.5f),.027f,.054f,.039f,foil,9);
    frame.block(V{x,-1.902f,z},V{.052f,.057f,.105f},lit(col,.483f),.009f);
  }
  frame.block(V{1.621f*s,-1.193f,-36.821f},V{1.927f,1.531f,1.487f},carbon,.065f);
  for(int n=0;n<14;n++){
   float x=(.803f+.123f*n)*s;
   frame.block(V{x,-.284f,-36.821f},V{.05f,.321f,1.414f},pewter,.009f);
   frame.block(V{x,-1.074f,-36.014f},V{.046f,1.016f,.141f},mask,.005f);
   if(n%3==1)frame.block(V{x,-.86f,-35.94f},V{.039f,.143f,.019f},lit(col,.54f));
  }
  for(int i=0;i<7;i++){
   float x=s*(1.563f+.107f*i);
   base.block(V{x,-1.971f,-28.324f},V{.037f,.021f,10.18f},copper);
   // 由同一个时钟驱动的七层金属刻线，每层有四十八个实物采样位。
   for(int j=0;j<48;j++){
    float z=-23.402f-.183f*j;
    base.block(V{x,-1.942f,z},V{.063f,.029f,j%6?.057f:.091f},j%6?foil:enamel);
   }
   flow(etch,[=](float u){return V{x,-1.921f,-23.402f-8.616f*u};},.009f,s<0?frost:gold,78.097f+.019f*i+.269f*(s>0),.814f,52,4);
  }
  for(int j=0;j<10;j++){
   float z=-24.031f-j*1.765f;
   T e=P(s*3.418f,-1.966f,z);
   base.box(e*P(0,.267f,0),V{1.516f,.481f,1.229f},carbon,.057f);
   base.box(e*P(0,.529f,0),V{1.303f,.046f,1.053f},mask,.014f);
   for(int j=0;j<4;j++)base.box(e*P(.261f,.559f,(j-1.5f)*.161f),V{.484f,.021f,.032f},pewter);
   base.disc(e*P(-.473f,.558f,.34f)*RX(-piF*.5f),.059f,.013f,foil,11);
   for(int a:{-1,1})for(int k=0;k<12;k++){
    float p=(k-5.5f)*.091f;
    base.box(e*P(.862f*a,.108f,p),V{.317f,.042f,.052f},pewter);
    base.box(e*P(.979f*a,.051f,p),V{.051f,.119f,.052f},foil);
    base.box(e*P(1.014f*a,.017f,p),V{.152f,.039f,.065f},enamel);
   }
   for(int k=0;k<4;k++){
    float x=s*(4.811f+.621f*k);
    T v=P(x,-1.988f,z)*RX(-piF*.5f);
    base.disc(v*P(0,0,.449f),.216f,.921f,mask,16,.027f);
    base.ring(v*P(0,0,.868f),.202f,.226f,.029f,pewter,16);
    base.disc(v*P(0,0,.915f),.193f,.017f,pewter,16);
    for(int k=0;k<2;k++)base.box(v*P(0,0,.927f)*RZ(k*piF*.5f),V{.314f,.014f,.009f},carbon);
   }
  }
  for(int k=0;k<9;k++){
   float x=s*(.178f+.057f*k),z=-33.684f-.234f*k;
   base.line(V{x,-1.948f,-24.656f},V{x,-1.948f,z},.026f,.012f,foil);
   base.line(V{x,-1.948f,z},V{x+1.16f*s,-1.948f,z-.967f},.026f,.012f,foil);
   base.ring(P(x+1.16f*s,-1.948f,z-.967f)*RX(-piF*.5f),.029f,.049f,.026f,pewter,9);
  }
  V dest=channel(s,1);
  T d=P(dest);
  base.box(d*P(0,0,-.622f),V{1.156f,.929f,1.142f},carbon,.088f);
  base.box(d*P(0,-.409f,-.329f),V{1.263f,.119f,1.903f},pewter,.019f);
  base.ring(d,.237f,.469f,.201f,pewter,36,.033f);
  base.ring(d*P(0,0,.127f),.192f,.379f,.119f,mask,34,.018f);
  base.ring(d*P(0,0,.205f),.176f,.276f,.06f,foil,34,.009f);
  base.ring(d*P(0,0,.247f),.155f,.212f,.062f,mask,36,.009f);
  for(int i=0;i<7;i++){
   T t=d*P((i-3)*.102f,-.351f,.426f);
   base.box(t,V{.078f,.047f,.601f},mask,.006f);
   base.box(t*P(0,.029f,-.036f),V{.043f,.021f,.49f},foil);
   base.ring(t*P(0,.031f,.239f)*RX(-piF*.5f),.012f,.029f,.012f,enamel,9);
  }
  for(int i:{-1,1})for(int j:{-1,1}){
    T bolt=d*P(.473f*i,.354f*j,-.034f);
    base.disc(bolt,.048f,.068f,pewter,14,.007f);
    base.box(bolt*P(0,0,.036f)*RZ(.737f*i*j),V{.058f,.009f,.005f},mask);
  }
  for(int j=0;j<14;j++){
   float a=tau*j/14;
   base.box(d*RZ(a)*P(.431f,0,.111f),V{.057f,.021f,.039f},j%2?carbon:enamel);
  }
  for(int j=0;j<9;j++){
   float z= -.201f-.102f*j;
   base.box(d*P(0,.475f,z),V{.762f,.038f,.034f},pewter);
  }
  for(int j=0;j<4;j++){
   float u=.392f+.111f*j;
   T p=P(channel(s,u))*face(channel(s,u-.001f)-channel(s,u+.001f));
   base.ring(p,.139f,.238f,.061f,pewter,18,.008f);
   base.box(p*P(0,-.278f,0),V{.241f,.407f,.131f},mask,.014f);
  }
  for(int i=0;i<8;i++){
   float n=i*tau/8;
   flow(etch,[=](float u){return channel(s,u)+.057f*polar(n+u*4.613f);},.013f,
         s<0?sea:ember,s<0?77.966f:78.277f,1.122f,56,5);
  }
 }
 led.ring(P(0,0,.192f),.273f,.345f,.028f,lit(W,1),42,.009f);
 led.disc(P(0,0,.044f),.168f,.019f,lit(W,1.69f),28);
 for(int k=0;k<6;k++)led.block(V{(k-2.5f)*.108f,.323f,-.001f},V{.083f,.043f,.022f},lit(W,.93f));
 c.make("cx_board",std::move(base));c.make("cx_base",std::move(frame));
 c.make("cx_bus",std::move(etch));c.make("cx_receiver",std::move(led));
}
inline void receive(Cast& c,float t,Music m){
 if(t<74.935f)return;
 float glow=sm(75.63f,77.992f,t);
 T carrier=P(0,-32.f*(1-inout((t-74.958f)/2.254f)),0);
 c.show("cx_board",carrier,W*(.096f+.904f*glow),glow);
 c.show("cx_base",carrier,W*(.11f+.69f*glow),glow);
 send(c,"cx_bus",carrier,.026f,.76f*glow);
 for(int s:{-1,1}){
  float at=s<0?77.966f:78.277f;
  float f=ramp(at,at+1.122f,t);
  V col=s<0?frost:signal;
  if(f>0&&f<1){
   V p=channel(s,f);
   float r=.147f+.042f*m.kick;
   c.show("cx_head",P(p)*face(channel(s,f+.001f)-p)*S(r,r,.973f),paper,3.06f);
  }
  float fired=sm(at+1.09f,at+1.168f,t);
  c.show("cx_receiver",carrier*P(channel(s,1)),col*(.037f+.963f*fired),(.16f+fired*2.13f));
 }
}
}
inline void build(Cast& c){
 for(int s:{-1,1})anatomy::Fold(s).build(c);
 inletMesh(c);aperture(c);memory::arbor(c);memory::board(c);
}
inline void play(Cast& c,Stage& s,float t,Music m){
 lighting(s,t,m);
 conduct(c,t);memory::scatter(c,t,m);memory::receive(c,t,m);
}
}
