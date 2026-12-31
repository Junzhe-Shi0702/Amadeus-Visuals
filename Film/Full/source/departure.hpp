#pragma once
#include "capsule.hpp"

// 31　旧屋面上的单程机。地坪 y=0，舱门朝 +Z，停在原地改变光程。
// 日轮、票口、两处座位、门闩、屋面应答灯共享一组米制坐标。
namespace depart {
const Paint steelwork{rgb(0x909796),.37f,.72f,0,Alloy}, gun{rgb(0x323b45),.336f,.64f,0,Alloy},
  oxide{rgb(0x9b4a2e),.5f,.35f,0,Rock}, ivory{rgb(0xe7ddbd),.38f,.22f,0,Shell},
  petrol{rgb(0x2d6069),.32f,.36f,0,Shell}, rubber{rgb(0x101720),.65f,.036f},
  loom{rgb(0x263b45),.7f,.03f,0,Fabric}, soot{rgb(0x10171e),.79f,.02f},
  weave{rgb(0x202932),.28f,.49f,0,Fabric}, clay{rgb(0x944d37),.78f,.043f,0,Fabric},
  amber{rgb(0xf49b48),.33f,.2f,.08f,Shell}, tar{rgb(0x404747),.73f,.09f,0,Rock},
  pigment{rgb(0xfff5d4),.48f,.053f,.26f}, felt{rgb(0x18282b),.76f,.04f,0,Fabric},
  burnish{rgb(0xbe9463),.28f,.68f,0,Alloy}, glass{rgb(0x9fcbd1),.19f,.08f,0,24};
const V hot=rgb(0xff833a),cold=rgb(0x74eaff),cream=rgb(0xffe3a5);
inline T vertical(V p){return P(p)*RX(-piF*.5f);}
inline void screw(Geo& g,T t,float r){
 g.disc(t,r,r*.43f,steelwork,10,r*.1f);
 g.box(t*P(0,0,r*.23f)*RZ(.83f),V{1.41f*r,.23f*r,.062f*r},rubber);
}
inline T desk(){return P(-2.85f,1.42f,2.636f)*RY(.23f);}
inline T dateInk(){return desk()*P(-.445f,.478f,.096f)*S(.483f);}
inline T coupon(float t){
 float u=sm(140.237f,140.926f,t);
 return P(-.11f,-.539f,.138f)*RX(-.829f-.143f*u)*P(0,.251f-.414f*u,0);
}
inline T ticketInk(float t){return desk()*coupon(t)*P(-.373f,-.005f,.007f)*S(.335f);}
inline T label(float t){return t<140.68f?dateInk():ticketInk(t);}
inline T seat(int side){return P(.422f*side,1.181f,-.369f)*RY(-.091f*side)*S(.688f);}
inline T gate(int side,float t){return capsule::gate(side,sm(143.239f,144.771f,t)*(1-sm(170.274f,171.654f,t)));}
inline T pointPair(){return P(-1.68f,1.146f,1.946f)*RY(.078f);}
inline float calendar(float t){return 24.f*sm(136.22f,139.246f,t);}
inline string day(int n){
 int d=n<4?n+28:n-3;
 return string(n<4?"2010.07.":"2010.08.")+(d<10?"0":"")+std::to_string(d);
}
inline T axle(int i){return P((i-4.5f)*.152f-.025f,.126f,.118f);}
namespace metalwork {
// 露底的漆边沿板缝断续分布。细口留一圈氧化层，条痕不会漂在离开零件的地方。
inline void wear(Geo& g,T f,float length,float width,int n,int salt){
 for(int i=0;i<n;i++){
  float x=(rnd(salt+i)-.5f)*length,r=width*(.29f+.71f*rnd(salt+144+i));
  float l=r*(1.1f+4.9f*rnd(salt+75+i));
  T a=f*P(x,(rnd(salt+i+170)-.4f)*width,0)*RZ((rnd(salt+i+300)-.5f)*.19f);
  g.plane(a.pt(V{-l,.13f*r,0}),a.pt(V{-.1f*l,.42f*r,0}),a.pt(V{l,.06f*r,0}),a.pt(V{.4f*l,-.56f*r,0}),a.z,i%4?gun:oxide);
  if(i%3)g.facet(a.pt(V{-l*.61f,0,.00017f}),a.pt(V{l,-r*.21f,.00017f}),a.pt(V{l*.13f,-r*.77f,.00017f}),steelwork,a.z);
 }
}
// 每个笔画在转轴上裁开，两面各自随叶片运动，避免半个数字穿过另一页。
inline Geo leaf(char c,bool upper){
 Geo g;float k=upper?1.f:-1.f;
 g.block(V{0,k*.093f,0},V{.144f,.18f,.009f},soot,.004f);
 auto line=[&](V a,V b){
  if(a.y*k<.004f&&b.y*k<.004f)return;
  if(a.y*k<.004f)a=mix(a,b,(.004f*k-a.y)/(b.y-a.y));
  if(b.y*k<.004f)b=mix(b,a,(.004f*k-b.y)/(a.y-b.y));
  V dir=b-a;
  if(len(dir)<.00001f)return;
  V n=unit(cross(Z,dir))*.0097f;
  V delta=Z*.00487f;
  g.plane(a-n+delta,b-n+delta,b+n+delta,a+n+delta,Z,pigment);
  for(V p:{a,b})if(fabsf(p.y)>.014f){
   for(int i=0;i<8;i++)g.facet(p+delta,p+delta+.0097f*polar(i*tau/8),p+delta+.0097f*polar((i+1)*tau/8),pigment,Z);
  }
 };
 auto draw=[&](std::initializer_list<V2> pts){
   V last=O;int j=0;for(auto p:pts){V v={p.x*.048f,p.y*.127f,0};if(j++)line(last,v);last=v;}
 };
 auto oval=[&](float y,float r){
  for(int i=0;i<28;i++){
   auto pt=[&](int n){float a=tau*n/28;return V{.0465f*cosf(a),y+r*sinf(a),0};};
   line(pt(i),pt(i+1));
  }
 };
 switch(c){
  case '0':oval(0,.126f);break;
  case '1':draw({{-.79f,.61f},{.18f,.98f},{.18f,-.98f}});draw({{-.66f,-.98f},{.91f,-.98f}});break;
  case '2':draw({{-1,.57f},{-.83f,.84f},{-.37f,.99f},{.42f,.99f},{.83f,.84f},{1,.57f},{.84f,.3f},{-1,-.85f},{-1,-.99f},{1,-.99f}});break;
  case '3':draw({{-.9f,.95f},{.96f,.95f},{-.18f,.1f},{.59f,.062f},{1,-.2f},{1,-.63f},{.51f,-.96f},{-.48f,-.96f},{-1,-.74f}});break;
  case '4':draw({{.61f,-1},{.61f,1},{-1,-.205f},{1,-.205f}});break;
  case '5':draw({{1,.99f},{-.85f,.99f},{-.94f,.116f},{.42f,.116f},{.96f,-.16f},{.96f,-.64f},{.47f,-.96f},{-.48f,-.96f},{-1,-.74f}});break;
  case '6':oval(-.062f,.063f);draw({{-.97f,-.5f},{-.97f,.58f},{-.52f,.94f},{.43f,.97f},{.91f,.79f}});break;
  case '7':draw({{-1,.96f},{.96f,.96f},{-.38f,-.98f}});break;
  case '8':oval(-.063f,.064f);oval(.063f,.062f);break;
  case '9':oval(.062f,.063f);draw({{.97f,.5f},{.97f,-.58f},{.52f,-.94f},{-.43f,-.97f},{-.91f,-.79f}});break;
  default:if(!upper)g.disc(P(0,-.112f,.0055f),.017f,.0018f,pigment,14);break;
 }
 return g;
}
inline string leafKey(char c,bool upper){return string(upper?"d31_top_":"d31_low_")+c;}
// 采用和翻页轮相同的字模印刷，纸票上没有独立字牌或活动叶片。
inline void stamp(Geo& g,T t,const string& number,Paint ink){
 for(int n=0;n<number.size();n++)for(bool upper:{true,false}){
  Geo d=leaf(number[n],upper);
  T a=t*P(.148f*(n-.5f*(number.size()-1)),0,0);
  for(size_t k=0;k<d.idx.size();k+=3){
   auto v=d.v[d.idx[k]];
   if(v.m.z==0||v.n.z<.99f)continue;
   auto point=[&](int j){V p=d.v[d.idx[k+j]].p.xyz;p.z=.0006f;p.y-=upper?.004f:-.004f;return a.pt(p);};
   g.facet(point(0),point(1),point(2),ink,a.z);
  }
 }
}
inline void console(Cast& c){
 Geo g,pin,stock,lever,touch;
 for(char d:string("0123456789."))for(bool upper:{true,false})c.make(leafKey(d,upper),leaf(d,upper));
 g.block(V{0,0,-.092f},V{1.828f,1.356f,.322f},petrol,.074f);
 g.block(V{0,.078f,.065f},V{1.727f,1.07f,.056f},ivory,.023f);
 g.block(V{-.025f,.126f,.09f},V{1.576f,.402f,.042f},rubber,.016f);
 wear(g,P(.008f,.586f,.0933f),1.58f,.0051f,28,805);
 wear(g,P(-.145f,-.392f,.0933f),1.29f,.0057f,35,704);
 for(float sign:{-1.f,1.f})wear(g,P(.829f*sign,.064f,.0933f)*RZ(piF*.5f),.925f,.0044f,17,637+int(sign));
 for(int j=0;j<10;j++){
  T a=axle(j);
  for(float side:{-1.f,1.f}){
   g.disc(a*P(.071f*side,0,.006f)*RY(piF/2),.011f,.009f,steelwork,8);
   g.box(a*P(0,.174f*side,-.004f),V{.028f,.017f,.01f},gun);
  }
 }
 // 只剩一趟。余次计数轮跟实际离架事件同步。
 g.block(V{.457f,.476f,.097f},V{.367f,.207f,.019f},oxide,.008f);
 g.block(V{.516f,.476f,.105f},V{.184f,.183f,.019f},rubber,.007f);
 g.block(V{.333f,.478f,.113f},V{.076f,.013f,.008f},pigment);
 g.extrude({{0,.031f},{.039f,0},{0,-.031f}},P(.369f,.478f,.113f),.007f,pigment);
 g.block(V{-.446f,.393f,.095f},V{.312f,.009f,.003f},petrol);
 for(int i=0;i<12;i++)g.block(V{-.152f+i*.031f,.48f,.095f},V{.009f,i%4==0?.065f:.033f,.003f},i==11?oxide:gun);
 // 下部从指示线通向机械锁销，末端随确认杆闭合。
 g.block(V{.021f,-.282f,.096f},V{.879f,.017f,.007f},petrol);
 g.disc(P(-.429f,-.282f,.098f),.045f,.012f,petrol,18);
 g.ring(P(.493f,-.282f,.098f),.032f,.052f,.013f,oxide,18);
 for(int i=0;i<4;i++)g.box(P(-.157f+i*.106f,-.282f,.102f),{.103f,.137f,.014f},gun,.005f);
 touch.block(O,{.092f,.119f,.044f},ivory,.009f);
 for(float s:{-1.f,1.f})touch.box(P(0,s*.018f,.023f)*RZ(-s*.732f),{.061f,.011f,.004f},oxide);
 c.make("d31_touch",std::move(touch));
 for(int side:{-1,1}){
  g.box(P(.784f*side,.492f,.104f),V{.052f,.109f,.017f},gun,.004f);
  g.disc(P(.784f*side,.492f,.122f),.018f,.02f,lit(side==1?cold:hot,1.36f),16);
  for(float y:{-.573f,.614f})screw(g,P(.854f*side,y,.072f),.021f);
  g.box(P(.652f*side,-.979f,-.086f),V{.071f,.858f,.12f},steelwork,.012f);
  g.box(P(.652f*side,-1.384f,-.086f),V{.232f,.07f,.41f},gun,.015f);
  for(float z:{-.232f,.057f})g.disc(vertical(V{.652f*side,-1.34f,z}),.02f,.019f,steelwork,6);
 }
 g.block(V{-.041f,-.117f,.103f},V{1.528f,.056f,.02f},gun,.005f);
 for(int i=0;i<25;i++){
   float x=-.708f+.055f*i;
   g.block(V{x,-.116f,.114f},V{.005f,i%4?.017f:.038f,.002f},i==0||i==24?amber:ivory);
 }
 g.extrude({{0,.021f},{.041f,0},{0,-.021f}},P(.672f,-.117f,.117f),.006f,amber);
 pin.extrude({{-.028f,.027f},{.028f,.027f},{0,-.017f}},P(0,0,.002f),.015f,lit(hot,1.f));
 pin.block(V{0,.028f,.003f},V{.046f,.039f,.017f},oxide,.005f);
 for(int i=0;i<13;i++)g.block(V{-.784f+.017f*i,-.279f,.097f},V{.006f,.129f,.009f},gun);
 g.disc(P(.715f,-.29f,.124f),.074f,.063f,gun,32,.008f);
 lever.disc({},.059f,.025f,amber,32,.008f);
 lever.block(V{0,.022f,.016f},V{.011f,.047f,.009f},soot);
 lever.block(V{0,-.008f,.029f},V{.026f,.079f,.021f},gun,.006f);
 g.block(V{-.11f,-.541f,.084f},V{1.34f,.13f,.05f},rubber,.018f);
 g.block(V{-.11f,-.466f,.096f},V{1.331f,.049f,.028f},petrol,.003f);
 for(int j:{-1,1})g.block(V{-.11f,-.54f+.054f*j,.108f},V{1.317f,.018f,.04f},steelwork,.006f);
 wear(g,P(-.1f,-.486f,.1282f),1.244f,.003f,43,131);
 for(int j=0;j<44;j++){
  float x=-.696f+j*.0272f;
  g.extrude({{-.008f,0},{0,-.009f},{.008f,0}},P(x,-.495f,.119f),.005f,gun);
 }
 g.block(V{.711f,-.53f,.074f},V{.121f,.047f,.021f},rubber,.005f);
 for(int j=0;j<3;j++)g.block(V{.673f+j*.038f,-.53f,.087f},V{.016f,.03f,.009f},lit(cold,.75f));
 stock.block(O,V{1.182f,.36f,.005f},ivory,.002f);
 stamp(stock,P(.103f,-.009f,.0035f)*S(.448f),"2010.08.21",soot);
 stock.block(V{-.235f,-.006f,.004f},V{.003f,.177f,.002f},oxide);
 stock.block(V{0,.122f,.004f},V{1.178f,.026f,.003f},oxide);
 for(int i=0;i<29;i++)stock.block(V{-.526f+i*.037f,-.142f,.004f},V{.014f,.006f,.003f},gun);
 for(int j=0;j<2;j++)for(int i=0;i<6;i++)stock.disc(P((j?1:-1)*.541f,-.136f+.055f*i,.004f),.011f,.002f,soot,10);
 for(int i=0;i<6;i++)stock.block(V{.475f+.008f*i,0,.004f},V{.004f,.168f-.016f*(i%3),.003f},soot);
 for(int i=0;i<88;i++){
  V v={.97f*(rnd(i+715)-.5f),.327f*(rnd(i+915)-.5f),.0027f};
  float r=.0021f+.0061f*rnd(i+602);
  stock.facet(v-X*r,v+Y*.0014f,v+X*r+Y*(.004f*rnd(i+53)),ivory.shade(.693f),Z);
 }
 c.make("d31_console",std::move(g));c.make("d31_day",std::move(pin));c.make("d31_ticket",std::move(stock));c.make("d31_pick",std::move(lever));
}
}
inline void timetable(Cast& c,float t){
 T board=desk();
 c.show("d31_console",board);
 constexpr float impacts[]={135.262f,136.22f,137.973f,139.495f};
 for(int i=0;i<4;i++){
  float q=t-impacts[i];
  float hit=sm(-.084f,0,q)-sm(.041f,.211f,q);
  c.show("d31_touch",board*P(-.157f+i*.106f,-.282f,.133f-.022f*hit)*RX(-.11f*hit));
 }
 c.show("d31_pick",board*P(.715f,-.29f,.159f)*RZ(.748f-1.57f*sm(135.77f,136.355f,t)-.729f*sm(139.47f,139.76f,t)));
 for(int i=0;i<2;i++)for(bool up:{true,false})
  c.show(metalwork::leafKey(i&&t<168.27f?'1':'0',up),board*P(.476f+.079f*i,.476f,.119f)*S(.48f));
 float f=calendar(t);int n=std::min(24,int(f));
 string old=day(n),next=day(std::min(24,n+1));
 c.show("d31_day",board*P(-.708f+.055f*f,-.111f,.126f));
 for(int i=0;i<10;i++){
  T a=board*axle(i);
  float u=sm((f-n-.038f*(9-i))/.835f);
  c.show(metalwork::leafKey(next[i],true),a);
  c.show(metalwork::leafKey(old[i],false),a);
  if(old[i]!=next[i]){
   bool front=u<.5f;
   c.show(metalwork::leafKey(front?old[i]:next[i],front),a*P(0,0,.012f)*RX((front?u:u-1.f)*piF));
  }
 }
 if(t>140.237f)c.show("d31_ticket",board*coupon(t));
}
namespace metalwork {
inline void chairs(Cast& c){
 Geo chair,belt,pin,lock,glow,nib,slide;
 // 座椅靠背用成形表面，留出两条安全带通槽；穿过坐垫前沿的末端由卷收器收紧。
 chair.box(P(0,.751f,.187f),V{.94f,.219f,.841f},gun,.044f);
 chair.box(P(0,.923f,.211f),V{.904f,.146f,.826f},loom,.038f);
 auto pad=[](float u,float v){
  float x=2*u-1,z=.573f-.68f*v;
  float crease=.011f*expf(-sq((fabsf(x)-.74f)*29.f));
  float y=.997f+sinf(piF*v)*(.012f+x*x*.044f+.002f*cosf(x*18.f))
    +.024f*sinf(piF*u)*sq(1-v)-crease;
  return V{.41f*x,y,z};
 };
 chair.patch(pad,74,14,loom.shade(1.19f));
 chair.patch([=](float u,float v){return mix(V{(u-.5f)*.82f,.963f,.624f},pad(u,0),v);},22,3,loom);
 for(float d:{0.f,1.f})chair.patch([=](float u,float v){return mix(V{.85f*(d-.5f),.964f,.573f-.68f*u},pad(d,u),v);},18,3,loom);
 chair.curve([=](float u){return pad(u,0);},.008f,loom.shade(1.83f),26,7);
 for(float d:{-.74f,.74f}){
  for(int i=0;i<23;i++){
   float u=.5f+.5f*d,v=.028f*i;
   chair.rod(pad(u,v)+Y*.001f,pad(u,v+.017f)+Y*.001f,.0019f,ivory.shade(.36f),4);
  }
 }
 chair.box(P(0,1.626f,-.143f)*RX(-.094f),V{.823f,1.245f,.152f},weave,.055f);
 for(int row=0;row<6;row++){
  float h=1.09f+row*.147f;
  auto cushion=[=](float u,float v){
   float x=u*2-1;
   return V{x*.368f,h+.14f*v,.052f-.106f*(h+.14f*v-1.19f)+.041f*sinf(piF*v)+.079f*x*x};
  };
  chair.patch(cushion,24,9,row%2?loom:loom.shade(.91f));
  chair.curve([=](float u){return cushion(u,.07f);},.0056f,loom.shade(1.68f),20,5);
  for(int j=0;j<25;j++){
   float u=.021f+.038f*j;
   chair.rod(cushion(u,.12f)+Z*.001f,cushion(u+.018f,.12f)+Z*.001f,.00144f,ivory.shade(.37f),4);
  }
 }
 chair.box(P(0,2.094f,-.088f),V{.834f,.299f,.178f},loom,.049f);
 for(float d:{-1.f,1.f}){
  Geo id;
  id.block(V{0,2.099f,.002f},V{.226f,.194f,.015f},ivory,.007f);
  stamp(id,P(0,2.099f,.011f)*S(.576f),d<0?"01":"02",soot);
  id.block(V{0,2.015f,.012f},V{.209f,.01f,.005f},d<0?oxide:petrol);
  for(float side:{-1.f,1.f})for(float y:{2.032f,2.175f})id.disc(P(.101f*side,y,.011f),.004f,.004f,burnish,7);
  wear(id,P(0,2.189f,.0098f),.175f,.0026f,8,d<0?617:781);
  c.make(d<0?"d31_01":"d31_02",std::move(id));
  for(int n=0;n<4;n++)chair.box(P((.18f+.061f*n)*d,2.089f,.008f)*RZ(.19f*d),V{.026f,.109f,.006f},rubber);
  chair.box(P(.323f*d,1.049f,.215f),V{.094f,.052f,.186f},gun,.016f);
  chair.box(P(.349f*d,1.078f,.196f),V{.071f,.017f,.122f},rubber,.008f);
 }
 for(float side:{-1.f,1.f}){
  float x=.425f*side;
  T bolster=P(x,1.481f,.089f)*RX(-.126f);
  chair.box(bolster,V{.138f,.914f,.31f},petrol.shade(.73f),.052f);
  chair.box(bolster*P(0,-.022f,.156f),V{.035f,.692f,.009f},rubber,.004f);
  for(int j:{-1,1})screw(chair,bolster*P(0,.315f*j-.022f,.165f),.013f);
  chair.box(P(x,1.22f,.28f)*RX(-.03f),V{.124f,.085f,.494f},gun,.018f);
  chair.box(P(x,1.265f,.285f),V{.111f,.025f,.459f},rubber,.008f);
  for(int k=0;k<10;k++)chair.box(P(x,1.279f,.325f+.017f*k),V{.087f,.005f,.008f},loom,.001f);
  for(float y:{1.067f,1.185f})chair.ring(vertical(V{x,y,.454f}),.028f,.037f,.014f,burnish,12);
  chair.rod(V{x,1.22f,.454f},V{x,1.003f,.454f},.029f,steelwork,10);
  for(int j=0;j<3;j++)chair.box(P(x,1.568f+.069f*j,.25f)*RZ(-.108f*side),V{.084f,.018f,.018f},gun);
  chair.box(P(.239f*side,1.941f,.067f),V{.161f,.053f,.047f},steelwork,.011f);
  chair.box(P(.239f*side,1.941f,.095f),V{.121f,.028f,.024f},rubber,.007f);
  glow.block(V{.432f*side,2.069f,.008f},V{.028f,.257f,.019f},lit(W,2.46f),.006f);
  glow.block(V{.427f*side,1.24f,.536f},V{.094f,.024f,.008f},lit(W,2.35f),.003f);
  for(int f=0;f<9;f++)chair.box(P(.377f*side,1.021f,.113f+.052f*f),V{.017f,.016f,.032f},rubber);
 }
 glow.block(V{0,2.225f,-.019f},V{.705f,.013f,.018f},lit(W,1.25f));
 for(int i=0;i<8;i++)glow.block(V{-.226f+.065f*i,.817f,.61f},V{.05f,.012f,.011f},lit(W,1.51f));
 // 局部 +Z 是扁带长度方向，X 为带宽；对称的边缝跟带身一起收卷。
 belt.block(O,V{.09f,.013f,1},clay.shade(.75f),.004f);
 // 带上三个梭织区的棉线密度不同。留出边缘双缝，收紧时织纹和扣环随带身走。
 for(int k=-9;k<=9;k++){
  float x=.00372f*k;
  belt.block(V{x,.007f,0},V{.00336f,.0018f,.997f},clay.shade(k%3?.805f:.99f));
 }
 for(float s:{-1.f,1.f}){
   belt.block(V{.041f*s,.0066f,0},V{.006f,.003f,.99f},clay.shade(.53f));
   for(int i=0;i<22;i++)belt.block(V{.034f*s,.008f,(i-10.5f)*.044f},V{.0022f,.0026f,.024f},ivory.shade(.57f));
   slide.block(V{.05f*s,.004f,0},V{.011f,.022f,.058f},steelwork,.003f);
   slide.block(V{0,.004f,.0265f*s},V{.11f,.023f,.011f},steelwork,.003f);
   slide.rod(V{-.029f,.0089f,.037f*s},V{.029f,.0089f,.037f*s},.0014f,ivory.shade(.47f),5);
 }
 slide.block(V{0,.014f,0},V{.098f,.009f,.018f},gun,.003f);
 slide.block(V{0,.019f,0},V{.087f,.003f,.009f},burnish);
 for(int k=0;k<5;k++)slide.block(V{.013f*(k-2),.021f,0},V{.005f,.001f,.009f},gun);
 pin.block(V{-.041f,0,0},V{.114f,.123f,.039f},gun,.009f);
 pin.block(V{.028f,0,.004f},V{.134f,.071f,.018f},steelwork,.005f);
 pin.block(V{.065f,0,.014f},V{.028f,.032f,.003f},rubber);
 pin.block(V{-.048f,0,.022f},V{.062f,.086f,.017f},oxide,.005f);
 lock.block(V{.058f,0,0},V{.135f,.143f,.081f},gun,.015f);
 lock.block(V{.058f,0,.041f},V{.106f,.114f,.022f},steelwork,.007f);
 lock.block(V{.058f,0,.057f},V{.084f,.074f,.019f},clay,.008f);
 for(int i=-2;i<=2;i++)lock.block(V{.058f,i*.009f,.067f},V{.061f,.003f,.003f},oxide);
 for(float side:{-1.f,1.f}){
  screw(pin,P(-.047f,.032f*side,.032f),.008f);
  screw(lock,P(.058f+side*.043f,-.047f,.053f),.0058f);
  pin.block(V{-.041f,.056f*side,.018f},V{.065f,.006f,.008f},steelwork,.002f);
 }
 wear(lock,P(.058f,-.051f,.0523f),.067f,.0024f,11,283);
 wear(pin,P(-.042f,.042f,.0308f),.044f,.0027f,9,118);
 pin.box(P(-.047f,0,.0313f)*RZ(.786f),V{.014f,.014f,.002f},burnish);
 lock.block(V{-.009f,0,.004f},V{.01f,.089f,.028f},rubber);
 nib.block(V{.058f,.048f,.057f},V{.079f,.014f,.009f},lit(W,2.8f),.002f);
 for(auto& p:chair.v)if(p.c.w==Fabric)p.c.xyz=mix(p.c.xyz,rgb(0x725542),.613f);
 for(auto& p:belt.v)if(p.c.w==Fabric)p.c.xyz=mix(p.c.xyz,rgb(0x603828),.457f);
 c.make("d31_slide",std::move(slide));c.make("d31_seat",std::move(chair));c.make("d31_strap",std::move(belt));c.make("d31_tongue",std::move(pin));
 c.make("d31_release",std::move(lock));c.make("d31_seatLamp",std::move(glow));c.make("d31_latchLamp",std::move(nib));
}
inline void signals(Cast& c){
 Geo base,bulb;
 base.block(V{0,-.597f,0},V{.119f,1.061f,.097f},gun,.017f);
 base.block(V{0,-1.119f,0},V{.282f,.049f,.295f},steelwork,.009f);
 base.block(V{0,-.04f,0},V{.655f,.307f,.167f},petrol,.037f);
 base.block(V{0,.125f,.087f},V{.704f,.034f,.287f},steelwork,.009f);
 for(int j=0;j<2;j++){
   float x=j?.145f:-.145f;
   base.disc(P(x,0,.079f),.101f,.084f,rubber,22,.006f);
   base.ring(P(x,0,.121f),.079f,.094f,.049f,burnish,20,.006f);
   for(int k=0;k<18;k++)base.box(P(x,0,.148f)*RZ(k*tau/18.f)*P(.09f,0,0),V{.01f,.004f,.005f},gun);
 }
 for(float s:{-1.f,1.f}){
  screw(base,P(.282f*s,-.123f,.084f),.014f);
  wear(base,P(.177f*s,-.142f,.0841f),.135f,.003f,11,407+int(s));
  base.box(P(.238f*s,.084f,.124f)*RZ(.52f*s),V{.021f,.085f,.105f},gun,.005f);
 }
 base.block(V{0,-.072f,.087f},V{.018f,.089f,.009f},burnish);
 for(int i=0;i<5;i++)base.block(V{0,-.039f-.016f*i,.093f},V{.024f,.003f,.003f},gun);
 bulb.ball(S(.073f,.073f,.038f),lit(W,3.13f),20,12);
 for(int j=1;j<9;j++){
  float q=.1f*j;
  bulb.torus(P(0,0,.038f*sqrtf(1-q*q)),.073f*q,.00147f,lit(W,1.1f),32,5);
 }

 c.make("d31_check",std::move(base));c.make("d31_reply",std::move(bulb));
}
}
inline float seatOn(int side,float t){return side<0?sm(162.832f,163.148f,t):sm(163.403f,163.749f,t);}
inline float caught(int side,float t){
 float a=side>0?165.285f:166.051f;
 return .851f*sm(a,a+.67f,t)+.149f*sm(a+.834f,a+.932f,t);
}
inline void straps(Cast& c,T f,int side,float t){
 T h=f*seat(side);
 float u=caught(side,t),fire=seatOn(side,t);
 V col=side>0?cold:hot;
 c.show("d31_seat",h);
 c.show(side<0?"d31_01":"d31_02",h);
 c.show("d31_seatLamp",h,W*.027f+col*fire,.02f+fire*.92f);
 auto strap=[&](V from,V to){
  V z=unit(to-from),x=unit(cross(Z,z)),y=cross(z,x);
  c.show("d31_strap",h*T{x,y,z*len(to-from),.5f*(from+to)});
  if(from.y>1.5f)c.show("d31_slide",h*T{x,y,z,mix(from,to,.295f+.076f*u)});
 };
 for(int s:{-1,1}){
   V b={s*.118f*(1-u),1.233f+.063f*u,.453f-.027f*u};
   V tab=b+X*(s*.074f);
   strap(V{.239f*s,1.947f,.088f},tab);
   strap(V{.369f*s,1.068f,.203f},tab);
   c.show(s<0?"d31_tongue":"d31_release",h*P(b));
   if(s>0)c.show("d31_latchLamp",h*P(b),mix(hot,cold,sm(.951f,1.f,u)),fire);
 }
}
struct View {float t;V eye,look;float fov,bank;};
// 每个段落的眼点与视点分别用非匀速三次 Hermite 插值，共用节点切速。
template<size_t N>inline View dolly(const View (&keys)[N],float t){
 if(t<=keys[0].t)return keys[0];
 if(t>=keys[N-1].t)return keys[N-1];
 int i=0;while(i+1<N&&t>keys[i+1].t)i++;
 auto a=keys[std::max(0,i-1)],b=keys[i],d=keys[i+1],e=keys[std::min(int(N)-1,i+2)];
 float dt=d.t-b.t,u=(t-b.t)/dt;
 auto at=[&](auto x,auto y,auto z,auto w){
  return mix(y,z,sm(u))+(z-x)*(u*sq(1-u)*dt/(d.t-a.t))-(w-y)*(sq(u)*(1-u)*dt/(e.t-b.t));
 };
 return {t,at(a.eye,b.eye,d.eye,e.eye),at(a.look,b.look,d.look,e.look),at(a.fov,b.fov,d.fov,e.fov),at(a.bank,b.bank,d.bank,e.bank)};
}
inline View ticketRide(float t){
 // 从行程机局部坐标换到屋顶坐标后再插值，焦点沿机身向下，越过票沿后从应答灯旁抽离。
 auto panel=[](View v){v.eye=desk().pt(v.eye);v.look=desk().pt(v.look);return v;};
 static const View stops[]={
  panel({134.82f,{-.613f,.393f,1.844f},{-.238f,.101f,.121f},37.91f,-4.1f}),
  panel({135.48f,{-.151f,.262f,1.479f},{-.024f,.121f,.123f},36.82f,-1.21f}),
  panel({136.44f,{-.177f,.277f,1.46f},{-.009f,.231f,.122f},38.57f,-1.5f}),
  panel({137.97f,{.048f,.136f,1.702f},{.002f,.102f,.11f},37.461f,1.19f}),
  panel({139.36f,{.452f,-.174f,1.632f},{.108f,.062f,.142f},38.33f,3.428f}),
  panel({139.94f,{.229f,.021f,1.763f},{.039f,.014f,.119f},37.9f,1.19f}),
  panel({140.31f,{.149f,.261f,1.61f},{.011f,-.267f,.129f},40.1f,-.77f}),
  panel({140.68f,{.053f,.331f,1.37f},{-.093f,-.505f,.163f},40.32f,-3.9f}),
  panel({141.12f,{-.04f,.447f,1.071f},{-.109f,-.596f,.264f},38.67f,-4.64f}),
  panel({141.68f,{-.298f,.447f,.918f},{-.111f,-.609f,.266f},37.88f,-1.91f}),
  panel({142.174f,{-.326f,.414f,1.005f},{-.119f,-.618f,.276f},37.701f,.34f}),
  panel({142.52f,{-.258f,.379f,1.26f},{-.118f,-.598f,.247f},38.53f,1.41f}),
  {142.916f,{-2.599f,1.686f,4.651f},{-2.621f,1.16f,2.64f},39.28f,2.64f},
  {143.21f,{-2.22f,1.67f,5.295f},{-2.094f,1.322f,2.266f},39.7f,3.37f},
  {143.691f,{-1.682f,1.578f,6.972f},{-.861f,1.834f,.783f},42.78f,2.891f},
  {144.38f,{-.907f,1.269f,8.014f},{-.08f,2.177f,-.154f},42.54f,.977f},
  {145.53f,{-2.196f,1.347f,7.952f},{.006f,2.173f,-.14f},41.19f,-1.18f},
  {146.46f,{-3.07f,1.414f,7.481f},{-.081f,2.199f,-.14f},39.74f,-.621f}};
 return dolly(stops,t);
}
inline View approach(float t){
 static const View keys[]={
  {156.38f,{-4.088f,1.23f,8.042f},{-.275f,1.185f,-.138f},36.135f,.21f},
  {156.86f,{-4.015f,1.235f,7.946f},{-.274f,1.175f,-.138f},35.531f,.36f},
  {157.79f,{-2.831f,1.383f,6.854f},{.036f,1.822f,.66f},39.97f,1.61f},
  {158.66f,{-.768f,1.558f,5.237f},{.063f,1.324f,1.885f},47.83f,-2.46f},
  {159.18f,{-.134f,1.473f,4.202f},{.013f,.71f,2.507f},53.45f,-2.39f},
  {159.69f,{.038f,1.397f,3.518f},{-.027f,.486f,2.538f},51.47f,2.28f},
  {160.12f,{.052f,1.582f,3.166f},{-.063f,.909f,2.071f},53.16f,1.82f},
  {160.66f,{-.042f,1.881f,2.874f},{.026f,1.541f,1.731f},53.57f,-2.14f},
  {161.13f,{.041f,2.174f,2.613f},{.018f,2.077f,1.483f},56.88f,1.62f},
  {161.69f,{-.038f,2.436f,2.313f},{-.016f,2.374f,1.24f},58.41f,-1.45f},
  {162.211f,{.019f,2.653f,1.95f},{.026f,2.276f,.876f},59.19f,1.21f},
  {162.62f,{.018f,2.625f,1.629f},{.074f,2.076f,.158f},62.68f,.31f},
  {163.32f,{-.061f,2.545f,1.206f},{-.057f,2.29f,-.26f},58.54f,-1.41f},
  {164.036f,{.022f,2.39f,.973f},{.351f,2.36f,-.265f},54.31f,2.63f},
  {164.72f,{.121f,2.33f,.867f},{.411f,2.287f,-.261f},49.77f,2.74f},
  {166.62f,{.161f,2.28f,.75f},{.403f,2.118f,-.037f},44.21f,.27f},
  {168.37f,{-.048f,2.226f,.908f},{-.411f,2.208f,-.075f},47.61f,-1.56f},
  {169.55f,{.055f,2.192f,1.103f},{-.04f,2.283f,-.204f},56.81f,-.108f}};
 auto view=dolly(keys,t);
 float climb=sm(159.83f,160.51f,t)*(1-sm(161.97f,162.526f,t));
 float phase=(t-159.893f)*tau/.434f;
 view.eye.y+=climb*(.026f*sinf(phase)-.008f*cosf(phase*2));
 view.bank+=.548f*climb*sinf(.5f*phase);return view;
}

inline float phase(float t){return sm(174.67f,176.491f,t);}
inline float opening(float t){return sm(143.239f,144.771f,t)*(1-sm(170.274f,171.654f,t));}
inline float steps(float t){return sm(144.369f,145.713f,t)*(1-sm(169.625f,170.881f,t));}
inline void assemble(Cast& c,T p,float t,float gap,float stair,float warm){
 capsule::shell(c,p,gap,stair,warm);
 for(int s:{-1,1})straps(c,p,s,t);
}
inline void build(Cast& c){
 metalwork::console(c);metalwork::chairs(c);metalwork::signals(c);capsule::build(c);
 // 离场前仍投射日光，透射通道由 431 在镜像 pass 中让出。
 capsule::capture(c,"d31_phase",[&](){assemble(c,T{},174.67f,0,0,.121f);});
}
inline void plate(Cast& c,Stage& s,float t,Music m,float state=0,float rise=0){
 capsule::sky(c,state>.5f?1.f:0.f);
 if(state>.5f)assemble(c,P(0,rise,0),t,state>1.5f,state>1.5f,.115f);
 capsule::sunlight(s,t,state>1.5f,0);capsule::reference(s);
}
inline void empty(Cast& c,Stage& s,float t,Music m){plate(c,s,t,m,0,0);}
inline void play(Cast& c,Stage& s,float t,Music m,bool controls=false){
 if(t>220.f){empty(c,s,t,m);return;}
 float q=phase(t),gap=opening(t),stair=steps(t);
 float inside=sm(160.414f,162.845f,t)*(1-sm(168.906f,169.54f,t));
 float glow=.121f+.873f*inside;
 if(!controls){
   capsule::sky(c,1-q);
   if(q<=0)assemble(c,T{},t,gap,stair,glow);
   else capsule::ghost(c,T{},"d31_phase",q);
 }
 capsule::sunlight(s,t,gap,q);
 if(t<156.f){
  timetable(c,t);View v=ticketRide(t);
  s.cam(v.eye,v.look,v.fov,v.bank,.0036f+.0024f*sm(140.f,141.26f,t)-.0043f*sm(142.83f,144.34f,t));
  float u=sm(142.57f,144.26f,t);
  s.aimShadow=mix(desk().p,s.aimShadow,u);s.span=mix(4.17f,s.span,u);
  s.point(0,mix(desk().pt(V{-.923f,.815f,.538f}),s.lamp[0],u),mix(rgb(0xffbd78)*3.27f,s.radiance[0],u),mix(1.041f,s.lr[0],u));
  s.point(1,mix(desk().pt(V{1.032f,-.59f,.998f}),s.lamp[1],u),mix(rgb(0xacbffe)*1.88f,s.radiance[1],u),mix(1.28f,s.lr[1],u));
 }else if(t<169.f){
  View v=approach(t);
  s.cam(v.eye,v.look,v.fov,v.bank,.00158f+.001f*inside);
  s.point(2,{-.086f,2.837f,.973f},capsule::straw*(.16f+2.74f*inside),.824f);
  s.aimShadow=mix(s.aimShadow,V{0,2.11f,.441f},inside);s.span=mix(s.span,3.49f,inside);
 }else{
  capsule::reference(s);
  // 关舱时稍稍退后，让看见整座舱体；在重音之前重新找回原片的观察点。
  float u=inout(ramp(169.564f,172.84f,t))*(1-inout(ramp(172.84f,176.864f,t)));
  auto p=capsule::axis();
  s.cam(mix(s.eye,p.pt({1.55f,1.595f,9.82f}),u),mix(s.look,p.pt({-.314f,2.284f,0}),u),35.51f+1.14f*u,1.126f*u,.00145f);
  float charge=sm(171.84f,173.43f,t)*(1-sm(174.778f,175.86f,t));
  s.point(2,V{.065f,2.354f,1.423f},capsule::blue*(.131f+charge*5.317f+sq(sinf(q*piF))*7.811f),1.461f);
 }
}
}
