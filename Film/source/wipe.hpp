#pragma once
#include "geometry.hpp"
namespace cut {
struct Cue {const char* name; int matte,duration,dir;};
#include "cuts.inc"
inline int which(int frame){return std::clamp(int(std::upper_bound(cuts,cuts+EndShot,frame)-cuts)-1,0,int(EndShot)-1);}
}
struct Join {int matte;float x,y,angle;unsigned tint;float softness;};
struct Match {int frame=-1;Join link{};float progress=-1;int enter=-1;};
struct JoinUniform{Q control,anchor,hue;};
inline Match transition(int frame){
 using namespace cut;
 int a=which(frame);
 for(int i:{a,a+1}){
   if(i==0||i>=EndShot||cues[i].matte==0)continue;
   int n=cues[i].duration;
   float rt=(frame-cuts[i]+n/2+.5f)/n;
   if(rt>0&&rt<1){
    float angle=i%2?.265f:-.196f;
    return {cuts[i],{cues[i].matte,.5,.5,angle,(i%2?0xff582du:0xc6fafbu),1},rt,i};
   }
 }
 return {};
}
