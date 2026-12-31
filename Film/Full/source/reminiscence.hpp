#pragma once
#include "cels.hpp"

// 印相、底座、两只杯子和双页都在同一张桌面上。相纸全程不移动。
// 取景从书脊上方掠过，沿着纸面斜向右移，最后从照片里的咖啡杯回落到右页。
namespace maho::reminiscence {
constexpr float width=2.34f,height=width*9.f/16.f;
inline T foot(){return P(-.107f,1.891f,.052f)*RZ(-.047f);}
inline T print(){return foot()*RX(.919f)*P(0,height*.5f+.088f,0);}
inline T emulsion(){return print()*P(0,0,.0078f);}
inline void build(Cast& c){
 Geo g;
 T f=foot(),p=print();
 // 窄木座开槽。两道铜唇分别托住纸背和下沿，后撑落在木座上。
 g.box(f*P(0,.139f,-.008f),{1.816f,.424f,.083f},walnut,.019f);
 g.box(f*P(0,-.073f,-.004f),{1.768f,.007f,.019f},brassEdge,.002f);
 for(float sign:{-1.f,1.f}){
   T pin=f*P(sign*.791f,.203f,.026f);
   model::screw(g,pin,.035f);
   g.box(f*P(sign*.684f,.146f,-.047f),{.25f,.315f,.010f},dark,.003f);
   V a=f.pt({sign*.637f,.293f,.032f}),b=p.pt({sign*.637f,-.393f,-.036f});
   g.rod(a,b,.016f,brassEdge,20);
   g.bead(b,.02f,brassEdge,20,10);
 }
 g.box(p*P(0,-height*.5f-.044f,-.035f),{1.474f,.114f,.027f},brassEdge,.007f);
 g.box(p*P(0,-height*.5f-.069f,.013f),{1.474f,.064f,.024f},brassEdge,.004f);
 // 一层深色卡纸，一层温白的相纸。上方只留撕掉固定胶带后的轻微磨痕。
 g.box(p*P(0,-.008f,-.014f),{width+.114f,height+.157f,.016f},cloth,.006f);
 g.box(p*P(0,-.007f,0),{width+.102f,height+.141f,.012f},card,.004f);
 for(int i=0;i<23;i++){
   float x=-.947f+.322f*rnd(19+i);
   T q=p*P(x,height*.5f+.024f+.025f*rnd(41+i),.0064f)*RZ(.18f*rnd(14+i));
   model::sheet(g,q,.015f+.066f*rnd(173+i),.001f+.003f*rnd(388+i),stock.shade(.71f+.235f*rnd(i)));
 }
 // 一根单独的弯钢丝夹住照片左上角，外圈留在纸背，不跨越人物。
 T clip=p*P(-width*.5f+.094f,height*.5f+.015f,.012f)*RZ(-.139f);
 for(float sign:{-1.f,1.f}){
   g.rod(clip.pt({sign*.043f,.059f,0}),clip.pt({sign*.043f,-.063f,0}),.0054f,nickel,9);
   g.curve([=](float u){float a=u*piF;
     return clip.pt({sign*.043f,.059f+.022f*sinf(a),-.022f*(1-cosf(a))});},.0054f,nickel,19,9);
   g.rod(clip.pt({sign*.043f,.059f,-.044f}),clip.pt({sign*.043f,-.123f,-.044f}),.0054f,nickel,9);
 }
 g.curve([=](float u){return clip.pt({.043f*cosf(piF*u),-.063f-.043f*sinf(piF*u),0});},.0054f,nickel,26,9);
 c.make("mh30_keepsake",std::move(g));
}
inline void display(Cast& c){
 c.show("mh30_keepsake");
 cel::put(c,emulsion(),width,height,"SG0_EV048A",1.53f,1);
}
// 在实物坐标中标记照片附近的眼位。用相邻两段的间距计算共同切线，
// 接近印相时主动减速，最接近时仍沿相纸移动，不在时间分段处停帧。
inline Approach inspect(float t){
 auto close=[](float time,V eye,V target,float fov,float bank){
   T p=emulsion();return Approach{time,p.pt(eye),p.pt(target),fov,bank,.0041f};
 };
 const Approach keys[]={
  {first,{-1.248f,-5.62f,5.29f},{-.15f,.934f,.42f},44.f,-4.5f,.018f},
  {103.24f,{-.96f,-4.883f,4.052f},{-.133f,1.633f,.481f},40.68f,-3.27f,.013f},
  {103.745f,{-.672f,-1.795f,2.981f},{-.103f,2.134f,.63f},35.02f,-4.012f,.008f},
  close(104.07f,V{-.421f,-.283f,2.818f},V{-.096f,-.048f,0},32.40f,-4.33f),
  close(104.405f,V{-.272f,-.041f,2.418f},V{-.05f,.008f,0},31.73f,-4.55f),
  close(104.93f,V{.023f,.073f,2.271f},V{.011f,.025f,0},31.83f,-4.732f),
  close(105.435f,V{.284f,.117f,2.327f},V{.054f,.061f,0},31.96f,-3.815f),
  close(105.765f,V{.572f,.412f,2.681f},V{.169f,-.026f,0},32.352f,-2.017f),
  {106.11f,{.979f,-.293f,3.819f},{.413f,1.662f,.694f},37.47f,-2.102f,.0077f},
  {106.496f,{.821f,-1.769f,5.218f},{.286f,1.037f,.485f},40.26f,-1.748f,.0105f},
  {107.12f,{.709f,-2.113f,5.815f},{.231f,.788f,.325f},38.68f,-2.215f,.0102f}};
 constexpr int n=int(std::size(keys));
 int j=0;while(j<n-2&&t>keys[j+1].time)j++;
 auto a=keys[std::max(0,j-1)],b=keys[j],d=keys[j+1],e=keys[std::min(n-1,j+2)];
 float h=d.time-b.time,u=ramp(b.time,d.time,t);
 auto blend=[&](auto A,auto B,auto D,auto E,auto before){
   auto left=(D-A)*(h/(d.time-a.time)),right=(E-B)*(h/(e.time-b.time));
   if(!j)left=before*(h/(leaf-first));
   return B+(D-B)*sm(u)+left*(u*sq(1-u))+right*(sq(u)*(u-1));
 };
 return {t,blend(a.eye,b.eye,d.eye,e.eye,(V{.69f,-2.63f,6.04f}-keys[0].eye)*.48f),
   blend(a.aim,b.aim,d.aim,e.aim,V{.17f,.428f,.15f}-keys[0].aim),
   blend(a.fov,b.fov,d.fov,e.fov,-6.f),blend(a.bank,b.bank,d.bank,e.bank,2.69f),
   blend(a.aperture,b.aperture,d.aperture,e.aperture,-.009f)};
}
inline void illuminate(Stage& s,float t){
 float close=sm(102.76f,104.07f,t)*(1-sm(105.705f,106.844f,t)),side=sm(103.24f,105.935f,t);
 s.span-=4.343f*close;
 s.bloom-=.053f*close;
 s.vignette-=.138f*close;
 s.point(2,mix(s.lamp[2],V{-.96f+1.917f*side,.539f,2.956f},close),
    mix(s.radiance[2],rgb(0xfff5e2)*2.129f,close),mix(s.lr[2],2.318f,close));
}
// 沿纸上红线落到右页圆图。内圈半径 .300，下一镜的暗环半径是半画高的 .245。
// 通过相同的投影比例和偏心量锁定交接点，页上两人的署名仍完整保留。
inline void registerCircle(Approach& cam,float t){
 float go=phase(t,112.544f,113.532f);
 if(go<=0)return;
 float bank=-.058f,halfHeight=.300f/.245f;
 T axes=RZ(bank);
 V center=(leftRight(1)*P(-.596f,.10f,.0077f)).p;
 V target=center-axes.v({.217f*halfHeight,-.092f*halfHeight,0});
 V eye=target+Z*(halfHeight/tanf(36.08f*deg*.5f));
 cam.eye=mix(cam.eye,eye,go);cam.aim=mix(cam.aim,target,go);
 cam.fov=mix(cam.fov,36.08f,go);cam.bank=mix(cam.bank,bank/deg,go);
}
}
