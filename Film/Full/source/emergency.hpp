#pragma once
#include "voices.hpp"
#include "departure.hpp"
// 在相簿右边的工作桌使用分米。盖、键轴和显示像素都相对于同一个转轴定位。
// 剧本 SG0_M01_07 的 153、156、158 分别是控制码的三段，162 起等待管理员下令。
namespace emergency {
constexpr float w=3.264f,h=w*.5625f;
constexpr float confirm=132.722f,clear=133.324f,deleted=133.49f;
constexpr float codeAt[]={131.097f,131.461f,131.746f};
constexpr char32_t code[]=U"Der Alte würfelt nicht.";
constexpr V pivot={0,.231f,0};
inline T table(){return P(5.547f,-1.415f,3.177f)*RY(-.143f);}
inline T ticket(){return P(8.516f,.002f,3.47f)*RY(-.191f);}
inline T change(){return ticket()*travel::inverse(depart::desk());}
inline T lid(float t){return table()*P(pivot)*RX(-.385f+.0019f*expf(-39*std::max(0.f,t-confirm))*sinf(std::max(0.f,t-confirm)*108.f))*P(0,1.037f,.064f);}
inline V keypos(){return V{1.132f,.235f,.945f};}
inline float pressure(float t){return sm(confirm-.069f,confirm,t)-sm(confirm+.067f,confirm+.16f,t);}
inline T accept(float t){return table()*P(keypos()-Y*(.031f*pressure(t)));}
inline float recognition(float t){
 return (8*sm(codeAt[0],131.362f,t)+8*sm(codeAt[1],131.701f,t)+7*sm(codeAt[2],131.964f,t))/23.f;
}
namespace models {
using namespace voices::model;
const Paint graphite{rgb(0x29303a),.414f,.476f,0,Alloy},ebony{rgb(0x0c1217),.363f,.117f};
const Paint ivory{rgb(0xd4d8d0),.554f,.027f},mark{rgb(0x93755a),.61f,.022f};
const Paint hot{rgb(0xc04a31),.368f,.261f},aluminium{rgb(0x747d84),.392f,.763f,0,Alloy};
inline void worktop(Cast& c){
 Geo g;
 g.block({6.68f,-1.549f,4.415f},{7.39f,.265f,4.616f},wood,.063f);
 g.block({6.68f,-1.484f,4.432f},{7.386f,.122f,4.61f},maho::benchTop,.03f);
 g.block({6.68f,-1.599f,6.708f},{7.371f,.024f,.045f},aluminium,.005f);
 for(int i=0;i<4;i++){
   T a=P(i&1?9.962f:3.287f,-4.737f,i&2?6.412f:2.577f);
   g.box(a,{.331f,6.149f,.334f},edge,.024f);
   g.box(a*P(0,2.8f,0),{.46f,.23f,.415f},dark,.019f);
 }
 for(int i=0;i<3;i++){
   T b=P(3.506f+.057f*i,-1.376f+i*.056f,4.193f+.103f*i)*RY(.078f+.067f*i);
   g.box(b,{.87f,.045f,1.81f},i==0?oxide:maho::stock,.009f);
   for(int k=0;k<22;k++){
     g.box(b*P(-.073f,.024f,-.781f+k*.063f),{.513f+.138f*rnd(k),.002f,.009f},maho::ink);
   }
 }
 T pen=P(3.39f,-1.199f,4.174f)*RY(-.226f);
 g.disc(pen,.052f,1.387f,forest,24,.007f);
 g.disc(pen*P(0,0,.54f),.055f,.061f,al,24,.007f);
 g.box(pen*P(0,.066f,.336f),{.038f,.009f,.38f},al,.004f);
 // 电源线从左侧后角插入，右侧的机械改期器另有一根编织线。
 cable(g,{V{3.259f,-1.375f,2.345f},V{3.584f,-1.367f,2.571f},V{3.318f,-1.365f,2.975f},
         V{3.42f,-1.264f,3.17f},table().pt({-1.92f,.139f,.294f})},.026f);
 cable(g,{table().pt({1.834f,.13f,.335f}),V{7.546f,-1.218f,3.823f},V{7.714f,-1.374f,4.181f},
         V{8.094f,-1.376f,4.134f},V{8.215f,-1.362f,3.512f},ticket().pt({-.267f,-.613f,-.18f})},.028f,plum);
 for(int j=0;j<4;j++)g.box(ticket()*P(0,-1.401f,.36f+j*.031f),{1.381f,.014f,.009f},aluminium);
 c.make("batch30_worktop",std::move(g));
}
inline void lidFrame(Cast& c){
 Geo g;
 g.block({0,-.004f,-.101f},{3.544f,2.096f,.144f},graphite,.057f);
 g.block({0,-.003f,-.043f},{3.531f,2.082f,.074f},ebony,.026f);
 g.block({0,0,-.013f},{w+.024f,h+.025f,.021f},Paint{rgb(0x0f141b),.19f,.321f},.004f);
 for(float s:{-1.f,1.f}){
   g.block({1.697f*s,-.006f,-.004f},{.129f,2.063f,.069f},voices::model::abs,.019f);
   g.block({s*1.642f,0,.007f},{.017f,1.86f,.022f},seam,.004f);
   g.block({0,s*.979f,-.01f},{3.308f,.118f,.083f},voices::model::abs,.016f);
   g.block({0,s*.925f,.011f},{3.275f,.013f,.021f},graphite,.002f);
   g.box(P(s*1.307f,-1.023f,-.061f),{.242f,.174f,.126f},dark,.016f);
   for(float q:{-1.f,1.f}){
      g.disc(P(s*1.689f,.966f*q,.032f),.029f,.008f,seam,18,.002f);
      screw(g,P(s*1.691f,.967f*q,.035f),.018f);
   }
   g.block({s*1.477f,.973f,.039f},{.089f,.016f,.019f},graphite,.004f);
   for(int i=0;i<9;i++)g.disc(P(s*(.194f+.011f*i),.976f,.036f),.0039f,.0031f,seam,9);
 }
 T webcam=P(0,.978f,.032f);
 g.disc(webcam,.039f,.016f,graphite,36,.003f);
 g.ring(webcam*P(0,0,.009f),.021f,.03f,.012f,aluminium,36,.001f);
 g.disc(webcam*P(0,0,.013f),.021f,.012f,ebony,32);
 g.disc(webcam*P(-.007f,.007f,.019f),.004f,.001f,lit(rgb(0xb5dcef),.41f),16);
 g.block({0,-.979f,.037f},{.202f,.014f,.004f},aluminium);
 c.make("batch30_lid",std::move(g));
}
inline constexpr float span[][17]={
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,2,1,0,0},
  {1.5,1,1,1,1,1,1,1,1,1,1,1,1,1.5,1,0,0},
  {1.75,1,1,1,1,1,1,1,1,1,1,1,2.25,1,0,0,0},
  {2.25,1,1,1,1,1,1,1,1,1,1,2.75,1,0,0,0,0},
  {1.25,1.25,1.25,5,1.25,1,1,1,1,1,1,0,0,0,0,0,0}
};
inline void legends(Cast& c,T desk){
 static const char32_t* text[][16]={
   {U"Esc",U"F1",U"F2",U"F3",U"F4",U"F5",U"F6",U"F7",U"F8",U"F9",U"F10",U"F11",U"F12",U"Ins",U"Del",U"Prt"},
   {U"~",U"1",U"2",U"3",U"4",U"5",U"6",U"7",U"8",U"9",U"0",U"-",U"=",U"Back",U"Home"},
   {U"Tab",U"Q",U"W",U"E",U"R",U"T",U"Y",U"U",U"I",U"O",U"P",U"[",U"]",U"Enter",U"PgUp"},
   {U"Caps",U"A",U"S",U"D",U"F",U"G",U"H",U"J",U"K",U"L",U";",U"'",U"",U"PgDn"},
   {U"Shift",U"Z",U"X",U"C",U"V",U"B",U"N",U"M",U",",U".",U"/",U"Shift",U"End"},
   {U"Ctrl",U"Fn",U"Alt",U"",U"Alt",U"Ctrl",U"<",U"+",U"-",U">",U"Del"}
 };
 for(int j=0;j<6;j++){
   float z=j==0?.363f:.533f+(j-1)*.206f,left=-1.541f;
   for(int i=0;i<16&&span[j][i]>0;i++){
     float step=.1926f*span[j][i],x=left+.5f*step;left+=step;
     if(!*text[j][i])continue;
     voices::type(c,desk*P(x,.2574f,z-.016f)*RX(-.5f*piF),text[j][i],letter::Milk,step-.048f,j?.067f:.051f,.781f);
   }
 }
}
inline void bottom(Cast& c){
 Geo g,enter;
 for(float x:{-1.51f,1.51f})for(float z:{.179f,2.12f})g.disc(P(x,.017f,z)*RX(-piF*.5f),.072f,.041f,ebony,21,.006f);
 g.block({0,.086f,1.092f},{3.522f,.109f,2.342f},voices::model::abs,.041f);
 g.block({0,.148f,1.092f},{3.54f,.053f,2.361f},aluminium,.019f);
 g.block({0,.176f,1.092f},{3.533f,.044f,2.35f},graphite,.017f);
 g.block({0,.199f,.87f},{3.147f,.018f,1.225f},ebony,.007f);
 for(float s:{-1.f,1.f}){
    T pin=P(pivot+X*(s*1.309f))*RY(piF*.5f);
    g.disc(pin,.091f,.463f,graphite,36,.01f);
    for(float q:{-1.f,1.f}){
      g.disc(pin*P(0,0,q*.183f),.092f,.017f,aluminium,32,.002f);
      g.disc(pin*P(0,0,q*.23f),.059f,.018f,al,32,.003f);
    }
    for(int i=0;i<37;i++)for(int j=0;j<3;j++)g.disc(P(s*(1.63f+j*.016f),.201f,.362f+i*.026f)*RX(-piF*.5f),.005f,.003f,ebony,8);
    for(int i=0;i<13;i++)g.block({s*1.772f,.098f,.873f+.028f*i},{.006f,.069f,.012f},seam);
    for(float z:{.479f,.632f,1.423f}){
       g.block({s*1.771f,.102f,z},{.014f,.068f,.144f},seam);
       g.block({s*1.779f,.106f,z},{.005f,.014f,.116f},al);
    }
    g.box(P(s*1.811f,.132f,.313f),{.138f,.081f,.088f},ebony,.018f);
    g.disc(P(s*1.888f,.131f,.313f)*RY(piF*.5f),.031f,.067f,dark,18);
 }
 g.block({0,.19f,.139f},{1.989f,.027f,.112f},seam,.011f);
 for(int i=0;i<51;i++)g.block({(i-25)*.036f,.205f,.14f},{.016f,.004f,.061f},graphite);
 g.block({-.079f,.2f,1.858f},{1.101f,.013f,.609f},seam,.004f);
 g.block({-.079f,.207f,1.79f},{1.068f,.011f,.438f},edge,.004f);
 for(float q:{-1.f,1.f})g.block({-.079f+q*.269f,.213f,2.095f},{.518f,.033f,.097f},voices::model::abs,.013f);
 g.block({-.079f,.172f,2.265f},{.537f,.032f,.019f},seam,.009f);
 for(int j=0;j<6;j++){
    float z=j==0?.363f:.533f+(j-1)*.206f;
    float left=-1.541f;
    for(int i=0;i<16&&span[j][i]>0;i++){
       float step=.1926f*span[j][i],x=left+.5f*step;left+=step;
       if(j==3&&i==12)continue;
       T key=P(x,.23f,z);
       g.box(key,{step-.019f,.052f,j?.181f:.113f},voices::model::abs,.018f);
       if(j==3&&(i==4||i==7))g.box(key*P(0,.027f,.058f),{.039f,.004f,.009f},aluminium,.001f);
    }
 }
 enter.block({0,0,0},{.405f,.052f,.183f},hot,.017f);
 enter.block({.048f,.027f,-.003f},{.006f,.002f,.047f},ivory);
 enter.block({0,.027f,.02f},{.104f,.002f,.007f},ivory);
 for(float s:{1.f,-1.f})enter.box(P(-.043f,.027f,.02f)*RY(s*.54f),{.027f,.002f,.006f},ivory);
 c.make("batch30_enter",std::move(enter));c.make("batch30_deck",std::move(g));
 Geo arrow;
 auto face=[&](float d,float z,Paint tone){
   T f=P(-d,d,z)*S(1+d*8.f);
   arrow.extrude({{0,0},{.001f,-.153f},{.039f,-.116f},{.069f,-.176f},{.092f,-.163f},{.062f,-.104f},{.117f,-.104f}},f,.0004f,tone);
 };
 face(.0067f,.0f,ebony);face(0,.001f,lit(rgb(0xd9e7eb),.74f));
 c.make("~batch30_pointer",std::move(arrow));
}
}
inline void build(Cast& c){models::worktop(c);models::lidFrame(c);models::bottom(c);}

// 整台电脑只有一张显示面。批处理结束时背光没有熄灭，居中的是原版完成提示。
// 三段语音经同一条麦克风电平表送入，执行前留出一段供读完整口令的时间。
inline void play(Cast& c,float t){
 T desk=table(),f=lid(t);
 c.show("batch30_worktop");c.show("batch30_deck",desk);
 c.show("batch30_lid",f);c.show("batch30_enter",accept(t));models::legends(c,desk);
 voices::type(c,accept(t)*P(-.084f,.028f,-.021f)*RX(-piF*.5f),U"Enter",letter::Milk,.184f,.053f,.859f);
 auto px=[&](float x,float y,float z,float a,float b,unsigned color,float gain=1.f){
   c.show("~vc40_pixel",f*P(x,y,z)*S(a,b,1),rgb(color),gain);
 };
 auto put=[&](float x,float y,float a,float size,const char32_t* text,int ink,float power=1.f,float u=1.f){
   voices::type(c,f*P(x,y,.0172f),text,ink,a,size,power,u);
 };
 float hearing=0;
 for(float a:codeAt)hearing+=sm(a-.062f,a+.018f,t)*(1-sm(a+.137f,a+.289f,t));
 float ok=sm(131.967f,132.144f,t),down=pressure(t);
 float busy=sm(confirm-.03f,confirm+.057f,t)*(1-sm(clear-.03f,clear+.038f,t));
 float fade=sm(132.971f,clear,t);
 c.show("~vc40_led",f*P(.083f,.976f,.038f)*S(.009f,.009f,1),voices::aqua(),.112f+2.143f*hearing);
 for(int i=0;i<3;i++){
   float lit=i==0?.84f:i==1?.047f+1.16f*busy*sq(sinf(t*57.38f)):.14f+1.39f*down;
   c.show("~vc40_pixel",desk*P(.842f+i*.073f,.209f,2.178f)*RX(-piF*.5f)*S(.041f,.011f,1),i==2?voices::rust():voices::aqua(),lit);
 }
 // 05j 把显示器后面的二进制图案、完成提示与屏幕表面分到不同纵深。
 // 所有层均直接从 IBG070A 的同一块液晶取材，屏幕上的原拼写和字形保持不变。
 if(t>=deleted){
    float part=sm(deleted,133.958f,t),ease=sm(134.12f,134.689f,t);
    float free=part*(1-ease*.83f);
    cel::ink(c,f*P(0,0,.0021f),w,h,"SG0_IBG070A",.032f,.028f,.971f,.965f,.615f,0);
    auto sample=[&](float x0,float y0,float x1,float y1,float offset,float pop,float yaw,float gain){
       float u0=(x0-.032f)/.939f,v0=(y0-.028f)/.937f,du=(x1-x0)/.939f,dv=(y1-y0)/.937f;
       float x=(u0+.5f*du-.5f)*w,y=(.5f-v0-.5f*dv)*h;
       T pos=f*P(x+offset*free,y,.004f+pop*free)*RY(yaw*free);
       cel::ink(c,pos,w*du,h*dv,"SG0_IBG070A",x0,y0,x1,y1,gain,0,sm(deleted,deleted+.103f,t));
    };
    for(int i=0;i<4;i++){
       float cuts[5]={.032f,.344f,.531f,.716f,.971f};
       float q=(i-1.5f)/1.5f;
       for(int row:{0,1})sample(cuts[i],row?.537f:.028f,cuts[i+1],row?.965f:.462f,
                                   .071f*q,.042f+.105f*fabsf(q),.108f*q,1.097f+.142f*free);
    }
    sample(.032f,.462f,.341f,.537f,-.137f,.073f,-.144f,1.05f);
    sample(.656f,.462f,.971f,.537f,.137f,.073f,.144f,1.05f);
    sample(.341f,.462f,.656f,.537f,0,.333f,-.062f,1.186f+.197f*part);
    return;
 }
 // 屏幕边框留在实体外壳上，只取 IBG070A 的液晶有效像素，保留原始英文拼写。
 cel::ink(c,f*P(0,0,.001f),w,h,"SG0_IBG070A",.032f,.028f,.971f,.965f,1.154f,0);
 // 紧急操作窗口占据的是液晶内部。操作完成后显示器保留空白回显周期。
 float on=1-sm(clear-.051f,clear+.036f,t);
 if(t>=clear+.036f){
   // 人像已消失。旧窗口空着，插入点在命令行的第一个字符处跳亮。
   px(0,0,.006f,w-.001f,h-.001f,0x172635,.747f);
   px(-.351f,0,.008f,.008f,.054f,0xcfaa5e,1.036f);
   return;
 }
 px(0,.126f,.006f,3.024f,1.464f,0x101d28,.802f);
 px(0,.815f,.008f,3.025f,.013f,0x5f898a,1.145f);
 px(-.149f,.223f,.008f,.008f,.991f,0x3b5166,.741f);
 // 屏上人物使用附件差分。倒计时结束时按控制器的扫描行分四组停止寻址。
 // 四角始终不动，不用图片做场景间的转场。
 int mouth=0;
 if(t>=132.401f&&t<132.93f){
    float s=t-132.401f;
    mouth=s<.076f||(.19f<s&&s<.252f)||s>.426f?1:s<.19f||s>.3f?2:0;
 }
 string portrait="CRS_JLD_12_"+std::to_string(mouth);
 constexpr float ph=1.516f,pw=ph*.625f;
 T pos=f*P(-.836f,.042f,.011f);
 if(fade<.0001f)cel::put(c,pos,pw,ph,portrait,.986f,0);
 else{
    int lines=128;
    for(int i=0;i<lines;i++){
      float a=float(i)/lines,b=float(i+1)/lines;
      float phase=.16f*(i%4)+.386f*(1-a)+.097f*rnd(151+i);
      float gain=1-sm(phase,phase+.155f,fade*1.129f);
      if(gain>.001f)cel::ink(c,pos*P(0,ph*(.5f-.5f*(a+b)),0),pw,ph/lines,
             portrait,0,a,1,b,.975f*gain,0);
    }
 }
 // 语音不是键入的口令。机器把识别到的三段留在同一行，执行键和波形同拍响应。
 px(0,-.579f,.0131f,3.024f,.387f,0x071118,.697f);
 px(0,-.378f,.0135f,3.024f,.011f,0x71969e,.911f);
 put(.657f,.585f,1.381f,.139f,U"Amadeus",letter::Amber,.881f*on);
 put(.657f,.36f,1.435f,.092f,U"Salieri",letter::Frost,.78f*on);
 for(int i=0;i<55;i++){
   float x=(i-27)/27.f,p=rnd(i+814);
   float a=fabsf(sinf(t*42.f+12.1f*p)*cosf(t*19.77f+6*x));
   float height=.009f+(.219f*hearing+.024f)*(.19f+.81f*a)*sqrtf(1.f-x*x);
   px(.657f+.662f*x,.136f,.012f,.011f,height,busy>.01f?0xec9b54:0x70d9ec,.664f*on);
 }
 float progress=recognition(t);
 // 留出 ü 的双点及词间距。以三个词组的稳定左边界显示，句点独占字位。
 auto advance=[](char32_t u){
   if(u==U' ')return .471f;
   if(u==U'l'||u==U'i'||u==U'.')return .277f;
   if(u==U'r'||u==U'f'||u==U't')return .381f;
   if(u==U'w')return .789f;
   if(u==U'D'||u==U'A')return .719f;
   return .597f;
 };
 float total=0;for(char32_t ch:code)if(ch)total+=advance(ch);
 float x=-1.262f,scale=2.524f/total;
 int shown=std::min(23,int(progress*23+.13f));
 for(int j=0;j<shown;j++){
    float dx=advance(code[j])*scale;
    char32_t symbol[]={code[j],0};
    if(code[j]!=U' ')put(x+dx*.5f,-.584f,.216f,scale,symbol,letter::Frost,on*.954f);
    x+=dx;
 }
 if(shown<23)px(x+.023f,-.581f,.017f,.012f,.165f,0x9de4d9,.86f);
 if(t<confirm){
   px(.657f,-.163f,.01f,.969f,.229f,0x78301c,.303f+ok*.813f+down*1.871f);
   px(.657f,-.163f,.012f,.956f,.214f,0x281721,.576f+down*1.318f);
   put(.657f,-.167f,.791f,.15f,U"削除",letter::Amber,.179f+.799f*ok+.243f*down);
   float move=sm(131.891f,132.511f,t);
   c.show("~batch30_pointer",f*P(1.322f-.496f*move,.324f-.48f*move+.041f*sinf(move*piF),.022f)*S(.703f-.131f*down));
 }else{
   float q=ramp(confirm,clear,t);
   put(.657f,-.133f,1.373f,.118f,U"削除中",letter::Amber,.93f*on);
   px(.655f,-.27f,.011f,1.213f,.026f,0x323640,.673f);
   if(q<.99f)px(.049f+.606f*(1-q),-.27f,.012f,1.211f*(1-q),.026f,0xeb984b,1.271f*on);
 }
}
} // emergency
