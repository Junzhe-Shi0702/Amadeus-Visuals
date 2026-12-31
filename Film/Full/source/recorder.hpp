#pragma once
#include "cels.hpp"

// 34　桌面为 y=0，摄影机朝 +Z，机顶监看屏与镜头同向。此处一单位是十厘米。
namespace recorder {
const Paint black{rgb(0x171b20),.57f,.114f},leather{rgb(0x221d1c),.688f,.042f,0,Rock},
 charcoal{rgb(0x2c3235),.42f,.23f,0,Shell},cast{rgb(0x625f55),.44f,.52f,0,Alloy},
 alu{rgb(0xa3a59d),.318f,.72f,0,Alloy},nickel{rgb(0x706e62),.279f,.69f,0,Alloy},
 cream{rgb(0xd8cfac),.566f,.06f,0,Stone},paper{rgb(0xeadaba),.792f,.016f},
 oxide{rgb(0x993328),.455f,.133f,0,Shell},brasswork{rgb(0xb18b53),.309f,.633f,0,Alloy},
 leatherette{rgb(0x6a3c2b),.538f,.017f,0,Rock},cotton{rgb(0x3c4849),.71f,.034f,0,Fabric},
 teal{rgb(0x305054),.352f,.27f,0,Shell},wood{rgb(0x64432f),.563f,.027f,0,Rock},
 optical{rgb(0x86bdc6),.17f,.15f,0,24},glass{rgb(0xc3c8ab),.201f,.11f,0,24};
const V redlight=rgb(0xff2810),honey=rgb(0xffb263),tungsten=rgb(0xffcf82),blue=rgb(0x95caca);
inline T up(V p){return P(p)*RX(-piF*.5f);}
inline T camera(){return P(-.135f,2.685f,-.345f)*RY(-.097f);}
inline T deck(){return P(1.464f,.655f,1.79f)*RY(-.235f)*RX(-1.143f);}
inline T button(){return P(.963f,.179f,.216f);}
inline T lamp(){return P(.755f,.327f,.823f);}
inline T pivot(){return P(-.485f,-.009f,.208f);}
inline T tag(){return P(-.444f,-.389f,.126f)*RZ(-.041f);}
inline T axis(V a,V b){return P(a)*face(b-a);}
inline void screw(Geo& g,T t,float r){
 g.disc(t,r,r*.361f,nickel,12,r*.056f);
 for(int j=0;j<2;j++)g.box(t*P(0,0,r*.191f)*RZ(.584f+j*piF*.5f),V{r*1.172f,r*.182f,r*.05f},black);
}
// 直接取 24 kHz 分析文件中每 8 ms 的 RMS。只读 188.75–201.75 秒。
// 幅度表用快起慢落包络。另一个电路保持最近的峰值，逐帧可独立取值。
constexpr float begin=188.75f;
struct Sample{float rms,level,peak;};
inline std::array<Sample,781> signal{};
inline void readLevels(){
 std::ifstream in("score/handset-full.bin",std::ios::binary);
 using Packet=std::array<float,49>;
 in.seekg(static_cast<std::streamoff>(begin*60)*sizeof(Packet));
 float vu=0.f,held=0.f;
 for(auto& point:signal){
  Packet rms;
  if(!in.read((char*)rms.data(),sizeof(rms)))throw std::runtime_error("缺少 34 号录像段的母带音量");
  float power=0.f;
  for(int j=42;j<49;j++)power+=rms[j]*rms[j];
  float a=sqrtf(power/7.f)/.97f;
  vu=mix(vu,a,a>vu?.228f:.089f);
  held=std::max(held*.942f,a);
  point={a,vu,held};
 }
}
inline Sample meter(float t){
 float x=std::clamp((t-begin)*60.f,0.f,779.999f);
 int i=int(x);float u=x-i;
 Sample a=signal[i],b=signal[i+1];
 return {mix(a.rms,b.rms,u),mix(a.level,b.level,u),mix(a.peak,b.peak,u)};
}
inline float press(float t){
 return .38f*(sm(193.916f,194.36f,t)-sm(194.52f,194.856f,t))+
        .63f*sm(195.58f,196.089f,t)+.37f*sm(196.089f,196.15f,t)-.52f*sm(196.176f,196.29f,t)-.48f*sm(198.519f,198.643f,t);
}
constexpr float record=196.154f,replay=198.621f;
inline float on(float t){return sm(196.139f,196.192f,t)*(1-sm(198.557f,replay,t));}
inline float run(float t){return sm(200.301f,200.55f,t);}
inline float db(float rms){return 20*log10f(std::max(.0001f,rms)/.178f);}
inline float angle(float db){return mix(.886f,-.827f,sat((db+20.f)/23.f));}
inline void legend(Cast& c,T f,const char32_t* name,float width,float h,int mode=letter::Milk,float gain=1.f){
 letter::put(c,f*S(width),name,mode,h/width,1.f,gain);
}
namespace model {
// 细长的擦痕随金属件移动，集中在常碰的棱边。亮、暗两侧分别表现露底和积灰。
inline void rub(Geo& g,T t,float w,float h,float length,int n,int seed){
 for(int j=0;j<n;j++){
  float a=.31f*(rnd(j+seed+78)-.5f);
  T mark=t*P((rnd(j+seed)-.5f)*w,(rnd(j+seed+53)-.5f)*h,0)*RZ(a);
  float x=length*(.06f+.62f*rnd(seed+j+98)),y=.0007f+.0024f*rnd(j+seed+132);
  g.facet(mark.pt(V{-x,0,0}),mark.pt(V{.273f*x,y,0}),mark.pt(V{x,0,0}),
          j%4?cast:alu,mark.z);
  g.facet(mark.pt(V{-.822f*x,0,0}),mark.pt(V{.217f*x,-y,0}),mark.pt(V{x,0,0}),leather,mark.z);
 }
}
inline void pedestal(Cast& c){
 Geo g;
 // 台式三脚架的快装板和手柄。三只脚分别压在桌面上，折叠撑臂连接中央滑套。
 g.block(V{.211f,-.717f,-.063f},V{1.111f,.125f,1.319f},black,.033f);
 g.block(V{.211f,-.797f,-.063f},V{.94f,.056f,1.221f},nickel,.014f);
 g.disc(up(V{.19f,-.931f,-.043f}),.396f,.216f,charcoal,32,.021f);
 g.ring(up(V{.19f,-1.031f,-.043f}),.273f,.374f,.027f,brasswork,32);
 g.disc(up(V{.19f,-1.142f,-.043f}),.289f,.189f,cast,24,.018f);
 g.rod(V{.19f,-1.21f,-.043f},V{.19f,-2.195f,-.043f},.071f,alu,12);
 g.disc(up(V{.19f,-2.064f,-.043f}),.147f,.129f,black,18,.012f);
 g.disc(P(.563f,-.948f,-.043f)*RY(piF/2),.136f,.126f,black,24,.014f);
 g.disc(P(.637f,-.948f,-.043f)*RY(piF/2),.082f,.017f,alu,15);
 V h={-.145f,-.919f,.034f},q={-1.371f,-1.168f,-.843f};
 g.rod(h,q,.038f,alu,10);g.rod(mix(h,q,.592f),q,.087f,leather,12);
 for(int j=0;j<3;j++){
  V d=spin(j*tau/3-.394f);
  V a=V{.19f,-1.125f,-.043f}+.203f*d;
  V b=V{.19f,-2.664f,-.043f}+1.395f*d;
  T t=axis(a,b);
  g.rod(a,b,.051f,alu,10);
  g.rod(a,mix(a,b,.606f),.077f,charcoal,12);
  g.ring(t*P(0,0,.084f),.061f,.102f,.088f,nickel,14,.008f);
  g.ring(t*P(0,0,len(a-b)*.602f),.051f,.096f,.129f,black,14,.011f);
  g.rod(V{.19f,-2.064f,-.043f},mix(a,b,.663f),.028f,cast,8);
  g.disc(up(b+Y*.016f),.095f,.072f,black,14,.011f);
  g.ring(t*P(0,0,len(a-b)*.844f),.044f,.056f,.033f,nickel,12);
 }
 c.make("v34_tripod",std::move(g));
}
inline void body(Cast& c){
 Geo g,glassware,shutter,dust,red,standby;
 // 压铸骨架、卷带舱、背挂电池、带扣、橡胶目镜。
 g.block(V{.206f,-.068f,-.241f},V{1.371f,1.147f,1.993f},charcoal,.119f);
 g.block(V{.748f,-.052f,-.176f},V{.606f,1.079f,1.846f},cast,.081f);
 g.block(V{.706f,-.018f,.698f},V{.572f,.978f,.182f},nickel,.053f);
 g.block(V{.721f,-.197f,.788f},V{.545f,.446f,.084f},charcoal,.022f);
 g.block(V{.197f,-.167f,-1.338f},V{1.026f,.891f,.413f},black,.058f);
 for(int i=0;i<8;i++)g.block(V{.193f,-.516f+i*.096f,-1.542f},V{.765f,.02f,.026f},charcoal);
 g.block(V{.043f,.503f,-.534f},V{.65f,.262f,1.179f},charcoal,.041f);
 g.disc(P(.035f,.488f,-1.182f),.239f,.681f,black,32,.026f);
 g.lathe(P(.035f,.49f,-1.503f),{{.16f,0},{.207f,0},{.257f,-.136f},{.301f,-.171f},{.304f,-.206f},{.235f,-.206f},{.147f,-.116f}},leather,34);
 for(int sign:{-1,1}){
  T side=P(sign<0?-.481f:1.055f,-.059f,-.161f)*RY(sign*piF*.5f);
  g.box(side,V{1.626f,.856f,.099f},black,.041f);
  g.box(side*P(0,0,.051f),V{1.551f,.783f,.044f},sign<0?charcoal:cast,.017f);
  for(float x:{-.686f,.686f})for(float y:{-.311f,.311f})screw(g,side*P(x,y,.074f),.027f);
  if(sign<0){
   g.box(side*P(.612f,-.122f,.071f),V{.184f,.172f,.181f},black,.016f);
   for(int j=0;j<3;j++)g.disc(side*P(-.464f+j*.253f,-.173f,.092f),.061f,.038f,black,16,.007f);
  }else{
   g.box(side*P(0,-.111f,.07f),V{1.17f,.441f,.038f},leather,.015f);
   g.box(side*P(.012f,.246f,.078f),V{.951f,.094f,.021f},alu,.006f);
   g.curve([=](float u){return side.pt(V{-.774f+u*1.528f,-.077f+.143f*u,.051f+.177f*sinf(u*piF)});},.059f,leather,36,7);
  }
 }
 for(int i=0;i<6;i++)g.block(V{.729f,.478f,-.782f+.072f*i},V{.342f,.048f,.022f},black);
 g.disc(up(V{.723f,.539f,.268f}),.146f,.135f,charcoal,27,.012f);
 g.disc(up(V{.723f,.61f,.268f}),.126f,.021f,alu,27,.005f);
 for(int i=0;i<24;i++)g.box(up(V{.723f,.543f,.268f})*RZ(tau*i/24)*P(.146f,0,0),V{.017f,.008f,.096f},black);
 // 热靴的外置驻极体话筒、避震托、网罩孔和绞线。
 g.block(V{-.056f,.66f,-.297f},V{.312f,.08f,.4f},nickel,.012f);
 for(float z:{-.47f,.103f}){
  g.block(V{-.056f,.723f,z},V{.134f,.203f,.089f},black,.017f);
  g.ring(P(-.056f,.878f,z),.15f,.184f,.063f,black,18,.007f);
 }
 g.disc(P(-.056f,.878f,-.124f),.157f,1.273f,cast,28,.021f);
 g.disc(P(-.056f,.878f,.494f),.166f,.373f,black,28,.017f);
 for(int n=0;n<9;n++)g.ring(P(-.056f,.878f,.347f+.037f*n),.163f,.169f,.012f,nickel,22);
 g.ring(P(-.056f,.878f,-.282f),.155f,.162f,.087f,teal,28);
 g.ring(P(-.056f,.878f,-.257f),.161f,.165f,.021f,cream.shade(.64f),28);
 g.ring(P(-.056f,.878f,.683f),.138f,.161f,.012f,cast,28);
 for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++)if(i*i+j*j<=28)
  g.disc(P(-.056f+.026f*i,.878f+.026f*j,.683f),.0068f,.007f,nickel,6);
 g.curve([](float u){
  return V{-.056f-.509f*sm(u),.878f-.963f*u+.022f*sinf(u*68),-.754f-.459f*sinf(piF*u)+.124f*u+.022f*cosf(68*u)};
 },.025f,black,81,6);
 // 前组螺圈、滚花、对焦刻度、光闸以及镀膜上的灰点。玻璃下只留窗口的反光。
 g.disc(P(0,0,.669f),.519f,.404f,black,64,.021f);
 g.ring(P(0,0,.927f),.425f,.518f,.203f,charcoal,64,.016f);
 g.ring(P(0,0,1.039f),.423f,.526f,.038f,alu,64,.005f);
 g.ring(P(0,0,1.182f),.429f,.501f,.268f,black,64,.014f);
 g.ring(P(0,0,1.295f),.381f,.492f,.044f,cast,80,.008f);
 g.torus(P(0,0,1.317f),.483f,.003f,nickel,96,5);
 g.torus(P(0,0,1.317f),.389f,.0026f,black,96,5);
 for(int i=0;i<39;i++){
   float a=i*.6843f;
   rub(g,RZ(a)*P(0,.476f,1.3174f),.042f,.008f,.013f,4,720+9*i);
 }
 for(int j=0;j<104;j++){
  T a=RZ(tau*j/104);
  g.box(a*P(.518f,0,.944f),V{.014f,.012f,.144f},black,.003f);
  if(j%3==1)g.box(a*P(.449f,0,1.318f),V{j%12==1?.044f:.021f,.005f,.004f},j==25?oxide:cream);
 }
 for(int j=0;j<5;j++)g.ring(P(0,0,1.214f+.021f*j),.372f+.002f*j,.438f,.014f,black,64,.002f);
 for(int j=0;j<9;j++)g.ring(P(0,0,.918f+j*.026f),.284f+.008f*j,.427f,.019f,j%2?charcoal:black,56,.004f);
 g.disc(P(0,0,.876f),.347f,.012f,black,48);
 for(int j=0;j<10;j++){
  float a=j*tau/10.f,b=(j+1)*tau/10.f;
  V k=Z*1.195f,p=k+polar(a)*.257f,q=k+polar(b)*.257f;
  V u=k+polar(a-.267f)*.413f,v=k+polar(b-.267f)*.413f;
  shutter.plane(p,u,v,q,Z,j%2?charcoal:cast.shade(.41f));
  shutter.rod(p+Z*.001f,u+Z*.001f,.0016f,nickel,4);
 }
 glassware.lathe({},{{0,1.251f},{.084f,1.249f},{.18f,1.243f},{.281f,1.23f},{.346f,1.215f},{.394f,1.192f}},optical,72,0,tau,true);
 for(auto& p:glassware.v)p.m.w=.188f;
 for(int i=0;i<109;i++){
  float r=.354f*sqrtf(rnd(237+i));
  V a=polar(tau*rnd(1343+i))*r+Z*(1.254f-.334f*r*r);
  dust.bead(a,.0006f+.00171f*rnd(895+i),i%3?cast:cream.shade(.62f),5,3);
 }
 for(int i=0;i<11;i++){
  float r=.044f+.289f*rnd(201+i);
  dust.curve([=](float u){return polar(i*4.64f+u*.147f)*r+Z*(1.254f-.334f*r*r);},.00042f,cast,7,4,.3f);
 }
 // 录制灯的护圈、刻纹、导光罩和计时窗口。
 g.disc(lamp(),.113f,.084f,black,32,.009f);
 g.ring(lamp()*P(0,0,.048f),.074f,.098f,.024f,alu,36,.004f);
 g.torus(lamp()*P(0,0,.059f),.09f,.001f,nickel,44,5);
 for(float side:{-1.f,1.f}){
   screw(g,P(.912f,.314f+side*.078f,.79f),.012f);
   g.box(P(.755f+.135f*side,.327f,.791f),V{.012f,.101f,.008f},black,.002f);
   g.box(P(.755f+.135f*side,.327f,.795f),V{.007f,.073f,.005f},brasswork,.001f);
   rub(g,P(.767f,.327f+side*.12f,.7894f),.285f,.016f,.023f,17,341+int(37*side));
 }
 rub(g,P(.925f,.079f,.7894f)*RZ(piF*.5f),.221f,.007f,.013f,17,270);
 vector<V2> cap;
 for(int j=0;j<=49;j++){
  float q=j/49.f,r=.076f*cosf(q*piF*.5f);
  cap.push_back({r,.055f+.044f*sinf(q*piF*.5f)+.00042f*sinf(q*tau*12.f)});
 }
 red.lathe(lamp(),cap,lit(W,1.86f),72,0,tau,true);
 for(auto& v:red.v){
  float r=len((v.p.xyz-lamp().p)*V{1,1,0})/.076f;
  float hot=expf(-4.45f*r*r);
  v.m.z=.45f+1.22f*hot+.32f*sq(sinf(46.f*r));
  v.c.xyz=V{1,1+3.42f*hot,1+6.57f*hot};
 }
 g.block(V{.755f,.132f,.809f},V{.329f,.146f,.062f},black,.012f);
 g.block(V{.755f,.132f,.84f},V{.295f,.115f,.003f},leather.shade(.18f));
 for(float d:{-1.f,1.f})g.block(V{.755f,.132f+.068f*d,.835f},V{.276f,.002f,.004f},nickel.shade(.78f));
 standby.block(V{.622f,.13f,.842f},V{.014f,.066f,.006f},lit(W,1.6f));
 for(int j=0;j<5;j++)g.block(V{.755f,-.081f-.038f*j,.833f},V{.267f,.013f,.012f},black,.002f);
 g.disc(P(.749f,-.356f,.832f),.071f,.037f,black,24);
 g.disc(P(.749f,-.356f,.852f),.047f,.021f,brasswork,18);
 c.make("v34_shape",std::move(g));c.make("v34_iris",std::move(shutter));c.make("~v34_lens",std::move(glassware));
 c.make("v34_dust",std::move(dust));c.make("v34_tally",std::move(red));c.make("v34_gate",std::move(standby));
}
inline void desk(Cast& c){
 Geo g,key,lens,arm,led,conn,commit;
 // 斜面录音台下方为连续楔形机箱，机器两侧固定木饰板。插头从侧壁引出。
 T world=P(1.464f,0,1.79f)*RY(-.235f);
 vector<V2> wedge={{-.883f,.084f},{.834f,.084f},{.834f,.258f},{-.883f,1.064f}};
 conn.extrude(wedge,world*RY(-piF/2),3.114f,charcoal);
 for(float side:{-1.f,1.f}){
  conn.extrude(wedge,world*P(1.567f*side,0,0)*RY(-piF/2),.076f,wood);
  for(float z:{-.719f,.694f})conn.disc(world*up(V{1.412f*side,.045f,z}),.086f,.09f,black,14);
 }
 g.block(O,V{3.088f,1.89f,.172f},cast,.038f);
 g.block(V{0,0,.081f},V{3.017f,1.818f,.041f},charcoal,.011f);
 rub(g,P(0,.886f,.1017f),2.87f,.012f,.147f,77,46);
 rub(g,P(0,-.856f,.1017f),2.865f,.021f,.085f,61,72);
 for(float s:{-1.f,1.f}){
  for(float y:{-.804f,.799f})screw(g,P(s*1.421f,y,.106f),.046f);
  g.block(V{s*1.493f,0,.108f},V{.012f,1.572f,.018f},alu);
 }
 g.block(V{-.476f,.365f,.106f},V{1.737f,.865f,.114f},black,.044f);
 g.block(V{-.476f,.365f,.159f},V{1.672f,.801f,.036f},nickel,.015f);
 g.block(V{-.476f,.365f,.179f},V{1.606f,.743f,.019f},paper.light(.21f));
 lens.block(V{-.476f,.365f,.228f},V{1.603f,.737f,.024f},glass,.009f);
 for(auto& p:lens.v)p.m.w=.093f;
 T t=P(-.485f,-.009f,.195f);
 auto tick=[&](float db,float head,float tail,float w,Paint mat){
  g.box(t*RZ(angle(db))*P(0,(head+tail)*.5f,0),V{w,tail-head,.005f},mat);
 };
 for(int i=0;i<=46;i++){
  float db=.5f*i-20.f;
  tick(db,.617f,.617f+(i%10==0||i==46?.061f:i%2?.019f:.034f),i%10?.004f:.01f,db>=0?oxide:black);
 }
 g.torus(t,.618f,.004f,black,44,4,piF*.5f+angle(3),angle(-20)-angle(3));
 g.torus(t,.585f,.014f,oxide,21,7,piF*.5f+angle(3),angle(0)-angle(3));
 for(int j=0;j<=20;j++){
  float a=-20+j;
  tick(a,.567f,.567f+(j%5?.009f:.021f),j%5?.003f:.005f,cast);
 }
 g.torus(t,.574f,.002f,cast,36,4,piF*.5f+angle(.1f),angle(-20)-angle(.1f));
 for(float x:{-1.223f,.271f})for(float y:{.045f,.692f}){
  T pin=P(x,y,.19f);g.disc(pin,.019f,.006f,nickel,11);
  g.box(pin*P(0,0,.0035f)*RZ(-.41f),V{.024f,.004f,.003f},leather);
 }
 rub(g,P(-.43f,.767f,.1773f),1.444f,.009f,.061f,43,85);
 g.disc(t*P(0,.059f,.018f),.077f,.042f,charcoal,20,.007f);
 screw(g,t*P(0,.067f,.039f),.031f);
 arm.block(V{0,.352f,0},V{.011f,.569f,.006f},black);
 arm.block(V{0,.609f,0},V{.013f,.119f,.007f},oxide);
 // 红色弹簧键，未扣下时能看见压簧与上游行程。两次按压共用这一件。
 g.disc(button()*P(0,0,-.098f),.286f,.09f,black,42,.019f);
 g.ring(button()*P(0,0,-.013f),.205f,.276f,.107f,nickel,44,.009f);
 g.ring(button()*P(0,0,.038f),.205f,.24f,.02f,brasswork,42,.004f);
 g.torus(button()*P(0,0,.041f),.266f,.0031f,alu.shade(.64f),62,4);
 for(int j=0;j<64;j++){
  T f=button()*RZ(j*tau/64.f);
  g.box(f*P(0,.267f,.0407f),V{.004f,.008f,.003f},cast);
  if(j%2==0)rub(g,f*P(0,.246f,.0409f),.021f,.006f,.009f,3,479+5*j);
  if(j%4==0)rub(g,f*P(0,.210f,.0483f),.033f,.002f,.007f,3,391+19*j);
 }
 // 按键面有浅凹拇指窝，磨白的边缘随着弹簧移动。压下后外环留在面板上。
 commit.ring(button()*P(0,0,.045f),.217f,.231f,.012f,lit(W,2.86f),60,.003f);
 for(int j=0;j<4;j++)screw(g,button()*RZ((j+.5f)*piF*.5f)*P(.254f,0,.041f),.011f);
 key.disc(P(0,0,.029f),.189f,.153f,oxide,42,.016f);
 key.lathe({},{{0,.106f},{.075f,.106f},{.092f,.107f},{.123f,.112f},{.148f,.118f},{.161f,.118f},{.173f,.103f}},
           Paint{rgb(0xb63225),.316f,.118f,0,Shell},64,0,tau,true);
 key.disc(P(0,0,.1068f),.059f,.0015f,cream,48);
 key.torus(P(0,0,.1176f),.154f,.0014f,oxide.shade(.649f),64,5);
 key.torus(P(0,0,.1062f),.071f,.00094f,oxide.shade(.526f),44,5);
 for(int j=0;j<44;j++){
  T edge=RZ(j*2.867f)*P(0,.157f,.1184f);
  float r=.001f+.0086f*rnd(179+j);
  key.facet(edge.pt(V{-r,0,0}),edge.pt(V{0,.00155f,0}),edge.pt(V{r,0,0}),j%7?leatherette:paper.shade(.73f),Z);
 }
 for(int j=0;j<9;j++){
  T v=P(.078f*(rnd(j+190)-.5f),.072f*(rnd(j+699)-.5f),.1077f)*RZ(.35f+.31f*rnd(j+285));
  key.facet(v.pt(V{-.004f,0,0}),v.pt(V{0,.0013f,0}),v.pt(V{.008f,.0021f,0}),cream.shade(.548f),Z);
 }
 for(int i=0;i<36;i++)key.box(RZ(tau*i/36)*P(.187f,0,.032f),V{.009f,.011f,.071f},leatherette);
 for(int j=0;j<5;j++)g.ring(button()*P(0,0,-.067f+.016f*j),.127f,.144f,.009f,alu,19);
 for(int j=0;j<3;j++){
  T a=P(.629f+.304f*j,-.616f,.149f);
  g.disc(a,.124f,.079f,black,16,.009f);
  g.disc(a*P(0,0,.074f),.107f,.109f,nickel,18,.014f);
  for(int k=-6;k<=6;k++){
   T b=a*RZ(k*.389f);
   g.box(b*P(0,.129f,-.046f),V{.005f,k%3?.016f:.024f,.004f},k==6?oxide:cream.shade(.683f));
  }
  g.box(a*P(0,0,.128f)*RZ(-.67f+.398f*j)*P(0,.043f,0),V{.013f,.081f,.003f},cream);
 }
 g.block(V{-.46f,-.65f,.097f},V{1.69f,.147f,.044f},black,.017f);
 led.block(O,V{.063f,.08f,.013f},lit(W,1.73f),.004f);
 for(int j=0;j<17;j++)g.block(V{-1.195f+.09f*j,-.649f,.126f},V{.07f,.093f,.013f},cast);
 g.box(tag(),V{1.718f,.308f,.013f},paper,.005f);
 for(float d:{-1.f,1.f}){
  T tape=tag()*P(.787f*d,.025f,.0078f)*RZ(.093f*d);
  g.box(tape,V{.073f,.387f,.0021f},cream.shade(.659f));
  for(int i=0;i<8;i++){
   float x=(i-3.5f)*.009f;
   g.facet(tape.pt(V{x-.0046f,.193f,.0011f}),tape.pt(V{x+.0046f,.193f,.0011f}),
           tape.pt(V{x,.194f+.007f*rnd(44+i),.0011f}),cream.shade(.659f),Z);
  }
 }
 for(int j=0;j<41;j++){
  T v=tag()*P(1.5f*(rnd(j+341)-.5f),.266f*(rnd(j+71)-.5f),.0069f);
  g.facet(v.pt(V{-.004f,0,0}),v.pt(V{0,.0031f,0}),v.pt(V{.018f,.0021f,0}),cream.shade(.675f),Z);
 }
 g.block(V{.941f,.706f,.103f},V{.824f,.159f,.03f},black,.008f);
 for(float s:{-1.f,1.f})screw(g,P(.941f+s*.366f,.706f,.124f),.017f);
 // 电平台、摄录机和机背电源之间的实体软线。桌面支撑中间段。
 V a=world.pt(V{.246f,.526f,-.865f}),b=camera().pt(V{.709f,-.428f,-.84f});
 vector<V> p={a,a-Z*.236f,V{1.611f,.318f,.374f},V{1.564f,.047f,.183f},V{1.687f,.043f,-.294f},
              V{1.994f,.043f,-.977f},V{2.088f,.049f,-1.627f},V{1.863f,.047f,-2.038f},V{1.148f,.052f,-2.164f},
              V{.645f,.187f,-2.056f},V{.548f,.941f,-1.838f},V{.587f,1.872f,-1.854f},b-Z*.43f,b};
 conn.wire(p,.031f,black,9);
 conn.rod(a,a-Z*.187f,.057f,black,12);
 conn.rod(b,b-Z*.48f,.048f,charcoal,12);
 conn.rod(b-Z*.437f,b-Z*.51f,.061f,nickel,14);
 c.make("v34_desk",std::move(g));c.make("v34_key",std::move(key));c.make("v34_needle",std::move(arm));
 c.make("~v34_vu",std::move(lens));c.make("v34_ladder",std::move(led));c.make("v34_connect",std::move(conn));
 c.make("v34_keyRing",std::move(commit));
}
inline void reflection(Cast& c){
 Geo blinds;
 for(int i=-36;i<=36;i++){
   float y=.0073f*i;
   float w=2*sqrtf(std::max(.001f,.295f*.295f-y*y));
   blinds.block(V{0,y,.936f},V{w,.0074f,.003f},lit(mix(rgb(0x102531),rgb(0x52746b),sm(-.253f,.214f,y)),.36f));
 }
 for(int i=0;i<8;i++){
   float y=.043f+.026f*i;
   blinds.box(P(-.087f,y,.949f)*RZ(.053f),V{.226f,.018f,.002f},lit(mix(blue,tungsten,.37f),.317f+.084f*i));
 }
 for(float x:{-.194f,-.085f,.023f})blinds.block(V{x,.133f,.954f},V{.0055f,.213f,.006f},black);
 blinds.block(V{-.087f,.022f,.954f},V{.243f,.009f,.012f},nickel);
 for(int j=0;j<5;j++)blinds.rod(V{-.141f+j*.008f,.071f,.957f},V{-.127f+j*.0034f,.036f,.956f},.0014f,teal,5);
 blinds.block(V{-.121f,.032f,.957f},V{.018f,.015f,.011f},leatherette);
 blinds.block(V{.179f,.048f,.958f},V{.117f,.296f,.018f},leather.shade(.61f));
 for(int j=0;j<4;j++)blinds.block(V{.176f,-.092f+.085f*j,.974f},V{.138f,.006f,.011f},brasswork.shade(.564f));
 for(int j=0;j<3;j++)for(int k=0;k<6;k++){
   float h=.028f+.039f*rnd(j*102+k);
   blinds.block(V{.132f+.015f*k,-.088f+.085f*j+.5f*h,.969f},V{.012f,h,.011f},(j+k)%3?wood.shade(.75f):teal);
 }
 c.make("v34_virtualLight",std::move(blinds));
}
inline void room(Cast& c){
 Geo g,props,daylight;
 // 旧桌、地板和后侧的资料架。桌面压了两条修补木板，边缘露出浅色木芯。
 g.block(V{0,-.263f,-.08f},V{13.58f,.431f,7.388f},wood,.073f);
 for(int j=0;j<7;j++)g.block(V{0,-.034f,(j-3)*1.039f-.08f},V{13.536f,.068f,1.033f},wood.shade(.76f+.38f*rnd(j+107)),.014f);
 for(int i=0;i<61;i++){
  V v={12.883f*(rnd(311+i)-.5f),.001f,6.936f*(rnd(i+3)-.5f)};
  g.box(P(v)*RY(.093f-.16f*rnd(i+19)),V{.226f+.573f*rnd(i+82),.001f,.006f},i%5?black:leatherette);
 }
 for(float s:{-1.f,1.f})for(float z:{-3.196f,2.989f})g.block(V{6.096f*s,-3.79f,z},V{.638f,7.1f,.631f},wood,.031f);
 g.block(V{0,-7.466f,0},V{33.7f,.332f,34.5f},leatherette);
 // 后墙实际开窗，百叶间隙透入的斜光能在机背和木桌上投影。
 Paint plaster{rgb(0x545d57),.86f,.024f,0,Rock};
 auto wall=[&](float l,float r,float b,float t){
  g.block(V{(l+r)*.5f,(b+t)*.5f,-8.86f},V{r-l,t-b,.461f},plaster);
 };
 wall(-15.99f,-9.45f,-9.006f,10.294f);wall(-1.57f,15.99f,-9.006f,10.294f);
 wall(-9.45f,-1.57f,-9.006f,-.842f);wall(-9.45f,-1.57f,7.232f,10.294f);
 g.block(V{-13.219f,.817f,1.814f},V{.41f,21,23.11f},charcoal);
 for(int j=0;j<4;j++)g.block(V{.679f+j*3.87f,-.125f,-7.765f},V{.149f,14.278f,1.435f},wood);
 for(int j=0;j<6;j++){
  float y=j*2.36f-5.586f;
  g.block(V{6.46f,y,-7.748f},V{11.836f,.122f,1.679f},wood);
  for(int i=0;i<21;i++){
   if((i+j)%8==0)continue;
   float h=1.146f+.97f*rnd(j*19+i);
   V v={1.062f+i*.537f,y+.071f+.5f*h,-7.682f};
   g.block(v,V{.479f,h,1.316f},i%4==1?teal:i%4==2?leather:leatherette,.019f);
   g.block(v+V{0,.22f*h,.662f},V{.348f,.46f,.018f},paper.shade(.276f));
   g.disc(P(v+V{0,-.229f*h,.663f}),.081f,.023f,black,8);
  }
 }
 // 百叶后的傍晚，灯罩使热光仅在桌面形成一圈。明暗交界处放一条闲置的线。
 daylight.patch([](float u,float v){return V{-9.694f+8.395f*u,-1.f+8.5f*v,-9.104f};},21,24,lit(W,1));
 for(auto& v:daylight.v){
  float x=v.p.xyz.x+3.55f,y=v.p.xyz.y-5.31f;
  float glow=expf(-sq(x*.243f)-sq(y*.37f));
  v.c.xyz=mix(rgb(0x528e9a),rgb(0xe8f4d7),glow);
  v.m.z=.58f+1.54f*glow;
 }
 g.block(V{-5.51f,-.842f,-8.356f},V{8.342f,.21f,.817f},wood,.025f);
 for(int i=0;i<19;i++){
  float y=i*.443f-.738f;
  g.box(P(-5.51f,y,-8.23f)*RX(.838f+.265f*sm(.17f,.74f,i/18.f)),V{8.18f,.362f,.031f},charcoal,.008f);
 }
 for(float x:{-8.842f,-6.036f,-4.988f,-2.221f})g.rod(V{x,-.807f,-8.007f},V{x,7.47f,-8.007f},.016f,leather,6);
 for(int i=-1;i<=1;i++)g.block(V{-5.51f+i*3.97f,3.17f,-8.054f},V{.137f,8.423f,.17f},wood);
 for(int k=0;k<7;k++){
  T t=P(-2.276f,.053f+.112f*k,-1.979f)*RY(-.43f+.184f*rnd(k+5));
  props.box(t,V{2.1f,.109f,1.16f},k%2?black:teal,.017f);
  props.box(t*P(0,0,.584f),V{1.71f,.066f,.009f},cream.shade(.73f));
 }
 // 手边一盘旧带，保护盖后仰，盒内仍有半卷磁带。压簧、卷盘和写保护拨片均落在盒中。
 T tape=up(V{-1.933f,0,.356f})*RZ(-.137f);
 props.box(tape*P(0,0,.027f),V{.793f,.586f,.054f},teal,.016f);
 for(int d:{-1,1}){
  props.box(tape*P(.38f*d,0,.091f),V{.026f,.579f,.148f},charcoal,.008f);
  props.box(tape*P(0,.278f*d,.082f),V{.742f,.024f,.129f},black,.005f);
  props.disc(tape*P(.379f*d,.253f,.145f)*RY(piF*.5f),.04f,.031f,nickel,10);
 }
 T lid=tape*P(0,.259f,.144f)*RX(-1.774f)*P(0,-.277f,0);
 props.box(lid,V{.732f,.559f,.021f},teal,.006f);
 props.box(lid*P(0,0,-.012f),V{.669f,.493f,.009f},cream.shade(.68f));
 props.box(lid*P(0,.113f,-.019f),V{.663f,.069f,.005f},oxide);
 for(int i=0;i<3;i++)props.box(lid*P(-.044f,-.046f-.069f*i,-.019f),V{.482f,.007f,.006f},cast);
 for(int j=0;j<7;j++)props.box(lid*P(.232f+.012f*j,-.106f,-.019f),V{j%3?.005f:.009f,.132f,.005f},charcoal);
 props.box(tape*P(0,0,.101f),V{.663f,.476f,.097f},black,.016f);
 props.box(tape*P(0,-.19f,.138f),V{.638f,.073f,.051f},teal,.007f);
 for(float d:{-1.f,1.f}){
  T hub=tape*P(.157f*d,.021f,.153f);
  props.disc(hub,.135f,.009f,leather,24);
  props.ring(hub*P(0,0,.006f),.052f,d<0?.12f:.09f,.007f,leatherette,24);
  props.ring(hub*P(0,0,.008f),.032f,.062f,.009f,cream,16);
  for(int j=0;j<6;j++)props.box(hub*RZ(j*tau/6)*P(0,.029f,.009f),V{.009f,.013f,.009f},nickel);
 }
 props.box(tape*P(.249f,-.197f,.166f),V{.052f,.022f,.009f},oxide);
 props.box(tape*P(-.052f,.195f,.15f),V{.495f,.049f,.005f},cream);
 props.disc(up(V{4.926f,.087f,-2.184f}),.695f,.166f,teal,32,.026f);
 V a={4.926f,.154f,-2.184f},b={5.63f,2.966f,-2.831f},d={3.914f,4.676f,-1.96f};
 for(float v:{-.072f,.072f}){
  props.rod(a+X*v,b+X*v,.042f,cast,9);
  props.rod(b+Y*v,d+Y*v,.042f,cast,9);
 }
 props.disc(P(b),.188f,.218f,black,24,.018f);screw(props,P(b+Z*.107f),.074f);
 T hood=P(d)*RZ(-.261f)*RX(.133f)*RX(-piF*.5f);
 props.lathe(hood,{{.944f,-.876f},{.963f,-.838f},{.616f,-.242f},{.354f,-.064f},{.226f,.052f},{.12f,.12f},{0,.12f}},teal,40);
 props.lathe(hood,{{.932f,-.874f},{.933f,-.831f},{.603f,-.241f},{.319f,-.093f}},lit(tungsten,.681f),40);
 props.ball(hood*P(0,0,-.706f)*S(.294f,.297f,.317f),lit(tungsten,4.28f),20,11);
 props.ring(hood*P(0,0,-.851f),.91f,.971f,.057f,brasswork,28,.007f);
 for(int i=0;i<9;i++){
   T f=P(3.893f,.008f+.014f*i,.411f)*RY(-.18f+.159f*rnd(i+89));
   props.box(f,V{1.954f,.012f,2.674f},paper.shade(.79f+.12f*rnd(81+i)));
   if(i==8){
    for(int j=0;j<16;j++){
     float x=-.765f,z=j*.116f-1.039f;
     for(int n=0;n<8;n++){
      float w=.056f+.171f*rnd(379+17*j+n);
      if(x+w>.761f)break;
      props.box(f*P(x+.5f*w,.008f,z)*RY(.042f-.074f*rnd(n+j*31)),V{w,.002f,.013f},nickel);
      x+=w+.023f;
     }
    }
    props.box(f*P(-.842f,.009f,-.083f),V{.006f,.002f,2.373f},oxide.shade(.52f));
    T clip=f*up(V{-.64f,.012f,-1.199f})*RZ(.128f);
    props.torus(clip,.052f,.008f,nickel,18,6,piF,piF);
    for(int s:{-1,1})props.rod(clip.pt(V{s*.052f,0,0}),clip.pt(V{s*.052f,.143f,0}),.008f,nickel,7);
    props.torus(clip*P(0,.143f,0),.052f,.008f,nickel,18,6,0,piF);
   }
 }
 props.disc(P(3.721f,.19f,.419f)*RY(.984f),.054f,1.307f,black,11);
 props.disc(P(3.721f,.19f,.419f)*RY(.984f)*P(0,0,.46f),.062f,.202f,brasswork,11);
 T mug=up(V{-3.314f,0,.611f});
 props.lathe(mug,{{.37f,0},{.383f,.034f},{.448f,.914f},{.435f,.941f},{.394f,.943f},{.39f,.913f},{.349f,.097f}},cream,42);
 props.ring(mug*P(0,0,.833f),.391f,.455f,.033f,teal,32);
 props.disc(mug*P(0,0,.384f),.381f,.009f,leather,28);
 props.torus(mug*P(0,0,.527f),.374f,.0061f,leatherette,32,5);
 props.torus(mug*P(0,0,.946f),.409f,.0072f,cream.shade(.587f),39,5,.379f,4.841f);
 for(int i=0;i<3;i++){
  T stain=up(V{-3.021f+.007f*i,.002f,.962f-.024f*i});
  props.torus(stain,.377f+.009f*i,.004f+.003f*(i%2),wood.shade(i==0?1.46f:.382f),39,4,.09f+.071f*i,4.24f-.43f*i);
 }
 props.torus(P(-3.811f,.506f,.611f),.258f,.052f,cream,23,7,piF*.31f,piF*1.38f);
 props.curve([](float u){return V{-4.87f+.644f*cosf(u*4.45f*piF),.042f+.075f*u,-.931f+.658f*sinf(u*4.45f*piF)};},.024f,black,82,6);
 c.make("v34_room",std::move(g));c.make("v34_objects",std::move(props));c.make("~v34_daylight",std::move(daylight));
}
}
#include "viewfinder.inc"
inline void build(Cast& c){
 readLevels();model::pedestal(c);model::body(c);model::desk(c);model::reflection(c);model::room(c);finder::build(c);
}
inline void controls(Cast& c,float t){
 auto a=meter(t);float hot=on(t);
 T d=deck();
 c.show("v34_desk",d);c.show("~v34_vu",d);
 c.show("v34_connect");
 c.show("v34_key",d*button()*P(0,0,-.064f*press(t)));
 c.show("v34_keyRing",d,redlight*(.061f+.939f*hot),hot);
 float gain=db(a.level);
 c.show("v34_needle",d*pivot()*RZ(angle(gain)));
 // 准备状态也监听电平，录制时按键信号和右侧峰值灯变为红色。
 for(int i=0;i<17;i++){
  float start=i*1.4375f-20.f;
  float k=sm(start-.84f,start+.62f,db(a.peak));
  V col=i<12?rgb(0x73dbad):i<15?honey:redlight;
  c.show("v34_ladder",d*P(-1.195f+.09f*i,-.649f,.139f),col*(.037f+.963f*k),k*(.46f+.463f*hot));
 }
 legend(c,d*tag()*P(0,0,.01f),U"2025.07.28",1.428f,.213f,letter::Paper);
 legend(c,d*P(.941f,.706f,.123f),U"TO 2010",.578f,.126f,letter::Milk);
 legend(c,d*P(.961f,-.224f,.108f),U"REC",.422f,.143f,hot>.5f?letter::Amber:letter::Milk);
 for(int j=0;j<5;j++){
  constexpr float scale[]={-20,-10,-5,0,3};
  const char32_t* marks[]={U"-20",U"-10",U"-5",U"0",U"+3"};
  T at=pivot()*RZ(angle(scale[j]))*P(0,.498f,.039f)*RZ(-angle(scale[j]));
  legend(c,d*at,marks[j],j<2?.146f:.092f,.067f,j<3?letter::Paper:letter::Oxide);
 }
 legend(c,d*P(-.487f,.259f,.247f),U"VU",.231f,.105f,letter::Paper);
}
inline void cameraRig(Cast& c,float t,Stage& s){
 T f=camera();
 // 播放结束后先看到未通电的深红透镜。取景标志向内咬合，读出灯随后才建立亮度。
 float rolling=run(t);
 float fire=on(t)+rolling*(1.f+.129f*expf(-sq((t-200.565f)*19.f)));
 if(t>200.094f&&t<200.945f){
   s.glow=to4(f.pt(lamp().p+Z*.066f),5312.f);
   s.ages=to4(f.pt(lamp().p+Z*.066f+X*.076f),t-200.f);
 }
 finder::show(c,t);
 c.show("v34_tripod",f);c.show("v34_shape",f);c.show("~v34_lens",f);
 float open=.827f+.173f*sm(196.606f,198.354f,t);
 c.show("v34_iris",f*RZ(.189f*fire-.069f*rolling)*S(open,open,1));
 c.show("v34_dust",f);
 float shell=.064f-.044f*sm(199.947f,200.115f,t);
 c.show("v34_tally",f,redlight*(shell+(1.f-shell)*fire),fire*(1.012f+.134f*expf(-sq((t-196.21f)*13.f))));
 c.show("v34_gate",f,mix(honey,redlight,rolling),.611f+.619f*rolling);
 legend(c,f*P(.776f,.131f,.844f),rolling>.5f?U"OUT":t>=replay?U"PLAY":fire>.5f?U"REC":U"STBY",.193f,.084f,rolling>.5f?letter::Amber:letter::Milk,.54f+.49f*fire);
 legend(c,f*P(.752f,-.301f,.836f),U"DV",.124f,.049f,letter::Etch);
 for(int i=0;i<5;i++){
   const char32_t* p[]={U"1.8",U"2.8",U"4",U"5.6",U"8"};
   T k=RZ((i-2)*.313f);
   legend(c,f*k*P(0,.405f,1.325f),p[i],.087f,.038f,letter::Etch);
 }
 // 百叶窗的亮边随视点改变，虹膜与遮光筒裁掉镜缘之外的部分。
 V view=unit(s.eye-f.pt(V{0,0,1.226f}));
 float x=dot(f.x,view),y=dot(f.y,view);
 c.show("v34_virtualLight",f*P(-.043f*x,-.027f*y,0));
}
struct Shot{float t;V eye,look;float fov,roll,blur;};
inline Shot shot(float t){
 static constexpr Shot keys[]={
  {189.60f,{-3.02f,2.621f,10.463f},{-.283f,1.98f,.11f},30.92f,-1.31f,.026f},
  {190.68f,{-2.991f,2.687f,10.292f},{-.194f,2.014f,.059f},30.55f,-1.28f,.024f},
  {191.49f,{-2.87f,2.893f,9.462f},{.029f,2.103f,.019f},30.11f,-1.04f,.028f},
  {192.68f,{-.246f,3.839f,5.45f},{.54f,1.826f,.795f},37.28f,1.56f,.024f},
  {193.372f,{1.405f,3.313f,3.806f},{1.427f,.886f,1.733f},37.94f,4.34f,.011f},
  {194.12f,{2.527f,2.371f,3.463f},{1.952f,.841f,1.75f},35.38f,7.576f,.011f},
  {194.78f,{2.724f,1.937f,3.481f},{2.148f,.947f,1.722f},33.78f,6.913f,.017f},
  {195.53f,{2.633f,2.445f,2.997f},{2.196f,.886f,1.784f},30.62f,4.23f,.019f},
  {196.15f,{2.456f,2.172f,2.864f},{2.354f,1.003f,1.788f},29.96f,1.08f,.012f},
  {196.309f,{2.413f,2.214f,2.868f},{2.291f,1.028f,1.807f},30.14f,.83f,.012f},
  {196.631f,{1.779f,2.578f,2.887f},{1.251f,1.002f,1.484f},34.58f,-4.924f,.013f},
  {197.136f,{.917f,2.528f,2.874f},{.964f,1.087f,1.422f},33.49f,-6.75f,.014f},
  {197.812f,{.548f,3.34f,3.023f},{.62f,3.184f,.494f},37.416f,2.43f,.009f},
  {198.277f,{.566f,3.672f,2.546f},{.701f,3.725f,.379f},34.612f,1.605f,.006f},
  {198.621f,{.622f,3.758f,2.312f},{.731f,3.851f,.392f},32.432f,.439f,.0044f},
  {199.45f,{.762f,3.806f,2.137f},{.746f,3.853f,.401f},32.227f,-.418f,.0037f},
  {199.804f,{.768f,3.761f,2.109f},{.744f,3.805f,.398f},33.263f,-.822f,.004f},
  {200.087f,{.624f,3.349f,1.977f},{.641f,3.334f,.47f},37.417f,-1.427f,.006f},
  // 读出时只俯拍。让灯罩与输出端子同时留在画面内，不再向灯贴近。
  {200.295f,{.548f,3.03f,1.889f},{.54f,3.007f,.598f},35.6f,0.f,.008f},
  {200.411f,{.534f,3.006f,1.884f},{.534f,3.006f,.619f},35.6f,0.f,.008f},
  {200.655f,{.534f,3.006f,1.884f},{.534f,3.006f,.619f},35.6f,0.f,.008f},
  {200.965f,{.534f,3.006f,1.884f},{.534f,3.006f,.619f},35.6f,0.f,.008f}
 };
 int n=sizeof(keys)/sizeof(*keys),i=0;
 if(t<=keys[0].t)return keys[0];if(t>=keys[n-1].t)return keys[n-1];
 while(i<n-2&&keys[i+1].t<t)i++;
 Shot a=keys[std::max(0,i-1)],b=keys[i],d=keys[i+1],e=keys[std::min(n-1,i+2)];
 float dt=d.t-b.t,u=(t-b.t)/dt;
 auto x=[&](auto p,auto q,auto r,auto w){return mix(q,r,sm(u))+(r-p)*(u*sq(1-u)*dt/(d.t-a.t))-(w-q)*(sq(u)*(1-u)*dt/(e.t-b.t));};
 return {t,x(a.eye,b.eye,d.eye,e.eye),x(a.look,b.look,d.look,e.look),x(a.fov,b.fov,d.fov,e.fov),x(a.roll,b.roll,d.roll,e.roll),x(a.blur,b.blur,d.blur,e.blur)};
}
inline void play(Cast& c,Stage& s,float t,Music m){
 s=art::bench();s.other.y=1;s.other.z=0;
 s.env=.518f;s.sun=unit(V{-.454f,.371f,-.948f});s.key=rgb(0xcbede9);s.keyPower=3.25f;
 s.fog=rgb(0x355458);s.depth=.026f;s.accent=rgb(0xb1d9bf);s.horizon=rgb(0x61827b);s.sky=rgb(0x142b39);
 s.aimShadow=V{.52f,1.716f,.527f};s.span=5.294f;s.halo=.717f;s.grain=1.33f;s.contrast=1.053f;
 s.shafts=.197f;s.bloom=.114f+.023f*on(t);s.streak=.021f;s.fringe=.00062f;s.vignette=.467f;
 s.point(0,V{3.64f,3.539f,-1.835f},honey*5.971f,1.764f);
 s.point(1,V{-2.583f,4.763f,-1.241f},blue*5.76f,2.691f);
 s.point(2,V{1.022f,2.109f,3.584f},mix(rgb(0xecdda8),tungsten,sm(196.15f,197.84f,t))*1.759f,2.022f);
 Shot q=shot(t);
 V eye=q.eye,aim=q.look;
 float release=std::max(t-196.15f,0.f);
 aim.y+=.023f*expf(-release*8)*sinf(43*release);
 float focus=len(eye-aim);
 if(t<192.73f)focus=mix(focus,len(eye-camera().pt(V{0,.017f,.952f})),1-sm(191.597f,192.71f,t));
 if(t>197.27f){
  T f=camera();
  V focal=mix(f.pt(lamp().p+Z*.09f),f.pt(finder::front().p+Z*.005f),sm(197.734f,198.284f,t)*(1-sm(199.902f,200.331f,t)));
  focus=mix(focus,dot(unit(aim-eye),focal-eye),sm(197.427f,197.934f,t));
 }
 s.cam(eye,aim,q.fov,q.roll,q.blur,std::max(.042f,focus));
 c.show("v34_room");c.show("~v34_daylight");c.show("v34_objects");
 cameraRig(c,t,s);controls(c,t);
}
}
