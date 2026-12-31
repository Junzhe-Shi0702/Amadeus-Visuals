// BG11E7 的摄影坐标，镜心在原点，-Z 向前。近景顶点先沿原片的光线
// 落在真实坡面上，再用同一光线取 UV。每个点只有一个原片位置。
namespace e7 {
constexpr float width=1920.f,height=1080.f,back=16.68f;
inline float focal(){return back*width*lensScale()/paperW;}
struct Survey {
 float f=focal(),camera,down,up;
 Survey(){
   Stage shot;capsule::reference(shot);
   T basis=face(shot.eye-shot.look);
   camera=shot.eye.y;down=basis.z.y;up=basis.y.y;
 }
 float pavement(float y)const{
   return std::min(back-.024f,camera/(down+up*(y-height*.5f)/f));
 }
 // 两边踢脚交在 1277 处。远角的最后半米收进相纸厚度内。
 float toe(float x)const{return x<1277?mix(772.f,634.f,x/1277.f):mix(634.f,666.f,(x-1277.f)/643.f);}
 float top(float x)const{return x<1277?mix(425.f,483.f,x/1277.f):mix(483.f,481.f,(x-1277.f)/643.f);}
 V ray(float x,float y,float d)const{return V{(x-width*.5f)/f,(height*.5f-y)/f,-1}*d;}
 V surface(float x,float y)const{return ray(x,y,pavement(std::max(y,toe(x))));}
 void expose(Geo& g)const{
   for(auto& v:g.v){
     V p=v.p.xyz;
     v.p.w=sat(.5f-p.x*f/(p.z*width));
     v.n.w=sat(.5f-p.y*f/(p.z*height));
     v.n.xyz=Z;v.c=Q{1,1,1,45};
   }
 }
};
inline void build(Cast& c){
  Survey map;
  Geo scene;
  const Paint emulsion{W,.41f,0,1,45};
  // 把屋面、远墙和天空连成一张连续的感光面。
  // 地砖的逆深度随像素纵坐标线性变化，墙面在转角处连续。
  constexpr int n=192;
  for(int i=0;i<=n;i++){
    float x=i<=128?1277.f*i/128.f:1277.f+643.f*(i-128)/64.f;
    float base=map.toe(x);
    for(int j=0;j<=112;j++){
       float y=j<32?base*j/32.f:mix(base,height,(j-32)/80.f);
       auto v=scene.vert(map.surface(x,y),Z,emulsion);
       if(i&&j)scene.quad(v-114,v-113,v,v-1);
    }
  }
  // 女儿墙、上弦和逐根立柱按原片各自的消失点收小，柱脚锁入压顶。
  const float posts[]={0,165,391,578,740,867,975,1066,1145,1214,1277,1360,1459,1558,1661,1767,1880,1920};
  V previous{},low{},curb{};
  for(int i=0;i<int(std::size(posts));i++){
    float x=posts[i],y=map.toe(x),z=map.pavement(y)-.026f;
    V sill=map.ray(x,y,z),a=map.ray(x,map.top(x),z),b=sill+.151f*Y;
    if(i){
      scene.rod(previous,a,.024f,emulsion,10);
      scene.rod(low,b+.052f*Y,.017f,emulsion,9);
      scene.line(curb,sill+Y*.067f,.114f,.134f,emulsion);
      scene.rod(curb+Y*.074f,sill+Y*.141f,.013f,emulsion,7);
    }
    if(i&&i+1<int(std::size(posts))){
      scene.rod(b,a,.022f,emulsion,10);
      scene.disc(P(b)*RX(-piF*.5f),.047f,.037f,emulsion,12,.004f);
      for(float d:{-1.f,1.f})scene.bead(b+V{d*.033f,.021f,.016f},.0068f,emulsion,6,4);
    }
    previous=a;low=b+.052f*Y;curb=sill+Y*.067f;
  }
  // 原片砖缝的两道斜边，避免用新的等距方格覆盖原来的交点。
  auto seam=[&](float x0,float y0,float x1,float y1){
    V a=map.surface(x0,y0),b=map.surface(x1,y1);
    scene.rod(a-Y*.0021f,b-Y*.0021f,.0039f,emulsion,6);
  };
  seam(0,848,1321,654);seam(185,1080,1614,675);seam(1241,1080,1919,700);
  seam(0,852,459,1080);seam(393,748,1547,1080);seam(792,701,1919,893);
  seam(1039,658,1919,757);seam(1351,649,1919,699);
  // 通风井凸边和防雨帽。后沿埋入踢脚，面向摄影机的一侧保留凹槽。
  for(V spec:{V{1359,645,.81f},V{1745,670,1.f}}){
     float x=spec.x,z=map.pavement(spec.y);
     T cap=P(map.ray(x,spec.y,z-.017f))*RY(-.469f)*S(spec.z);
     scene.box(cap*P(0,.178f,0),{.746f,.356f,.578f},emulsion,.016f);
     scene.box(cap*P(0,.451f,0),{.628f,.204f,.497f},emulsion,.013f);
     for(float y:{.366f,.554f})scene.box(cap*P(0,y,0),{1.008f-.638f*y,.036f,.894f-.638f*y},emulsion,.009f);
     scene.box(cap*P(0,.207f,.296f),{.282f,.041f,.018f},emulsion,.005f);
  }
  map.expose(scene);
  c.make("~cel#BG11E7!terrace",std::move(scene));
  Geo contact;
  contact.patch([](float u,float v){return spin(tau*u)*(.003f+1.477f*v);},36,5,Paint{W,.83f,.01f,0,43});
  c.make("~ch38_pad",std::move(contact));
}
inline void set(Cast& c,T sheet,T stage,float t,float u,float loss){
  // 抬头前相机回到原片光心。两套坐标在这里逐点重合，物体没有越出相框。
  if(t<176.518f){
    c.show("~cel#BG11E7!terrace",sheet*P(0,0,distance())*S(lensScale()),V{1.018f,4,1},1,0,0,1,1);
  }else cel::put(c,sheet,paperW,paperH,"BG11E7",1.018f-.237f*u,4);
  if(loss<1.f)for(float a:{-2.357f,-1.307f,.077f,1.55f}){
     T shoe=stage*RY(a)*P(0,.0061f,2.029f);
     c.show("~ch38_pad",shoe*S(.092f,1.f,.092f),W,1,1-loss,0,0,434);
  }
}
}
