#pragma once
#include "../../source/stage.hpp"
namespace longplay{
constexpr int length=14281;
struct Audio {
 vector<Music> dynamics;
 vector<std::array<float,49>> traces;
 Audio(){
  dynamics.resize(length);traces.resize(length);
  std::ifstream stream("score/dynamics.bin",std::ios::binary);
  if(!stream.read((char*)dynamics.data(),length*sizeof(Music)))throw std::runtime_error("完整录音动态表缺失");
  std::ifstream trace("score/handset-full.bin",std::ios::binary);
  if(!trace.read((char*)traces.data(),length*49*4))throw std::runtime_error("时间波形表缺失");
 }
 Music at(float t) const{return dynamics[std::clamp(int(roundf(t*60)),0,length-1)];}
 const float* waveform(float t) const{return traces[std::clamp(int(roundf(t*60)),0,length-1)].data();}
};
struct Tock{float t,peak;int band,i;};
#include "taps.inc"
inline float accent(float t,float decay=.081f,int band=-1){
 auto it=std::lower_bound(std::begin(accents),std::end(accents),t-.87f,[](Tock k,float x){return k.t<x;});
 float g=0;
 for(;it!=std::end(accents)&&it->t<t+.005f;++it){
   if(band>=0&&it->band!=band)continue;
   g=std::max(g, it->peak*expf(-std::max(0.f,t-it->t)/decay));
 }
 return sat(g);
}
}
