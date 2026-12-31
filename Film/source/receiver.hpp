#pragma once
#include "trace.hpp"
namespace correspondence {
struct Trapezoid{float x1,x2,x3,x4,y,top;};
#include "letters.inc"
template<size_t N>inline Geo mesh(const Trapezoid (&p)[N]){
 Geo g;auto white=lit(W,1.0f);
 for(auto& a:p){
   V tl={a.x4,a.top,0},tr={a.x3,a.top,0},br={a.x2,a.y,0},bl={a.x1,a.y,0};
   if(a.x2-a.x1>.0000007f)g.facet(bl,br,tr,white,Z);
   if(a.x3-a.x4>.0000007f)g.facet(bl,tr,tl,white,Z);
 }
 return g;
}
inline void buildLabels(Cast& c){
 c.make("m3_kurisu",mesh(kurisu));c.make("m3_app",mesh(app));c.make("m3_call",mesh(dial));
 c.make("m24_RINE",mesh(rine));c.make("m24_rec",mesh(rec));c.make("m24_zero",mesh(zero));
 c.make("m24_video",mesh(message));c.make("m25_beta",mesh(beta));
 c.make("m24_2010",mesh(source));c.make("m24_2025",mesh(remote));
}
inline void info(Cast& c,T t,float call){
 // The local label stays on glass and inherits the handset's exact vibration.
 if(!c.all[c.names.at("m3_indicator")].inst.empty()){
  auto a=c.all[c.names.at("m3_indicator")].inst.back();
  t=T{a.x.xyz,a.y.xyz,a.z.xyz,a.p.xyz}*P(-.917f,-2.479f,-.194f);
 }
 c.show("m3_kurisu",t*P(0,1.56f,.204f)*S(1.533f),rgb(0xe4eeed),1.23f);
 c.show("m3_app",t*P(0,-.738f,.204f)*S(.91f),rgb(0xbdcbd6),.70f);
 if(call<.66f)c.show("m3_call",t*P(0,-1.094f,.209f)*S(.287f),rgb(0xf6b39b),.72f*(1-call));
}
inline void memory(Cast& c,T t,bool video){
 c.show(video?"m24_video":"m24_RINE",t*P(0,1.727,.067)*S(video?2.071f:1.36f),rgb(0xdfe9d8),1.43f);
 c.show(video?"m24_rec":"m24_zero",t*P(0,-1.751,.069)*S(1.68f),rgb(0xff9863),1.34f);
}
}
namespace discharge{
using waveform::copper;
using waveform::silverblue;
using waveform::rubber;
using waveform::porcelain;
const Paint steelwire{rgb(0x56585c),.36f,.64f,0,Alloy},phenol{rgb(0x342427),.416f,.09f},
            ceramic{rgb(0xaca088),.47f,.11f,0,Porcelain},wall{rgb(0xc9e1df),.154f,.09f,0,24},
            nickel{rgb(0x817f78),.31f,.68f,0,Alloy},mica{rgb(0x64554a),.44f,.317f,0,Stone};
constexpr int code[7]={1,1,2,9,9,5,4};
// Space the ten cathodes behind the anode. Give the broad loops an unobstructed
// view through the grid. The stack never moves when the high voltage comes up.
inline float planeOf(int k){
 constexpr int slot[10]={7,3,4,5,2,1,8,6,9,0};
 return .136f-.0295f*slot[k];
}
inline vector<V> filament(int id){
 vector<V> p;
 auto end=[&](float x,float y){p.push_back(V{x,y,0});};
 auto bend=[&](float x1,float y1,float x2,float y2,float x3,float y3,int n=10){
  V a=p.back(),b={x1,y1,0},c={x2,y2,0},d={x3,y3,0};
  for(int j=1;j<=n;j++){
   float t=float(j)/n,u=1-t;
   p.push_back(a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t));
  }
 };
 switch(id){
 case 0:for(int j=0;j<=56;j++){float a=tau*j/56;end(.269f*cosf(a),.49f*sinf(a));}break;
 case 1:
  end(-.205f,.286f);end(.013f,.467f);bend(.039f,.489f,.055f,.483f,.055f,.449f,4);end(.055f,-.485f);break;
 case 2:
  end(-.258f,.217f);bend(-.247f,.541f,.159f,.582f,.236f,.318f,17);
  bend(.307f,.086f,.074f,-.043f,-.236f,-.435f,19);
  bend(-.258f,-.46f,-.255f,-.476f,-.221f,-.476f,4);end(.261f,-.476f);break;
 case 3:
  end(-.247f,.468f);end(.204f,.468f);bend(.229f,.467f,.244f,.452f,.221f,.422f,4);
  end(-.051f,.059f);bend(.40f,.08f,.317f,-.505f,-.002f,-.485f,20);
  bend(-.141f,-.485f,-.214f,-.405f,-.257f,-.305f);break;
 case 4:
  end(.141f,-.486f);end(.141f,.445f);bend(.14f,.48f,.121f,.488f,.103f,.453f,5);
  end(-.256f,-.127f);bend(-.276f,-.155f,-.277f,-.179f,-.236f,-.179f,5);end(.279f,-.179f);break;
 case 5:
  end(.235f,.471f);end(-.173f,.471f);bend(-.2f,.471f,-.207f,.459f,-.211f,.429f,4);
  end(-.244f,.018f);bend(-.244f,-.013f,-.236f,-.02f,-.213f,.001f,4);
  bend(-.077f,.145f,.26f,.108f,.26f,-.218f,15);
  bend(.26f,-.496f,-.104f,-.597f,-.246f,-.324f,17);break;
 case 6:
 case 9:
  end(-.235f,-.066f);bend(-.118f,.162f,.256f,.115f,.256f,-.202f,15);
  bend(.256f,-.578f,-.251f,-.613f,-.251f,-.146f,18);
  bend(-.251f,.295f,-.14f,.471f,.03f,.485f,13);
  bend(.112f,.492f,.185f,.453f,.228f,.392f,7);
  if(id==9)for(auto& a:p)a=-a;
  break;
 case 7:end(-.265f,.466f);end(.223f,.466f);bend(.252f,.466f,.263f,.445f,.25f,.422f,4);
  bend(.021f,.077f,-.104f,-.178f,-.133f,-.487f,16);break;
 case 8:for(int j=0;j<=64;j++){float q=tau*j/64;end(.246f*sinf(2*q),.487f*sinf(q));}break;
 }
 return p;
}
inline void tube(Cast& c){
 Geo can,coat,cage;
 // Local +Z is vertical in the lathe; the wire drawings below use screen X/Y.
 can.lathe({},{{0,-.865f},{.341f,-.865f},{.366f,-.851f},{.386f,-.818f},{.386f,-.74f},
               {.374f,-.735f},{.374f,-.694f},{.36f,-.68f},{0,-.68f}},phenol,52);
 can.ring(P(0,0,-.729f),.355f,.397f,.035f,nickel,48,.006f);
 can.ring(P(0,0,-.847f),.341f,.383f,.019f,rubber,48,.005f);
 for(int i=0;i<12;i++){
   float a=tau*(i+.5f)/12;
   V v=.282f*polar(a);
   can.rod(v-.849f*Z,v-1.111f*Z,.015f,silverblue,9);
   can.ring(P(v-.873f*Z),.014f,.034f,.023f,ceramic,10,.003f);
   can.ring(P(v-.893f*Z),.014f,.023f,.017f,copper,10,.002f);
   // Shallow injection-moulded grips around the insulating boot.
   for(int j=0;j<3;j++)can.box(RZ(a+j*.056f)*P(.385f,0,-.783f),V{.008f,.011f,.061f},phenol.shade(.65f));
 }
 for(float s:{-1.f,1.f}){
  can.rod(V{s*.331f,0,-.737f},V{s*.331f,0,.656f},.012f,silverblue,9);
  can.disc(P(0,0,s*.623f),.348f,.019f,mica,48,.003f);
  can.ring(P(0,0,s*.624f),.323f,.354f,.024f,steelwire,48,.004f);
  can.ring(P(0,0,s*.639f),.163f,.328f,.012f,ceramic,36,.002f);
  can.ring(P(0,0,s*.600f),.308f,.347f,.014f,nickel,40,.002f);
  for(int j=0;j<8;j++){
   V p=polar(j*tau/8)*.266f+Z*(s*.647f);
   can.ring(P(p),.013f,.026f,.012f,copper,8);
   can.disc(P(p),.013f,.016f,rubber,8);
  }
 }
 can.torus(P(0,0,.712f),.209f,.013f,silverblue,36,6);
 can.rod(V{-.22f,0,.633f},V{-.204f,0,.716f},.011f,steelwire,6);
 can.rod(V{.22f,0,.633f},V{.204f,0,.716f},.011f,steelwire,6);
 can.lathe(P(0,0,.689f),{{.139f,0},{.093f,.031f},{.049f,.042f}},nickel,22);
 coat.lathe({},{{.345f,-.704f},{.381f,-.663f},{.391f,-.606f},{.391f,.565f},{.384f,.617f},
                {.368f,.666f},{.345f,.708f},{.302f,.754f},{.256f,.782f},{.204f,.802f},{.142f,.815f},
                {.077f,.826f},{.054f,.837f},{.042f,.855f},{.031f,.881f},{.019f,.893f},{0,.895f}},wall,72,0,tau,true);
 for(auto& v:coat.v)v.m.w=.089f;
 // Each shared edge is built once. A clipped honeycomb ends flush on the
 // stamped frame instead of projecting through the glass at the corners.
 const float r=.048f,pitch=1.7320508f*r,z=.188f,limit=.302f;
 for(int row=-8;row<=8;row++)for(int j=-5;j<=5;j++){
  V base=V{pitch*(j+.5f*(row&1)),1.5f*r*row,z};
  for(int edge=0;edge<3;edge++){
   float a=piF/6+edge*piF/3;
   V p=base+polar(a)*r,q=base+polar(a+piF/3)*r;
   float lo=0,hi=1;
   for(int d=0;d<2;d++){
    float l=d?.566f:limit,delta=q[d]-p[d];
    if(fabsf(delta)<1.e-6f){if(fabsf(p[d])>l)hi=-1;continue;}
    float m=(-l-p[d])/delta,n=(l-p[d])/delta;
    lo=std::max(lo,std::min(m,n));hi=std::min(hi,std::max(m,n));
   }
   if(hi>lo)cage.rod(mix(p,q,lo),mix(p,q,hi),.00132f,steelwire,4);
  }
 }
 for(float s:{-1.f,1.f}){
  cage.block(V{limit*s,0,z},V{.009f,1.184f,.007f},nickel,.002f);
  cage.block(V{0,s*.568f,z},V{.61f,.013f,.008f},nickel,.002f);
  cage.block(V{0,s*.575f,-.164f},V{.608f,.027f,.011f},steelwire,.002f);
  for(float side:{-1.f,1.f}){
   V p={limit*side,s*.573f,z};
   cage.rod(p,p+Y*(s*.054f),.006f,silverblue,6);
   cage.rod(p,V{.33f*side,s*.573f,0},.005f,nickel,6);
   cage.disc(P(p+Z*.005f),.012f,.009f,silverblue,8);
  }
 }
 c.make("m25_cathode",std::move(can));c.make("~m25_shell",std::move(coat));c.make("m25_mesh",std::move(cage));
 for(int j=0;j<10;j++){
  Geo filamentMesh,dark;
  auto shape=filament(j);
  filamentMesh.wire(shape,.0184f,lit(W,1.78f),12);
  // Rounded cathode ends and a hotter inner band on the ionised surface.
  for(V a:{shape.front(),shape.back()})filamentMesh.bead(a,.0182f,lit(W,1.78f),10,6);
  for(auto& v:filamentMesh.v){
    float central=sm(.15f,.92f,fabsf(v.n.z));
    v.c.xyz=V{1.f,.52f+.83f*central,.32f+.82f*central};v.m.z*=.47f+.59f*central;
  }
  dark.wire(shape,.0044f,nickel,6);
  for(float s:{-1.f,1.f}){
    V a=*std::max_element(shape.begin(),shape.end(),[=](V x,V y){return s*x.y<s*y.y;});
    V b={a.x,s*.591f,0},d={a.x,s*.624f,0};
    dark.rod(a,b,.0031f,steelwire,5);
    dark.rod(b,d,.0074f,ceramic,6);
    dark.bead(a,.0051f,nickel,7,4);
  }
  c.make("m25_live"+std::to_string(j),std::move(filamentMesh));
  c.make("m25_spare"+std::to_string(j),std::move(dark));
 }
}
inline void build(Cast& c){
 tube(c);
 Geo plate,socket,decimal;
 const Paint pcb{rgb(0x205548),.445f,.18f},trace{rgb(0x467b60),.366f,.41f},
             tin{rgb(0xacac98),.313f,.58f,0,Alloy};
 plate.block(V{0,-1.122f,-.031f},V{7.9f,.145f,1.622f},pcb,.028f);
 plate.block(V{0,-1.35f,-.02f},V{8.23f,.351f,1.968f},rubber,.07f);
 for(int s:{-1,1}){
   plate.box(P(3.968f*s,-1.232f,0),V{.246f,.341f,1.99f},silverblue,.033f);
   plate.disc(P(3.96f*s,-1.191f,.999f),.081f,.043f,steelwire,21,.009f);
   plate.box(P(3.96f*s,-1.191f,1.023f)*RZ(.71f*s),V{.107f,.019f,.01f},rubber);
   for(int j=0;j<4;j++){
    float x=s*(3.428f+.094f*j);
    plate.block(V{x,-1.018f,-.304f},V{.061f,.071f,.436f},phenol,.011f);
    for(float d:{-.49f,-.123f})plate.block(V{x,-.991f,d},V{.062f,.031f,.049f},tin,.006f);
    plate.block(V{x,-1.043f,.214f},V{.017f,.009f,.618f},trace);
    plate.ring(P(x,-1.043f,.534f)*RX(-piF/2),.012f,.027f,.014f,copper,9);
   }
 }
 // Plated holes and a ceramic socket under each of the twelve leads.
 socket.disc(P(0,-1.027f,0)*RX(-piF/2),.424f,.048f,phenol,40,.008f);
 socket.ring(P(0,-.998f,0)*RX(-piF/2),.34f,.421f,.021f,mica,40,.004f);
 socket.ring(P(0,-1.022f,0)*RX(-piF/2),.402f,.439f,.024f,nickel,40,.003f);
 for(int i=0;i<12;i++){
   float a=tau*(i+.5f)/12;
   V pos=V{.282f*cosf(a),-.983f,-.282f*sinf(a)};
   T well=P(pos)*RX(-piF/2);
   socket.ring(well,.022f,.051f,.052f,ceramic,12,.005f);
   socket.ring(well*P(0,0,.022f),.014f,.028f,.016f,copper,12,.003f);
   V p=V{.399f*cosf(a),-1.046f,-.399f*sinf(a)};
   V q=V{.462f*cosf(a),-1.046f,-.462f*sinf(a)};
   socket.rod(p,q,.006f,trace,5);
   socket.ring(P(q)*RX(-piF/2),.008f,.018f,.01f,tin,9);
 }
 // Staggered component row, solder fillets and short fan-out traces.
 for(int i=0;i<6;i++){
   float x=(i-2.5f)*.135f;
   socket.line(V{x,-1.046f,.512f},V{x*.82f,-1.046f,.331f},.011f,.007f,trace);
   for(float z:{.483f,.697f}){
    socket.block(V{x,-1.042f,z},V{.082f,.011f,.066f},copper,.004f);
    socket.block(V{x,-1.025f,z},V{.072f,.031f,.047f},tin,.009f);
   }
   if(i==1||i==4){
    socket.disc(P(x,-1.006f,.59f),.037f,.158f,ceramic,12,.008f);
    for(int j=0;j<3;j++)socket.ring(P(x,-1.006f,.55f+.032f*j),.033f,.038f,.012f,j==1?phenol:copper,12);
    for(float z:{.494f,.686f})socket.rod(V{x,-1.013f,z},V{x,-1.006f,.59f},.008f,tin,6);
   }else{
    socket.block(V{x,-1.014f,.59f},V{.062f,.054f,.209f},i==2?mica:rubber,.008f);
    for(float z:{.506f,.674f})socket.block(V{x,-1.014f,z},V{.064f,.056f,.04f},nickel,.006f);
   }
 }
 for(float s:{-1.f,1.f}){
  socket.block(V{.404f*s,-1.045f,.59f},V{.008f,.007f,.284f},ceramic);
  socket.block(V{.404f*s,-1.326f,.959f},V{.032f,.131f,.018f},steelwire,.006f);
  socket.disc(P(.29f*s,-1.318f,.969f),.022f,.019f,nickel,11,.004f);
 }
 socket.block(V{0,-1.326f,.966f},V{.392f,.057f,.014f},phenol,.005f);
 socket.block(V{0,-1.326f,.975f},V{.32f,.011f,.005f},nickel);
 c.make("m25_socket",std::move(socket));
 // The decimal has its own pair of insulated leads. It is dark until the first tube fires.
 const V point={-2.3775f,-.492f,.038f};
 for(float s:{-1.f,1.f}){
   V a=point+V{.019f*s,-.035f,-.011f},b=V{a.x,-1.04f,a.z};
   plate.rod(a,b,.005f,nickel,6);
   plate.rod(mix(a,b,.62f),b,.011f,phenol,8);
   plate.ring(P(b)*RX(-piF/2),.009f,.018f,.019f,copper,10);
 }
 plate.disc(P(point-Z*.034f),.052f,.026f,nickel,18,.003f);
 plate.ring(P(point),.039f,.052f,.052f,steelwire,18,.005f);
 decimal.ball(P(point)*S(.039f,.039f,.041f),lit(rgb(0xff5b1b),2.74f),16,9);
 c.make("m25_decimal",std::move(decimal));
 c.make("m25_chassis",std::move(plate));
}
inline void show(Cast& c,T t,float p,float impulse){
 c.show("m25_chassis",t);
 c.show("m25_beta",t*P(-3.32f,-1.33f,.982f)*S(.152f),rgb(0xe9d6ac),.71f);
 float point=sm(.073f,.17f,p);
 c.show("m25_decimal",t,W*(.048f+.952f*point),point);
 for(int j=0;j<7;j++){
  float x=(j-3)*.951f;
  T f=t*P(x,-.05f,0);
  c.show("m25_socket",t*P(x,0,0));
  c.show("m25_cathode",f*RX(-piF/2));c.show("~m25_shell",f*RX(-piF/2));
  float fire=sm(.087f*j,.087f*j+.161f,p);
  c.show("m25_mesh",f,W*(1.f-.31f*fire));
  for(int k=0;k<10;k++){
   T q=f*P(0,0,planeOf(k));
   c.show("m25_spare"+std::to_string(k),q,W*(1.f-.47f*fire));
   if(k==code[j]&&fire>.014f)
    c.show("m25_live"+std::to_string(k),q,rgb(0xff5a1c),(2.81f+impulse*.57f)*fire);
  }
 }
}
}
