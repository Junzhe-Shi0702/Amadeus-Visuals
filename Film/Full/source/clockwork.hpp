#pragma once
#include "../../source/geometry.hpp"
namespace longplay {
struct Seam {int span;};
struct ExposureCue{int frame=-1;float progress=0;int enter=-1,kind=0;};
#include "plan.inc"
inline int partAt(int frame){
 return std::clamp(int(std::upper_bound(start,start+count,frame)-start)-1,0,int(count)-1);
}
inline ExposureCue joint(int frame){
 // 模式 3 保留两台人物机和天台机。模式 4 同时处理两台实体机位，7 进入屏内。
 struct Lap{int a,b,shot,mode;};
 constexpr Lap work[]={{2787,3424,Portrait,5},{3424,3444,Net,2},{3854,3882,Promise,1},{3954,4276,Promise,6},
                       {5504,5809,Familiar,7},{5860,5910,NewName,4},{5910,5948,Cup,4},{6272,6365,Maho,8},{6411,6483,Correction,4},{7770,7798,Salieri,4},{8071,8593,Ticket,9},{9102,9410,TrackEnd,10},{10016,10230,Companions,3},{11088,11317,Divergence,11},{13396,13456,Search,4},{13634,13730,Flight,12}};
 for(auto x:work)if(frame>=x.a&&frame<x.b)return {(x.a+x.b)/2,float(frame-x.a)/float(x.b-x.a-1),x.shot,x.mode};
 int k=partAt(frame);
 for(int i:{k,k+1}){
   if(i<1||i>=int(count))continue;
   int n=program[i].span;
   if(n<1)continue;
   int age=frame-start[i]+n/2;
   if(age>=0&&age<n)return {start[i],(age+.5f)/n,i};
 }
 return {};
}
}
