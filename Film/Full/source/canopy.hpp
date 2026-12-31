#pragma once
// 由 rain.hpp 在 rain 命名空间内引入。局部 +Y 从伞尖指向弯柄。
namespace parasol {
// WAKAO 1014 的十片规格。主骨 70 cm，开伞直径约 120 cm，收拢总长 93 cm。
constexpr float gripY=.815f,hub=.071f,length=.700f;
constexpr int ribs=10,rows=12;
constexpr float step=tau/ribs;
// 摄影机与伞共用同一道楼梯和步相。楼梯的世界尺寸由 rainwalk_05h 校对。
constexpr float floor2=3.195f,sill=.041f,first=.428f,tread=.231f;
constexpr int steps=17;
constexpr V basket={.362f,floor2+.002f,4.787f};
// 读完预报才收机。先提伞、再移向第一阶，脚步在「傘」起音前收住。
constexpr float lowerAt=28.645f,liftAt=29.325f,approach=30.18f,footing=33.50f;
inline float lift(float t){return inout(ramp(liftAt,29.83f,t));}
inline float walk(float t){return sm(29.67f,approach,t);}
inline float turn(float t){return inout(ramp(34.081f,35.157f,t));}
inline float open(float t){return sm(34.954f,35.697f,t);}
inline float raise(float t){return inout(ramp(35.495f,36.741f,t));}
inline float stride(float t){
  // 首尾各半步缓冲，踏面中间匀速。上身的重心延后于落脚。
  float u=ramp(approach,footing,t);
  constexpr float edge=.030f;
  float q=u<edge?.5f*u*u/edge:u>1-edge?1-edge-.5f*sq(1-u)/edge:u-.5f*edge;
  return q/(1-edge);
}
inline V eye(float t){
  float a=sm(25.337f,29.118f,t);
  float seek=sm(28.783f,29.413f,t),next=sm(29.67f,approach,t);
  float q=stride(t),wave=piF*steps*q;
  V upstairs=mix(V{-3.153f,1.534f,4.911f},V{-.113f,1.545f,5.186f},a);
  float cadence=tau*(t-25.008f)/.567f;
  upstairs+=V{0,.012f*cosf(cadence),.018f*sinf(cadence*.5f)}*sinf(piF*a);
  // 提伞时一同直起身，伞尖越过篓沿以后再往楼梯走。
  upstairs.y-=.165f*seek*(1-sm(liftAt,29.83f,t));
  V top={-.089f,1.546f,first+(steps-.5f)*tread};
  V p=mix(upstairs,top,next)+Y*floor2;
  p+=V{.015f*sinf(wave),-(floor2-sill)*(q-.071f*sinf(2*wave)/steps),-steps*tread*q};
  // 最后一级到门槛时放慢脚步，下一步才迈入雨里。
  float out=sm(33.67f,34.992f,t),pace=sm(35.312f,38.931f,t);
  p+=V{-.053f,-sill,-1.08f}*out+V{-.153f,.012f,-1.467f}*pace;
  p+=V{.017f*sinf((t-35.11f)*4.339f),.013f*cosf((t-35.11f)*8.678f),0}*sinf(piF*pace);
  return p;
}
inline T pose(float t){
  float a=lift(t),p=walk(t),r=turn(t),h=raise(t),q=stride(t);
  // 伞尖先垂直越过伞篓的上沿。转过门框后，右手贴着扶手内侧下楼。
  float nudge=.083f*(1-sm(29.176f,29.468f,t));
  V base=basket+V{-.019f,.044f,-.005f};
  V grip=base+(RZ(-nudge)*RX(-.032f)).v(Y*gripY)+V{-.024f,.484f,.013f}*a;
  float drift=sinf(piF*steps*q);
  float stair=sm(29.853f,30.428f,t)*(1-sm(32.991f,33.91f,t));
  V ahead={.226f+.018f*drift,-.509f+.018f*sinf(2*piF*steps*q-.35f),-.493f+.026f*drift};
  ahead+=V{.101f,-.152f,.329f}*stair;
  grip=mix(grip,eye(t)+ahead,p);
  // 在门口停半拍。先把伞尖送到前方，再翻转、开伞、移到头顶。
  float lock=std::max(0.f,t-35.697f),shock=sinf(lock*24)*expf(-lock*6);
  float bend=sm(33.417f,33.931f,t)*(1-sm(34.142f,34.635f,t));
  grip+=V{.013f,-.043f,-.049f}*bend+V{-.062f,.018f,-.168f}*r;
  grip+=V{.097f,.402f,.468f}*h+V{.005f,-.022f,0}*shock;
  float roll=-nudge+.036f*a+.027f*drift-.117f*r+.052f*h+.023f*shock;
  float tilt=-.032f+.032f*a+.18f*p+2.539f*r+.445f*h-.164f*stair;
  return P(grip)*RZ(roll)*RX(tilt)*RY(-.573f+.738f*p-.31f*h)*P(-Y*gripY);
}

// 滑套和伞面由同一组长度解出。撑杆两端销钉不伸缩，布面分十二圈弯曲。
// 布幅上每一圈按半径与母线斜率定位，同一边的两个实例共用端点。
struct Dome {
  float radius,height,bend,runner;
  float drop(float v)const{return height*v+bend*v*(v-1);}
  V at(float v,float a)const{return Y*(hub+drop(v))+spin(a)*(radius*v);}
};
constexpr float strut=.296f,hingeV=5.f/rows;
inline Dome load(float t){
  float k=open(t),d=std::max(0.f,t-35.697f);
  float flex=expf(-7.f*d)*sinf(25.f*d);
  // 保持每根主骨的十二段弧长之和不变，避免收束时主骨穿进握柄。
  float radius=.044f+.556f*k+.009f*flex;
  float bend=.273f*sm(35.142f,35.854f,t)+.018f*flex;
  float lo=0.f,hi=length;
  for(int it=0;it<23;it++){
     float depth=.5f*(lo+hi),arc=0.f;
     for(int j=0;j<rows;j++){
        float slope=depth+bend*((2.f*j+1.f)/rows-1.f);
        arc+=sqrtf(sq(radius)+sq(slope))/rows;
     }
     if(arc<length)lo=depth;else hi=depth;
  }
  Dome b{radius,.5f*(hi+lo),bend,0};
  b.runner=hub+b.drop(hingeV)+.007f+sqrtf(sq(strut)-sq(b.radius*hingeV-.014f));
  return b;
}

inline void build(Cast& c){
  Paint blue{rgb(0x224563),.398f,.19f,.106f,Fabric},hem{rgb(0xb6d7d8),.31f,.41f,.234f};
  for(int i=0;i<rows;i++){
    Geo g;
    auto panel=[&](float u,float v){
      float a=u*step,q=(i+v)/rows;
      float r=q*(1-.048f*sinf(piF*u)*(.47f+.53f*q));
      return spin(a)*r+Y*v;
    };
    g.patch(panel,14,3,blue);
    if(i==rows-1){
      for(float v:{.668f,.887f})g.curve([&](float x){return panel(x,v);},.00256f,hem,21,6);
      g.curve([&](float x){return panel(x,.998f);},.0038f,blue.shade(1.87f),23,6);
    }
    c.make("rn26_gore"+std::to_string(i),std::move(g));
  }
  Geo rod,pin,lock,cap;
  rod.rod(-Z*.5f,Z*.5f,1.f,aluminium,9);
  pin.ball({},pale,10,6);
  lock.lathe(up(O),{{.007f,-.039f},{.014f,-.039f},{.016f,-.036f},{.014f,-.032f},
    {.012f,-.027f},{.012f,-.008f},{.018f,-.006f},{.018f,.007f},{.007f,.008f}},lacquer,30);
  for(float y:{-.029f,-.021f,-.016f})lock.disc(up(Y*y),.0135f,.0025f,steel,24);
  lock.torus(up(O),.0162f,.0024f,pale,30,7);
  c.make("rn26_rib",std::move(rod));c.make("rn26_pin",std::move(pin));
  cap.lathe({},{{0,-.007f},{.0036f,-.007f},{.0036f,-.003f},{.0048f,.0005f},
       {.0046f,.0035f},{.0025f,.0051f},{0,.0059f}},brass,21,0,tau,true);
  cap.ring(P(0,0,-.0043f),.0033f,.0041f,.0012f,gold,20);
  c.make("rn26_ferrule",std::move(cap));
  c.make("rn26_runner",std::move(lock));
}
inline void play(Cast& c,float t){
  T cane=pose(t);
  c.show("rn26_cane",cane);
  float d=std::max(0.f,t-liftAt);
  float swing=.52f*expf(-1.5f*d)*sinf(d*10.48f)+.37f*sinf(piF*turn(t))+.13f*sinf(d*7)*walk(t);
  c.show("rn26_red",P(cane.pt({.006f,.794f,.014f}))*RZ(.179f+swing)*RX(-.246f+.27f*swing));
  Dome b=load(t);
  c.show("rn26_runner",cane*P(Y*b.runner));
  for(int j=0;j<rows;j++){
    float h=b.drop(float(j)/rows),dh=b.drop(float(j+1)/rows)-h;
    T row=cane*P(Y*(hub+h))*S(b.radius,dh,b.radius);
    auto id=c.names.at("rn26_gore"+std::to_string(j));
    for(int i=0;i<ribs;i++)c.show(id,row*RY(-step*i),W*(.812f+.426f*rnd(i+35)));
  }
  for(int i=0;i<ribs;i++){
    float a=step*i;
    auto rod=[&](V p,V q,float r,V tint=W){
      c.show("rn26_rib",cane*between(p,q,r),tint);
    };
    auto pin=[&](V p,float r){c.show("rn26_pin",cane*P(p)*S(r));};
    V in=Y*b.runner+spin(a)*.014f,out=b.at(hingeV,a)+Y*.007f;
    pin(in,.0032f);pin(out,.0042f);
    rod(in,out,.00231f);
    for(int j=0;j<rows;j++){
      V p=b.at(float(j)/rows,a),q=b.at(float(j+1)/rows,a);
      rod(p+Y*.002f,q+Y*.002f,.00256f,rgb(0x8eb7d9));
    }
    V edge=b.at(1,a);
    rod(out,b.at(hingeV,a),.0029f);
    c.show("rn26_ferrule",cane*P(edge)*face(edge-b.at(1.f-1.f/rows,a)));
    // 水珠从缝线向伞缘汇流，脱离后沿当时的世界坐标自由下落。
    if(t<35.512f)continue;
    for(int k=0;k<4;k++){
      float land=35.518f+.211f*k+.104f*rnd(13*i+k),period=.983f;
      float u=frac((t-land)/period);
      if(t<land)continue;
      float birth=t-u*period,release=birth+.458f;
      float v=mix(.26f+.26f*rnd(k+i*5),1.f,sq(sat((t-birth)/.458f)));
      float dt=std::max(0.f,t-release);
      if(dt>.416f)continue;
      float r=.00368f*sm(0,.131f,t-birth);
      if(r<.0001f)continue;
      T source=pose(t-dt);
      V p=source.pt(load(t-dt).at(v,a)-Y*.002f);
      if(p.z>-.259f)continue;
      V vel=source.v(spin(a))*.181f+V{.053f,-.383f,0};
      p+=vel*dt-Y*(4.905f*dt*dt);
      c.show("~rn27_drop",P(p)*S(r,r*(1.f+sm(0,.05f,dt)),r),W,1,2);
    }
  }
}
}
