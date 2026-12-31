#pragma once
#include "../../source/look.hpp"

// 共用舱体，+Z 对准门槛，+Y 竖直，单位为米。按附图 A5/A7、E3/E8 的地面和三道围带定标。
// 外景 E7 的观察方向与舱门法向相差约 27 度。看不见的舱顶、端口与内装按现有机构补足。
namespace capsule {
constexpr float R=1.651f,threshold=1.585f,lip=1.648f,bandTop=3.041f,rad=.467f;
inline T axis(){return RY(-rad);}
inline V radial(float a){return V{sinf(a),0,cosf(a)};}
inline T radialAt(float a,float y,float r){return P(radial(a)*r+Y*y)*RY(a);}
inline T axial(float y){return P(0,y,0)*RX(-piF*.5f);}
inline float shellR(float y){return mix(R,1.447f,ramp(threshold,bandTop,y));}
const Paint hull{rgb(0xb6babb),.447f,.463f,0,Alloy},lipMetal{rgb(0x8e999f),.383f,.588f,0,Alloy},
  pale{rgb(0xd3d6d0),.423f,.356f,0,Alloy},watertight{rgb(0x52585b),.496f,.58f,0,Alloy},
  strap{rgb(0x974543),.518f,.276f,0,Shell},gasket{rgb(0x202429),.672f,.068f,0,Rock},
  carbon{rgb(0x363e42),.537f,.465f,0,Alloy},graphite{rgb(0x17212a),.515f,.39f,0,Alloy},
  oxide{rgb(0x644238),.731f,.197f,0,Rock},brass{rgb(0xb1875c),.295f,.656f,0,Alloy},
  liner{rgb(0x735c4a),.693f,.06f,0,Fabric},edging{rgb(0xa68668),.473f,.348f,0,Shell},
  coal{rgb(0x262323),.684f,.093f,0,Rock},glaze{rgb(0x75a3b5),.166f,.093f,0,24};
const V straw=rgb(0xffdc9a),blue=rgb(0xa3dbf4);
inline void fasten(Geo& g,T t,float r=.0123f,Paint body=lipMetal){
 g.disc(t,r,.38f*r,body,7);
 g.disc(t*P(0,0,.214f*r),r*.424f,.075f*r,graphite,6);
}
inline void ring(Geo& g,float y,float r,float h,Paint mat,float thickness=.029f){
 g.ring(axial(y),r-thickness,r,h,mat,96,.005f);
}
inline void cover(Geo& g,float lo,float hi,float a,float b,float r0,float r1,Paint p,int n=8,int m=4){
 auto k=g.v.size();
 g.patch([=](float u,float v){return radial(mix(a,b,u))*mix(r0,r1,v)+Y*mix(lo,hi,v);},n,m,p);
 for(;k<g.v.size();k++){
  auto& w=g.v[k];V v=w.p.xyz;
  // 挡水圈下的雨渍偏竖直。装甲接缝更暗，板中部保留连续的弧面高光。
  float x=atan2f(v.x,v.z),y=v.y,edge=std::min({w.p.w,1-w.p.w,w.n.w,1-w.n.w});
  float grime=sm(.67f,1.f,sinf(59.f*x+.05f*sinf(y*19.f)))*(.31f+.69f*sq(1-w.n.w));
  w.c.xyz*=.943f+.057f*sm(.0f,.194f,edge)+.054f*sinf(39*x+2*y)+.021f*cosf(x*247+y*19)-.112f*grime;
  w.m.x+=.047f*grime;
 }
}
inline void speck(Geo& g,T f,float dx,float dy,int n,int seed){
 for(int i=0;i<n;i++){
  float a=rnd(seed+i),b=rnd(seed+41+i),r=.002f+.0091f*sq(rnd(seed+i*3+81));
  V c={dx*(a-.5f),dy*(b-.5f),0};
  V p=f.pt(c+X*r),q=f.pt(c+Y*r*.41f),k=f.pt(c-X*r*.82f-Y*r*.63f);
  g.facet(p,q,k,i%5?watertight:oxide,f.z);
 }
}
inline void body(Cast& c){
 Geo base,vent,post,solar,arm,top,hatch,step[3],window,inside,signal;
 // 底端的收口与浅色压条。地面至门槛依次是裙边、锥形承力段、百叶和暗红围带。
 base.lathe(axial(0),{{0,.071f},{.988f,.071f},{1.072f,.106f},{.979f,.432f},{1.264f,.932f},{R-.028f,.949f},{R-.018f,1.533f},{1.42f,1.582f}},carbon,96,0,tau,true);
 for(int k=0;k<16;k++){
  float a=tau*k/16.f,b=tau*(k+1)/16.f;
  cover(base,.095f,.429f,a+.004f,b-.004f,1.086f,.982f,watertight.shade(.82f+.222f*rnd(k+46)),5,4);
  base.rod(radial(a)*.977f+Y*.43f,radial(a)*1.246f+Y*.919f,.011f,lipMetal,6);
 }
 ring(base,.432f,.995f,.027f,lipMetal);ring(base,.688f,1.136f,.016f,lipMetal);
 ring(base,.934f,1.671f,.084f,strap);ring(base,1.555f,1.673f,.091f,strap);
 for(float y:{.98f,1.505f})ring(base,y,1.65f,.011f,gasket);
 // 每跨百叶有六道折边、两颗沉头螺栓和一对椭圆形检修孔。
 cover(vent,.978f,1.509f,-.103f,.103f,R+.001f,R+.001f,watertight,7,6);
 cover(vent,.978f,1.509f,.108f,.417f,R-.003f,R-.003f,carbon,8,6);
 for(int i=0;i<=6;i++){
  float y=1.013f+.076f*i;
  cover(vent,y,y+.017f,.109f,.416f,R+.002f,R+.012f,lipMetal.shade(.71f),9,1);
  cover(vent,y-.009f,y,.109f,.416f,R+.002f,R+.002f,graphite,9,1);
 }
 for(float s:{-1.f,1.f}){
  T o=P(0,1.244f+.139f*s,R+.004f)*S(.028f,.075f,.018f);
  vent.disc(o,1,.21f,graphite,18);
  vent.ring(o,.881f,1.037f,.41f,lipMetal,18);
  fasten(vent,radialAt(.062f*s,1.242f,R+.003f),.028f,carbon);
 }
 vent.block(V{0,1.242f,R+.003f},V{.041f,.007f,.004f},graphite);
 // 斜置承力腿与调平脚，活塞、叉耳和脚盘分别有支承。
 {V a={0,.916f,1.403f},b={0,.079f,2.029f};
 post.line(a,mix(a,b,.711f),.093f,.119f,watertight);
 post.rod(mix(a,b,.44f),b,.033f,lipMetal,12);
 for(float m:{.096f,.167f,.604f,.704f})post.disc(P(mix(a,b,m))*face(b-a),.073f,.028f,carbon,10);
 post.rod(V{0,.834f,1.191f},mix(a,b,.448f),.024f,lipMetal,8);
 post.disc(P(0,.036f,2.029f)*RX(-piF*.5f),.119f,.039f,graphite,22,.005f);
 post.disc(P(0,.013f,2.029f)*RX(-piF*.5f),.108f,.026f,gasket,22);
 post.disc(P(b)*RY(piF*.5f),.052f,.108f,watertight,12);
 for(float d:{-1.f,1.f})fasten(post,P(b+X*d*.059f)*RY(d*piF*.5f),.029f);}
 // 整圈壁板在前方留实体贯通的登舱口。外壳的收分比只由上下半径决定。
 constexpr int count=24;
 for(int i=1;i<count-1;i++){
  float a=i*tau/count,b=(i+1)*tau/count;
  cover(base,1.566f,3.058f,a-.001f,b+.001f,R-.011f,1.438f,gasket,8,7);
  cover(base,1.586f,3.029f,a+.0025f,b-.0025f,R,1.448f,hull.shade(.938f+.088f*rnd(i+43)),11,16);
  cover(base,1.595f,2.992f,a,b,1.543f,1.336f,coal,6,5);
  base.rod(radial(a)*1.544f+Y*1.59f,radial(a)*1.339f+Y*2.985f,.019f,watertight,7);
  T edge=radialAt(a+.025f,2.28f,shellR(2.28f)+.002f)*RX(-.138f);
  for(float y:{-.587f,.562f})fasten(base,edge*P(0,y,.004f),.009f);
  for(int k=0;k<6;k++){
   float x=a+.017f+.218f*rnd(i*26+k),y=1.624f+1.306f*rnd(i*11+k);
   speck(base,radialAt(x,y,shellR(y)+.0007f)*RX(-.138f),.058f,.166f,6,167*i+31*k);
  }
 }
 base.disc(axial(1.566f),1.606f,.056f,carbon,96);
 base.disc(axial(1.593f),1.536f,.025f,gasket,96);
 base.disc(axial(3.043f),1.449f,.057f,coal,96);
 ring(base,3.05f,1.481f,.094f,strap);
 ring(base,3.003f,1.464f,.012f,gasket);
 for(float d:{-1.f,1.f}){
  float e=d*piF/12.f;
  base.line(radial(e)*1.559f+Y*1.592f,radial(e)*1.366f+Y*3.004f,.065f,.153f,graphite);
  for(float h:{1.684f,2.062f,2.767f,2.944f}){
   T frame=radialAt(e,h,shellR(h)-.051f)*RX(-.138f);
   base.box(frame,V{.071f,.093f,.081f},watertight,.008f);fasten(base,frame*P(0,0,.043f));
  }
  // 绕线槽和双股油管绕至光伏翼的铰支。
  for(int j=0;j<2;j++){
   float y=2.298f+.073f*j;
   base.curve([=](float u){return radial(d*(.82f+1.387f*u))*(shellR(y)+.031f)+Y*y;},.027f,carbon,36,8);
  }
  cover(base,2.307f,2.399f,d*.275f,d*.848f,shellR(2.31f)+.005f,shellR(2.39f)+.005f,graphite,20,1);
  for(float y:{1.894f,2.693f}){
   T tab=radialAt(.797f*d,y,shellR(y))*RX(-.138f);
   base.box(tab*P(0,0,.041f),V{.162f,.261f,.196f},hull,.031f);
   base.box(tab*P(0,0,.141f),V{.119f,.192f,.012f},carbon,.006f);
   for(int j=-1;j<=1;j++)base.box(tab*P(j*.034f,0,.151f),V{.008f,.181f,.012f},lipMetal);
   fasten(base,radialAt(.594f*d,y,shellR(y)+.005f),.019f);
  }
  T side=radialAt(1.875f*d,2.337f,1.602f)*RX(-.138f);
  base.box(side,V{.264f,.903f,.111f},watertight,.044f);
  base.box(side*P(0,0,.056f),V{.183f,.725f,.134f},lipMetal,.027f);
  for(float y:{-.277f,.277f})fasten(base,side*P(0,y,.13f),.029f);
  base.disc(side*P(0,0,.132f),.134f,.059f,carbon,16,.006f);
  base.disc(side*P(0,0,.166f),.087f,.048f,lipMetal,12,.004f);
 }
 // 锥肩下压到第一道红带。上部的隔热筋和纵向加劲条收在顶筒的槽口。
 top.lathe(axial(0),{{1.449f,3.09f},{.792f,3.696f},{.766f,3.731f},{.751f,4.014f},{.69f,4.106f},{.484f,4.147f},{0,4.151f}},hull,96);
 for(int j=0;j<7;j++){
  float u=j/7.f;ring(top,3.101f+.6f*u,1.449f-.655f*u,.011f,watertight,.019f);
 }
 for(int j=0;j<8;j++){
  float a=tau*j/8.f;
  T t=RY(a);
  top.line(t.pt({0,3.094f,1.45f}),t.pt({0,3.726f,.764f}),.121f,.053f,lipMetal);
  top.box(t*P(0,3.865f,.747f),V{.15f,.312f,.041f},watertight,.01f);
  for(float h:{3.178f,3.637f,3.932f})fasten(top,radialAt(a,h,h>3.7f?.773f:1.49f-1.086f*(h-3.097f))*RX(-.81f),.016f);
 }
 ring(top,3.996f,.761f,.016f,watertight);
 top.ring(axial(4.145f),.236f,.497f,.037f,lipMetal,40,.009f);top.disc(axial(4.165f),.255f,.041f,carbon,48,.009f);
 for(int i=0;i<12;i++)fasten(top,axial(4.165f)*P(.427f*polar(tau*i/12)),.018f);
 c.make("d31_cabin",std::move(base));c.make("d31_cone",std::move(top));
 c.make("d31_vent",std::move(vent));c.make("d31_leg",std::move(post));

 // 半扇滑门。凸起锁盒由四面斜压边连回外壳，窄窗对齐在门中缝。
 auto p=[](float x,float y,float relief){return V{x,y,1.549f-.137f*(y-1.585f)-.168f*x*x+relief};};
 auto faceplate=[&](V a,V b,V d,V e,Paint mat){hatch.facet(a,b,d,mat,Z);hatch.facet(a,d,e,mat,Z);};
 V A=p(.003f,1.598f,.047f),B=p(.584f,1.598f,.047f),C=p(.553f,3.004f,.047f),D=p(.003f,3.004f,.047f);
 V a=p(.003f,1.893f,.201f),b=p(.299f,1.893f,.201f),d=p(.298f,2.797f,.201f),e=p(.003f,2.797f,.201f);
 faceplate(A,B,b,a,lipMetal);faceplate(B,C,d,b,hull);faceplate(C,D,e,d,pale);
 auto q=[&](float x,float y){return p(x,y,.201f);};
 faceplate(a,b,q(.299f,2.067f),q(.003f,2.067f),pale);
 faceplate(q(.074f,2.067f),q(.299f,2.067f),q(.298f,2.652f),q(.074f,2.652f),pale);
 faceplate(q(.003f,2.652f),q(.298f,2.652f),d,e,pale);
 faceplate(B,C,C-Z*.096f,B-Z*.096f,carbon);
 for(float y:{2.067f,2.652f})faceplate(q(.003f,y),q(.074f,y),p(.076f,y,.09f),p(.003f,y,.09f),graphite);
 faceplate(q(.074f,2.067f),q(.074f,2.652f),p(.074f,2.652f,.09f),p(.074f,2.067f,.09f),graphite);
 window.plane(p(.003f,2.067f,.103f),p(.074f,2.067f,.103f),p(.074f,2.652f,.103f),p(.003f,2.652f,.103f),Z,glaze);
 for(auto& v:window.v)v.m.w=.166f;
 for(float y:{1.854f,2.739f}){
  hatch.line(p(.003f,y,.045f),p(.539f,y,.045f),.082f,.078f,carbon);
  for(float x:{.143f,.236f})fasten(hatch,P(p(x,y,y>2?.204f:.183f)),.009f);
 }
 hatch.box(P(p(.247f,2.355f,.202f))*RX(-.135f),V{.017f,.089f,.018f},watertight,.004f);
 hatch.rod(p(.28f,2.345f,.147f),p(.64f,2.345f,.147f),.043f,carbon,14);
 hatch.rod(p(.384f,2.345f,.147f),p(.513f,2.345f,.147f),.044f,lipMetal,14);
 for(float y:{2.204f,2.488f}){
  fasten(hatch,P(p(.417f,y,.142f)),.024f,carbon);
  hatch.line(p(.422f,y,.149f),p(.497f,y,.112f),.012f,.009f,graphite);
 }
 c.make("d31_door",std::move(hatch));c.make("~d31_port",std::move(window));

 // 两条侧梁错开套收；每节两级，叠合后整梯横向滑进门槛下。
 for(int j=0;j<3;j++){
  auto& g=step[j];float x=.341f-.018f*j;
  for(float d:{-1.f,1.f}){
   T f=P(d*x,0,.369f);
   g.box(f,V{.052f,.086f,.736f},lipMetal,.008f);
   g.box(f*P(0,.042f,0),V{.026f,.007f,.683f},watertight);
   g.box(f*P(0,0,-.314f),V{.067f,.107f,.124f},carbon,.011f);
   fasten(g,f*P(0,.057f,-.314f)*RX(-piF*.5f));
   if(j==2)g.box(f*P(0,-.013f,.343f),V{.061f,.096f,.064f},gasket,.008f);
  }
  for(float z:{.198f,.507f}){
   g.rod({-x,0,z},{x,0,z},.017f,lipMetal,14);
   for(int i=-10;i<=10;i++)g.disc(P(.023f*i,0,z)*RY(piF*.5f),.0181f,.011f,carbon,9);
   for(float d:{-1.f,1.f})g.disc(P((x-.033f)*d,0,z)*RY(piF*.5f),.023f,.039f,watertight,12);
  }
  c.make("d31_stair"+std::to_string(j),std::move(g));
 }
 // 蓝色光伏翼。薄片、导带和老化的深色电池格用实际几何表现。
 for(int row=0;row<2;row++){
  Geo panel;
  Paint cell{rgb(row?0x7fadc8:0x305998),.273f,.417f,0,Alloy};
  panel.block(O,V{1.198f,2.513f,.064f},carbon,.012f);
  for(int k=0;k<15;k++)for(int j=0;j<20;j++){
   float x=(k-7)*.077f,y=(j-9.5f)*.1218f;
   Paint a=cell.shade(.641f+.381f*rnd(577+j*32+k));
   if((j==11&&row)||(j==9&&!row)||rnd(j*211+k)<.046f)a=graphite;
   // 组件背衬比层压面低 3.5 mm。近摄和年轮前的缩尺投影共用同一深度精度。
   panel.plane(V{x-.0359f,y-.0581f,.0355f},V{x+.0359f,y-.0581f,.0355f},V{x+.0359f,y+.0581f,.0355f},V{x-.0359f,y+.0581f,.0355f},Z,a);
  }
  for(float d:{-1.f,1.f}){
   panel.block({d*.59f,0,.026f},{.036f,2.529f,.053f},watertight,.007f);
   panel.block({0,1.236f*d,.026f},{1.164f,.042f,.052f},watertight,.006f);
   for(float y:{-.89f,.89f})fasten(panel,P(.59f*d,y,.058f),.009f);
  }
  c.make("d31_photo"+std::to_string(row),std::move(panel));
 }
 for(float y:{1.713f,2.621f})for(float x:{-.741f,.741f}){
  arm.rod({x,y,-1.285f},{x*1.57f,y,-1.797f},.061f,carbon,9);
  arm.rod({x,y,-1.285f},{x*1.57f,2.493f,-1.797f},.032f,lipMetal,9);
 }
 arm.block({0,2.511f,-1.822f},{6.087f,.089f,.085f},carbon,.016f);
 c.make("d31_arm",std::move(arm));

 // 舱内门框按 EV079 的左右包边、分层厚衬和成对的螺栓座制作。
 for(float s:{-1.f,1.f}){
  T bay=P(.647f*s,1.609f,.997f)*RY(-s*.458f);
  for(int j=0;j<4;j++){
   T q=bay*P(0,.183f+.338f*j,0);
   inside.box(q,V{.424f,.326f,.308f},coal,.034f);
   inside.box(q*P(0,0,.154f),V{.413f,.318f,.042f},edging,.019f);
   inside.box(q*P(0,0,.232f),V{.373f,.269f,.139f},liner,.055f);
   inside.box(q*P(-.014f*s,.008f,.269f),V{.289f,.221f,.083f},liner.shade(1.147f),.035f);
   T bracket=q*P(-.217f*s,0,-.114f);
   inside.box(bracket,V{.096f,.194f,.206f},carbon,.009f);
   inside.box(bracket*P(-.061f*s,0,.038f),V{.041f,.197f,.114f},watertight,.009f);
   for(float h:{-.062f,.062f})fasten(inside,bracket*P(-.05f*s,h,.111f),.015f);
  }
  inside.rod(bay.pt({-.207f*s,.027f,.02f}),bay.pt({-.207f*s,1.37f,.02f}),.024f,brass,11);
  inside.rod(V{.399f*s,1.698f,.867f},V{.399f*s,2.899f,.867f},.017f,watertight,8);
  for(int j=0;j<4;j++){
   T t=radialAt(s*(1.036f+.478f*j),2.292f,1.257f)*RY(piF);
   inside.box(t,V{.501f,1.329f,.169f},graphite,.048f);
   for(int k=0;k<5;k++){
    float y=(k-2)*.241f;
    inside.box(t*P(0,y,.117f),V{.474f,.226f,.093f},k==1?carbon:liner,.037f);
    inside.box(t*P(.037f,y+.039f,.167f),V{.373f,.008f,.008f},edging);
   }
   for(float y:{-.478f,.0f,.478f})fasten(inside,t*P(-.219f,y,.119f),.017f);
  }
  T board=P(.483f*s,2.324f,-.888f);
  inside.box(board,V{.873f,1.364f,.192f},carbon,.072f);
  for(float dx:{-.376f,.376f})inside.box(board*P(dx,0,.097f),V{.031f,1.31f,.027f},brass,.006f);
  for(int i=0;i<13;i++)inside.box(board*P(0,-.586f+.093f*i,.099f),V{.67f,.022f,.018f},gasket);
  signal.box(board*P(0,.611f,.114f),V{.608f,.028f,.028f},lit(straw,1.86f),.008f);
  for(float h:{-.49f,.49f})for(float dx:{-.381f,.381f})fasten(inside,board*P(dx,h,.118f));
 }
 for(int j=-4;j<=4;j++){
  inside.box(P(j*.186f,2.995f,.042f),V{.133f,.038f,1.522f},graphite,.012f);
  inside.box(P(j*.186f,1.611f,.267f),V{.162f,.014f,1.772f},carbon,.003f);
 }
 inside.block(V{0,2.982f,.964f},V{.734f,.063f,.137f},carbon,.021f);
 signal.block(V{0,2.947f,.956f},V{.65f,.012f,.076f},lit(straw,2.47f),.003f);
 c.make("d31_inner",std::move(inside));c.make("d31_courtesy",std::move(signal));
}


// 地坪坐标沿 E7 第一根栏杆至远角。矮箱、隔壁的玻璃塔楼、竖招牌分属不同深度。
inline void rooftop(Cast& c){
 Geo floor,world,environment;
 Paint stone{rgb(0x96948b),.641f,.116f,0,Rock},rail{rgb(0x464849),.486f,.451f,0,Alloy};
 T grid=axis()*P(3.29f,0,-12.611f)*RY(.932f);
 // 第一块台基保留既有底面，便于展厅移除深埋结构。
 floor.block(V{0,-13.95f,.41f},V{11.7f,27.66f,10.34f},stone);
 for(int k=0;k<11;k++)for(int j=0;j<10;j++){
  T t=grid*P(-(k+.5f)*2.231f,-.043f,(j+.5f)*2.231f);
  floor.box(t,{2.224f,.084f,2.224f},stone.shade(.794f+.16f*rnd(114+k+27*j)),.004f);
 }
 auto fence=[&](V left,V right,int count){
   float w=len(right-left),h=1.671f;
   V along=unit(right-left),n=cross(along,Y);
   floor.line(left+.068f*Y,right+.068f*Y,.177f,.136f,stone.shade(.47f));
   for(int k=0;k<=count;k++){
    V p=mix(left,right,k/float(count));
    floor.rod(p,p+1.832f*Y,.021f,rail,7);
    floor.disc(P(p+Y*.134f)*RX(-piF*.5f),.042f,.039f,carbon,8);
   }
   for(float y:{.169f,1.833f})floor.rod(left+Y*y,right+Y*y,.024f,rail,8);
   for(float d:{-1.f,1.f})for(int j=-17;j<15*count;j++){
    float x=w*j/(15.f*count),u=std::max(0.f,-x),v=std::min(h,w-x);
    if(v-u<.013f)continue;
    auto point=[&](float t){return left+along*(x+t)+Y*(.16f+(d<0?h-t:t))+n*.003f*d;};
    floor.rod(point(u),point(v),.0038f,rail,4);
   }
 };
 V corner=grid.p;
 fence(corner,corner+grid.z*22.31f,16);
 fence(corner,corner-grid.x*24.54f,18);
 for(float z:{1.025f,5.497f}){
  T v=grid*P(-.576f,0,z);
  floor.box(v*P(0,.154f,0),{.854f,.305f,.841f},stone,.013f);
  floor.box(v*P(0,.388f,0),{.712f,.172f,.718f},stone.shade(.797f),.013f);
  for(float y:{.318f,.477f})floor.box(v*P(0,y,0),{.883f-.225f*y,.041f,.863f-.24f*y},lipMetal,.008f);
  floor.box(v*P(-.432f,.187f,0),{.014f,.035f,.317f},rail);
 }
 for(auto& v:floor.v)if(fabsf(v.p.y+.001f)<.0042f&&v.n.y>.9f)v.c.w=43;
 c.make("d31_roof",std::move(floor));

 // 前侧两座楼各自独立于平台，移开机器后视线穿过中间四座退后的楼顶。
 Paint bronze{rgb(0x59524d),.46f,.41f,0,Alloy},glassBlue{rgb(0x53748a),.271f,.537f,0,Alloy};
 T tower=P(-8.863f,0,-9.71f)*RY(.421f);
 world.box(tower*P(0,-3.4f,0),{3.817f,23.5f,2.84f},bronze,.059f);
 for(float d:{1.f,0.f}){
  T facade=tower*RY(piF*.5f*d)*P(0,0,d?1.909f:1.425f);
  int n=d?13:18;float w=d?2.789f:3.769f;
  for(int i=0;i<n;i++)for(int j=0;j<15;j++){
   T grid=facade*P(w*((i+.5f)/n-.5f),-.391f+j*.58f,0);
   world.box(grid,{w/n-.012f,.561f,.023f},glassBlue.shade(.417f+.446f*rnd(i+13*j)+.261f*(j%4==2)),.003f);
  }
 }
 T sign=P(10.66f,0,-12.466f)*RY(-.132f);
 world.box(sign*P(0,-3.37f,-1.53f),{6.312f,25.f,3.06f},stone,.046f);
 for(int j=0;j<17;j++)world.box(sign*P(-3.116f+.383f*j,3.11f,.011f),{.011f,11.974f,.023f},rail);
 world.box(sign*P(0,.67f,.031f),{3.71f,2.86f,.057f},rail);
 for(int j=-1;j<=1;j++)world.box(sign*P(j*1.21f,.67f,.077f),{1.19f,2.792f,.066f},bronze);
 T mark=sign*P(-1.242f,6.445f,.041f);
 Paint red{rgb(0xb5352d),.653f,.117f,.115f,Shell};
 world.box(mark*P(0,.319f,0),{1.988f,.349f,.048f},red);
 world.box(mark*P(-.434f,.377f,0),{.422f,.961f,.044f},red);
 world.box(mark*P(.474f,.261f,0),{.439f,1.279f,.043f},red);
 world.box(mark*P(.171f,-.608f,0)*RZ(.488f),{1.014f,.393f,.042f},red);
 for(int j=0;j<5;j++){
  float x=(j==0?1.077f:j==1?7.446f:j==2?-6.31f:j==3?4.167f:-1.986f);
  float z=-20.f-3.9f*j,h=(j==0?4.126f:j==1?4.37f:j==2?3.79f:j==3?2.726f:1.914f);
  T t=P(x,0,z);bool round=!j||j==1;
  if(round){
   world.disc(t*axial(h-6.031f),1.043f,12.04f,watertight,12,.191f);
   for(int k=0;k<12;k++){
    T face=t*radialAt(tau*(k+.5f)/12,0,1.016f);
    for(int i=0;i<12;i++)world.box(face*P(0,h-.413f-.346f*i,0),{.49f,.312f,.013f},glassBlue.shade(.78f+.41f*rnd(19*i+31*k)));
   }
  }else world.box(t*P(0,h-5.f,0),{2.82f,10,2.41f},stone.shade(.552f));
 }
 c.make("d31_skyline",std::move(world));
}

inline void field(Cast& c){
 Geo filament;
 filament.curve([](float u){
   float a=u*2.631f;float r=.214f+.843f*sinf(piF*u);
   return V{r*cosf(a),2.f*u-1.f,r*sinf(a)};
 },.0027f,lit(W,2.12f),62,4,.06f);
 c.make("~d31_arc",std::move(filament));
}
inline void build(Cast& c){
 body(c);rooftop(c);field(c);
 for(auto name:{"d31_cabin","d31_door","d31_cone","d31_vent","d31_leg"}){
  auto& model=c.all.at(c.names.at(name));
  for(auto& v:model.geo.v)if(v.c.w==Alloy&&v.m.z==0)v.c.w=43;
 }
}
inline T gate(float d,float gap){return RY(d*gap*.281f)*S(d,1,1);}
inline T stairs(int section,float spread){
 float lean=.849f*sm(.207f,.593f,spread);
 float extension=.638f*sm(.558f,.997f,spread);
 return P(0,1.561f,.836f+.886f*sm(.01f,.253f,spread))*RX(lean)*P(0,.014f*(1-section),section*extension);
}
inline T wing(int j,int row){return P((j-2)*1.216f,1.298f+row*2.53f,-1.739f);}
inline void shell(Cast& c,T f,float gap,float stair,float warm,bool solo=false){
 for(auto name:{"d31_cabin","d31_cone","d31_inner","d31_arm"})c.show(name,f);
 c.show("d31_courtesy",f,W*(.174f+.768f*warm),.104f+warm*.936f);
 for(int i=0;i<12;i++)c.show("d31_vent",f*RY(tau*i/12+.224f));
 for(float a:{-2.357f,-1.307f,.077f,1.55f})c.show("d31_leg",f*RY(a));
 for(float d:{-1.f,1.f}){
  T p=f*gate(d,gap);
  c.show("d31_door",p);
  c.show("~d31_port",p);
 }
 for(int j=0;j<5;j++)for(int row=0;row<2;row++)
  c.show("d31_photo"+std::to_string(row),f*wing(j,row),V{.81f+.074f*j,.85f+.04f*j,.934f});
 if(stair>.001f&&!solo)for(int i=0;i<3;i++)c.show("d31_stair"+std::to_string(i),f*stairs(i,stair));
}
inline void diffraction(Cast& c,T seat,float q){
 float a=sm(.021f,.345f,q)*(1-sm(.759f,1.f,q));
 if(a<.003f)return;
 T origin=seat*P(0,2.068f,0);
 for(int j=0;j<38;j++){
  float u=(j+.19f)/38.f,h=sin(piF*q);
  float r=(1.665f+.698f*rnd(j+254))*(1-sm(.124f,.991f,q));
  float strength=.213f+1.69f*sq(rnd(j+74));
  c.show("~d31_arc",origin*RY(u*tau+q*(.63f+.62f*rnd(714+j)))*S(.001f+r,.018f+(1.198f+1.346f*rnd(977+j))*a,.001f+r),
      mix(straw,blue,rnd(441+j)),strength*a*h);
 }
}
inline void sky(Cast& c,float shadow=1){
 c.show("d31_roof",{},W,1,sat(shadow),0,0,433);
 c.show("d31_skyline",axis());
}
template<class F>inline void capture(Cast& c,const string& key,F assemble){
 vector<size_t> n;
 for(auto& o:c.all)n.push_back(o.inst.size());
 assemble();
 Geo solid;
 for(size_t i=0;i<n.size();i++){
  auto& o=c.all[i];
  if(o.name[0]!='~')for(size_t j=n[i];j<o.inst.size();j++){
   auto v=o.inst[j];T p{v.x.xyz,v.y.xyz,v.z.xyz,v.p.xyz};
   size_t start=solid.v.size();
   solid.add(o.geo,p,v.tint.xyz,v.tint.w);
   // 烘进闭舱姿态后门板和支脚的局部坐标仍随件保存，油渍不会在透射起点抹去。
   for(size_t j=0;j<o.geo.v.size();j++){
    auto &dst=solid.v[start+j];auto &src=o.geo.v[j];
    dst.p.w=src.p.x;dst.n.w=src.p.y;
    dst.m.w=src.c.w==43.f?src.p.z+64.f:0.f;
   }
  }
  o.inst.resize(n[i]);
 }
 for(auto& v:solid.v)v.c.w=43;
 c.make(key,std::move(solid));
}
inline void ghost(Cast& c,T f,const string& key,float q){
 if(q>=1.f)return;
 // 机身只产生一小段相位漂移，仍站在同一片地坪上。
 float pulse=sinf(q*piF);
 T jitter=P(.014f*pulse*sinf(q*23.f),.014f*pulse,0)*RY(.015f*pulse);
 c.show(key,f*jitter,W,1,q,0,0,431);
 diffraction(c,f,q);
}
inline void reference(Stage& s,float push=0){
 s.cam(axis().pt(V{0,1.223f,8.92f-push}),axis().pt(V{-.308f,1.166f,0}),35.516f,0,.00165f);
}
inline void sunlight(Stage& s,float t,float open,float q){
 s=art::winter(.731f,.084f);s.other.y=1;s.other.z=0;
 s.sky=rgb(0x904334);s.horizon=rgb(0xf9af64);s.fog=rgb(0xa37355);
 s.key=rgb(0xffcf86);s.sun=unit(axis().v({-.851f,.557f,.222f}));
 s.accent=rgb(0xef9861);s.depth=.0176f;s.clouds=.876f;s.span=9.031f;s.aimShadow={0,1.829f,.031f};
 s.keyPower=5.174f;s.env=.77f;s.halo=.706f;s.shafts=.29f;s.streak=.032f;
 s.brilliance=.965f;s.bloom=.126f;s.grain=1.264f;s.exposed=1.041f;s.contrast=1.035f;
 float shift=sq(sinf(piF*q));
 s.point(0,axis().pt({-3.281f,3.694f,1.37f}),rgb(0xffc78b)*1.961f,2.804f);
 s.point(1,axis().pt({1.706f,2.836f,3.344f}),rgb(0xa8a4ad)*1.246f,3.387f);
 s.point(2,{0,2.751f,1.211f},straw*(.091f+.31f*open)+blue*(shift*5.182f),1.216f);
 s.bloom+=.092f*shift;s.streak+=.089f*shift;
}
} // namespace capsule
