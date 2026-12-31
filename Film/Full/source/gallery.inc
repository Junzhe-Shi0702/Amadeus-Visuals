#pragma once
#include "full.hpp"

// 这份布置同时供图册、独立试镜和 Blender 导出使用。预建的零件不改变影片原网格。
// 调用次序为 Story::init、prepare、Renderer::load，之后每次 pose 会清空上一次的实例。
namespace collection {
inline constexpr int count=42;
inline constexpr const char* names[]={
 "楼梯口与长伞","檐下雨冠与湿鞋印","左侧举起的红色手机与草稿","研究室空座与来电","实验席记录与纪念夹",
 "双座舱与行程机","山手线 E231 系头车","停电街区与废弃记录","摄录机与录音台","记忆读出器与来访证",
 "大檜山楼与研究室","秋叶原站钟","年月轮与棘爪","双半球与神经束","会话终端与拾音头",
 "两份录像与收件机","单座舱与备用电池"};
static_assert(std::size(names)+std::size(art::names)==count);
inline const char* label(int k){
 if(k<=0||k>count)throw std::runtime_error("模型编号不在 1–42 内");
 return k<=25?art::names[k-1]:names[k-26];
}
inline T inverse(T t){
 auto n=t.normal();
 T b{V{n.x.x,n.y.x,n.z.x},V{n.x.y,n.y.y,n.z.y},V{n.x.z,n.y.z,n.z.z}};
 b.p=-b.v(t.p);return b;
}
inline T xf(const Item& i){return {i.x.xyz,i.y.xyz,i.z.xyz,i.p.xyz};}
inline void place(Item& i,T pose){
 T a=pose*xf(i);i.x.xyz=a.x;i.y.xyz=a.y;i.z.xyz=a.z;i.p.xyz=a.p;
}
inline auto& instances(Cast& c,const string& s){return c.all[c.names.at(s)].inst;}
inline void omit(Cast& c,std::initializer_list<const char*> list){for(auto s:list)instances(c,s).clear();}
template<class F>inline void retain(Cast& c,F test){
 for(auto& o:c.all)if(!o.inst.empty()&&!test(o.name))o.inst.clear();
}
inline void moveAll(Cast& c,T p){for(auto& o:c.all)for(auto& v:o.inst)place(v,p);}
template<class F>inline Geo isolated(const Geo& src,F keep){
 Geo out;vector<int> index(src.v.size(),-1);
 for(size_t j=0;j<src.idx.size();j+=3){
  if(!keep(src.v[src.idx[j]].p.xyz)||!keep(src.v[src.idx[j+1]].p.xyz)||!keep(src.v[src.idx[j+2]].p.xyz))continue;
  for(int r=0;r<3;r++){
   unsigned n=src.idx[j+r];
   if(index[n]<0){index[n]=int(out.v.size());out.v.push_back(src.v[n]);}
   out.idx.push_back(unsigned(index[n]));
  }
 }
 return out;
}
inline void prepare(longplay::Story& story){
 auto& c=story.c;
 if(c.names.contains("album30_keeper"))return;
 // 沿用 27 号雨膜计算的三段鞋底曲线。把着色器中的轮廓变为可编辑的湿痕，
 // 不把原来的透明矩形代理面带进模型册。
 Geo print,street;
 auto distance=[](float x,float z){
  float toe=powf(powf(std::abs((x+.003f)/.053f),2.37f)+powf(std::abs((z+.068f)/.075f),2.37f),.422f);
  return std::min({toe,hypotf((x-.011f)/.036f,(z-.002f)/.077f),hypotf((x-.006f)/.043f,(z-.087f)/.054f)});
 };
 auto edge=[=](float z,float d){
  float lo=.005f,hi=.075f*d;
  for(int i=0;i<12;i++){
   float mid=.5f*(lo+hi);if(distance(mid,z)<1.f)lo=mid;else hi=mid;
  }
  return V{lo,.0018f,z};
 };
 print.patch([=](float u,float v){
   float z=.139f-v*.28f;return mix(edge(z,-1),edge(z,1),u);
 },4,76,Paint{rgb(0x173344),.228f,.171f});
 for(int j=0;j<23;j++){
  float z=-.128f+j*.0118f;
  for(float d:{-1.f,1.f})
   print.rod(V{.002f,.0025f,z},edge(z+.003f,d)+Y*.00072f,.00087f,rain::seal,4);
 }
 for(int j=0;j<10;j++)for(int i=0;i<4;i++){
  float z=.578f-.451f*j;
  street.block({(i-1.5f)*.451f,-.021f,z},{.449f,.042f,.449f},
     z<rain::lintel?Paint{rgb(0x486579),.197f,.228f}:rain::plaster.shade(.56f),.004f);
 }
 c.make("album27_sole",std::move(print));c.make("album27_paving",std::move(street));
 c.make("album27_rain",isolated(c.all.at(c.names.at("~rn27_streak")).geo,[](V p){
   return p.y>.012f&&p.y<2.1f&&std::abs(p.x)<.87f;
 }));
 // 板上的收信头与镜圈使用原始网格，分离大面积背板和供摄影穿越的景深通道。
 c.make("album39_receivers",isolated(c.all.at(c.names.at("cx_board")).geo,[](V p){
  return std::abs(p.x)>.478f&&std::abs(p.x)<1.756f&&p.y> -1.979f&&p.z> -33.654f&&p.z< -31.613f;
 }));
 // 两只纸杯与小奶球沿用正片的独立网格。
 c.make("album30_keeper",isolated(c.all.at(c.names.at("mh30_locker")).geo,[](V a){
  return std::abs(a.x)<3.17f&&std::abs(a.y)<2.181f&&a.z> -1.865f;
 }));
 // 两个独立取样窗展示第一次会话写入前后，保留可移动的像素与信号轨。
 Geo rim;auto frame=voices::display();
 rim.box(frame*P(0,0,-.085f),V{5.493f,3.166f,.148f},depart::gun,.051f);
 for(int d:{-1,1}){
  rim.box(frame*P(d*2.711f,0,.011f),V{.063f,3.017f,.084f},depart::steelwork,.016f);
  for(float y:{-1.284f,1.284f})depart::screw(rim,frame*P(d*2.711f,y,.053f),.022f);
 }
 c.make("album35_detector",std::move(rim));
 // 只保留舱足周围的整块铺面，邻楼和天台的外墙不占展架。
 Geo tiles;T grid=capsule::axis()*P(3.29f,0,-12.611f)*RY(.932f);
 for(int k=0;k<11;k++)for(int j=0;j<10;j++){
  T t=grid*P(-(k+.5f)*2.231f,-.043f,(j+.5f)*2.231f);
  if(hypotf(t.p.x+.489f,t.p.z-.43f)>4.448f)continue;
  tiles.box(t,{2.224f,.084f,2.224f},depart::tar.shade(.794f+.16f*rnd(114+k+27*j)),.004f);
 }
 c.make("album31_terrace",std::move(tiles));
}
inline void recordPanels(Cast& c,longplay::Story& story){
 for(int j=0;j<2;j++){
  float t=j?97.453f:95.736f;
  std::vector<size_t> before;for(auto& o:c.all)before.push_back(o.inst.size());
  c.show("album35_detector");voices::conversation(c,t,story.track.at(t));
  T view=P(0,j?-1.733f:1.733f,0)*inverse(voices::display());
  for(size_t k=0;k<c.all.size();k++){
   auto& list=c.all[k].inst;
   for(size_t n=before[k];n<list.size();n++)place(list[n],view);
  }
 }
}
inline void train(Cast& c,float t){
 // 只保留首节车和它自己的外壳、窗格、前灯，不复制远处车厢或市区。
 auto car=railpass::train(t);
 auto shift=inverse(car);
 retain(c,[](const string& s){
  return s=="sk09_coach"||s=="sk09_cab"||s=="rp37_bezel"||s=="rp37_trim"||
         s=="~rp37_glass"||s=="sk09_pantograph";
 });
 moveAll(c,shift);
 for(auto& o:c.all)if(o.inst.size()>1){
  auto& list=o.inst;
  std::erase_if(list,[](const Item& i){return std::abs(i.p.x)>10.2f;});
 }
 c.show("sk09_span");
 for(int i=-2;i<=2;i++)c.show("rp37_walk",P(i*4.202f,0,0));
 c.show("rp37_gantry",P(-7.713f,0,0));
 c.show("rp37_stripe",P(-7.713f,0,0),railpass::dusk(),.52f);
}
inline void clockpair(Cast& c,float t){
 railpass::station(c,t,.51f);railpass::clockReflections(c,t,.34f);
 retain(c,[](const string& s){
  return s.starts_with("rp37_hand")||s=="rp37_clock"||s=="rp37_optics"||s=="rp37_grips"||
         s=="cs20_carriage"||s=="cs20_contact"||s=="cs20_tail"||s=="cs20_head";
 });
 auto clock=inverse(skyline::viaduct()*P(railpass::dialPos)*RY(piF*.5f)),window=inverse(railpass::bay(t));
 for(auto& o:c.all){
  bool dial=o.name=="rp37_clock"||o.name.starts_with("rp37_hand");
  if(o.name=="cs20_head")std::erase_if(o.inst,[=](const Item& v){return len(window.pt(v.p.xyz))>1.7f;});
  for(auto& i:o.inst)place(i,dial?P(-1.763f,-.307f,0)*clock:P(.742f,0,0)*window);
 }
}
inline void study(Cast& c,longplay::Story& story){
 story.frame(110.28f,110.28f);omit(c,{"mh30_lab"});
 omit(c,{"mh30_beforeCup"});if(c.all.at(c.names.at("mh30_rolled")).inst.empty())c.show("mh30_rolled");
 // 同组另存资料的纪念夹和玻璃隔页。沿用片内原来的两个时间姿态，平行陈列。
 moveAll(c,P(0,1.823f,0));
 std::vector<vector<Item>> previous;
 for(auto& o:c.all){previous.emplace_back();previous.back().swap(o.inst);}
 story.frame(127.17f,127.17f);omit(c,{"mh30_locker"});c.show("album30_keeper");moveAll(c,P(0,-1.862f,0));
 for(size_t j=0;j<c.all.size();j++)c.all[j].inst.insert(c.all[j].inst.end(),previous[j].begin(),previous[j].end());
}
inline void stage(longplay::Story& story,int k,Stage& s){
 auto& c=story.c;
 auto frame=[&](float t){return story.frame(t,t);};
 switch(k){
  case 26:rain::inside(c,27.55f);blocklab::landing::show(c,T{});break;
  case 27:{
   rain::weather(c,36.052f);
   V centre={.193f,0,-1.362f};
   retain(c,[](const string& n){return n=="~rn27_crown"||n=="~rn27_drop";});
   std::erase_if(instances(c,"~rn27_drop"),[=](const Item& i){return len(i.p.xyz-centre)>.114f;});
   moveAll(c,P(-1.669f,.101f,0)*S(43.f)*P(-centre));
   T strip=P(1.551f,-.661f,-.181f)*RY(.312f)*P(-.15f,0,1.414f);
   c.show("album27_paving",strip);c.show("album27_rain",strip*P(0,0,rain::lintel));
   for(int i=0;i<8;i++)c.show("album27_sole",strip*rain::foot(i));
   break;
  }
  case 28:{
   float t=43.653f;frame(t);
   retain(c,[](const string& n){
    return n.starts_with("m3_")||n.starts_with("lc01_")||n.starts_with("em28_")||n.starts_with("~em28_")||n.starts_with("gp28_")||n=="~jp_type";
   });
   auto inv=inverse(shelter::handset(t));moveAll(c,inv);
   std::erase_if(instances(c,"~jp_type"),[](const Item& v){return len(v.p.xyz)>3.41f;});
   break;
  }
  case 29:puzzle::play(c,s,53.85f,story.track.at(53.85f));retain(c,[](const string& n){return n.starts_with("lab29_")||n=="~lab29_cover"||n=="bl36_chair"||n.starts_with("lc01_")||n=="~jp_type"||n.starts_with("~cel#");});break;
  case 30:study(c,story);break;
  case 31:depart::assemble(c,T{},164.33f,1,1,.491f);depart::timetable(c,162.171f);
   retain(c,[](const string& n){return n.starts_with("d31_")||n=="~d31_port";});
   c.show("album31_terrace");
   letter::put(c,depart::dateInk(),U"到着日",letter::Paper,.184f);
   letter::put(c,depart::ticketInk(162.171f),U"片道",letter::Paper,.184f);break;
  case 32:jr05h::coach(c,.63f);break;
  case 33:
   for(int j=0;j<3;j++){
    T loc=P(0,0,4.86f*(j-1));c.show("yr38_block"+std::to_string(j),loc);
    c.show("yr38_way",loc);c.show("yr38_archive",loc);
   }break;
  case 34:frame(197.858f);omit(c,{"v34_room","v34_objects","~v34_daylight"});break;
  case 35:recordPanels(c,story);reader::show(c,P(5.583f,.02f,.061f)*S(.371f)*RZ(-.067f),84.265f);break;
  case 36:{
   frame(223.55f);
   retain(c,[](const string& n){
    return (n.starts_with("bl36_")&&n!="bl36_lane"&&n!="bl36_damp")||n.starts_with("~bl36_")||
     n.starts_with("rn26_")||n.starts_with("rm13_")||n.starts_with("lab5_")||n.starts_with("lab8_")||
     n.starts_with("m3_")||n.starts_with("crt")||n=="~jp_type";
   });
   moveAll(c,RY(piF)*inverse(blocklab::site()));
   std::erase_if(instances(c,"~jp_type"),[](const Item& v){return std::abs(v.p.x)>6.5f||std::abs(v.p.z)>7.7f;});
   break;
  }
  case 37:jr05h::stationClock(c,T{},146.85f);break;
  case 38:{
   float t=182.103f;frame(t);retain(c,[](const string& n){
    return n.starts_with("yr38_")&&!n.starts_with("yr38_block")&&n!="yr38_way"&&n!="yr38_archive";
   });moveAll(c,inverse(yearrun::carriage(t)));break;
  }
  case 39:{
   auto a=frame(72.315f);s.ages=a.ages;s.glow=a.glow;
   retain(c,[](const string& n){return n.starts_with("~cx_cortex")||n.starts_with("cx_white")||
    n.starts_with("cx_surface")||n.starts_with("cx_feed")||n.starts_with("cx_low")||n=="cx_cradle"||n=="cx_callosal"||n=="cx_relay";});
   T mounts=P(0,-4.248f,.373f)*S(1.143f)*P(0,1.501f,32.357f);
   c.show("album39_receivers",mounts);
   for(int d:{-1,1})c.show("cx_receiver",mounts*P(cortex::memory::channel(d,1)),d<0?cortex::frost:cortex::signal,1.2f);
   break;
  }
  case 40:voices::desk(c,90.f);omit(c,{"vc40_room"});voices::conversation(c,97.489f,story.track.at(96.502f));break;
  case 41:
   duet::prop::machine(c,204.337f,story.track.at(204.337f));duet::prop::receive(c,208.451f);omit(c,{"d41_room","d41_spark"});
   for(auto& o:c.all)for(auto& i:o.inst)if(i.p.x>5.f)place(i,P(-2.071f,4.231f,0));
   break;
  case 42:altair::vehicle(c,229.563f);break;
  default:throw std::runtime_error("没有该模型");
 }
}

struct Bounds{
 V lo=W*1.e8f,hi=-W*1.e8f;
 void add(V p){lo=simd_min(lo,p);hi=simd_max(hi,p);}
 void add(const Object& obj){
  if(obj.inst.empty())return;
  // 小件直接投影。高重复单元共用一次局部外包盒，避免对城市、波形做大量重复工作。
  if(obj.inst.size()<9){
   for(auto& v:obj.inst){auto a=xf(v);for(const auto& p:obj.geo.v)add(a.pt(p.p.xyz));}
  }else{
   Bounds local;for(auto& p:obj.geo.v)local.add(p.p.xyz);
   for(auto& v:obj.inst)for(int j=0;j<8;j++)add(xf(v).pt(local.corner(j)));
  }
 }
 V corner(int j)const{return V{j&1?hi.x:lo.x,j&2?hi.y:lo.y,j&4?hi.z:lo.z};}
 V centre()const{return (lo+hi)*.5f;}
 V range()const{return hi-lo;}
};
inline Bounds bounds(const Cast& c){Bounds b;for(auto& o:c.all)b.add(o);return b;}
inline Stage pose(longplay::Story& story,int k,int angle=0){
 label(k);
 if(angle<0||angle>2)throw std::runtime_error("三视角编号为 0、1、2");
 auto& c=story.c;
 if(k<=25){
   Stage s=story.asset(k,angle);
   if(k==3){
     c.reset();s=art::bench();s.span=4.117f;
     livecall::ring(c,s,{},12.311f,story.track.at(12.311f));
     s.cam(angle==0?V{.345f,.52f,8.623f}:angle==1?V{-6.552f,2.311f,-5.187f}:V{1.977f,2.37f,3.438f},angle==2?V{0,1.496f,.121f}:O,angle==2?34.22f:39.71f,-4.12f,.004f);
     s.point(2,V{1.5,2.3,3.2},rgb(0x86c2ff)*.823f,2.73f);
   }
   if(k==2)for(int j=0;j<7;j++){
    auto suffix=std::to_string(j);
    for(const auto& i:instances(c,"a02_sky"+suffix))c.show("a02_power"+suffix,xf(i));
   }
   if(k==9&&!instances(c,"city9_mast").empty()){
    const auto& mast=instances(c,"city9_mast").front();
    if(len(mast.p.xyz+11.84f*Y-roof::beacon)<.001f){
     broadcast::mast(c,226.63f,.74f);s.other.y=1;
    }
   }
   if(k==13)omit(c,{"rm13_walls","rm13_dust"});
   if(k==24)c.show("d24_dock");
   return s;
 }
 prepare(story);c.reset();Stage s=art::bench();stage(story,k,s);
 Bounds b=bounds(c);
 V centre=b.centre(),size=b.range(),view=V{.21f,.221f,1};
 float radius=.5f*len(size);
 if(!std::isfinite(radius)||radius<.0001f||simd_reduce_min(size)<0)throw std::runtime_error("模型范围无效 "+std::to_string(k));
 if(k==27)view=V{.177f,.534f,1};
 if(k==26)view=V{.066f,.098f,1};
 if(k==29||k==31||k==32)view=V{-.39f,.361f,1};
 if(k==33)view=V{.64f,.694f,.81f};
 if(k==36)view=V{-.487f,.31f,1};
 if(k==39)view=V{-.681f,.401f,1};
 if(k==35||k==41)view=V{.053f,.071f,1};
 if(angle==1)view=V{k==36?.645f:-.83f,k==30?.428f:.604f,k==36?-.835f:.587f};
 if(angle==1&&k==28)view=V{.951f,.377f,-.721f};
 if(angle==1&&k==42)view=V{-.786f,.081f,.931f};
 if(angle==1&&k==32)view=V{.87f,.245f,.46f};
 if(angle==1&&k==33)view=V{.094f,.204f,1};
 if(angle==1&&k==26)view=V{-.737f,.192f,1};
 if(angle==1&&k==36)view=V{.437f,.216f,1};
 view=unit(view);
 auto basis=face(view);float tangent=tanf(17.36f*deg),dist=0;
 for(int i=0;i<8;i++){
  V v=b.corner(i)-centre;
  float d=std::max(std::abs(dot(v,basis.x))*9/16,std::abs(dot(v,basis.y)));
  dist=std::max(dist,d*1.067f/tangent+dot(v,view));
 }
 V aim=centre;
 if(angle==2){
  float h=radius*.82f;
  auto detail=[&](const char* name,float height,V from,float offset=0){
   auto& o=c.all[c.names.at(name)];Bounds box;box.add(o);if(o.inst.empty())throw std::runtime_error(string("缺少细节 ")+name);
   aim=box.centre()+Y*offset;view=unit(from);h=height;
  };
  switch(k){
   case 26:detail("rn26_cane",.784f,V{.517f,.363f,1},.234f);break;
   case 27:detail("~rn27_crown",1.918f,V{.674f,1.148f,.784f});break;
   case 28:aim={-.142f,-.91f,.24f};h=2.63f;break;
   case 29:aim=puzzle::pane(53.85f).p;h=4.52f;break;
   case 30:aim={1.07f,2.283f,.076f};h=3.131f;break;
   case 31:aim=depart::desk().p+V{0,-.077f,.07f};view=unit(V{.379f,.346f,1});h=1.875f;break;
   case 32:aim={-9.24f,2.11f,0};view=unit(V{-1,.205f,.625f});h=5.414f;break;
   case 33:aim=V{.52f,-1.2f,-1.9f};view=unit(V{.113f,.283f,1});h=9.96f;break;
   case 34:aim=recorder::camera().pt(V{.186f,.106f,.835f});h=1.66f;break;
   case 35:aim={.96f,-1.73f,.011f};h=2.131f;break;
   case 36:aim={2.65f,3.18f,-.003f};view=unit(V{-.363f,.054f,1});h=5.68f;break;
   case 37:detail("j5_clock",1.669f,V{.295f,.04f,1});break;
   case 38:detail("yr38_die",5.21f,V{-.417f,.241f,1});break;
   case 39:detail("~cx_cortexr",5.987f,V{1,.364f,.237f});break;
   case 40:aim=voices::camera().p;h=1.21f;break;
   case 41:detail("d41_first",2.535f,V{-.096f,.175f,1});break;
   case 42:detail("a42_cell",.814f,V{.118f,.173f,1});break;
  }
  dist=h/(2*tangent);
 }
 s.cam(aim+view*dist,aim,34.72f,0,.0013f);
 s.span=std::max(.391f,radius*1.12f);s.aimShadow=centre;s.other.y=1;s.depth=.021f/(radius+.31f);
 s.bloom=.092f;s.vignette=.274f;s.streak=.017f;s.grain=.78f;s.shafts=.054f;
 s.key=rgb(0xffe2c3);s.sun=unit(V{-.61f,.74f,.593f});s.keyPower=2.69f;s.env=.942f;
 s.horizon=rgb(0x355268);s.sky=rgb(0x111d31);s.fog=rgb(0x314256);
 s.point(0,centre+radius*V{.418f,.87f,-.81f},rgb(0x83e3ff)*3.28f,radius*.88f);
 s.point(1,centre+radius*V{-.96f,.36f,1.11f},rgb(0xffc079)*1.96f,radius*.72f);
 s.point(2,centre+radius*V{.92f,.312f,1.04f},rgb(0xbbdafa)*1.663f,radius*.82f);
 if(k==33){
  s.env=1.512f;s.exposed=1.476f;s.keyPower=4.69f;
  s.point(1,{2,2,1},rgb(0xffdb98)*7.7f,9.21f);
 }
 return s;
}
} // namespace collection
