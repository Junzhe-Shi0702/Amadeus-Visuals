#pragma once
#include "../../source/look.hpp"

// 手机原始尺度，+Z 是正面。左拇指手套的 (0,0,0) 是受压后的触点。
// 手套是沿掌骨和指骨扫过的连续截面，指端收拢，掌侧与背侧的厚度独立。
namespace grip {
constexpr float glass=.2025f;
constexpr V target={-.70f,-1.044f,glass};
const Paint knit{rgb(0x454e57),.789f,.016f,.092f,Fabric},
  glove{rgb(0x363f47),.815f,.018f,.078f,Fabric},welt{rgb(0x2a3137),.752f,.031f,.066f,Fabric},
  yarn{rgb(0x6b747d),.787f,.013f,.098f,Fabric},tip{rgb(0x54575d),.64f,.02f,.06f,Fabric},
  coat{rgb(0x586266),.671f,.036f,.075f,Fabric},edge{rgb(0x252f38),.52f,.12f,.016f,Fabric},
  horn{rgb(0x302c28),.335f,.19f,.025f,Shell};
inline T thumb(float touch,float retreat){
 float p=sat(touch),back=sat(retreat/.8f);
 V rest={-1.372f,-1.671f,.418f};
 V point=mix(rest,target,p)+V{-.564f,-.482f,.117f}*back;
 point.z+=.077f*sinf(piF*p)*(1-p);
 float a=mix(.527f,.693f,p)-.106f*back;
 return P(point)*RZ(a)*RY(.078f*(1-p)+.063f*back)*S(1.f,1.f+.048f*p,1.f-.085f*p);
}
namespace stitch {
struct Ring{V p;float w,h;};
struct Section{V p,y,z;float w,h;};
struct Path{
 vector<Ring> keys;
 Ring sample(float u)const{
   float v=sat(u)*(keys.size()-1);
   int i=std::min(int(v),int(keys.size())-2);
   auto a=keys[std::max(i-1,0)],b=keys[i],c=keys[i+1],d=keys[std::min(i+2,int(keys.size()-1))];
   v-=i;
   auto cr=[&](auto A,auto B,auto C,auto D){
     return B+(C-B)*(v*v*(3.f-2.f*v))+.5f*v*(1.f-v)*((C-A)*(1.f-v)-(D-B)*v);
   };
   return {cr(a.p,b.p,c.p,d.p),std::max(.001f,cr(a.w,b.w,c.w,d.w)),std::max(.001f,cr(a.h,b.h,c.h,d.h))};
 }
 Section at(float u)const{
   auto r=sample(u);
   V x=unit(sample(u+.0025f).p-sample(u-.0025f).p);
   V z=unit(cross(x,Y));
   return {r.p,cross(z,x),z,r.w,r.h};
 }
};
struct YarnPoint{V p,n;};
inline YarnPoint oval(Section b,float a){
 float co=cosf(a),si=sinf(a);
 V p=b.p+b.y*(co*b.w)+b.z*(si*b.h);
 V n=unit(b.y*(co*b.h)+b.z*(si*b.w));
 return {p,n};
}
inline void surface(Geo& g,const Path& path,int rows,int sides,Paint m,float weft,bool cap=false){
 // 针圈交错改变表面法线和色差，沿骨节弯曲，不以屏幕坐标映射。
 for(int j=0;j<=rows;j++){
   float u=j/float(rows);
   auto b=path.at(u);
   V axis=cross(b.y,b.z);
   auto l=path.sample(u-.0025f),r=path.sample(u+.0025f);
   float d=std::max(.00001f,len(r.p-l.p));
   for(int i=0;i<=sides;i++){
     float a=tau*i/sides;
     auto [p,n]=oval(b,a);
     n=unit(n-axis*(sq(cosf(a))*(r.w-l.w)+sq(sinf(a))*(r.h-l.h))/d);
     float phase=weft*u*tau+2.32f*fabsf(sinf(a*(sides/8)));
     float rib=cosf(a*(sides/4)+.193f*sinf(u*9.f));
     float amp=std::min(1.f,b.h*8.f);
     float relief=(.0027f*rib+.0021f*cosf(phase))*amp;
     if(cap&&p.z<.042f)relief=0;
     auto c=m.shade(1.f+(.084f*rib+.059f*cosf(phase))*amp);
     if(cap&&b.p.x>-.62f&&sinf(a)<-.465f)c=tip;
     auto k=g.vert(p+n*relief,n,c);
     if(i&&j)g.quad(k-sides-2,k-sides-1,k,k-1);
   }
 }
}
inline void cord(Geo& g,const Path& path,float a,float b,float angle,float r,Paint m,int steps){
 g.curve([&](float u){
   auto [p,n]=oval(path.at(mix(a,b,u)),angle+.023f*sinf(u*6.3f));
   return p+n*(r*.19f);
 },r,m,steps,7);
}
// 像手套工艺的并缝。两片针织料在指腹与指背交界压出高低两道边，
// 顺着边缘走线，指端各针脚跟随收口变短。
inline void seam(Geo& g,const Path& path,float a,float b,float angle,int count){
 cord(g,path,a,b,angle,.013f,welt,74);
 cord(g,path,a,b,angle+.058f,.0084f,knit,74);
 for(int i=0;i<count;i++){
   float u=mix(a,b,(i+.061f)/count),v=mix(a,b,(i+.732f)/count);
   auto l=oval(path.at(u),angle+.031f),r=oval(path.at(v),angle+.043f);
   g.rod(l.p+l.n*.012f,r.p+r.n*.012f,.0051f,yarn.shade(.71f),5);
 }
}
inline void knitted(Geo& g,const Path& path,int begin,int end,int rows,int stacks){
 // 用一股线的两条斜腿表现 V 型正针。靠近相机和拇指弯曲面的针脚保留实际厚度。
 for(int i=begin;i<end;i++){
   float a=tau*i/stacks;
   for(int j=1;j<rows;j++){
     float u=(j+.028f)/rows,v=(j+.84f)/rows;
     auto base=path.at(u),finish=path.at(v);
     if(base.h<.155f||finish.h<.119f)continue;
     float alpha=.781f+.194f*rnd(i*153+j);
     auto bottom=oval(base,a),left=oval(finish,a-.392f*tau/stacks),right=oval(finish,a+.392f*tau/stacks);
     V low=bottom.p+bottom.n*.0007f;
     for(auto pt:{left,right}){
       V high=pt.p+pt.n*.001f;
       V side=unit(cross(high-low,pt.n));
       V l=low-side*.007f,h=low+side*.007f;
       V b=high-side*.006f,c=high+side*.006f;
       V ridge=low+bottom.n*.0075f,top=high+pt.n*.006f;
       g.plane(l,b,top,ridge,unit(pt.n-side*.41f),yarn.shade(.59f*alpha));
       g.plane(ridge,top,c,h,unit(pt.n+side*.48f),knit.shade(.89f*alpha));
     }
   }
 }
}
inline Geo thumbPad(bool active){
 Geo g;
 Path path{{
   {{-3.940f,-.112f,-.875f},.971f,.72f},
   {{-3.624f,-.017f,-.716f},1.185f,.86f},
   {{-3.197f, .075f,-.552f},1.226f,.941f},
   {{-2.723f, .077f,-.324f},.994f,.842f},
   {{-2.221f, .078f,-.081f},.713f,.643f},
   {{-1.797f, .069f, .212f},.509f,.492f},
   {{-1.566f, .051f, .310f},.447f,.406f},
   {{-1.286f, .026f, .393f},.388f,.354f},
   {{-1.038f, .003f, .451f},.358f,.347f},
   {{-.827f,-.009f, .442f},.353f,.349f},
   {{-.729f,-.019f, .419f},.341f,.333f},
   {{-.633f,-.019f, .396f},.356f,.342f},
   {{-.427f,-.015f, .367f},.365f,.333f},
   {{-.241f,-.007f, .338f},.363f,.322f},
   {{-.083f,-.001f, .318f},.344f,.313f},
   {{ .000f, .000f, .312f},.323f,.312f},
   {{ .115f, .001f, .312f},.288f,.294f},
   {{ .221f, .001f, .317f},.227f,.242f},
   {{ .306f, .002f, .320f},.138f,.154f},
   {{ .348f, .002f, .323f},.021f,.026f},
   {{ .349f, .002f, .323f},.001f,.001f}}};
 if(!active){
   path.keys[0]={{-3.98f,-.022f,-.896f},.797f,.627f};
   path.keys[1]={{-3.52f,.014f,-.894f},.873f,.676f};
   path.keys[2]={{-3.124f,.023f,-.748f},.827f,.847f};
   path.keys[3]={{-2.713f,-.039f,-.489f},.737f,.699f};
   path.keys[4]={{-2.202f,-.048f,-.211f},.584f,.526f};
   // 拇指根沿红黑机壳外边弯过天线座，掌根保留在后盖的原支点。
   for(auto& k:path.keys)k.p.y-=.319f*sm(.581f,1.544f,-k.p.x)*(1-sm(2.247f,3.757f,-k.p.x));
 }
 surface(g,path,160,104,knit,36,true);
 for(float a:{-.249f,piF+.245f})seam(g,path,.202f,.940f,a,45);
 for(float u:{.473f,.517f}){
   g.curve([&](float v){
      auto [p,n]=oval(path.at(u+.007f*sinf(v*piF)),.089f+v*2.968f);
      return p+n*.001f;
   },.0072f,welt,35,6);
 }
 knitted(g,path,0,19,57,36);
 // 接触点取自指腹的切平面，指尖其余部分始终留在屏幕外侧。
 for(auto& point:g.v)if(point.p.x>-.67f){
   point.p.z=std::max(0.f,point.p.z);
   if(len(point.p.xyz)<.010f)point.p.xyz=O;
 }
 // 指尖内侧导电纱的折边。在最受力的平面以外收针。
 g.curve([&](float u){
   float a=.195f+u*(piF-.39f),p=.935f-.04f*sinf(a);
   return oval(path.at(p),a).p;
 },.007f,welt,36,5);
 return g;
}
inline Geo cradle(){
 Geo g;
 // 左手其余指节轻收在拇指球后，掌缘顺着小鱼际进入袖口。
 for(int i=0;i<3;i++){
   float d=.251f*i;
   Path folds{{
     {{-3.714f,-.521f,-1.03f-d},.52f,.38f},
     {{-3.101f,-.851f,-.857f-d},.494f,.465f},
     {{-2.61f-.063f*i,-1.02f,-.721f-1.89f*d},.422f,.386f},
     {{-2.41f-.124f*i,-.902f,-.628f-1.94f*d},.317f,.343f},
     {{-2.37f-.13f*i,-.708f,-.551f-1.99f*d},.224f,.209f},
     {{-2.381f-.13f*i,-.581f,-.421f-1.94f*d},.041f,.043f}}};
   surface(g,folds,39,37,glove,12);
   seam(g,folds,.08f,.906f,1.631f,16);
 }
 return g;
}
inline Geo rear(){
 Geo g;
 Path palm{{
    {{-2.94f,0,-.023f},.94f,.678f},{{-2.56f,0,-.03f},1.12f,.717f},
    {{-2.21f,0,.08f},1.291f,.761f},{{-1.65f,-.028f,.106f},1.536f,.824f},
    {{-1.16f,.077f,.072f},1.736f,.825f},{{-.54f,.12f,.092f},1.705f,.771f},
    {{.01f,.196f,.146f},1.476f,.714f},{{.615f,.181f,.163f},1.129f,.561f},
    {{1.021f,.03f,.189f},.763f,.481f},{{1.367f,-.103f,.199f},.427f,.296f},
    {{1.549f,-.072f,.174f},.023f,.025f}}};
 surface(g,palm,89,72,glove,23);
 Geo world;
 world.add(g,P(1.31f,-1.487f,-1.25f)*RZ(2.081f));
 // 食指和中指从背后包到音量键外侧，无名指停在左缘，小指承托机底。
 for(int j=0;j<3;j++){
   float y=1.148f-.764f*j;
   float d=j==0?.963f:j==2?.915f:1.f;
   float z=j==2?-.171f:0.f;
   Path finger{{
     {{1.592f,.135f-.715f*j,-1.183f},.407f,.419f},
     {{.967f,.362f-.74f*j,-.884f},.42f,.411f},
     {{.431f,y-.435f,-.657f},.387f,.384f},
     {{-.095f,y-.264f,-.595f},.352f,.362f},
     {{-.631f,y-.125f,-.579f},.344f,.341f},
     {{-.945f,y-.074f,-.574f},.351f,.352f},
     {{-1.341f,y-.053f,-.562f},.332f,.337f},
     {{-1.665f,y-.018f,-.471f},.334f,.301f},
     {{-1.869f,y,-.215f},.334f,.277f},
     {{-1.903f,y,.011f+.46f*z},.312f,.271f},
     {{-1.828f,y+.012f,.212f+.61f*z},.286f,.213f},
     {{-1.696f,y+.031f,.324f+.81f*z},.212f,.166f},
     {{-1.574f,y+.036f,.371f+z},.121f,.093f},
     {{-1.515f,y+.037f,.397f+z},.003f,.004f}}};
   for(auto& r:finger.keys){r.w*=d;r.h*=d;}
   if(j==2){
     finger.keys[10]={{-1.851f,y,.115f},.243f,.185f};
     finger.keys[11]={{-1.764f,y+.026f,.223f},.205f,.164f};
     finger.keys[12]={{-1.696f,y+.032f,.279f},.121f,.097f};
     finger.keys[13]={{-1.64f,y+.038f,.337f},.004f,.005f};
   }
   surface(world,finger,91,60,knit,25);
   seam(world,finger,.461f,.948f,.205f,24);
   seam(world,finger,.462f,.937f,piF-.163f,24);
   knitted(world,finger,0,12,30,24);
 }
 Path last{{
  {{1.871f,-2.04f,-.972f},.307f,.34f},
  {{1.285f,-2.226f,-.829f},.329f,.312f},
  {{.944f,-2.48f,-.659f},.311f,.305f},
  {{.721f,-2.827f,-.533f},.298f,.305f},
  {{.376f,-3.112f,-.333f},.297f,.303f},
  {{-.043f,-3.158f,-.034f},.296f,.297f},
  {{-.292f,-3.145f,.092f},.272f,.283f},
  {{-.511f,-3.124f,.124f},.227f,.204f},
  {{-.644f,-3.103f,.127f},.004f,.006f}}};
 surface(world,last,74,48,knit,21);seam(world,last,.224f,.919f,4.195f,25);
 return world;
}
inline Geo sleeve(bool left){
 Geo g;
 // 先是有厚度的双层罗口，袖身以环形衣褶围绕手腕。两只手的搭扣朝外。
 Path band{{
  {{-4.679f,-.039f,-.891f},1.326f,.927f},{{-4.399f,-.021f,-.897f},1.302f,.914f},
  {{-4.082f,-.016f,-.885f},1.264f,.922f},{{-3.866f,-.008f,-.883f},1.261f,.929f},
  {{-3.816f,0,-.884f},1.223f,.902f},{{-3.795f,0,-.876f},.989f,.709f}}};
 surface(g,band,40,80,welt,7);
 for(int i=0;i<63;i++)cord(g,band,.082f,.887f,tau*i/63,.035f,i%2?knit:glove,13);
 for(float u:{.668f,.737f})g.curve([&](float a){return oval(band.at(u),tau*a).p;},.030f,glove,65,7);
 Path cloth{{
   {{-10.04f,-.19f,-.65f},1.854f,1.56f},{{-7.31f,-.121f,-.773f},1.81f,1.495f},
   {{-6.453f,-.103f,-.848f},1.741f,1.44f},{{-6.12f,-.012f,-.823f},1.794f,1.413f},
   {{-5.751f,.021f,-.886f},1.524f,1.244f},{{-5.373f,-.073f,-.957f},1.643f,1.311f},
   {{-5.093f,-.118f,-.972f},1.575f,1.304f},{{-4.708f,-.134f,-.925f},1.548f,1.267f},
   {{-4.392f,-.091f,-.888f},1.481f,1.248f},{{-4.316f,-.054f,-.878f},1.431f,1.193f},
   {{-4.318f,-.036f,-.886f},1.199f,.805f}}};
 surface(g,cloth,91,84,coat,13);
 for(float u:{.65f,.811f,.909f})g.curve([&](float a){
   return oval(cloth.at(u+.009f*sinf(4*tau*a)),tau*a).p;},u>.88f?.034f:.020f,edge,82,7);
 float angle=left?.82f:2.32f;
 seam(g,cloth,.036f,.825f,angle,54);
 T cuff=face(oval(cloth.at(.761f),angle).n,X)*RZ(1.571f);
 cuff.p=oval(cloth.at(.761f),angle).p;
 g.box(cuff,{.466f,.662f,.068f},coat,.026f);
 g.ring(cuff*P(0,.113f,.065f),.072f,.147f,.062f,horn,31,.012f);
 g.disc(cuff*P(0,.113f,.051f),.078f,.021f,welt,25);
 return g;
}
}
inline void build(Cast& c){
 Geo left=stitch::thumbPad(true);left.add(stitch::cradle());c.make("gp28_left",std::move(left));c.make("gp28_right",stitch::thumbPad(false));
 c.make("gp28_fingers",stitch::rear());
 c.make("gp28_coatL",stitch::sleeve(true));c.make("gp28_coatR",stitch::sleeve(false));
}
// 右手掌根沿着背壳固定。拇指从外框伸出，指腹离发送键保留两毫米空气。
inline T hover(float send,float recoil=0){
 float p=sat(send);
 V a=V{1.544f,-.447f,.208f},b=V{1.061f,-1.222f,.277f};
 V contact=mix(a,b,p);
 float bow=sinf(piF*p);
 contact+=V{-.109f,.069f,.178f}*bow+V{.037f,.016f,.054f}*recoil;
 V wrist={2.958f,-4.042f,-.679f};
 V d=contact-wrist;
 float yaw=atan2f(d.y,d.x)+.063f*p;
 float pitch=atan2f(d.z,sqrtf(d.x*d.x+d.y*d.y))-.229f;
 float reach=std::clamp(len(d)/3.959f,.846f,1.058f);
 return P(contact)*RZ(yaw)*RY(-pitch)*S(reach,1+.013f*p,1-.011f*p);
}
// 删除是一个持续的按压。松手后沿候选栏分四次落指，每次定位均在手机坐标内完成。
inline T typing(float select,float press,float slide){
 float d=sat(select),k=sat(press);
 V rest={-1.372f,-1.671f,.418f};
 V p=mix(rest,V{-.762f+slide,-.633f,glass+.147f-.147f*k},d);
 p+=Z*(.111f*sinf(piF*d))+V{-.222f,-.17f,.012f}*((1-k)*d);
 return P(p)*RZ(.527f+.201f*d+.027f*slide)*RY(.078f*(1-d)+.037f*(1-k)*d)*S(1.f,1+.038f*k,1-.068f*k);
}
inline void hold(Cast& c,T phone,T left,T right){
 T l=phone*left,r=phone*right;
 c.show("gp28_fingers",phone);c.show("gp28_left",l);c.show("gp28_coatL",l*S(.862f,.946f,.94f));
 c.show("gp28_right",r);c.show("gp28_coatR",r*S(.858f,.93f,.95f));
}
inline void hold(Cast& c,T phone,float touch,float retreat){
 hold(c,phone,thumb(touch,retreat),hover(0));
}
}
