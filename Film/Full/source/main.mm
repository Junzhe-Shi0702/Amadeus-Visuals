#include "renderer.hpp"
#include "../../source/movie.hpp"
#include "album.hpp"
#include "full.hpp"
#include "gallery.inc"
#include "observer.hpp"
#include <sstream>
#include <memory>
namespace fs=std::filesystem;
struct Options{
 int w=1280,quality=1,spp=2,first=0,last=14220,stride=1,kbps=44000,rate=60;
 int model=-1,debug=0;
 float shutter=.49;
 string out="review/test",ext=".jpg";vector<int> frames;
 bool album=false,flat=false,assets=false,local=false;int angle=0;
 explicit Options(int argc,const char**argv){
  for(int i=1;i<argc;i++){
    string k=argv[i];
    if(k=="-album"){album=true;continue;}
    if(k=="-excerpt"){local=true;continue;}
    if(k=="-flat"){flat=true;continue;}
    if(k=="-models"){assets=true;continue;}
    if(k=="-debug"){debug=1;continue;}
    if(i+1==argc)throw std::runtime_error("缺少参数");
    string v=argv[++i];int n=atoi(v.c_str());
    if(k=="-w")w=n;else if(k=="-q")quality=n;else if(k=="-n")spp=n;else if(k=="-out")out=v;
    else if(k=="-from")first=n;else if(k=="-to")last=n;else if(k=="-step")stride=n;
    else if(k=="-kbps")kbps=n;else if(k=="-fps")rate=n;else if(k=="-angle")angle=n;
    else if(k=="-shutter")shutter=atof(v.c_str());else if(k=="-ext")ext=v;
    else if(k=="-at"||k=="-frames"){
     std::istringstream ss(v);string x;
     while(std::getline(ss,x,','))frames.push_back((int)lround(atof(x.c_str())*(k=="-at"?60.:1.)));
    }else throw std::runtime_error("未知参数"+k);
  }
  if(w%32||w<160||w>5760||quality>3||quality<0||spp<1||spp>20||first<0||last>14220||first>=last||stride<1||rate<1||rate>60||60%rate)throw std::runtime_error("渲染参数越界");
  if((assets||album)&&frames.empty())for(int i=1;i<=collection::count;i++)frames.push_back(i);
  if(stride>1&&!assets&&frames.empty())for(int i=first;i<last;i+=stride)frames.push_back(i);
 }
};
static double now(){return std::chrono::duration_cast<std::chrono::duration<double>>(std::chrono::steady_clock::now().time_since_epoch()).count();}
static int run(Options& o){
 double init=now();longplay::Story film;film.init();if(o.album||o.assets)collection::prepare(film);film.c.stats();
 auto pathCheck=[](const string& name){
   auto p=fs::absolute(name).lexically_normal(),root=fs::current_path();
   auto rel=fs::relative(p,root);string folder=rel.begin()->string();
   if(folder!="review"&&folder!="Deliver"&&folder!="build"&&folder!="art"&&folder!="checks")throw std::runtime_error("请写入本工程的输出目录");
   if(fs::exists(p))throw std::runtime_error("已存在的输出请另存版本 "+name);
   fs::create_directories(p.parent_path());
 };
#ifdef MODELS
 if(o.album){
   if(fs::exists(o.out+"/manifest.json"))throw std::runtime_error("已有同名模型清单");
   album::Export exporter(o.out);
   for(auto k:o.frames){collection::pose(film,k,0);exporter.save(film.c,k,collection::label(k));}
   exporter.close();return 0;
 }
#endif
 int h=o.w*9/16;Renderer render(o.w,h,o.quality);render.load(film.c);
 int force=-1;int currentAsset=0;std::unique_ptr<Observer> observer;int observedFrame=0;
 auto fn=[&](float t,float center,V2 jitter){
    Stage s;
#ifdef MODELS
    if(o.assets)s=collection::pose(film,currentAsset,o.angle);
    else
#endif
    s=film.frame(t,center,force);
    if(observer){
       observer->visit(film.c,observedFrame);
       if(observedFrame>=6413&&observedFrame<6483)observer->plates["MAH_AMB_closed"].insert(observedFrame);
    }
    if(s.other.y>1.51f)render.cityFrame=film.surface.pack(o.w,h,t,jitter,film.track.at(center));
    if(o.debug){s.bloom=0;s.streak=0;s.shafts=0;s.aperture=0;s.fringe=0;s.grain=0;}
    return std::make_pair(&film.c,s.pack(o.w,h,t,jitter,film.track.at(center)));
 };
 auto photo=[&](int f){
    force=-1;
    if(o.assets){
      currentAsset=f;render.render(fn,o.spp,900,0);return;
    }
    auto m=longplay::joint(f);
    if(!o.flat&&m.kind>=5){
        render.preparePlates();
        bool tunnel=m.kind==12||(m.kind==7&&f>=5564&&f<5808);
        bool inside=(m.kind==7&&f>=5599&&f<5808)||(m.kind==12&&f>=13665);
        // 推过瞳孔后，整幅画面只用一台物理相机，不生成额外会谈室平面。
        if(inside)force=-m.kind;
        render.render(fn,o.spp,f,tunnel?0:o.shutter,render.exitPlate);
        force=-1;
        if(tunnel&&!inside){
           force=-m.kind;
           render.render(fn,o.spp,f,0,render.enterPlate);
           force=-1;
        }
        if(observer){
           if(m.kind==5){observer->plates["SG0_EV023A"].insert(f);observer->plates["BG11A5"].insert(f);}
           if(m.kind==6&&f>=3954&&f<4274)for(auto k:{"ev_k018a","ev_k018b","ev_k018c"})observer->plates[k].insert(f);
           if(m.kind==7&&f>=5621&&f<5739)observer->plates["CRS_JLE_06_0"].insert(f);
           if(m.kind==11){
              if(f<11170)for(auto k:{"OKA_CME","BG01A"})observer->plates[k].insert(f);
              else if(f>=11190&&f<11236)for(auto k:{"SG0_EV005B","Amadeus_原标记"})observer->plates[k].insert(f);
              else if(f>=11255&&f<11308)for(auto k:{"CRS_JLD_01_0","CRS_JLD_01_1"})observer->plates[k].insert(f);
           }
           if(m.kind==8)observer->plates["SG0_EV048A"].insert(f);
           if(m.kind==9)for(auto k:{"BG11E3","BG11E7"})observer->plates[k].insert(f);
        }
        render.dream(m,f);
    }else if(o.flat||m.enter<1||(o.local&&(m.frame<=o.first||m.frame>=o.last))){
        render.render(fn,o.spp,f,o.shutter);
    }else{
        // 两侧曝光锁在同一帧。只移动两块画面的接缝，退场时再整体平移。
        int pictureFrame=m.kind==3?10016:f;
        render.preparePlates();force=m.enter-1;render.render(fn,o.spp,pictureFrame,o.shutter,render.exitPlate);
        force=m.enter;render.render(fn,o.spp,pictureFrame,o.shutter,render.enterPlate);
        if(m.kind==3&&f>=10096){
            force=longplay::Outside;
            render.render(fn,o.spp,f,o.shutter,render.roof05m());
        }
        render.join(m,f);force=-1;
    }
 };
 double start=now();fprintf(stderr,"准备 %.3f 秒\n",start-init);
 if(!o.frames.empty()){
   for(int f:o.frames)@autoreleasepool{
    if(f<0||f>=14220)throw std::runtime_error("请检查帧号");
    string path=o.out+"-"+std::to_string(f)+o.ext;
    pathCheck(path);photo(f);render.image(path);
   }
   fprintf(stderr,"%zu 张 %.3f 秒\n",o.frames.size(),now()-start);return 0;
 }
 pathCheck(o.out);
 int step=60/o.rate;
 int count=0;
 {
  observer=std::make_unique<Observer>(o.out);
  Movie movie(o.out,o.w,h,o.rate,o.kbps,false);
  for(int f=o.first;f<o.last;f+=step)@autoreleasepool{
   observedFrame=f;photo(f);observer->read(render.readback.contents,render.stride,o.w,h,f);movie.add(render.readback.contents,render.stride,count++);
   if(count%300==0||f==o.last-1){fprintf(stderr,"帧 %d  %.3f 秒  %.2f 张/秒\n",f,now()-start,count/(now()-start));fflush(stderr);}
  }
 }
 fprintf(stderr,"写入 %d 帧 %.3f 秒 %.2f 张/秒\n",count,now()-start,count/(now()-start));return 0;
}
int main(int argc,const char** argv){
 @autoreleasepool{
  try{Options o(argc,argv);return run(o);}
  catch(const std::exception& e){fprintf(stderr,"%s\n",e.what());return 1;}
 }
}
