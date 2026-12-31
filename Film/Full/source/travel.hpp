#pragma once
#include "cels.hpp"
namespace travel {
inline T inverse(const T& t){
  T v=t.normal();T a{V{v.x.x,v.y.x,v.z.x},V{v.x.y,v.y.y,v.z.y},V{v.x.z,v.y.z,v.z.z}};
  a.p=-a.v(t.p);return a;
}
inline void move(Item& i,T t){
  i.x.xyz=t.v(i.x.xyz);i.y.xyz=t.v(i.y.xyz);i.z.xyz=t.v(i.z.xyz);i.p.xyz=t.pt(i.p.xyz);
}
struct Set{
 Cast& c;vector<int> count;
 Set(Cast& graph):c(graph){count.reserve(c.all.size());for(auto& ob:c.all)count.push_back(ob.inst.size());}
 template<class F>void each(F f){
  int j=0;for(auto& ob:c.all){int n=count[j++];for(int k=n;k<int(ob.inst.size());++k)f(ob.name,ob.inst[k]);}
 }
 void put(T t){each([&](const string&,Item& i){move(i,t);});}
 void pose(Stage& s,T t){
   put(t);auto scale=len(t.x);
   s.eye=t.pt(s.eye);s.look=t.pt(s.look);s.up=unit(t.v(s.up));s.sun=unit(t.v(s.sun));
   s.aimShadow=t.pt(s.aimShadow);s.span*=scale;
   for(int k=0;k<3;k++){s.lamp[k]=t.pt(s.lamp[k]);s.lr[k]*=scale;}
   if(s.focus>0)s.focus*=scale;
   s.depth/=scale;s.aperture*=scale;
 }
};
inline Stage track(const Stage& a,const Stage& b,float h,V step,float bank=0,float lag=0){
 if(h<.000001f)return a;
 if(h>.999999f)return b;
 float p=inout(h),q=inout(h-lag*sinf(h*piF)),crest=4*p*(1-p);
 Stage s=a;
 s.eye=mix(a.eye,b.eye,p)+step*crest;
 s.look=mix(a.look,b.look,q);
 s.up=unit(mix(a.up,b.up,p));s.sun=unit(mix(a.sun,b.sun,p));s.fov=mix(a.fov,b.fov,p)+2.4f*crest;
 s.bank=mix(a.bank,b.bank,p)+deg*bank*crest;
 #define RIDE(x) s.x=mix(a.x,b.x,p)
 RIDE(span);RIDE(aimShadow);RIDE(key);RIDE(sky);RIDE(horizon);RIDE(fog);RIDE(halo);
 RIDE(env);RIDE(aperture);RIDE(exposed);RIDE(keyPower);RIDE(bloom);RIDE(shafts);RIDE(brilliance);
 RIDE(vignette);RIDE(depth);RIDE(streak);RIDE(grain);RIDE(fringe);RIDE(contrast);RIDE(echo);
 for(int k=0;k<3;k++){RIDE(lamp[k]);RIDE(radiance[k]);RIDE(lr[k]);}
 #undef RIDE
 s.focus=len(s.look-s.eye)+mix(a.focus>0?a.focus-len(a.look-a.eye):0.f,b.focus>0?b.focus-len(b.look-b.eye):0.f,p);
 s.impact=mix(a.impact,b.impact,p);
 s.span+=len(a.look-b.look)*crest*.31f;
 s.aperture*=1-.21f*crest;
 s.other=p<.5f?a.other:b.other;s.other.y=std::max(a.other.y,b.other.y);
 s.ages=mix(a.ages,b.ages,p);s.glow=mix(a.glow,b.glow,p);
 return s;
}
inline void line(Cast& c,V p,V q,float w,V color,float glow=1.f){
 if(len(q-p)<.0001f||w<=0)return;
 c.show("film_ray",between(p,q)*S(w,w,1.01f),color,glow);
}
inline void speck(Cast& c,V p,float r,V color,float glow=1){
 if(r>.00001f)c.show("film_fleck",P(p)*S(r),color,glow);
}
}
