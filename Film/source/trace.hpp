#pragma once
#include "palette.hpp"
namespace waveform {
const Paint porcelain{rgb(0xdfe4d5),.31,.03,0,Porcelain},silverblue{rgb(0xa3bed2),.27,.77,0,Alloy},
    plastic{rgb(0x19212b),.48,.09,0},wire{rgb(0x24485b),.39,.39,0,Shell},
    copper{rgb(0xb77442),.27,.76,0,Alloy},rubber{rgb(0x141720),.64,.025},aqua{rgb(0x8bdccd),.195,.24,0,24};
const V heat=rgb(0xff4826),aquaLight=rgb(0x74f7fa),calcium=rgb(0xfff1cf),cyanide=rgb(0x5cafe6);
struct Band {float lo,hi,rms,bin[7];};
inline std::array<Band,4096> data;
inline std::array<std::array<float,49>,6205> phoneSamples;
inline const float* wave(float t){return phoneSamples[std::clamp(int(t*60+.5f),0,6204)].data();}
inline void read(){
 std::ifstream fp("score/phrase.bin",std::ios::binary),ph("score/handset.bin",std::ios::binary);
 if(!fp.read((char*)data.data(),sizeof(data))||!ph.read((char*)phoneSamples.data(),sizeof(phoneSamples)))throw std::runtime_error("音频切片缺失");
}
inline Band value(float u){return data[lroundf(sat(u)*4095.f)];}
inline float env(float u,int j){
 float tot=0,s=0;
 for(int k=-5;k<=5;k++){auto d=value(u+k/2048.f);float w=6-abs(k);tot+=w*(j<0?d.rms:d.bin[j]);s+=w;}
 return tot/s;
}
// The screen at z=0 is imaged from (0,0,8). The same projected x is kept
// for each sample regardless of depth. After the cut point y vanishes exactly.
inline V eyeLine(float x,float y,float z){return V{x*(1-z/8),y*(1-z/8),z};}
constexpr float gap=.439f;
inline V partial(float u,float sample,int row=0){
 float a=sm(gap-.055f,gap,u),x=(u-.5f)*7.69f;
 float y=(1-a)*sample;
 float z=a*sample+(row*.048f)*(1-.56f*a);
 return eyeLine(x,y,z);
}
inline V signalPoint(float u){float amp=.99f*env(u,-1);return partial(u,amp);}
// 每一束光都在同一时刻的投影直线上展开。用振幅方向上的窄面代替圆线，
// 切口后连线的外轮廓也落在 y=0，不会因圆线、针帽或采样球再次起伏。
inline V across(V p,float dx){return p+X*(dx*(1.f-p.z*.125f));}
inline void buildTrace(Cast& c){
 Geo body,contours,carrier,coat;
 constexpr float dx=7.69f/4095.f;
 body.v.reserve(4096*10);body.idx.reserve(4096*24);
 for(int i=0;i<4096;i++){
   float u=i/4095.f;
   auto d=data[i];
   float k=.155f+.772f*sm(0,.4f,d.rms);
   float a=sm(gap-.055f,gap,u);
   V normal=unit(V{0,-a,1.f-a});
   float lo=1.03f*d.lo,hi=1.03f*d.hi;
   // 极值决定两端的真实位置；低密度的中段透出零线，振幅越大，切面越亮。
   float w=dx*(.42f+.075f*k);
   float hot=sm(.31f,.58f,d.rms);
   V top=mix(rgb(0x91f7ee),rgb(0xffcf96),hot);
   V base=mix(rgb(0x4674a7),rgb(0x78ddec),k);
   V center=mix(rgb(0x09243c),rgb(0x17546c),k);
   auto crossSection=[&](float amp,float width,V color,float power){
     V p=partial(u,amp);
     Paint ink{color,.47f,.45f,power,Glow};
     return std::pair{body.vert(across(p,-width),normal,ink),body.vert(across(p,width),normal,ink)};
   };
   float mid=mix(lo,hi,.5f);
   auto bottom=crossSection(lo,w*.87f,base,.72f+.42f*k);
   auto tail=crossSection(mix(lo,mid,.16f),w,base*.34f,.38f);
   auto fold=crossSection(mid,w,center,.42f);
   auto neck=crossSection(mix(hi,mid,.127f),w,top*.34f,.61f);
   auto tip=crossSection(hi,w*.89f,top*.70f,.62f+.45f*k);
   auto join=[&](auto a,auto b){body.quad(a.first,a.second,b.second,b.first);};
   // Metal 中材质是 flat 插值，让峰、谷分别作为各自外沿的首顶点。
   join(bottom,tail);join(tail,fold);join(fold,neck);
   body.quad(tip.second,tip.first,neck.first,neck.second);
 }
 // 两条均方根轮廓与七条频带各自成带，亮边、暗边都沿同一条实测曲线取样。
 auto ribbon=[](Geo& g,auto amplitude,int row,int count,float width,V tint,float glow){
   // 在切口补一个节点，禁止跨越切口的三角形将左侧的振幅带进平线。
   int cut=int(ceilf(gap*count));
   for(int i=0;i<=count+1;i++){
     float u=i==cut?gap:float(i-(i>cut))/count;
     float a=sm(gap-.055f,gap,u);
     float v=amplitude(u);
     V n=unit(V{0,-a,1.f-a});
     // 陡坡按曲线斜率补偿线宽，避免近乎竖直的部分缩成断点。
     float slope=(amplitude(sat(u+1.f/count))-amplitude(sat(u-1.f/count)))*count/15.38f;
     float h=width*(.68f+.45f*sm(.13f,.55f,fabsf(v)))*sqrtf(1.f+std::min(4.f,.37f*sq(slope)));
     const auto k=g.vert(partial(u,v-h,row),n,lit(tint*.11f,.23f*glow));
     g.vert(partial(u,v,row),n,lit(tint,glow));
     g.vert(partial(u,v+h,row),n,lit(tint*.28f,.38f*glow));
     if(i){g.quad(k-3,k,k+1,k-2);g.quad(k-2,k+1,k+2,k-1);}
   }
 };
 for(int sign:{-1,1}){
   ribbon(contours,[=](float u){return sign*(env(u,-1)*1.36f+.025f);},
     sign,924,.017f,sign>0?rgb(0xb1fff2):rgb(0x6ddde3),1.18f);
 }
 for(int j=0;j<7;j++){
   Geo shape;
   float sign=(j%2)?-1:1;float spread=.23f+.067f*j;
   constexpr int colors[]={0x62bcec,0x6396ce,0xf77c4e,0x78a7ce,0x68c8dc,0x71a3c3,0x9acdd0};
   auto amplitude=[=](float u){
     return sign*(.048f+env(u,j)*(.65f+spread)+.072f*j);
   };
   ribbon(shape,amplitude,j-3,890,j==2?.016f:.014f,rgb(colors[j]),j==2?.89f:.51f);
   c.make("a01_band"+std::to_string(j),std::move(shape));
 }
 // 直视时折面重叠在原始零线上。转身时，透明片前缘的亮线和下沉的背边
 // 把相同的时间坐标留在原处，供眼睛在两次曝光间追踪。
 auto longitudinal=[](Geo& g,float u,float v,V a,V b,V n,Paint paint){
   auto pos=[](float t,V p){return eyeLine((t-.5f)*7.69f,p.y,p.z);};
   g.plane(pos(u,a),pos(v,a),pos(v,b),pos(u,b),n,paint);
 };
 Paint spine=lit(rgb(0xc6ffef),1.36f);
 longitudinal(carrier,0,1,V{0,-.008f,.005f},V{0,.008f,.005f},Z,spine);
 longitudinal(carrier,0,1,V{0,-.008f,-.009f},V{0,-.008f,.005f},-Y,spine);
 longitudinal(carrier,0,1,V{0,.008f,-.009f},V{0,.008f,.005f},Y,spine);
 longitudinal(coat,gap,1,V{0,-.007f,-.094f},V{0,-.007f,-.009f},-Y,aqua);
 longitudinal(coat,gap,1,V{0,.007f,-.094f},V{0,.007f,-.009f},Y,aqua);
 longitudinal(carrier,gap,1,V{0,-.007f,-.102f},V{0,-.007f,-.094f},-Y,wire);
 longitudinal(carrier,gap,1,V{0,.007f,-.102f},V{0,.007f,-.094f},Y,wire);
 for(auto& point:coat.v)point.m.w=.23f;
 c.make("a01_zero",std::move(carrier));c.make("~a01_carrier",std::move(coat));
 c.make("a01_envelope",std::move(body));c.make("a01_splines",std::move(contours));
 Geo dots;
 for(int i=0;i<160;i++){
  float u=i/159.f,x=(u-.5f)*7.69f;
  for(int sign:{-1,1}){
   float y=sign*1.79f;
   dots.line(V{x,y,0},V{x,y-sign*((i%12)?.021f:.061f),0},.004,.005,lit(rgb(0x608493),.22f));
  }
 }
 c.make("a01_clock",std::move(dots));
 Geo key;key.ball(S(1),lit(W,1),20,12);c.make("a01_dot",std::move(key));
 Geo cursor;cursor.block(O,V{.014f,3.415f,.011f},lit(W,1),.003f);
 for(float s:{-1.f,1.f})cursor.extrude({{-.054f,.077f*s},{.054f,.077f*s},{0,0}},P(0,1.71*s,0),.023f,lit(W,1));
 c.make("a01_cursor",std::move(cursor));
}
inline void dotAt(Cast& c,T t,V col,float brightness){c.show("a01_dot",t,col,brightness);}
inline void render(Cast& c,T t,float progress,float energy,float detail=1,bool ticks=true){
 c.show("a01_zero",t);c.show("~a01_carrier",t);
 c.show("a01_envelope",t,W,.85f+energy*.33f);
 c.show("a01_splines",t,W,1.f+energy*.3f);
 if(ticks)c.show("a01_clock",t);
 for(int j=0;j<7;j++)c.show("a01_band"+std::to_string(j),t,W*mix(.48f,1.f,detail),.3f+detail*.87f+energy*.32f);
 float x=(progress-.5f)*7.69f;
 if(ticks)c.show("a01_cursor",t*P(eyeLine(x,0,.038f)),heat,1.52f);
 for(int k=0;k<12;k++){
  float u=sat(progress-k*.0015f),size=(.046f+.032f*energy)*(1-.071f*k);
  dotAt(c,t*P(signalPoint(u))*S(size),mix(heat,calcium,k==0?.71f:.02f),2.2f);
 }
}
// 共用切割模板。六条内接缝在不同高度转折，左右两片始终读取同一条边。
// 两端仍是原始取景框的落点，深度不同的片也使用同一套成像坐标。
struct Seam{float first,dx,second,dy;};
constexpr Seam seams[8]={
 {.10f,0,.90f,0},{.31f,-.30f,.62f,.66f},{.19f,.54f,.76f,-.34f},{.38f,-.31f,.635f,.59f},
 {.28f,-.55f,.74f,.59f},{.36f,.51f,.68f,.19f},{.235f,-.48f,.75f,-.133f},{.10f,0,.90f,0}};
inline V cutPos(int j,float p){
 constexpr float xs[8]={-4.61,-3.36,-1.81,-.94,.57,1.78,3.14,4.61};
 constexpr float lean[8]={0,.62,.43,-.47,.65,.51,-.55,0};
 auto [a,x,b,y]=seams[j];
 float shift=p<a?x*ramp(0,a,p):p<b?mix(x,y,ramp(a,b,p)):y*ramp(1,b,p);
 return V{xs[j]+lean[j]*(p-.5f)+shift,p*4.59f-2.295f,0};
}
inline float depthOf(int j){constexpr float a[7]={-1.38f,1.06f,-.69f,1.86f,-1.91f,.49f,-.12f};return a[j];}
inline void buildSkyPlates(Cast& c){
 for(int j=0;j<7;j++){
   Geo frame,glint;
   std::array<float,6> cuts{0,seams[j].first,seams[j].second,seams[j+1].first,seams[j+1].second,1};
   std::sort(cuts.begin(),cuts.end());
   auto facePoint=[=](float u,float v,float inset){
     float q=std::clamp(v,inset/4.59f,1.f-inset/4.59f);
     return mix(cutPos(j,q)+X*inset,cutPos(j+1,q)-X*inset,u);
   };
   // 局部 Z 的每一层也绕同一投影中心缩放。贴合深度不会改变云纹坐标。
   auto project=[](V p,float z){return eyeLine(p.x,p.y,z);};
   constexpr float emulsion=.043f;
   const Paint paper{rgb(0x41798b),.225f,.12f,.01f,26};
   const Paint crown{rgb(0xb5eee7),.126f,.13f,0,24};
   const Paint edge{rgb(0x317882),.14f,.21f,.04f,24};
   const Paint seal{rgb(0x143542),.215f,.57f,.016f,Crystal};
   const Paint silver{rgb(0x92d1ce),.138f,.62f,.16f,Crystal};
   const Paint flash{rgb(0xecfcde),.177f,.44f,.47f,Crystal};
   auto film=[&](Geo& g,float z,float margin,Paint m){
     for(int k=0;k<6;k++){
       for(int side=0;side<2;side++){
         V p=facePoint(side,cuts[k],margin);
         g.vert(project(p,z),Z,m,.5f+p.x/9.22f,.5f+p.y/4.59f);
       }
       if(k){unsigned n=g.v.size();g.quad(n-4,n-3,n-1,n-2);}
     }
   };
   // 天空和透明层同在折射通道，背景采样不含影像本身。
   film(glint,0,emulsion,paper);
   c.make("~a02_coatBare"+std::to_string(j),glint);

   // 磨圆的长棱、透明芯层、背面的封片与乳剂边。在斜视中各道截面彼此分开。
   auto rim=[&](Geo& g,float a,float z,float b,float w,Paint mat){
     auto ring=[&](int k,float d,float h){
       k%=12;
       return project(facePoint(k<6?0:1,cuts[k<6?k:11-k],d),h);
     };
     for(int k=0;k<12;k++){
       V p=ring(k,a,z),q=ring(k+1,a,z),r=ring(k+1,b,w),s=ring(k,b,w);
       V normal=unit(cross(q-p,s-p));
       g.plane(p,q,r,s,normal,mat);
     }
   };
   rim(glint,emulsion,.024f,.023f,.024f,crown);
   rim(glint,.023f,.024f,.017f,.024f,seal);
   rim(glint,.017f,.024f,.010f,.022f,flash.light(.94f));
   rim(glint,.010f,.022f,.005f,.016f,edge);
   rim(glint,.005f,.016f,.002f,.007f,edge);
   rim(glint,.002f,.007f,.002f,-.007f,edge);
   rim(glint,.002f,-.007f,.002f,-.012f,silver);
   rim(glint,.002f,-.012f,.002f,-.045f,crown);
   rim(glint,.002f,-.045f,.002f,-.051f,seal);
   rim(glint,.002f,-.051f,.002f,-.055f,edge);
   rim(glint,.002f,-.055f,.005f,-.065f,edge);
   rim(glint,.005f,-.065f,.011f,-.071f,silver);
   rim(glint,.011f,-.071f,.017f,-.073f,crown);
   rim(glint,.017f,-.073f,emulsion,-.073f,edge);
   rim(frame,.040f,0,emulsion,0,silver);
   rim(frame,.034f,0,.040f,0,seal);
   rim(frame,.031f,0,.034f,0,flash);
   rim(frame,.031f,0,.031f,-.013f,seal);
   rim(frame,.031f,-.013f,.040f,-.017f,silver);
   rim(frame,.040f,-.017f,.040f,-.039f,seal);
   rim(frame,.040f,-.039f,.035f,-.041f,flash);
   rim(frame,.035f,-.041f,.035f,-.051f,seal);
   rim(frame,.013f,-.057f,.019f,-.060f,silver);
   rim(frame,.007f,-.025f,.007f,-.030f,silver);
   // 同一份 76 点频带曝光留在每片的下缘。密度由实测峰值控制，余下天空留白。
   for(int i=0;i<76;i++){
     float u=i/75.f,v=value(u).bin[j];
     float width=.30f+.14f*v;
     auto expose=[&](float h,Paint ink){
       auto pos=[&](float s){
         return project(facePoint(.012f+.976f*(i+width*s)/75.f,(.049f+h)/4.59f,emulsion),.003f);
       };
       return std::pair{frame.vert(pos(-1),Z,ink),frame.vert(pos(1),Z,ink)};
     };
     auto a=expose(0,seal);
     auto b=expose(.015f+.172f*v,silver.shade(.63f));
     auto d=expose(.022f+.172f*v,flash.light(.18f+.54f*v));
     frame.quad(a.first,a.second,b.second,b.first);
     frame.quad(d.second,d.first,b.first,b.second);
   }
   for(auto& point:glint.v)if(point.c.w==24)point.m.w=.38f;
   c.make("a02_sky"+std::to_string(j),std::move(frame));
   c.make("~a02_coat"+std::to_string(j),std::move(glint));
 }
}
inline T placement(int j,float mis,float lift){
 float z=depthOf(j);
 float d=(j-3)/3.f;
 return P(1.14f*d*lift,(j%2?1.f:-1.f)*mis*(.38f+.79f*rnd(733+j)),z-1.93f*lift*rnd(j+13))*
 S(1-z/8)*RY(mis*.12f*(j-3))*RX(mis*.4f*cosf(j*2));
}
// 片面原点落在可竖排的安全区中心，局部高度为 1，宽度至少 .15。
// 两侧长片留出更多净空，尤其是右外片；字随同一张感光片发生视差。
inline T inscription(int piece,float mis,float lift){
 constexpr std::array<V,7> area{{
   {-4.194f,0,3.75f},{-2.302f,-.43f,2.75f},{-1.381f,.72f,2.32f},
   {-.074f,.72f,2.32f},{1.680f,.43f,2.75f},{2.548f,.43f,2.75f},{4.133f,0,3.75f}}};
 V region=area.at(piece);
 constexpr float z=.032f;
 return placement(piece,mis,lift)*P(eyeLine(region.x,region.y,z))*S(region.z*(1.f-z/8.f));
}
inline void skyPlates(Cast& c,T root,float mis,float lift,bool engraved=true){
 for(int j=0;j<7;j++){
   T t=root*placement(j,mis,lift);
   c.show("a02_sky"+std::to_string(j),t);
   c.show((engraved?"~a02_coat":"~a02_coatBare")+std::to_string(j),t);
 }
}
inline void build(Cast& c){read();buildTrace(c);buildSkyPlates(c);}
}
