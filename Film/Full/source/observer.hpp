#pragma once
#include <string>
#include <cstdio>
#include <fstream>
#include <cstdint>
#include <vector>
#include <set>
// Linear-time inspection of the frame that is actually sent to the writer.
// One averaged pixel per 12x12 (1080) or 24x24 (2160) region, no frame files.
struct Observer{
 static constexpr int cols=160,rows=90;
 struct RGB{int r,g,b;};
 std::vector<RGB> last=std::vector<RGB>(cols*rows);
 std::ofstream csv,appearance;
 bool seen=false;
 std::map<std::string,std::set<int>> plates;
 explicit Observer(const std::string& path){
   csv.open(path+".frame.csv");appearance.open(path+".plates.csv");
   if(!csv||!appearance)throw std::runtime_error("无法建立镜头核验文件");
   csv<<"frame,sec,Y,stdev,delta,dY,blackPct,whitePct,low,high\n";
   appearance<<"plate,first,last,sampledFrames\n";
 }
 void visit(const Cast& cast,int index){
    for(auto& obj:cast.all)if(!obj.inst.empty()&&obj.name.starts_with("~cel#")){
       auto key=obj.name.substr(5);key=key.substr(0,key.find('!'));
       plates[key].insert(index);
    }
 }
 float before=0;
 void read(const void* buffer,int stride,int w,int h,int index){
   auto data=(const uint8_t*)buffer;
   double y=0,y2=0,dist=0;
   int dark=0,white=0,lo=255,hi=0;
   for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
     int b=0,g=0,r=0;
     for(int v:{1,3,5,7}){
       int row=(8*j+v)*h/(rows*8);
       for(int q:{1,3,5,7}){
          const uint8_t* p=data+row*stride+4*((8*i+q)*w/(cols*8));
          b+=p[0];g+=p[1];r+=p[2];
       }
     }
     int k=i+j*cols;
     auto& ref=last[k];dist+=abs(ref.b-b)+abs(ref.g-g)+abs(ref.r-r);
     ref={r,g,b};
     int f=(54*r+183*g+19*b+2048)>>12;
     y+=f;y2+=f*f;
     dark+=f<3;white+=f>251;lo=std::min(lo,f);hi=std::max(hi,f);
   }
   double n=cols*rows,mu=y/n,sd=std::sqrt(std::max(0.,y2/n-mu*mu));
   char row[256];
   std::snprintf(row,sizeof(row),"%d,%.6f,%.4f,%.4f,%.4f,%.4f,%.5f,%.5f,%d,%d\n",index,index/60.,mu,sd,seen?dist/(n*48.):0,seen?mu-before:0,100*dark/n,100*white/n,lo,hi);
   csv<<row;if(index%120==0)csv.flush();
   before=mu;seen=true;
 }
 ~Observer(){
   for(auto& [key,times]:plates){
      int first=-1,prev=-1,count=0;
      auto write=[&]{if(first>=0)appearance<<key<<","<<first<<","<<prev<<","<<count<<"\n";};
      for(int f:times){
        if(first<0||f>prev+1){write();first=f;count=0;}
        count++;prev=f;
      }
      write();
   }
 }
};
