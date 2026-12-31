#pragma once
#include "cafe_05l.hpp"
// 同一册神经科学会资料。只拆 05m 原有左右页、背板和托纸，不另造一册书。
// 后半场的原右杯、右页与事件视界继续用 proofsheet::frame()；新左图反投影左杯。
namespace notes05n {
inline T page(){return maho::leftRight(0)*P(0,-.487f,.023f)*RZ(proofsheet::sheetRoll);}
inline T origin(){
   T seat=cafe05l::registerCup()*P(-2.356f,.038f,cafe05l::lip);
   return {unit(seat.x),unit(seat.y),unit(seat.z),seat.p};
}
inline T hinge(float f,float delay){
    float x=ramp(6040.f+delay,6104.f+delay,f);
    float a=piF*(1.f-(.793f*sm(x)+.207f*inout(x)));
    float fall=std::max(.0f,f-6104.f-delay);
    float spring=.009f*expf(-.239f*fall)*sinf(.47f*fall)*(1-sm(6117.f,6124.f,f));
    T joint=maho::ledger()*P(0,0,.188f);
    return joint*RY(-a-spring)*travel::inverse(joint);
}
inline V branch(float u,float side){
    float v=sm(.226f,.894f,u);
    return V{-.157f+1.361f*u,.031f*sinf(8.2f*u)*sinf(piF*u)+side*.346f*v,0};
}
inline Geo sketch(){
   using namespace proofsheet;
   Geo g=diagrams(true);
   T p=travel::inverse(page())*origin()*P(0,0,.0014f);
   // 两个观察端来自同一段记忆。旧右页圆规的颜色与线宽沿用在左侧，轨迹从圈内分开。
   for(float r:{.522f,.442f,.234f,.109f}){
      stroke(g,p,[=](float u){
        float a=tau*u-.27f;
        return polar(a)*(r+.0018f*sinf(7*a)+.0012f*sinf(11*a));
      },r==.234f?ink:blue,r==.234f?.00374f:.0024f,162,.23f);
   }
   for(int j=0;j<34;j++){
       float a=tau*j/34.f;
       pen(g,p,polar(a)*.445f,polar(a)*(j%4?.473f:.507f),.00189f,pencil);
   }
   for(int j=0;j<58;j++){
       float a=tau*rnd(71+j);
       V center=polar(a)*(.128f+.275f*rnd(338+j));
       T node=p*P(center);
       arc(g,node,.009f+.018f*rnd(638+j),0,tau,blue,.0024f,14);
       if(j%3==0)pen(g,p,center,center*.75f+polar(a+.422f)*.058f,.0014f,blue);
   }
   for(float d:{-1.f,1.f}){
      T q=p*P(branch(1,d)+Z*.00041f);
      for(float r:{.119f,.085f})arc(g,q,r,0,tau,ink,.0027f,55);
      g.disc(q,.024f,.0011f,d>0?blue:maho::stain,18);
      stroke(g,p,[=](float u){return branch(u,d);},pencil,.0037f,91,.433f);
      for(int i=2;i<22;i++){
          float u=i/23.f;
          V a=branch(u,d);
          pen(g,p,a-V{0,.016f,0},a+V{0,.016f,0},.00137f,pencil);
      }
      pen(g,p,branch(.493f,d),branch(1,d)+V{.094f,-d*.197f,0},.0014f,pencil);
   }
   pen(g,p,V{-.499f,0,0},V{1.258f,0,0},.0014f,ink);
   pen(g,p,V{0,-.517f,0},V{0,.548f,0},.0014f,ink);
   for(float d:{-1.f,1.f}){
       T q=p*P(.715f,d*.114f,0);
       stroke(g,q,[=](float u){return V{u*.51f,.038f*sinf(u*4*piF)*sinf(piF*u)*d,0};},blue,.0033f,58);
   }
   return g;
}
inline void build(Cast& c){
   c.make("notes05n_fixed",maho::model::ledgerPages(0));
   c.make("notes05n_rising",maho::model::ledgerPages(1));
   Geo board,fly;
   board.box(maho::ledger()*P(1.1875f,0,.031f),{2.375f,3.36f,.057f},maho::cloth,.021f);
   // 纸束之间的空气先从近角排出。三片薄纸依次经过同一组装订环，最终归到纸束内。
   T base=maho::ledger()*P(1.164f,0,.071f);
   fly.box(base,{2.195f,3.152f,.004f},maho::stock,.0017f);
   for(float s:{1.f,-1.f}){
      T q=base*P(0,0,.0022f*s)*RY(s>0?0:piF);
      for(int k=0;k<19;k++)maho::model::line(fly,q,0,-1.307f+.142f*k,1.898f,.0041f,maho::faded);
      maho::model::line(fly,q,-.776f,0,.006f,2.951f,maho::carmine);
   }
   c.make("notes05n_cover",std::move(board));c.make("notes05n_leaves",std::move(fly));
   c.make("notes05n_branch",sketch());
}
inline void unfold(Cast& c,float t){
    float f=t*60;
    c.all.at(c.names.at("mh30_ledger")).inst.clear();
    c.show("notes05n_fixed");c.show("notes05n_cover",hinge(f,0));
    for(int j=0;j<3;j++)c.show("notes05n_leaves",hinge(f,1.9f+j*2.12f)*P(0,0,.0051f*j));
    auto half=hinge(f,8.32f);
    c.show("notes05n_rising",half);
    letter::put(c,maho::heading(t),U"神経科学会",letter::Paper,.156f);
    letter::put(c,maho::name(0,t),U"比屋定 真帆",letter::Paper,.155f);
    letter::put(c,half*maho::name(1,t),U"牧瀬 紅莉栖",letter::Paper,.155f);
}
inline void comparison(Cast& c,float t){
    float f=t*60.f;
    T q=page();c.show("notes05n_branch",q);
    T title=q*P(0,.702f,.006f);
    letter::put(c,title*S(1.713f),U"Amadeus    記憶の分岐",letter::Paper,.068f);
    letter::put(c,q*P(0,-.678f,.006f)*S(1.58f),U"同一の記憶   →   A / B",letter::Paper,.055f);
    T o=origin();
    for(float side:{-1.f,1.f}){
       letter::put(c,o*P(.946f,side*.426f,.005f)*S(.119f),side>0?U"A":U"B",letter::Paper,.831f);
       float progress=.431f*ramp(6482,6569,f)+.569f*sm(6482,6569,f);
       float tip=sm(6479.f,6488.f,f)*(1.f-sm(6573.f,6590.f,f));
       V color=side>0?rgb(0x164965):rgb(0x206d74),energy=side>0?rgb(0x5cc9de):rgb(0x65d3a6);
       for(int k=0;k<93;k++){
          float u=k/93.f;if(u>=progress)break;
          V a=branch(u,side),b=branch(std::min((k+1)/93.f,progress),side);
          if(len(b-a)<.00001f)continue;
          T line=between(a,b,.00517f+.0016f*rnd(k+39))*S(1,1,1.117f);
          c.show("pf_pen",o*P(0,0,.0047f)*S(1,1,.61f)*line,color);
          float recent=1.f-sm(.0f,.129f,progress-u);
          if(recent>.001f)c.show("~pf_tick",o*P(0,0,.0065f)*line,energy,.667f*recent*tip);
       }
       if(tip>.001f){
          V a=branch(progress,side);
          c.show("pf_ink",o*P(a+Z*.006f)*S(.026f,.026f,.008f)*S(tip),color);
          c.show("~pf_mote",o*P(a+Z*.012f)*S(.017f,.017f,.006f)*S(tip),energy,1.436f);
       }
    }
}
}
