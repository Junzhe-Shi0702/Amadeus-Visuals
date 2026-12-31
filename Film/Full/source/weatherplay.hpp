#pragma once
#include "letterpress.hpp"
#include "livecall.hpp"
#include "rain.hpp"
#include "travel.hpp"
#include "meteo_05i.hpp"

namespace season {
// 片头红机同一块 2.5 × 4.144 的 LCD。
constexpr float phoneScale=.0247f;
inline void weatherPanel(Cast& c){
   meteo::menu(c);
   Geo g;
   const Paint base{rgb(0x122538),.57f,.018f,.64f};
   const Paint navy{rgb(0x1f4662),.68f,.01f,.64f};
   const Paint aqua=lit(rgb(0x72ccd6),.62f);
   g.block({0,0,.00081f},{2.493f,4.135f,.00132f},base);
   for(int i=0;i<4;++i){
      float h=.043f+.036f*i;
      g.block({-1.111f+.061f*i,1.841f+h*.5f,.0024f},{.037f,h,.00061f},aqua);
   }
   g.block({.951f,1.918f,.00181f},{.31f,.147f,.00045f},aqua);
   g.block({1.118f,1.918f,.00181f},{.023f,.081f,.00045f},aqua);
   g.block({.951f,1.918f,.00238f},{.268f,.104f,.00051f},base);
   g.block({.919f,1.918f,.00312f},{.163f,.073f,.00047f},aqua);
   g.block({0,-1.892f,.0023f},{2.492f,.341f,.00068f},navy);
   for(float x:{-.412f,.412f})meteo::line(g,P(x,-1.892f,.003f),.016f,.295f,meteo::sky);
   c.make("rn26_lcd",std::move(g));
   Geo page;
   meteo::line(page,P(0,.028f,0),2.493f,3.484f,base);
   meteo::strip(page,P(0,1.419f,.00027f),2.491f,.698f,navy,meteo::sky.shade(.58f));
   meteo::strip(page,P(0,.134f,.00027f),2.491f,1.134f,meteo::ink,meteo::sky.shade(.57f));
   for(float y:{.707f,-.438f,-1.435f,-1.713f})
      meteo::line(page,P(0,y,.00063f),2.492f,.016f,meteo::sky);
   for(float x:{-.413f,.413f})
      meteo::line(page,P(x,-.949f,.00063f),.014f,.807f,navy.shade(1.9f));
   c.make("rn26_forecast",std::move(page));
}
inline void forecast(Cast& c,T phone,float t){
   livecall::body(c,phone);c.show("lc01_lcd",phone);
   T f=phone*P(0,livecall::y0,livecall::faceZ);
   c.show("rn26_lcd",f);
   auto type=[&](float x,float y,float w,float h,letter::U label,int style=letter::Frost){
      letter::put(c,f*P(x,y,.0051f)*S(w),label,style,h/w);
   };
   const float open=sm(meteo::selectAt,meteo::expandBy,t);
   type(-.163f,1.913f,.32f,.181f,U"16");
   if(frac(t)<.73f)type(0,1.913f,.14f,.181f,U":");
   type(.163f,1.913f,.32f,.181f,U"38");
   type(-.818f,-1.889f,.61f,.235f,U"戻る",letter::Milk);
   type(0,-1.889f,.64f,.246f,open<.5f?U"選択":U"予報");
   type(.813f,-1.889f,.61f,.235f,U"設定",letter::Milk);
   if(open<1.f){
      float pick=sm(25.259f,25.662f,t);
      float confirm=sm(25.746f,meteo::selectAt,t);
      float shade=1.f-.76f*sm(.1f,.832f,open);
      c.show("rn26_menu",f,W*shade);
      c.show("rn26_choice",f*P(.78f*(pick-1),.04f,.0032f)*S(1-.068f*confirm),W,1+1.32f*confirm);
      if(open<.5f){
         type(0,1.506f,2.051f,.384f,pick<.5f?U"メール":U"天気予報");
         type(0,-1.448f,1.586f,.271f,U"M E N U",letter::Tube);
      }
   }
   if(open<.002f)return;
   // 选中后从中央键展开，表头与尾部的软键始终固定在机身上。
   f=f*P(0,.04f*(1-open),.0061f)*S(.283f+.717f*open,.205f+.795f*open,1);
   c.show("rn26_forecast",f);
   auto pixel=[&](float x,float y,float w,float h,V color,float angle=0){
      c.show("rn26_px",f*P(x,y,.0012f)*RZ(angle)*S(w,h,1),color);
   };
   type(0,1.417f,2.296f,.411f,U"明日の天気");
   type(-.688f,.90f,.96f,.232f,U"東京",letter::Tube);
   type(.534f,.90f,1.287f,.217f,U"秋葉原");
   type(.504f,.471f,1.304f,.286f,U"降水確率");
   type(.478f,-.019f,1.289f,.618f,U"90%",letter::Amber);
   // 两层云错开漂移，不同远近的雨丝交替落下，在分时栏上方收尾。
   float d=t-meteo::selectAt;
   c.show("rn26_cloud",f*P(-.719f+.081f*sinf(d*2.43f),.268f,.0021f)*S(1.2f,1.18f,1),rgb(0x669cbc));
   c.show("rn26_cloud",f*P(-.597f-.043f*cosf(d*2.86f),.153f,.0027f)*S(1.25f,1.23f,1));
   for(int i=0;i<7;++i){
      float u=frac(d*(i%2?1.91f:2.39f)+.293f*i);
      float h=(.134f+.082f*(i%2))*sm(0,.27f,u)*(1-sm(.68f,1,u));
      if(h>.001f)pixel(-.876f+.105f*i-.113f*u,.069f-.443f*u,i%2?.043f:.027f,h,
                       i%2?rgb(0x67d8ff):rgb(0x4596dc),-.289f);
   }
   constexpr float arrive[]={26.386f,26.741f,27.071f},chance[]={.70f,.90f,.80f};
   for(int k=0;k<3;k++){
      float x=(k-1)*.823f,progress=sm(arrive[k],arrive[k]+.421f,t);
      float w=.632f*chance[k]*progress;
      type(x,-.679f,.703f,.229f,k==0?U"06:00":k==1?U"12:00":U"18:00");
      type(x,-1.036f,.682f,.31f,k==0?U"70%":k==1?U"90%":U"80%",letter::Tube);
      pixel(x,-1.282f,.632f,.066f,rgb(0x254663));
      if(w>.001f)c.show("rn26_px",f*P(x-.316f+.5f*w,-1.282f,.0016f)*S(w,.066f,1),
                        k==1?rgb(0xff9e39):rgb(0x58c4e2));
   }
   type(0,-1.571f,2.168f,.171f,U"最高  11℃   最低  6℃");
}
} // namespace season
