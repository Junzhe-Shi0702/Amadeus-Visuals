#pragma once
#include "letterpress.hpp"
#include "../../source/lab.hpp"

// 41  两份录像。左盘已经存好，右卡由同一机架送入读头。
// 铜线终止于桌面的两只线圈。翻盖机只收到寄往 2010 的一份。
namespace duet {
namespace prop {
using namespace lab::work;
const Paint gun{rgb(0x27333c),.31f,.63f,0,Alloy},
 iceSteel{rgb(0x789ca0),.274f,.71f,0,Alloy},
 nick{rgb(0xcac7ba),.24f,.84f,0,Alloy},
 enamel{rgb(0x365258),.43f,.30f,0,Shell},
 pad{rgb(0x0b1417),.69f,.06f,0,Fabric},
 plum{rgb(0x2b2022),.29f,.29f,0,Shell},
 cherry{rgb(0x982e1e),.25f,.44f,0,Shell},
 gold{rgb(0xcb842f),.25f,.79f,0,Alloy},
 ferrite{rgb(0x3a201c),.33f,.29f},
 redwire{rgb(0xb33b23),.32f,.55f,0,Alloy},
 ivory{rgb(0xe8d6af),.66f,.01f,.047f,Plain},
 linen{rgb(0xf4e6cc),.678f,.013f,.039f,Plain},
 bezel{rgb(0x061115),.26f,.154f},
 lcdblue{rgb(0x10242c),.54f,.034f,.32f},
 glassline{rgb(0x365456),.45f,.1f,.287f};
const V mint=rgb(0x84fff1), fire=rgb(0xff5621), light=rgb(0xffaa52);
inline void shape(Geo& g,T t,float w,float h,float z,Paint p,float r=.047f,float b=.014f,float lip=0.f){
 housing(g,t,V{w,h,z},r,b,p,lip,5);
}
inline void ink(Cast& c,T t,const char32_t* s,float width,float h,int mode,float gain=1){
 letter::put(c,t*S(width),s,mode,h/width,1,gain);
}
inline float snap(float x,float start,float end,float bounce=.038f){
 float a=x-end;
 return inout(ramp(start,end,x))+(a>0?bounce*expf(-17*a)*sinf(a*45.f):0.f);
}
constexpr float col=1.773f;
inline T place(int i,float t){
 float r=i?snap(t,206.088f,206.784f,.021f):snap(t,204.599f,205.414f,.019f);
 return P(i?col:-col,i?.459f-1.955f*r:2.658f*r,i?.136f:.006f);
}
inline T tag(int i){return P(.002f,-.465f,i?.278f:.355f)*RZ(i?-.017f:.009f);}
inline void labels(Cast& c){
 for(int i=0;i<2;i++){
  Geo g;
  shape(g,P(0,0,-.038f),2.412f,1.240f,.091f,i?graphite:alu,.062f);
  shape(g,P(0,0,.015f),2.359f,1.211f,.019f,i?linen:ivory,.05f,.004f);
  Paint code=i?cherry:enamel;
  print(g,P(-1.103f,0,.026f),.065f,1.163f,code);
  print(g,P(-.699f,.432f,.026f),.607f,.17f,code);
  for(float y:{-.274f,.282f})print(g,P(.026f,y,.026f),2.048f,.013f,code);
  for(int k=0;k<43;k++){
   float x=-.994f+k*.026f;
   print(g,P(x,-.412f,.026f),.003f+.016f*rnd(302+k+i*133),.184f-.039f*(k%6>2),graphite);
  }
  for(int k=0;k<83;k++){
   float y=(k%2?1:-1)*(.564f+.039f*rnd(k+141));
   print(g,P(2.17f*(rnd(k+59)-.5f),y,.0264f)*RZ(.11f*rnd(k+472)),.068f*rnd(k+119),.005f,
         k%5?ivory.shade(.74f):ivory.shade(.46f));
  }
  for(float sg:{-1.f,1.f}){
   T edge=P(sg*1.202f,.018f,.003f);
   shape(g,edge,.107f,.414f,.066f,nick,.033f);
   screw(g,edge*P(0,0,.034f),.034f,sg);
  }
  c.make(i?"d41_second":"d41_first",std::move(g));
 }
}
inline void writing(Cast& c,int i,T f){
 c.show(i?"d41_second":"d41_first",f);
 T q=f*P(0,0,.03f);
 ink(c,q*P(-.699f,.432f,0),i?U"REC 02":U"REC 01",.569f,.138f,letter::Milk,1.28f);
 ink(c,q*P(.699f,.439f,0),U"2025",.59f,.147f,letter::Paper);
 ink(c,q*P(-.502f,.002f,0),i?U"2010":U"2011",.984f,.397f,letter::Paper);
 ink(c,q*P(.581f,.004f,0),i?U"自分へ":U"鈴羽へ",1.062f,.348f,letter::Paper);
 ink(c,q*P(.696f,-.417f,0),i?U"送信":U"保存済み",.804f,.162f,i?letter::Oxide:letter::Paper);
}
inline void bay(Cast& c){
 Geo g,latch,wheel,fuse;
 g.block({0,.14f,-.796f},{8.079f,10.17f,.552f},gun,.113f);
 shape(g,P(0,.14f,-.476f),7.901f,10.056f,.11f,enamel,.133f,.033f,.126f);
 for(int i=0;i<2;i++){
  float x=i?col:-col;
  T origin=P(x,0,0);
  shape(g,origin*P(0,.06f,-.471f),3.305f,9.53f,.115f,pad,.183f);
  for(int k=0;k<15;k++)g.box(origin*P((k-7)*.19f,0,-.41f),{.043f,9.16f,.022f},gun,.008f);
  for(float d:{-1.f,1.f}){
   T f=origin*P(d*1.595f,.12f,0);
   g.box(f*P(0,0,-.211f),{.191f,9.178f,.554f},gun,.026f);
   g.box(f*P(d*.072f,0,.029f),{.039f,9.22f,.142f},nick,.009f);
   for(int j=0;j<13;j++){
    float y=(j-6)*.725f;
    T p=f*P(0,y,.09f);
    g.box(p,{.157f,.286f,.125f},iceSteel,.023f);screw(g,p*P(0,0,.064f),.056f,.6f*j+d);
    if((j%3)==1){
     T f1=p*P(-d*.114f,.0f,.389f);
     g.box(f1,{.364f,.174f,.082f},gun,.017f);
     g.box(f1*P(d*.111f,0,-.183f),{.133f,.175f,.378f},iceSteel,.027f);
     g.box(f1*P(-d*.108f,0,-.047f),{.122f,.135f,.078f},rubber,.021f);
    }
   }
   for(int j=0;j<68;j++){
    float y=-4.3f+.132f*j;
    print(g,f*P(-d*.031f,y,.068f),j%5?.046f:.112f,.011f,j%5?chrome:copper);
   }
  }
 }
 // 左槽入口让出整块硬盘和标签的厚度。
 shape(g,P(-col,3.751f,.546f),3.448f,2.701f,.172f,enamel,.071f);
 shape(g,P(-col,2.394f,.534f),3.332f,.187f,.156f,nick,.033f);
 for(int k=0;k<22;k++)shape(g,P(-col+(k-10.5f)*.139f,3.643f,.642f),.064f,1.537f,.043f,pad,.029f,.004f);
 for(float sg:{-1.f,1.f})screw(g,P(-col+sg*1.443f,2.738f,.643f),.075f,1.27f*sg);
 // 右卡触点和压片。斜面引导插入，镀金弹片在板卡边沿合拢。
 T dock=P(col,-3.373f,0.f);
 shape(g,dock*P(0,-.551f,-.278f),3.023f,1.947f,.33f,gun,.074f);
 shape(g,dock*P(0,-.816f,.006f),2.69f,1.278f,.237f,board,.06f);
 for(int j=0;j<29;j++){
  float x=-1.002f+.072f*j+(j>20?.063f:0);
  T a=dock*P(x,0,.0f);
  g.box(a*P(0,-.322f,.17f),{.054f,.258f,.138f},ferrite,.011f);
  g.wire({a.pt({0,-.214f,.221f}),a.pt({0,-.361f,.149f}),a.pt({0,-.641f,.144f}),
          a.pt({x*.26f,-.864f,.144f}),a.pt({x*.26f,-.976f,.144f})},.008f,gold,6);
  latch.box(P(x,.126f,-.113f),{.046f,.421f,.058f},gold,.011f);
  latch.rod({x,.24f,-.101f},{x,.284f,-.1455f},.021f,nick,8);
 }
 latch.block({0,.031f,0},{2.433f,.231f,.179f},graphite,.029f);
 latch.block({0,.055f,.092f},{2.208f,.104f,.036f},nick,.012f);
 for(float d:{-1.f,1.f}){
  latch.box(P(1.237f*d,.019f,.0f),{.214f,.284f,.295f},cherry,.034f);
  latch.rod({d*1.217f,0,0},{d*1.515f,0,0},.096f,alu,19);
  shape(g,dock*P(1.398f*d,-.446f,.267f),.292f,.504f,.534f,iceSteel,.066f);
  screw(g,dock*P(1.396f*d,-.556f,.539f),.089f,d);
  shape(g,dock*P(1.398f*d,-.222f,.52f),.336f,.154f,.111f,nick,.026f);
 }
 for(int i=0;i<6;i++)components(g,dock*P((i-2.5f)*.513f,-1.185f,.15f)*S(.456f));
 for(int i=0;i<2;i++){
  float x=3.707f*(i?1:-1);
  g.rod({x,-4.692f,-.14f},{x,4.862f,-.14f},.12f,nick,21);
  for(int k=-14;k<=14;k++)g.ring(P(x,k*.293f,-.142f)*RX(piF*.5f),.1f,.161f,.047f,gold,14,.009f);
 }
 for(float x:{-3.719f,0.f,3.719f})for(float y:{-4.65f,4.816f}){
  g.block({x,y,-.114f},{.516f,.499f,.802f},iceSteel,.072f);
  screw(g,P(x,y,.292f),.152f,x-y);
 }
 for(int k=0;k<4;k++)for(float s:{-1.f,1.f}){
  float x=s*3.734f,y=1.676f*(k-1.5f);
  g.block({x,y,.02f},{.42f,.715f,.577f},gun,.041f);
 }
 // 针轮从下方的轴肩延伸到长边，给进给方向一个可见的反转。
 disc(wheel,{},.326f,.094f,gun,36);
 wheel.ring({},.164f,.256f,.116f,nick,32,.012f);
 for(int j=0;j<21;j++){
  wheel.box(RZ(tau*j/21.f)*P(.325f,0,.0f),{.067f,.051f,.103f},gold,.009f);
  if(j%3==0)disc(wheel,RZ(tau*j/21.f)*P(.216f,0,.059f),.036f,.014f,pad,11);
 }
 screw(wheel,P(0,0,.061f),.096f,.33f);
 disc(fuse,{},.065f,.028f,lit(W,1.f),20);
 // 双列信号灯的塑料槽及金属灯座。
 for(int i=0;i<2;i++){
  float x=i?col:-col,y=i?-4.672f:2.709f,z=i?.286f:.676f;
  shape(g,P(x,y,z-(i?.096f:.027f)),.908f,.239f,i?.17f:.057f,gun,.083f);
  for(int j=0;j<4;j++)g.ring(P(x+.184f*(j-1.5f),y,z),.052f,.079f,.05f,nick,21,.008f);
 }
 c.make("d41_bay",std::move(g));c.make("d41_latch",std::move(latch));
 c.make("d41_wheel",std::move(wheel));c.make("d41_lamp",std::move(fuse));
}
constexpr float mx=8.65f,my=-4.156f,faceY=2.163f;
inline T phone(){return P(mx,my,-.305f)*RZ(.084f);}
inline float angle(float t){
 float q=sm(207.515f,207.679f,t)*.097f+.903f*snap(t,207.705f,208.307f,.057f);
 return mix(piF,.307f,q);
}
inline T lid(float t){return phone()*RX(angle(t));}
inline T screen(float t){return lid(t)*P(0,faceY,-.044f);}
inline void plastics(Cast& c){
 Geo deck,cover,ok,key;
 // 转轴在两片壳的唇缘之上。关合时键面距玻璃仍有余量。
 T base=P(0,-faceY,-.236f);
 for(float side:{-1.f,1.f})for(float end:{-1.f,1.f})
  shape(deck,base*P(.875f*side,1.719f*end,-.151f),.31f,.182f,.054f,rubber,.058f,.013f);
 shape(deck,base,2.41f,3.99f,.274f,plum,.23f,.062f);
 shape(deck,base*P(0,0,.017f),2.435f,3.963f,.069f,nick,.215f,.013f);
 shape(deck,base*P(0,0,.069f),2.413f,3.935f,.068f,cherry,.22f,.012f);
 shape(deck,base*P(0,0,.125f),2.363f,3.923f,.061f,bezel,.189f);
 shape(deck,base*P(0,.022f,.158f),2.147f,3.533f,.018f,gun,.116f,.004f);
 T dial=P(0,-.899f,-.069f);
 disc(deck,dial,.554f,.021f,rubber,64);
 deck.ring(dial,.315f,.505f,.096f,nick,64,.018f);
 deck.ring(dial*P(0,0,.049f),.402f,.419f,.003f,gun,64);
 deck.ring(dial*P(0,0,.046f),.316f,.331f,.004f,copper,64);
 for(int k=0;k<4;k++){
  T tip=dial*RZ(k*piF*.5f)*P(0,.436f,.05f);
  deck.facet(tip.pt({-.051f,-.029f,0}),tip.pt({.051f,-.029f,0}),tip.pt({0,.026f,0}),graphite);
 }
 disc(ok,{},.286f,.076f,plum,44);
 ok.ring(P(0,0,.037f),.228f,.253f,.014f,chrome,52);
 for(float s:{-1.f,1.f}){
  for(int j=0;j<3;j++){
   T b=P(.805f*s,-.508f-.371f*j,-.047f);
   shape(deck,b,.464f,.289f,.059f,j==2?(s<0?enamel:cherry):graphite,.08f,.014f);
   if(j==2){
    deck.torus(b*P(0,-.039f,.032f)*RZ(s>0?0:.534f),.114f,.021f,absWhite,16,6,.565f,2.012f);
   }else if(j){
    for(int i=0;i<3;i++)print(deck,b*P(0,(i-1)*.047f,.033f),.139f,.014f,absWhite);
   }else shape(deck,b*P(0,0,.033f),.19f,.099f,.008f,absWhite,.011f,.002f,.018f);
  }
  for(int j=0;j<2;j++)shape(deck,P(1.208f*s,-.894f-.553f*j,-.231f),.057f,.382f,.12f,gun,.026f,.009f);
  shape(deck,P(.776f*s,-3.889f,-.09f),.143f,.051f,.045f,rubber,.023f,.009f);
 }
 shape(key,{},.671f,.438f,.074f,graphite,.062f);
 shape(key,P(0,0,.038f),.583f,.373f,.011f,gun,.043f,.004f);
 print(key,P(0,-.158f,.045f),.453f,.008f,iceSteel);
 for(int j=-3;j<=3;j++)disc(deck,P(j*.05f,-3.938f,-.078f),.015f,.009f,pad,8);
 T top=P(0,faceY,-.186f);
 shape(cover,top,2.402f,3.978f,.216f,plum,.229f,.054f);
 shape(cover,top*P(0,0,.022f),2.42f,3.959f,.061f,nick,.212f,.015f);
 shape(cover,top*P(0,0,.072f),2.396f,3.934f,.058f,cherry,.21f,.012f);
 shape(cover,top*P(0,0,.103f),2.346f,3.914f,.064f,bezel,.195f,.012f);
 shape(cover,top*P(0,0,.134f),2.107f,3.237f,.009f,nick,.058f,.002f,.029f);
 shape(cover,top*P(0,0,.135f),2.037f,3.159f,.010f,lcdblue,.023f,.003f);
 shape(cover,top*P(0,1.787f,.134f),.546f,.084f,.016f,gun,.036f,.004f);
 for(int i=-6;i<=6;i++)disc(cover,top*P(.036f*i,1.788f,.141f),.011f,.006f,black,8);
 for(float s:{-1.f,1.f})for(float d:{-1.f,1.f}){
  disc(cover,top*P(.974f*s,d*1.739f,.134f),.049f,.026f,graphite,12);
  screw(cover,top*P(.974f*s,d*1.739f,.147f),.032f,s+d);
 }
 for(int j=0;j<4;j++)print(cover,top*P((j-1.5f)*.095f,-1.758f,.14f),.071f,.019f,iceSteel);
 shape(cover,top*P(0,.32f,-.117f),2.08f,1.195f,.059f,gun,.166f,.02f);
 shape(cover,top*P(0,.336f,-.142f),2.031f,1.109f,.029f,plum,.143f,.007f);
 for(int j=0;j<3;j++){
  T bf=top*P(-.628f+.228f*j,.585f,-.161f);
  disc(cover,bf,.073f,.039f,iceSteel,20);
  disc(cover,bf*P(0,0,-.021f),.048f,.015f,bezel,20);
 }
 disc(cover,top*P(.555f,.302f,-.163f),.337f,.043f,nick,42);
 disc(cover,top*P(.555f,.302f,-.19f),.281f,.039f,bezel,42);
 disc(cover,top*P(.555f,.302f,-.214f),.171f,.017f,gem(rgb(0x345976),.03f),32);
 // 一根轴芯，中间轴套随屏翻开，外侧双耳固定在键盘上。
 deck.rod({-1.164f,0,0},{1.164f,0,0},.098f,nick,28);
 cover.rod({-.822f,0,0},{.822f,0,0},.146f,gun,32);
 cover.block({0,.172f,-.114f},{1.608f,.221f,.161f},plum,.035f);
 for(float s:{-1.f,1.f}){
  deck.rod({.843f*s,0,0},{1.159f*s,0,0},.165f,nick,28);
  deck.block({s*.977f,-.178f,-.117f},{.273f,.248f,.218f},cherry,.05f);
  for(int j=0;j<3;j++)deck.ring(P(s*(.891f+.107f*j),0,0)*RY(piF*.5f),.144f,.17f,.019f,gun,28);
  disc(deck,P(1.167f*s,0,0)*RY(s*piF*.5f),.124f,.02f,gun,24);
 }
 for(int j=0;j<56;j++){
  float x=(j%2?1:-1)*(1.094f+.043f*rnd(j+395));
  scuff(cover,top*P(x,2.96f*(rnd(300+j)-.5f),.137f)*RZ(.215f*rnd(j+70)),.004f,.148f*rnd(j+270),gun);
 }
 c.make("d41_keys",std::move(deck));c.make("d41_upper",std::move(cover));
 c.make("d41_digit",std::move(key));c.make("d41_confirm",std::move(ok));
}
constexpr float lineW=1.812f, lineH=.268f;
inline void display(Cast& c){
 Geo tray,env,noise,player,trace,cursor;
 for(float y:{1.241f,-1.227f})print(tray,P(0,y,.0005f),1.942f,.011f,lit(rgb(0x527782),.22f));
 for(int i=0;i<4;i++){
  print(tray,P(-.889f+i*.057f,1.376f+i*.019f,.0007f),.041f,.043f+.038f*i,lit(mint,.621f));
  print(tray,P(.751f+i*.046f,1.42f,.0007f),.026f,.097f,lit(mint,.72f));
 }
 shape(tray,P(.821f,1.42f,.001f),.248f,.154f,.002f,lit(mint,.78f),.018f,.0004f,.012f);
 print(tray,P(.96f,1.42f,.0007f),.018f,.061f,lit(mint,.67f));
 print(tray,P(0,-1.392f,.0006f),.638f,.272f,lit(rgb(0x19647b),.465f));
 for(float d:{-1.f,1.f})print(tray,P(d*.366f,-1.394f,.0007f),.009f,.215f,glassline);
 // 封面信封轮廓以两侧折角压出深浅，亮色仅标记未读状态。
 V a={-.446f,.047f,.002f},b={.446f,.047f,.002f},f={.446f,.614f,.002f},e={-.446f,.614f,.002f},m={0,.261f,.002f};
 env.facet(a,b,m,lit(rgb(0xefaa50),.86f));
 env.facet(b,f,m,lit(rgb(0xb56634),.66f));env.facet(e,a,m,lit(rgb(0xc57537),.764f));
 env.facet(m,f,e,lit(rgb(0xffdb82),.898f));
 for(V v:{a,b,e,f})env.rod(m+Z*.001f,v+Z*.001f,.009f,ferrite,5);
 // 片尾的信封是一张带衬里的折纸。信封盖以纸口上缘为转轴，两面布料颜色不同。
 Geo pocket,fold;
 pocket.facet(a,b,m,lit(rgb(0xefaa50),.86f));
 pocket.facet(b,f,m,lit(rgb(0xb56634),.66f));pocket.facet(e,a,m,lit(rgb(0xc57537),.764f));
 V deep=-Z*.00142f;
 pocket.facet(m+deep,f+deep,e+deep,lit(rgb(0x713c27),.523f));
 for(V v:{a,b,e,f})pocket.rod(m+Z*.001f,v+Z*.001f,.009f,ferrite,5);
 fold.facet(m,f,e,lit(rgb(0xffdb82),.898f));
 fold.facet(m+deep,e+deep,f+deep,lit(rgb(0xf5b85b),.752f));
 for(V v:{e,f})fold.rod(m+Z*.001f,v+Z*.001f,.0085f,ferrite,5);
 c.make("d41_pocket",std::move(pocket));c.make("d41_fold",std::move(fold));
 for(int j=0;j<49;j++){
  float u=0,y=(j-24)*.0198f;
  while(u<1.81f){
   float l=std::min(1.81f-u,.018f+.091f*rnd(191+int(u*2048)+j*291));
   float k=rnd(7+int(2383*u)+j*271);
   print(noise,P((u+l*.5f)-.905f,y,.001f),l+.0004f,.019f,lit(rgb(0x8daad1)*(.066f+.744f*k),.615f));
   u+=l;
  }
 }
 print(player,P(0,-.629f,.002f),lineW,.016f,glassline);
 player.facet({-.855f,-.952f,.003f},{-.855f,-.77f,.003f},{-.706f,-.861f,.003f},lit(mint,.835f));
 // 4096 个真实峰谷沿用原曲切片。到 .439 后投影为零，以同一点衔接下一镜。
 for(int k=0;k<4096;k++){
  float u=k/4095.f;
  auto b=waveform::data[k];float gain=1-sm(waveform::gap-.055f,waveform::gap,u);
  float lo=b.lo*gain*lineH,hi=b.hi*gain*lineH;
  if(hi-lo<.0002f)continue;
  print(trace,P(lineW*(u-.5f),.5f*(hi+lo),.0026f),lineW/4095*1.042f,hi-lo,lit(rgb(0x6fc3ce),.74f));
 }
 for(int j=0;j<2;j++){
  vector<V> line;
  for(int k=0;k<=840;k++){
   float u=k/840.f,v=waveform::env(u,-1)*lineH*(1-sm(waveform::gap-.055f,waveform::gap,u));
   line.push_back(V{lineW*(u-.5f),(j?-v:v)*1.274f,.0034f});
  }
  trace.wire(line,.00158f,j?lit(rgb(0x8bcbdc),.821f):lit(rgb(0xd1fff8),1.041f),5);
 }
 print(trace,P(0,0,.0041f),lineW,.0047f,lit(rgb(0xb3ffff),1.07f));
 print(cursor,{},.0068f,.962f,lit(fire,1.54f));
 for(float s:{-1.f,1.f})cursor.facet({-.034f,s*.493f,0},{.034f,s*.493f,0},{0,s*.441f,0},lit(fire,1.563f));
 c.make("d41_lcd",std::move(tray));c.make("d41_env",std::move(env));
 c.make("d41_static",std::move(noise));c.make("d41_play",std::move(player));c.make("d41_trace",std::move(trace));c.make("d41_cursor",std::move(cursor));
}
inline V path(float u){
 return V{2.145f+3.837f*u,-4.303f-.464f*sinf(4.18f*u)-.714f*sm(.23f,.864f,u),.172f+.641f*sm(.068f,.436f,u)-1.11f*sm(.376f,.923f,u)};
}
inline void room(Cast& c){
 Geo g,ribbon,spark;
 g.block({1.3f,-2.9f,-1.315f},{31.f,25.f,.461f},pad,.1f);
 for(int j=0;j<12;j++){
  T f=P(9.382f,(j-7)*1.766f,-.919f);
  g.box(f,{9.851f,1.756f,.399f},pigment::wood.shade(.657f+.214f*rnd(267+j)),.016f);
  for(int k=0;k<25;k++){
   float y=1.692f*(rnd(j*91+14*k)-.5f),x=8.081f*(rnd(131*j+9*k)-.5f);
   print(g,f*P(x,y,.2002f)*RZ(.04f*rnd(12*j+111*k)-.02f),.012f+1.68f*rnd(813*k+j),.003f+.005f*rnd(811*k+j),pigment::wood.shade(.39f+1.1f*rnd(53*j+7*k)));
  }
 }
 // 传输线跨过两块桌面的接缝，走到发射线圈停止。
 T jack=P(2.038f,-4.303f,.211f);
 shape(g,jack,.251f,.598f,.179f,graphite,.036f);
 shape(g,jack*P(0,0,.078f),.173f,.573f,.096f,nick,.039f);
 for(float s:{-1.f,1.f})screw(g,jack*P(0,.239f*s,.132f),.035f,s);
 for(int k=-2;k<=2;k++){
  g.rod({2.141f,-4.303f+k*.089f,.173f},{2.223f,-4.358f+k*.089f,.183f},.047f,iceSteel,12);
  auto lane=[=](float t){return path(t)+Y*(k*.089f);};
  g.curve(lane,.043f,k%2?gun:k?redwire:gold,86,8);
 }
 for(int j=0;j<11;j++){
  float u=(j+1)/12.f;
  T clamp=P(path(u))*face(path(u+.001f)-path(u-.001f));
  if(j%3==1){
   shape(g,clamp,.137f,.582f,.091f,nick,.062f,.016f,.027f);
   g.box(clamp*P(-.067f,0,0),{.016f,.337f,.12f},gun,.006f);
  }
 }
 for(int i=0;i<2;i++){
  T f=P(6.047f,-4.534f-i*1.297f,-.421f);
  if(!i){
   shape(g,f*P(-.111f,-.083f,.14f),.183f,.519f,.098f,gun,.032f);
   for(int j=-2;j<=2;j++)g.ring(f*P(-.074f,-.083f+j*.087f,.188f),.025f,.043f,.02f,gold,16,.003f);
  }
  shape(g,f*P(0,0,-.191f),1.391f,1.331f,.154f,gun,.213f);
  disc(g,f,.551f,.237f,ferrite,40);
  g.ring(f*P(0,0,.105f),.457f,.581f,.046f,gold,40,.009f);
  for(int j=0;j<8;j++)g.torus(f*P(0,0,.142f),.176f+.044f*j,.021f,i?redwire:gold,40,7);
  screw(g,f*P(0,0,.134f),.131f,.61f*i);
  for(float d:{-1.f,1.f})screw(g,f*P(.547f*d,.521f*d,-.106f),.077f,d);
 }
 spark.ball(S(1),lit(W,1.f),14,10);
 ribbon.block({.5f,0,0},{1.f,1.f,1.f},lit(W,1.f));
 // 2010 的桌上留下折痕、稿纸边、装订孔和一组松散的实验零件。
 for(int i=0;i<4;i++){
  T sheet=P(12.347f,-2.652f,-.713f+.011f*i)*RZ(-.188f+.064f*i);
  g.box(sheet,{4.403f,6.68f,.009f},ivory.shade(.616f+.048f*i),.002f);
  if(i!=3)continue;
  for(int j=-10;j<=10;j++){
   print(g,sheet*P(0,j*.295f,.0058f),3.701f,.008f,iceSteel);
   if(j%2==0)disc(g,sheet*P(-2.041f,j*.295f,.006f),.043f,.003f,ferrite,12);
  }
  for(int j=0;j<8;j++){
   T a=sheet*P(.022f,-1.081f+.291f*j,.006f);
   g.curve([=](float v){return a.pt({-1.584f+2.738f*v,.074f*sinf(v*27.f+j*1.34f),0});},.003f,graphite,50,5);
  }
 }
 T pen=P(11.236f,-3.561f,-.531f)*RZ(-.345f)*RX(-piF*.5f);
 g.lathe(pen,{{.003f,-2.92f},{.041f,-2.673f},{.119f,-2.28f},{.124f,-1.9f},{.126f,1.818f},{.107f,1.91f}},cherry,17);
 for(int k=0;k<14;k++)g.ring(pen*P(0,0,-2.23f+k*.055f),.111f,.131f,.018f,nick,17);
 for(int k=0;k<8;k++){
  float z=-.697f;
  T a=P(5.46f+1.249f*rnd(179*k),-1.063f-1.904f*rnd(107*k),z)*RZ(.328f*k);
  g.ring(a,.056f,.103f,.031f,k%2?nick:gold,12,.006f);
 }
 c.make("d41_room",std::move(g));c.make("d41_spark",std::move(spark));c.make("d41_line",std::move(ribbon));
}
inline float cursorX(float t){return lineW*(mix(.022f,waveform::gap,sm(209.706f,211.327f,t))-.5f);}
inline void machine(Cast& c,float t,Music m){
 c.show("d41_room");c.show("d41_bay");
 float lever=std::min(1.f,snap(t,206.658f,206.786f,.075f));
 c.show("d41_latch",P(col,-3.562f,.503f)*RX((1-lever)*1.127f));
 for(int i=0;i<2;i++){
  T f=place(i,t);
  c.show(i?"lab8_card":"lab8_disk",f);
  writing(c,i,f*tag(i));
  float status=i?sm(206.747f,206.817f,t):1.f;
  c.show("lab8_status",f*(i?P(.936f,-1.189f,.203f):P(.312f,-1.31f,.248f)),W*(.071f+.92f*status),status);
  for(int j=0;j<4;j++){
   float active=i?sm(206.7f+.067f*j,206.83f+.067f*j,t):1;
   c.show("d41_lamp",P(i?col:-col,i?-4.672f:2.709f,i?.308f:.694f)*P(.184f*(j-1.5f),0,0),mint*(.05f+active),1.183f);
   float d=i?1:-1;
   c.show("d41_wheel",P(d*3.737f,1.676f*(j-1.5f),.368f)*RZ(.325f*j+d*f.p.y/.345f));
  }
 }
 float u=sm(206.804f,207.717f,t);
 if(t>=206.786f&&t<207.946f){
  for(int j=0;j<37;j++){
   float x=u-j*.005f;if(x<0)break;
   float k=(1-j/37.f)*(1-sm(207.731f,207.93f,t));
   c.show("d41_spark",P(path(x)+Z*.045f)*S(.021f+.049f*k),mix(fire,light,k)*k,2.18f+.65f*m.attack);
  }
 }
 for(int i=0;i<2;i++){
  float p=sm(207.425f+i*.107f,207.684f+i*.107f,t)*(1-sm(207.914f,208.277f,t));
  for(int j=0;j<19;j++){
   float k=p*sm(.045f,.381f,frac((t-207.545f)*2.20f-j/19.f));
   c.show("d41_spark",P(6.047f,-4.534f-i*1.297f,-.253f)*RZ(j*tau/19.f)*P(.475f,0,0)*S(.028f),fire*k,1.707f);
  }
 }
}
inline void receive(Cast& c,float t,bool withVideo=false){
 T a=phone(),l=lid(t),f=screen(t);
 c.show("d41_keys",a);c.show("d41_upper",l);
 const char32_t* num[]={U"1",U"2",U"3",U"4",U"5",U"6",U"7",U"8",U"9",U"*",U"0",U"#"};
 const char32_t* micro[]={U".",U"ABC",U"DEF",U"GHI",U"JKL",U"MNO",U"PQRS",U"TUV",U"WXYZ",U"",U"+",U""};
 float power=sm(207.74f,208.148f,t);
 for(int j=0;j<12;j++){
  T key=a*P((j%3-1)*.711f,-1.851f-(j/3)*.526f,-.048f);
  c.show("d41_digit",key);
  ink(c,key*P(-.161f,0,.047f),num[j],.256f,.21f,letter::Etch,.445f+.632f*power);
  ink(c,key*P(.116f,-.024f,.047f),micro[j],.291f,.079f,letter::Milk,.549f+.417f*power);
 }
 float press=sm(209.107f,209.225f,t)*(1-sm(209.226f,209.346f,t));
 T button=a*P(0,-.899f,-.046f-.026f*press);
 c.show("d41_confirm",button);
 ink(c,button*P(0,0,.043f),U"OK",.335f,.173f,letter::Etch,.73f+.477f*power);
 if(t<208.056f){
  float led=art::pulse(t,207.474f,208.055f,.082f);
  c.show("d41_lamp",l*P(-.628f,faceY+.585f,-.391f)*RY(piF),fire*(.028f+led),1.491f);
 }
 if(power<=.001f)return;
 c.show("d41_lcd",f,W*power,.926f);
 bool noise=t>=209.224f&&t<209.663f;
 bool run=t>=209.663f;
 float lit1=.914f*power;
 ink(c,f*P(0,1.406f,.002f),run?U"2010/08/21":U"2010/07/28",1.186f,.187f,letter::Frost,lit1);
 if(!withVideo||!(noise||run))ink(c,f*P(0,1.029f,.002f),noise||run?U"動画":U"受信箱",1.47f,.274f,letter::Tube,lit1);
 ink(c,f*P(.677f,-1.387f,.002f),U"戻る",.516f,.162f,letter::Frost,lit1);
 ink(c,f*P(-.684f,-1.387f,.002f),U"保存",.516f,.162f,letter::Frost,lit1);
 ink(c,f*P(0,-1.387f,.002f),run?U"停止":noise?U"再生":U"開く",.558f,.192f,letter::Frost,lit1);
 if(noise||run)ink(c,f*P(0,withVideo?-.431f:.728f,.002f),U"07/28 受信",1.321f,.162f,letter::Frost,.691f);
 if(!noise&&!run){
  c.show("d41_env",f,W*power,1.05f);
  ink(c,f*P(0,-.265f,.004f),U"未読",1.25f,.372f,letter::Amber,lit1);
  ink(c,f*P(0,-.786f,.004f),U"映像を開く",1.699f,.241f,letter::Frost,lit1);
 }else if(noise){
  int n=int(t*40.f);c.show("d41_static",f*(withVideo?P(0,.783f,0)*S(.849f,.889f,1.f):T{})*S(n%2?-1.f:1.f,n%3?-1.f:1.f,1.f),W*(.778f+.24f*rnd(n)),.673f);
  ink(c,f*P(0,-.792f,.002f),U"00:00",.81f,.177f,letter::Frost,.659f);
 }else{
  c.show("d41_play",f);c.show("d41_trace",f);
  float x=cursorX(t);
  c.show("d41_line",f*P(-lineW*.5f,-.629f,.002f)*S(x+lineW*.5f,.016f,.001f),mint,.829f);
  c.show("d41_cursor",f*P(x,0,.006f)*S(1,withVideo?.669f:1.f,1));
  ink(c,f*P(-.408f,-.868f,.003f),U"再生",.541f,.209f,letter::Tube,1.f);
  ink(c,f*P(.549f,-.868f,.003f),t>=210.663f?U"00:01":U"00:00",.765f,.181f,letter::Frost,.866f);
 }
}
struct Node{float sec;V eye,to;float lens,roll,blur;};
inline Node camera(float t){
 constexpr float vh=33.4f;
 float stop=(.5f-waveform::gap)*lineW/.145f/(2.f*tanf(.5f*vh*deg)*(16.f/9.f))+.006f;
 T f=screen(211.65f);
 const Node keys[]={
  {203.70f,{-3.476f,-2.161f,3.216f},{-1.867f,-.606f,.331f},33,-8.f,.017f},
  {204.055f,{-3.159f,-1.707f,3.881f},{-1.68f,-.467f,.347f},32.2f,-6.f,.014f},
  {204.58f,{-1.654f,-1.663f,5.141f},{-1.069f,-.296f,.368f},35,-2.f,.017f},
  {205.005f,{-.341f,-2.125f,6.941f},{-.095f,.306f,.342f},35.8f,2.5f,.018f},
  {205.45f,{.941f,-2.017f,6.861f},{.786f,.605f,.326f},34.184f,5.964f,.017f},
  {205.991f,{3.191f,-1.42f,3.627f},{1.783f,-.053f,.416f},32.471f,5.029f,.014f},
  {206.247f,{3.172f,-1.939f,2.966f},{1.699f,-.377f,.409f},33.765f,4.65f,.014f},
  {206.597f,{2.906f,-4.784f,2.041f},{1.866f,-2.951f,.352f},35.9f,-1.75f,.016f},
  {206.818f,{2.309f,-5.033f,1.732f},{1.963f,-3.371f,.433f},34.75f,-4.61f,.014f},
  {207.034f,{2.193f,-5.606f,1.874f},{2.563f,-3.898f,.367f},36.09f,-7.31f,.016f},
  {207.372f,{3.383f,-6.724f,2.258f},{4.409f,-4.902f,.601f},39.82f,-12.8f,.019f},
  {207.737f,{5.156f,-8.568f,4.244f},{7.265f,-5.347f,.143f},42.478f,-12.2f,.018f},
  {208.051f,{6.372f,-9.642f,5.347f},{8.316f,-4.034f,.645f},44.67f,-9.4f,.014f},
  {208.347f,{7.526f,-8.315f,6.691f},{8.473f,-3.642f,.064f},44.19f,-4.773f,.017f},
  {208.835f,{9.215f,-5.154f,5.96f},f.pt({.0f,-.417f,0}),38.117f,.13f,.014f},
  {209.291f,f.pt({1.176f,-.591f,5.169f}),f.pt({0,-.025f,0}),36.697f,2.37f,.012f},
  {209.688f,f.pt({.946f,-.385f,5.095f}),f.pt({0,.017f,0}),36.563f,1.624f,.008f},
  {210.011f,f.pt({.335f,-.191f,5.181f}),f.pt({0,.011f,0}),36.971f,-.734f,.006f},
  {210.359f,f.pt({-.275f,-.182f,4.011f}),f.pt({-.041f,-.07f,0}),35.482f,-.953f,.005f},
  {210.764f,f.pt({-.307f,-.16f,2.125f}),f.pt({-.119f,-.066f,0}),34.73f,-.611f,.003f},
  {211.125f,f.pt({-.093f,-.054f,1.013f}),f.pt({-.041f,-.012f,0}),33.961f,-.337f,.001f},
  {211.506f,f.pt({0,0,stop}),f.p,vh,0,.0001f},
  {211.94f,f.pt({0,0,stop}),f.p,vh,0,.0001f}
 };
 constexpr int n=sizeof(keys)/sizeof(*keys);
 if(t<=keys[0].sec)return keys[0];
 if(t>=keys[n-2].sec)return keys[n-2];
 int i=0;while(i<n-2&&keys[i+1].sec<t)++i;
 Node a=keys[std::max(i-1,0)],b=keys[i],d=keys[i+1],e=keys[std::min(n-1,i+2)];
 float l=d.sec-b.sec,u=sat((t-b.sec)/l);
 auto h=[&](auto p,auto q,auto r,auto w){
  float v=i==n-3?0.f:1.f;
  return mix(q,r,sm(u))+(r-p)*(u*sq(1-u)*l/(d.sec-a.sec))-(w-q)*(sq(u)*(1-u)*l/(e.sec-b.sec)*v);
 };
 return {t,h(a.eye,b.eye,d.eye,e.eye),h(a.to,b.to,d.to,e.to),h(a.lens,b.lens,d.lens,e.lens),h(a.roll,b.roll,d.roll,e.roll),h(a.blur,b.blur,d.blur,e.blur)};
}
inline void illuminate(Stage& s,float t,Music m){
 auto k=camera(t);
 float warm=sm(206.971f,208.542f,t),last=sm(209.911f,211.28f,t);
 float hit=.31f*art::kick(t,204.58f)+.61f*art::kick(t,206.784f)+.39f*art::kick(t,208.305f)+.22f*art::kick(t,209.655f);
 float sound=(.674f*m.kick+.232f*m.tone+hit)*(1.f-last);
 s=art::bench();
 s.sky=rgb(0x142c3b);s.horizon=rgb(0x425b5b);s.fog=rgb(0x35505a);s.accent=rgb(0x9cddd6);
 s.sun=unit(V{-.62f,.499f,.68f});s.key=mix(rgb(0xffe9c1),rgb(0xffcda2),warm);
 s.keyPower=(2.698f+.271f*sound)*(1-.768f*last);s.env=.562f-.294f*last;
 s.bloom=.097f+.023f*hit;s.span=5.93f;s.depth=.024f;s.aimShadow=k.to;
 s.vignette=.401f-.095f*last;s.grain=1.137f-.312f*last;s.fringe=.00048f;s.halo=.481f;
 s.shafts=.186f;s.contrast=1.049f;s.brilliance=1.026f;s.exposed=.976f;
 s.up=unit(mix(Y,screen(t).y,sm(208.45f,210.968f,t)));
 s.cam(k.eye,k.to,k.lens,k.roll,k.blur);
 s.point(0,V{-2.46f,3.02f,2.422f},rgb(0x7feaea)*(2.84f+.301f*sound),4.136f);
 float u=sm(206.799f,207.721f,t);
 s.point(1,path(u)+V{.0f,.0f,.624f},rgb(0xff7138)*(.291f+2.335f*art::pulse(t,206.612f,208.062f,.161f)+.397f*sound),2.744f);
 s.point(2,mix(V{3.872f,-.571f,2.324f},V{8.486f,-2.482f,3.365f},warm),
     mix(rgb(0xffae5b),rgb(0x6cadce),warm)*(2.135f+.207f*sound)*(1.f-last),3.177f);
}
} // namespace prop
inline void build(Cast& c){
 prop::labels(c);prop::bay(c);prop::plastics(c);prop::room(c);prop::display(c);
}
inline void play(Cast& c,Stage& s,float t,Music m){
 prop::illuminate(s,t,m);prop::machine(c,t,m);prop::receive(c,t);
}
} // namespace duet
