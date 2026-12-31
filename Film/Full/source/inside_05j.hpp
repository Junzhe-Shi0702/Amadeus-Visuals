#pragma once
#include "emergency.hpp"
#include "travel.hpp"
#include "express_05j.hpp"

// EV052A。相机在原点时，四周轮廓和原图对齐。镜头离开相纸后从真帆的手腕旁绕到液晶正面。
// 宽度坐标为原图的 1/2。空间以分米计，焦距由屏幕四个角的透视拟合得到。
namespace darkroom05j {
constexpr float lens=628.0f;
inline V imagePoint(float u,float v,float d){return V{d*(u-480.f)/lens,d*(270.f-v)/lens,-d};}
inline T lcd(){
   V x=unit(V{.450661f,-.236657f,-.860754f}),y=unit(V{-.357796f,.835498f,-.417043f});
   V z=unit(cross(x,y));
   return {x,unit(cross(z,x)),z,V{-1.261f,-2.711f,-12.318f}};
}
inline T rig(){return lcd()*travel::inverse(emergency::lid(131.f));}
inline void build(Cast& c){
   // 投影到不同深度的纸面，肩、袖与手沿桌子前后延伸，前臂能遮住机身而不会跟着屏幕转。
   Geo shell,room,door,speaker,listener,arms,seat;
   const Paint pigment{W,.61f,0,1,45};
   struct Scan{float y,a,b;};
   auto vertex=[&](Geo& g,float x,float y,float z,float u,float v){
      g.vert(imagePoint(x,y,z),Z,pigment,u/960.f,1-v/540.f);
   };
   auto band=[&](Geo& g,std::initializer_list<Scan> rows,auto dist){
      bool first=true;Scan last{};
      for(auto r:rows){
         int steps=first?1:std::max(1,int(ceilf((r.y-last.y)/7)));
         for(int j=1;j<=steps;j++){
            float f=float(j)/steps,y=mix(last.y,r.y,f);
            for(float x:{mix(last.a,r.a,f),mix(last.b,r.b,f)})vertex(g,x,y,dist(x,y),x,y);
            uint32_t n=uint32_t(g.v.size());if(!first)g.quad(n-2,n-1,n-3,n-4);first=false;
         }
         last=r;
      }
   };
   auto pane=[&](Geo& g,float x0,float x1,float y0,float y1,float d,
                 float u0,float u1,float v0,float v1){
      auto start=(uint32_t)g.v.size();
      for(int j=0;j<=10;j++)for(int i=0;i<=10;i++){
         float x=i*.1f,y=j*.1f;
         vertex(g,mix(x0,x1,x),mix(y0,y1,y),d,mix(u0,u1,x),mix(v0,v1,y));
         if(i&&j){uint32_t n=start+j*11+i;g.quad(n-1,n,n-11,n-12);}
      }
   };
   // 裸露的墙面使用同一幅原画中的无字金属区。设备上方的警示牌与海报分别投影。
   pane(room,-680,1770,-350,901,29.61f,310,388,86,299);
   pane(room,294,603,0,329,23.05f,294,603,0,329);
   pane(room,298,610,328,680,23.06f,310,393,308,113);
   pane(room,601,1572,-60,680,23.19f,301,390,86,286);
   pane(room,-112,297,-106,65,22.74f,1,297,0,61);
   pane(room,-410,38,0,601,23.11f,5,31,124,381);
   pane(room,289,310,26,576,22.68f,289,310,26,534);
   pane(room,-143,353,26,781,28.39f,150,180,112,184);
   // 门拉开了一道缝，门轴不与人物共面。
   band(door,{{57,39,62},{73,37,78},{111,36,146},{298,22,141},{365,19,138},{374,18,146},
       {390,17,147},{396,16,137},{488,13,135},{539,9,112}},
       [](float x,float){return 22.85f+.018f*(x-36.f);});
   band(door,{{13,262,296},{46,40,296},{59,42,290},{75,58,140}},[](float,float){return 22.63f;});
   // 门口的人和指向前方的手。前臂单独压在衣服上。
   band(speaker,{{95,215,233},{98,211,250},{105,204,258},{113,198,265},{124,193,268},
       {136,188,271},{146,188,272},{156,192,267},{164,196,261},{168,205,251},{172,210,243},
       {177,209,232},{183,205,231},{186,181,232},{193,176,241},{202,175,255},{208,175,264},
       {223,178,270},{238,184,278},{248,188,280},{258,195,277},{268,199,266},{282,202,265},
       {300,203,265},{313,198,267},{329,187,270},{342,180,273},{361,174,275},{385,174,274},
       {413,176,271},{449,179,265},{463,181,262},{466,186,258},{492,191,255}},
       [](float x,float y){return 25.84f+.096f*sinf(x*.087f)+.002f*(y-120.f);});
   band(speaker,{{204,229,238},{210,225,242},{222,224,245},{227,206,243},{232,201,241},
       {239,196,241},{246,195,236},{250,211,233}},[](float x,float){return 25.68f-.028f*(x-195.f);});
   band(listener,{{11,713,714},{23,710,716},{35,703,720},{42,702,762},{48,672,777},
       {61,656,789},{80,637,802},{87,611,809},{96,632,816},{109,629,842},{114,625,858},
       {122,622,840},{135,611,857},{140,630,862},{147,631,867},{153,632,851},{166,644,859},
       {181,655,866},{193,655,888},{198,652,892},{203,656,878},{211,677,878},
       {223,680,887},{236,678,896},{255,669,891},{273,662,891},{288,656,894},
       {301,650,901},{309,642,918},{326,634,945},{349,628,960},{357,626,960},
       {378,738,960},{390,752,960},{412,743,960},{434,731,960}},
       [](float x,float y){return 9.24f+.0033f*(x-715.f)+.0023f*(y-192.f);});
   // 用独立的发束避免将发梢之间的背景色带走。
   band(listener,{{12,698,700},{28,695,703},{53,705,716}},[](float,float){return 9.16f;});
   band(listener,{{177,680,698},{201,673,688},{215,665,678},{220,661,665}},[](float,float){return 9.18f;});
   band(listener,{{231,887,889},{249,888,902},{264,900,901}},[](float,float){return 9.73f;});
   auto sleeve=[](float x,float){return 9.01f+std::max(0.f,705.f-x)*.0093f;};
   band(arms,{{222,706,716},{230,690,723},{247,678,730},{268,669,739},{287,660,746},
      {310,649,753},{325,642,754},{338,633,759},{357,626,766},{373,600,751},
      {393,580,706},{416,553,670},{432,539,649},{441,536,625},{445,529,613},
      {451,525,603},{458,510,589},{460,484,579},{467,472,569},{471,515,564},{475,545,558}},
      sleeve);
   band(arms,{{449,524,535},{451,498,539},{456,487,540},{460,479,543},{466,469,539},{468,470,515}},sleeve);
   band(seat,{{235,959,960},{282,922,960},{325,900,960},{411,898,960},{415,874,960},{428,708,960},
      {431,687,960},{457,688,960},{460,590,960},{469,575,960},{493,570,960},{540,555,960}},
      [](float x,float){return 8.77f+.0037f*(770.f-x);});
   c.make("~cel#SG0_EV052A!wall",std::move(room));c.make("~cel#SG0_EV052A!door",std::move(door));
   c.make("~cel#SG0_EV052A!speaker",std::move(speaker));c.make("~cel#SG0_EV052A!maho",std::move(listener));
   c.make("~cel#SG0_EV052A!sleeve",std::move(arms));c.make("~cel#SG0_EV052A!chair",std::move(seat));
   // 实体桌板接到原图前缘，计算机外壳、键盘和背光铰链仍取自既有的实物模型。
   T home=rig()*emergency::table();
   using namespace emergency::models;
   // 根据相纸可见的前棱反求桌板。桌面水平，笔记本绕竖轴斜放，铰链独立于桌沿。
   auto edgeAt=[&](float x,float y){
      V dir=imagePoint(x,y,1);
      return dir*(dot(home.p,home.y)/dot(dir,home.y));
   };
   V corner=edgeAt(117,491),along=unit(edgeAt(544,472)-corner);
   T top{along,home.y,unit(cross(along,home.y)),corner};
   shell.box(top*P(6.31f,-.228f,-4.331f),{12.62f,.42f,8.64f},wood,.026f);
   shell.box(top*P(6.31f,-.047f,-4.328f),{12.621f,.097f,8.658f},maho::benchTop,.022f);
   shell.box(top*P(6.31f,-.451f,-4.331f),{12.47f,.031f,8.474f},graphite,.006f);
   shell.box(top*P(6.31f,-1.293f,-.25f),{12.282f,1.702f,.237f},ebony,.016f);
   for(float x:{.352f,11.92f})for(float z:{-.362f,-7.95f}){
      shell.box(top*P(x,-4.154f,z),{.303f,7.765f,.303f},ebony,.013f);
   }
   c.make("room05_desk",std::move(shell));
}
inline void play(Cast& c,Stage& s,float t,Music m){
   travel::Set pc(c);emergency::play(c,t);pc.put(rig());
   c.all.at(c.names.at("batch30_worktop")).inst.clear();
   c.show("room05_desk");
   float focus=sm(129.748f,131.741f,t),glass=sm(132.89f,133.92f,t);
   auto layer=[&](const char* n,float opacity){
      c.show("~cel#SG0_EV052A!"+std::string(n),{},V{opacity,!strcmp(n,"wall")?5.f:3.f,1.f},1,0,0,1,1);
   };
   layer("wall",.874f-.33f*focus);layer("door",.863f-.241f*focus);layer("speaker",.946f-.08f*focus);
   layer("maho",.941f-.107f*focus);layer("sleeve",.957f);layer("chair",.907f);
   T f=rig()*emergency::lid(t);
   auto at=[&](float u,V o,V aim,float fov,float roll){
      return depart::View{u,f.pt(o),f.pt(aim),fov,roll};
   };
   const depart::View path[]={
     {129.22f,{-.08f,.024f,.151f},{0,.08f,-12.36f},46.824f,.2f},
     {129.77f,{.0f,0,.0f},{0,0,-12.36f},46.532f,0},
     {130.16f,{.126f,-.151f,-.883f},{-.115f,-.621f,-12.38f},45.482f,-.68f},
     {130.55f,{.617f,-.88f,-3.47f},{-.796f,-1.976f,-12.245f},41.658f,-1.727f},
     {130.971f,{1.497f,-1.336f,-7.915f},{-1.129f,-2.502f,-12.25f},38.206f,-2.24f},
     at(131.384f,V{-.421f,.225f,3.934f},V{-.053f,-.106f,.053f},35.632f,-1.763f),
     at(131.863f,V{-.188f,.118f,3.436f},V{-.028f,-.061f,0},34.618f,-.811f),
     at(132.631f,V{-.017f,.056f,3.249f},V{.004f,-.038f,.015f},34.19f,-.33f),
     at(133.112f,V{.035f,.025f,3.174f},V{0,-.022f,.006f},33.864f,-.131f),
     at(133.611f,V{.056f,.027f,2.872f},V{.011f,.0f,.008f},33.295f,-.159f),
     at(134.158f,V{.028f,.011f,2.136f},V{.017f,.001f,.002f},32.137f,.192f),
     at(134.92f,V{.012f,-.013f,1.737f},V{.012f,.001f,.002f},31.888f,.131f),
     at(135.407f,V{0,.002f,1.553f},V{0,0,.007f},31.828f,.0f)
   };
   auto a=depart::dolly(path,t);
   s=art::bench();s.sky=rgb(0x637373);s.fog=rgb(0x748883);s.env=.458f;
   s.key=rgb(0xfff1db);s.sun=unit(V{-.682f,.713f,.42f});s.keyPower=2.346f;
   s.up=unit(mix(Y,f.y,sm(130.036f,131.52f,t)));
   s.cam(a.eye,a.look,a.fov,a.bank,.0021f+.0027f*sinf(focus*piF)-.00161f*glass);
   s.aimShadow=f.p;s.span=5.973f;s.shafts=.015f;s.depth=.0014f*(1-focus);
   s.exposed=.969f+.034f*focus;s.streak=.024f;s.grain=.68f;
   s.point(0,f.pt({-2.07f,1.306f,1.087f}),rgb(0x8dcaeb)*.86f,2.719f);
   s.point(1,f.pt({1.64f,.583f,1.718f}),rgb(0xe2ccaa)*(1.062f-.923f*sm(132.872f,133.382f,t)),2.12f);
   s.point(2,f.pt({-.486f,-.146f,.348f}),rgb(0x8cd8ff)*(.513f+.314f*m.attack)*(1-.68f*glass),1.471f);
   s.vignette=.226f-.038f*focus;s.bloom=.062f+.017f*glass;s.fringe=.000251f;
}
} // namespace darkroom05j
