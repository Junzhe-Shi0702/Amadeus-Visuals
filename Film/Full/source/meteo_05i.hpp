#pragma once
#include "letterpress.hpp"

// 红机的菜单和天气页共用 LCD、状态栏、软键以及同一个云图。
namespace season::meteo {
constexpr float selectAt=25.973f,expandBy=26.307f;
const Paint frost{rgb(0xdef4f5),.69f,0,.73f},ink{rgb(0x0d253c),.69f,0,.56f};
const Paint sky{rgb(0x367f9f),.69f,0,.75f},amber{rgb(0xff9938),.63f,0,1.12f};
inline void strip(Geo& g,T f,float w,float h,Paint low,Paint high){
   V x=f.x*(w*.5f),y=f.y*(h*.5f);
   auto k=g.vert(f.p-x-y,Z,low);
   g.vert(f.p+x-y,Z,low);g.vert(f.p+x+y,Z,high);g.vert(f.p-x+y,Z,high);
   g.quad(k,k+1,k+2,k+3);
}
inline void line(Geo& g,T f,float w,float h,Paint color){strip(g,f,w,h,color,color);}
inline void dot(Geo& g,T f,float r,Paint color){g.disc(f,r,.00016f,color,24);}
inline void menu(Cast& c){
   Geo grid,focus,cloud,cell;
   strip(grid,P(0,.028f,.0019f),2.49f,3.484f,ink,sky.shade(.37f));
   strip(grid,P(0,1.505f,.0022f),2.49f,.523f,sky.shade(.35f),sky.shade(.83f));
   line(grid,P(0,1.241f,.0025f),2.49f,.016f,frost.shade(.49f));
   // 数字键盘的九个入口。焦点框沿第四键的信封移到第五键的天气。
   for(int k=0;k<9;++k){
      T f=P((k%3-1)*.78f,(1-k/3)*.784f+.04f,.0027f);
      strip(grid,f,.685f,.686f,sky.shade(.19f),sky.shade(.64f));
      line(grid,f*P(0,.334f,.0002f),.685f,.018f,sky);
   }
   strip(focus,T{},.765f,.77f,amber,amber.shade(1.62f));
   strip(focus,P(0,0,.00018f),.64f,.64f,amber.shade(.19f),amber.shade(.71f));
   c.make("rn26_choice",std::move(focus));
   // 电子钟、电话簿、相机。
   T clock=P(-.78f,.824f,.0039f),book=P(0,.824f,.0039f),lens=P(.78f,.824f,.0039f);
   dot(grid,clock,.232f,sky);dot(grid,clock*P(0,0,.00025f),.20f,frost);
   line(grid,clock*P(0,.064f,.00053f),.038f,.16f,ink);
   line(grid,clock*RZ(-.62f)*P(.07f,0,.00054f),.157f,.035f,ink);
   dot(grid,clock*P(0,0,.00076f),.032f,amber);
   strip(grid,book,.374f,.425f,sky.shade(.81f),sky.shade(1.66f));
   for(float y:{-.136f,0.f,.136f})line(grid,book*P(-.191f,y,.00023f),.091f,.039f,frost);
   dot(grid,book*P(.017f,.061f,.00031f),.082f,frost);
   dot(grid,book*P(.017f,-.119f,.00031f)*S(1,.62f,1),.122f,frost);
   strip(grid,lens,.489f,.32f,sky,frost);
   line(grid,lens*P(-.12f,.176f,.00021f),.14f,.052f,frost);
   dot(grid,lens*P(.048f,0,.00031f),.143f,ink);
   dot(grid,lens*P(.048f,0,.00061f),.093f,sky);
   dot(grid,lens*P(.022f,.027f,.00091f),.038f,frost);
   T mail=P(-.78f,.04f,.0039f),weather=P(0,.04f,.0039f),music=P(.78f,.04f,.0039f);
   strip(grid,mail,.494f,.347f,frost.shade(.58f),frost);
   for(float i:{-1.f,1.f})line(grid,mail*P(i*.118f,.059f,.00028f)*RZ(i*.688f),.296f,.033f,ink);
   dot(grid,weather*P(.111f,.097f,0),.145f,amber);
   for(int k=0;k<8;k++)line(grid,weather*P(.111f,.097f,0)*RZ(k*tau/8)*P(0,.184f,0),.032f,.047f,amber);
   for(V blob:{V{-.197f,0,.133f},V{-.04f,.083f,.204f},V{.168f,.027f,.159f}})
      dot(cloud,P(blob.x,blob.y,0),blob.z,frost);
   line(cloud,P(0,-.06f,0),.382f,.142f,frost);
   for(auto& v:cloud.v)v.c.xyz=mix(rgb(0x82b9d7),frost.c,(v.p.y+.14f)/.43f);
   grid.add(cloud,weather*P(-.049f,-.096f,.00048f)*S(.706f,.706f,1));
   c.make("rn26_cloud",std::move(cloud));
   for(float x:{-.11f,.165f}){
      float y=x*.26f;
      line(grid,music*P(x,y,.0001f),.043f,.339f,frost);
      dot(grid,music*P(x-.067f,y-.153f,.0001f)*S(1,.78f,1),.089f,frost);
   }
   line(grid,music*P(.029f,.164f,.0001f)*RZ(.254f),.327f,.088f,frost);
   T cal=P(-.78f,-.744f,.0039f),web=P(0,-.744f,.0039f),gear=P(.78f,-.744f,.0039f);
   line(grid,cal,.438f,.423f,frost);line(grid,cal*P(0,.153f,.00026f),.438f,.123f,amber);
   for(int i=0;i<6;i++)line(grid,cal*P(.117f*(i%3-1),.009f-.116f*(i/3),.00026f),.071f,.068f,sky);
   dot(grid,web,.229f,sky);
   for(float x:{.5f,1.f})grid.ring(web*P(0,0,.0003f)*S(x,1,1),.206f,.231f,.00013f,frost,24);
   line(grid,web*P(0,0,.0004f),.453f,.035f,frost);
   for(int j=0;j<4;j++)line(grid,gear*RZ(j*piF/4),.095f,.491f,frost);
   dot(grid,gear,.192f,frost);dot(grid,gear*P(0,0,.00027f),.106f,ink);
   c.make("rn26_menu",std::move(grid));
   line(cell,T{},1,1,Paint{W,.68f,0,.77f});
   c.make("rn26_px",std::move(cell));
}
} // namespace season::meteo
