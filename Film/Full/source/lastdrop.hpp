#pragma once
#include "weatherplay.hpp"
#include "glass.hpp"
#include "labstreet.hpp"
#include "puzzle.hpp"
#include "travel.hpp"

// 手里的手机仍有轻微呼吸。把脱离点换算到报告坐标，再沿同一颗水滴下落。
namespace lastdrop {
constexpr float metre=20.f,phoneUnit=.0247f*metre,cover=.544f+.061f;
constexpr float turn=45.427f,arrive=46.134f,detach=46.308f;
constexpr float clearStreet=46.092f,clearPhone=46.473f;
inline T stopped(){return P(-.142f,4.894f,-.131f)*RY(-.393f)*RX(-.795f)*RZ(-.021f)*S(phoneUnit);}
inline T toStreet(float t){return shelter::handset(t)*travel::inverse(stopped());}
inline T handle(float){return stopped();}
inline V lip(){return stopped().pt({-.89f,-2.846f,.224f});}
constexpr float g=9.81f*metre,initial=.841f,radius=.066f;
inline float flight(){return (sqrtf(sq(initial)+2.f*g*(lip().y-cover-radius))-initial)/g;}
inline float impact(){return detach+flight();}
inline V fall(float t){
 float d=std::clamp(t-detach,0.f,flight());
 return lip()+V{-.126f,-initial,.403f}*d-Y*(g*.5f*d*d);
}
inline void roll(Item& it,T ph,float t){
 float move=sm(turn,46.111f,t),run=sm(45.975f,46.269f,t),edge=sm(46.215f,detach,t);
 float x=-.195f-.695f*move;
 float y=-1.288f-.436f*move-.946f*run-.176f*edge;
 float z=shelter::glassZ+.00045f+.0277f*sm(45.994f,46.079f,t)-.00615f*edge;
 float r=.218f*.84f;
 float neck=std::max(.001f,1-sm(46.249f,detach,t));
 T q=ph*P(x,y+.092f*(1-neck),z)*S(mix(r,.137f,edge)*neck,mix(r*1.53f,.183f,edge)*neck,mix(.113f,.182f,edge)*neck);
 it.x.xyz=q.x;it.y.xyz=q.y;it.z.xyz=q.z;it.p.xyz=q.p;
}
inline void water(Cast& c,float t){
 if(t<detach){
   float load=sm(46.231f,detach,t);
   if(load>.001f){
     V p=handle(t).pt({-.89f,-2.573f-.273f*load,.278f-.054f*load});
     float w=radius*load/sqrtf(1.36f);
     c.show("~em28_bead",P(p)*S(w,1.36f*radius*load,w));
   }
   return;
 }
 if(t<impact()){
   float k=1.f+.36f*(1-sm(detach,detach+.069f,t));
   float w=radius/sqrtf(k);
   c.show("~em28_bead",P(fall(t))*S(w,radius*k,w));
   return;
 }
 float age=t-impact(),a=sm(0,.047f,age);
 float r=.071f+.083f*a+.038f*expf(-age*17.4f)*sinf(age*68.f);
 V p=fall(t);p.y=cover+.00065f;
 T plane=P(p)*RX(-piF*.5f);
 c.show("~em28_water",plane*S(r*1.058f,r,.151f-.106f*a),W,1,0,0,age,742);
 if(age<.146f){
   float wave=.078f+.107f*sm(0,.125f,age);
   float w=.013f*(1-sm(.018f,.141f,age));
   if(w>.0001f)c.show("~em28_ring",plane*P(0,0,.002f)*S(wave,wave,w),W,.49f,0,0,age);
   for(int i=0;i<8;i++){
     float v=.64f+.92f*rnd(71+i),speed=.87f+2.36f*rnd(95+i);
     float h=age*(speed*3.44f-.5f*g*age);
     if(h<=0)continue;
     V p=polar(i*tau/8+.309f*rnd(i+63))*(.087f+age*(1.46f+v));
     float d=.0076f+.011f*rnd(117+i);
     c.show("~em28_bead",plane*P(p+h*Z)*S(d,d,d*1.13f));
   }
 }
}
inline void play(Cast& c,Stage& s,float t,Music m){
 if(t<turn){shelter::longTake(c,s,t,m);blocklab::replaceStreet(c);return;}
 if(t>=46.802f){puzzle::play(c,s,t,m);water(c,t);return;}
 travel::Set scene(c);
 Stage rain;
 shelter::longTake(c,rain,t,m);
 if(t<clearStreet)blocklab::replaceStreet(c);
 T ph=handle(t);
 T street=toStreet(t);
 scene.pose(rain,travel::inverse(street));
 int j=0;
 for(auto& o:c.all){
    auto k=scene.count[j++];
    if(o.name=="~em28_water"&&int(o.inst.size())>k){
      if(t<detach)roll(o.inst[k],ph,t);
      else o.inst.erase(o.inst.begin()+k);
    }
    if(t>=clearPhone||(t>=clearStreet&&!(o.name.starts_with("lc01_")||o.name.starts_with("em28_")||
           o.name.starts_with("~em28_")||o.name=="~jp_type")))o.inst.resize(k);
 }
 // 先把字和水珠推成微距。取景边界全部在实体屏幕内，随后跟水离开下沿。
 Stage lid=rain;
 if(t>=clearStreet)puzzle::play(c,lid,t,m);
 water(c,t);
 // 最后一个字落下后，镜头才沿屏幕移向下沿。
 float down=sm(45.713f,46.073f,t);
 float tip=sm(46.106f,46.352f,t);
 V eye=mix(V{-.368f,-2.062f,1.762f},V{-1.29f,-2.702f,3.687f},tip);
 V aim=mix(V{-.359f,-2.066f,.204f},V{-.89f,-2.846f,.224f},tip);
 rain.eye=mix(rain.eye,ph.pt(eye),down);rain.look=mix(rain.look,ph.pt(aim),down);
 rain.fov=mix(rain.fov,39.45f+.48f*tip,down);rain.bank*=1-.914f*down;
 rain.focus=len(rain.eye-rain.look);
 Stage ride=rain;
 if(t>=detach){
   float d=t-detach;
   // 水珠触玻璃的一瞬速度归零，镜头在它落地前约三帧开始减速。
   float brake=impact()-.048f;
   float q=sat((t-brake)/.096f);
   float follow=t<brake?t:brake+.096f*q*(1-.5f*q);
   V p=fall(follow);
   ride.eye=stopped().pt(eye)+(p-lip())*.726f+V{-.417f,.163f,.209f}*sm(0,.185f,d);
   ride.look=p+(stopped().pt(aim)-lip());
   ride.up=unit(stopped().y);
   ride.focus=len(ride.look-ride.eye);
 }
 // 按与焦面的距离配速，过水珠的切平面后移向玻璃上的署名。
 float zoom=ramp(46.427f,46.722f,t);
 s=travel::track(ride,lid,ramp(46.051f,46.542f,t),O);
 V warm=fall(impact())+V{-.149f,.367f,.195f};
 float hit=sm(46.433f,impact()+.024f,t)*(1-sm(impact()+.034f,46.789f,t));
 s.point(2,mix(s.lamp[2],mix(warm,V{-3.475f,1.278f,2.87f},sm(impact()+.024f,46.765f,t)),hit),
       mix(s.radiance[2],rgb(0xffac65)*3.71f,hit),mix(s.lr[2],.842f,hit));
 float k=sm(zoom);
 float a=len(ride.eye-ride.look),b=len(lid.eye-lid.look);
 float w=fabsf(a-b)<.0001f?k:(expf(mix(logf(a),logf(b),k))-a)/(b-a);
 s.eye=mix(ride.eye,lid.eye,w);s.look=mix(ride.look,lid.look,w);
 s.up=unit(mix(ride.up,lid.up,k));s.bank=mix(ride.bank,lid.bank,k);
 s.focus=len(s.eye-s.look);
 s.fov=mix(ride.fov,lid.fov,k)+3.97f*sinf(piF*k);
 s.aimShadow=mix(ph.p,lid.aimShadow,sm(46.144f,46.549f,t));
 s.ages=t<clearStreet?rain.ages:lid.ages;
 // 雨街的地砖由米制世界坐标着色。移出下沿后把机位、物件、灯按相同倍率归入实验台坐标。
 float native=1-sm(46.424f,46.561f,t);
 if(native>=1)scene.pose(s,street);
 else if(native>0){
    T orient=face(mix(Z,unit(street.z),native),unit(mix(Y,unit(street.y),native)));
    scene.pose(s,P(street.p*native)*orient*S(powf(1.f/metre,native)));
 }
}
}
