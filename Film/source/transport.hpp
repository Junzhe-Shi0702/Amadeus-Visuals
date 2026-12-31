#pragma once
#include "trace.hpp"
namespace flow {
using namespace waveform;
inline V wireAt(float u,int k){
 float r=k?1.f:-1.f;
 // Pairs routed in parallel at the connector, split and cross only in projection.
 float a=tau*(1.22f*u+.134f*sm(.31f,.77f,u));
 V p=V{1.51f*sinf(u*tau*1.137f)+.34f*cosf(a),.58f-.95f*cosf(tau*u),4-16*u};
 float width=.48f+1.04f*sq(sinf(piF*u));
 p+=r*(X*(.52f-.69f*cosf(a)) + Y*sinf(a)*width);
 return p;
}
inline T axle(float u,int k){
 V p=wireAt(u,k),next=wireAt(u+.001f,k);
 return P(p)*face(next-p);
}
// Split outer braid. Keep the tangent basis fixed to the actual cable centreline
// so the service cut, the insulating tape and the travelling light share one seam.
inline float lay(float u,int k){return tau*((k?.17f:.37f)+(k?-1.f:1.f)*u*1.34f);}
inline void leads(Cast& c,int k){
 Geo g,jacket;
 const Paint skin{k?rgb(0x5e2824):rgb(0x193b47),.376f,.22f,0,Shell};
 const Paint trim{k?rgb(0xb64329):rgb(0x388999),.33f,.43f,.08f,Shell};
 const V fire=k?rgb(0xff6a3d):aquaLight;
 auto local=[=](float u){return axle(u,k)*RZ(lay(u,k));};
 auto route=[=](float u){return wireAt(u,k);};
 g.curve(route,.032f,lit(fire,.73f),323,10);
 // A pair of insulated conductors with four bare drain strands.
 for(int side:{-1,1}){
  g.curve([=](float u){return local(u).pt(X*(side*.052f));},.019f,side==1?trim:porcelain.shade(.48f),303,8);
  for(int j:{-1,1})g.curve([=](float u){return local(u).pt(V{.034f*side,.039f*j,0});},
      .0085f,side==j?copper:silverblue.shade(.63f),303,5);
 }
 auto band=[&](Geo& to,float a,float b,float r,float phase,float arc,Paint mat,int segs){
  to.patch([&](float u,float v){return local(mix(a,b,v)).pt(r*polar(phase+arc*u));},segs,std::max(2,int(345*(b-a))),mat);
 };
 for(int j=0;j<2;j++){
  float phase=piF*j;
  band(g,0,1,.090f,phase-1.19f,2.38f,skin,12);
  for(int side:{-1,1}){
    float a=phase+side*1.19f;
    g.curve([=](float u){return local(u).pt(.088f*polar(a));},.0055f,rubber,321,5);
    band(g,0,1,.0906f,a-side*.22f,side*.15f,trim,2);
  }
  band(g,0,1,.091f,phase-.062f,.124f,lit(fire,.91f),2);
  // The clear window covers only the cutout, leaving a raised edge on each side.
  band(jacket,0,1,.089f,phase+1.202f,.738f,Paint{rgb(0xb5d3d8),.28f,.10f,0,24},5);
  for(int side:{-1,1}){
   // Exposed braid runs under the window, returning under the opaque jacket.
   g.curve([=](float u){
    float theta=phase+piF*.5f+side*.58f*sinf(tau*(u*24.f+.125f));
    return local(u).pt((.073f+side*.0031f*cosf(tau*48*u))*polar(theta));
   },.0027f,side==1?copper:steel.shade(.58f),634,4);
  }
  for(int r=0;r<8;r++){
   float lo=.032f+.117f*r;
   for(int n=0;n<4;n++){
    float u=lo+n*.0036f;
    band(g,u,u+(n?.00128f:.0027f),.0915f,phase+.39f,.346f,n?trim:porcelain.shade(.73f),3);
   }
  }
 }
 // Collars sit at the ends of the harness. The conductor ends are cut flush.
 for(int end=0;end<2;end++){
  T tip=local(float(end))*RY(piF*end);
  g.ring(tip*P(0,0,.063f),.085f,.121f,.121f,steel,24,.006f);
  g.disc(tip,.086f,.006f,rubber,18);
  for(int v:{-1,1}){
   g.disc(tip*P(.05f*v,0,-.004f),.022f,.009f,copper,12,.003f);
   g.disc(tip*P(0,.045f*v,-.005f),.014f,.012f,silverblue,10);
  }
  g.disc(tip*P(0,0,-.006f),.026f,.013f,lit(fire,1.5f),16);
  g.ring(tip*P(0,0,.142f),.081f,.116f,.041f,trim,20,.005f);
  for(int n=0;n<4;n++){
   T t=local(end+(end?-1:1)*(.011f+.00246f*n));
   g.ring(t,.083f,.112f-.0045f*n,.026f,rubber,18,.0042f);
  }
 }
 // Split clip, insulated bed, hinged ear, locking screw and flag with channel bars.
 constexpr float taps[2][3]={{.193f,.423f,.803f},{.138f,.508f,.728f}};
 for(int i=0;i<3;i++){
  float u=taps[k][i];
  T t=axle(u,k)*RZ(i==1?-.85f:.32f+i*1.58f);
  g.ring(t,.084f,.108f,.178f,rubber,24,.008f);
  for(int side:{-1,1}){
   g.ring(t,.104f,.125f,.126f,side>0?silverblue:iron,16,.006f,side>0?.014f:piF+.014f,piF-.028f);
   g.box(t*P(.134f,side*.016f,0),V{.078f,.03f,.126f},side>0?silverblue:iron,.006f);
  }
  g.disc(t*P(-.129f,0,0),.028f,.141f,iron,12,.004f);
  g.disc(t*P(.144f,.039f,0)*RX(-piF/2),.024f,.019f,steel,14,.004f);
  g.box(t*P(.144f,.0486f,0)*RY(.56f),V{.033f,.003f,.008f},rubber);
  g.disc(t*P(.144f,-.041f,0)*RX(-piF/2),.022f,.024f,brass,6);
  g.box(t*P(0,.121f,-.043f),V{.123f,.044f,.254f},rubber,.012f);
  g.box(t*P(0,.145f,-.043f),V{.112f,.01f,.236f},porcelain.shade(.87f),.004f);
  for(int r=0;r<7;r++){
   float h=r%3==1?.014f:.006f;
   g.box(t*P(.008f,.151f,-.137f+r*.021f),V{r%2?.065f:.085f,.003f,h},rubber);
  }
  for(int r=0;r<=k;r++)g.box(t*P(0,.151f,.011f+.032f*r),V{.089f,.004f,.023f},trim);
  // Printed ID band on the cable, upstream of the clip.
  T tape=axle(u-.012f,k);
  g.ring(tape,.085f,.096f,.086f,trim,22,.002f);
  for(int n=0;n<=k;n++)g.ring(tape*P(0,0,.018f-.029f*n),.095f,.097f,.011f,porcelain,22);
 }
 c.make("t06_strands"+std::to_string(k),std::move(g));
 for(auto& v:jacket.v)v.m.w=.23f;
 c.make("~t06_shield"+std::to_string(k),std::move(jacket));
}
inline void cables(Cast& c){
 for(int k=0;k<2;k++)leads(c,k);
 // The moving light is a narrow trace travelling on the seam, not a chain of beads.
 Geo pulse;
 pulse.box({},V{1,1,1},lit(W,1),.13f);
 c.make("t06_pulse",std::move(pulse));
 Geo white;
 for(int i=0;i<5;i++){
  float a=tau*i/5.f,b=tau*(i+1)/5.f;
  V p=polar(a),q=polar(b);
  white.facet(p,q,Z*1.38f,lit(W,.96f));
  white.facet(p,-Z*1.54f,q,lit(W,.59f));
 }
 c.make("t11_seed",std::move(white));
 // The small seed is also used by the rooftop light and dust. Keep that
 // silhouette separate from the fractured, much larger samples in this shot.
 Geo chip,flake;
 const Paint frost{rgb(0xcde8ea),.18f,.46f,.23f,Crystal};
 const Paint mirror{rgb(0x7b929f),.126f,.72f,.11f,Alloy};
 const Paint split{rgb(0xf0f7ed),.223f,.34f,.71f,Crystal};
 const V crown{-.162f,.12f,1.38f},point{.343f,-.12f,-1.51f};
 V seam[]={{.93f,.21f,.16f},{.31f,.97f,.39f},{-.81f,.55f,.26f},{-.87f,-.46f,-.37f},{.26f,-.83f,-.21f}};
 for(int j=0;j<5;j++){
   V a=seam[j],b=seam[(j+1)%5],u=mix(a,crown,.27f),v=mix(b,crown,.27f);
   V c1=mix(a,point,.07f),c2=mix(b,point,.07f);
   chip.facet(u,v,crown,j==0?lit(W,1.39f):j&1?frost:split);
   chip.plane(a,b,v,u,unit(cross(b-a,u-a)),j&1?split:mirror);
   chip.plane(c1,c2,b,a,unit(cross(b-a,a-c1)),j==3?frost:lit(W,1.02f));
   chip.facet(c1,point,c2,j==2?lit(W,.94f):j&1?mirror:frost);
 }
 c.make("t11_crystal",std::move(chip));
 // A cleaved corner, double metallisation and registration bars distinguish
 // the sample plates even when seen edge-on during the return flight.
 vector<V2> outline={{-.50f,-.35f},{.35f,-.35f},{.50f,-.20f},{.50f,.31f},{.43f,.38f},{-.50f,.38f}};
 flake.extrude(outline,{},.085f,mirror);
 flake.extrude(outline,S(.94f,.93f,1),.107f,frost);
 for(float s:{-1.f,1.f}){
   flake.block(V{.36f,.05f,s*.059f},V{.043f,.49f,.014f},lit(W,1.14f));
   flake.block(V{-.05f,-.206f,s*.059f},V{.67f,.026f,.014f},lit(W,.96f));
   for(int i=0;i<4;i++)flake.block(V{-.303f+.145f*i,.022f,s*.06f},V{.062f,.29f-.055f*i,.017f},i?mirror:split);
 }
 c.make("t11_sample",std::move(flake));
}
inline void trail(Cast& c,T root,int k,float q,float energy){
 V col=k?rgb(0xff754d):aquaLight;
 int id=c.names.at("t06_pulse");
 for(int side=0;side<2;side++){
  auto edge=[=](float u){return axle(u,k).pt(.096f*polar(lay(u,k)+side*piF));};
  for(int i=0;i<21;i++){
   if(i==5||i==11||i==16)continue;
   float a=sat(q-(i+1)*.00268f),b=sat(q-i*.00268f);
   if(b<=a)continue;
   float t=1.f-i/21.f;
   float width=(.012f+.023f*t)*(1+.41f*energy);
   c.show(id,root*between(edge(a),edge(b))*S(width,width*.79f,1.053f),
          mix(col,calcium,.865f*sm(.79f,1,t)),(.67f+2.58f*t)*(.78f+.42f*energy));
  }
 }
}
inline void signal(Cast& c,T root,float q,float power,bool sheath=true){
 for(int k=0;k<2;k++){
  c.show("t06_strands"+std::to_string(k),root,W,k?sm(.11f,.34f,q):1);
  if(sheath)c.show("~t06_shield"+std::to_string(k),root);
  trail(c,root,k,q*(k?1.2f:1.f)-k*.204f,power);
 }
}
// Static dust is placed in physical space. The camera and the pressure impulse carry it.
inline void dust(Cast& c,T root,int count,float radius,float time,float power,float size=.009f){
 Random rndm{73111};
 int g=c.names.at("t11_seed");
 for(int i=0;i<count;i++){
  float r=rndm.f(.46f,1.f);V a=rndm.cube()*radius;
  float b=rndm.f(.20f,1.f);float len=size*(.35f+b*b*b);
  a.y-=.018f*b*time;a.x+=.006f*time*b;
  V col=mix(i%9==0?heat:cyanide,calcium,r);
  c.show(g,root*P(a)*RZ(i*.765f)*S(len*.72f,len,len*1.7f),col,b*power);
 }
}
inline V initial(int i){
 float angle=rnd(71+i*6)*tau;
 float dist=1.5f+.61f*rnd(11+i)+1.2f*rnd(i+5);
 return V{1.31f*dist*cosf(angle),dist*sinf(angle),rnd(i*17+3)*9.71f-5.8f};
}
inline V destination(int i){
 int j=i%7;float u=rnd(73+i);
 return partial(u,(i%2?1:-1)*env(u,j)*1.37f,j-3);
}
inline float lockAt(int i,float p){
 return inout(ramp(.039f+.31f*rnd(73+i),.684f+.31f*rnd(30021+i),p));
}
inline V landing(int i,float u){
 if(u>=1.f)return destination(i);
 V init=initial(i);
 // Seven bands approach the recorded points along separate arcs before landing.
 float bow=4*u*(1-u),j=i%7-3.f;
 V curve={-.27f*j,.31f*j,.52f*sinf(j*1.42f)};
 return mix(RZ((1-u)*(.51f+1.41f*rnd(i))).v(init),destination(i),u)+curve*bow;
}
inline V integrate(int i,float p){return landing(i,lockAt(i,p));}
inline void grains(Cast& c,T root,float progress,float energy,int n=1176){
 int a=c.names.at("t11_sample"),b=c.names.at("t11_crystal");
 for(int i=0;i<n;i++){
  float u=lockAt(i,progress),angle=i*1.352f;
  V loc=landing(i,u);
  float size=(.014f+.084f*powf(rnd(711+i),3.63f))*(1-.75f*u);
  bool tile=i%5==0;
  V tint=i%14==2?heat:(i%3?mix(aquaLight,calcium,rnd(307+i)):calcium);
  // Tumble in free flight. As each grain seats, its long axis rotates to
  // the in-plane amplitude direction, which goes into depth after the break.
  float settle=sm(.63f,1.f,u);
  float roll=(1-settle)*(fmodf(angle,tau)+(1-u)*(2.54f+3.4f*rnd(i)));
  float pitch=mix((1.f-u)*2.6f*rnd(i),tile?0.f:-.5f*piF*(1-sm(gap-.055f,gap,rnd(73+i))),settle);
  T tr=root*P(loc)*rot(pitch,-1.114f*(1-u),roll);
  if(tile)c.show(a,tr*S(size*2.6f),tint,.56f+energy*.55f);
  else c.show(b,tr*S(size*.54f,size*.57f,size*(1.8f-u)),tint,(.63f+energy*.87f)*(1.f+1.16f*u));
 }
}
inline void plate(Cast& c){
 Geo g;
 g.plane(V{-1.251,-1.953,.1968},V{1.251,-1.953,.1968},V{1.251,2.194,.1968},V{-1.251,2.194,.1968},Z,Paint{rgb(0x96c1db),.056,.12,.0,28});
 c.make("~m3_city",std::move(g));
 Geo window;
 const Paint rail{rgb(0x424e58),.34f,.72f,0,Alloy},mask{rgb(0x0d1b21),.48f,.16f},edge{rgb(0x718b90),.31f,.61f,.08f,Alloy};
 const Paint enamel{rgb(0x1b4248),.39f,.25f,.055f,Shell};
 // Slotted end cheeks receive the seven strips. A gap in both label rails
 // reserves the middle of the field for the original date and message stamps.
 for(int s:{-1,1}){
  window.block(V{s*2.995f,0,-.124f},V{.17f,2.51f,.169f},rail,.026f);
  window.block(V{s*2.96f,0,-.021f},V{.041f,2.32f,.054f},enamel,.007f);
  for(int f:{-1,1}){
   window.block(V{s*2.086f,f*1.706f,-.112f},V{1.74f,.026f,.051f},edge,.009f);
   window.block(V{s*2.936f,f*1.706f,-.061f},V{.064f,.132f,.048f},porcelain,.007f);
   for(int i=0;i<3;i++)window.block(V{s*(1.26f+i*.042f),f*1.706f,-.073f},V{.012f,.068f,.031f},i?edge:copper);
  }
 }
 for(int j=0;j<7;j++){
  float y=(j-3)*.205f;
  window.block(V{0,y,-.148f},V{5.9f,.139f,.078f},mask,.016f);
  for(int s:{-1,1}){
   window.block(V{0,y+s*.076f,-.088f},V{5.86f,.013f,.05f},rail);
   window.block(V{s*2.868f,y,-.087f},V{.116f,.119f,.065f},rubber,.014f);
   window.block(V{s*2.87f,y,-.044f},V{.047f,.068f,.025f},copper,.006f);
   for(int n=0;n<5;n++)window.block(V{s*(1.798f+n*.172f),y,-.097f},V{.012f,.086f,.021f},n==0?edge:rail);
  }
 }
 c.make("t24_slot",std::move(window));
 // Seven real spectra sampled at the same 120 instants. Independent layers:
 // substrate, dark optical mask, amplitude bars, threshold tips and alignment clock.
 for(int j=0;j<7;j++){
  Geo packet;
  packet.block(O,V{5.86f,.236f,.094f},enamel,.018f);
  packet.block(V{0,0,.047f},V{5.776f,.197f,.027f},mask,.007f);
  packet.block(V{0,0,.063f},V{5.694f,.006f,.004f},rail);
  for(int i=0;i<120;i++){
   float u=(i+.5f)/120.f,sample=value(u).bin[j];
   float x=(u-.5f)*5.644f;
   V col=mix(j%3==1?calcium:aquaLight,heat,sm(.62f,.76f,sample));
   float h=.0085f+.161f*sample;
   // Dark encapsulation around the luminous face is visible along the rails.
   packet.block(V{x,0,.071f},V{.032f,h+.004f,.017f},enamel.tint(col));
   V center={x,0,.0798f},dx=.0135f*X,dy=.5f*h*Y;
   packet.plane(center-dx-dy,center+dx-dy,center+dx+dy,center-dx+dy,Z,lit(col,.175f+.94f*sample));
   if(sample>.58f)packet.block(V{x,.5f*h+.005f,.073f},V{.027f,.005f,.017f},lit(calcium,.86f));
   if(i%4==0)packet.block(V{x,.103f,.054f},V{.021f,.01f,.021f},i%12?edge:porcelain);
   if(i%6==0)packet.block(V{x,-.104f,.054f},V{.062f,.013f,.023f},i%12?rail:copper);
  }
  for(int s:{-1,1}){
   packet.block(V{s*2.876f,0,.066f},V{.067f,.205f,.051f},rail,.009f);
   for(int n=0;n<3;n++){
    bool mark=((j+1)>>n)&1;
    packet.block(V{s*2.876f,(n-1)*.056f,.096f},V{.038f,.032f,.014f},mark?porcelain:rubber);
   }
  }
  c.make("t24_cell"+std::to_string(j),std::move(packet));
 }
 Geo bus,head,streak;
 for(int s:{-1,1}){
   float y=s*1.26f;
   bus.block(V{0,y,0},V{6.4f,.136f,.22f},rubber,.033f);
   bus.block(V{0,y,.115f},V{6.25f,.095f,.017f},rail,.004f);
   bus.block(V{0,y,.129f},V{6.06f,.053f,.016f},mask);
   for(int j=0;j<106;j++)bus.block(V{(j-52.5f)*.056f,y,.138f},V{.019f,j%8?.041f:.101f,.027f},j%8?copper:porcelain);
   for(int end:{-1,1}){
    bus.box(P(end*3.074f,y,.029f),V{.208f,.186f,.224f},rail,.021f);
    bus.disc(P(end*3.074f,y,.144f),.042f,.025f,silverblue,12,.004f);
    bus.box(P(end*3.074f,y,.157f)*RZ(.73f*end),V{.057f,.011f,.004f},rubber);
   }
   head.block(V{0,s*.106f,.082f},V{.103f,.032f,.051f},rail,.009f);
   head.extrude({{-.039f,.12f*s},{.039f,.12f*s},{0,.073f*s}},P(0,0,.114f),.011f,lit(rgb(0xff8249),1.84f));
 }
 head.block(V{0,0,.106f},V{.012f,.193f,.013f},lit(calcium,1.56f));
 c.make("t24_head",std::move(head));
 c.make("t24_bus",std::move(bus));
 streak.block(O,V{1,.28f,1},lit(W,1));
 streak.block(V{-.64f,0,0},V{.09f,.19f,1},lit(W,.39f));
 c.make("t24_streak",std::move(streak));
}
inline void record(Cast& c,T root,float p,float energy,bool emitTrail=true){
 c.show("t24_slot",root);c.show("t24_bus",root);
 for(int j=0;j<7;j++){
  float u=sm(j*.051f,.633f+j*.051f,p);
  T pose=root*P((1-u)*.32f*sinf(j*2),(.31f-.105f*u)*(j-3),.018f+(1-u)*(.41f+.552f*j))*RY((1-u)*.06f*(j-3));
  T cell=pose*S(1-u*.43f,1-u*.434f,1-u*.29f);
  c.show("t24_cell"+std::to_string(j),cell,W,.59f+.96f*energy);
  if(u>.001f&&u<.999f)c.show("t24_head",cell*P(5.644f*(u-.5f),0,0),W,.93f+.43f*energy);
 }
 if(!emitTrail)return;
 // A single tapered travelling ribbon, anchored to the transfer path at both
 // segment ends. It intentionally lives in the same tint group as the archive.
 auto path=[](float t){return V{5.17f*t,.26f*sinf(piF*t)-.49f*t,.1f-t*5};};
 for(int j=0;j<17;j++){
  float a=sm(.42f,.99f,p-(j+1)*.019f),b=sm(.42f,.99f,p-j*.019f);
  if(b-a<.0001f)continue;
  float k=1-j/17.f,r=.011f+.094f*k*k;
  c.show("t24_streak",root*between(path(a),path(b))*RZ(.5f*piF)*S(r,r,1.016f),
         mix(rgb(0xff6538),calcium,sm(.78f,1.f,k)),(.36f+2.08f*k)*(.92f+energy*.34f));
 }
}
// An independently editable, layered background study for the material-only effects.
inline void atmosphere(Cast& c){
 Geo sky,disk,depth;
 for(int i=0;i<11;i++){
  float u=i/10.f;
  Paint col{mix(rgb(0xf1a77d),rgb(0x253e75),u),.58f,.05f,.26f,26};
  float y=-2.2f+u*4.38f;
  auto coord=[=](float x,float a){return V{(x-.5f)*8,y+.44f*(a-.5f),-.27f*sq(2*x-1)-.016f*i};};
  size_t j=sky.v.size();sky.patch(coord,42,3,col);
  for(;j<sky.v.size();j++)sky.v[j].n.w=(i+sky.v[j].n.w)/11.f;
 }
 c.make("t12_atmosphere",std::move(sky));
 for(int j=0;j<31;j++){
  float a=1.64f+.084f*j;
  float f=rnd(j);
  V col=mix(heat,calcium,f);
  float angle=tau*rnd(j*17+23);
  disk.curve([=](float u){
   float theta=angle+u*(2.37f+3.f*f);
   V v={cosf(theta)*a,.27f*a*sinf(theta),.55f*a*sinf(theta)};
   if(v.z<0)v.y+=.98f*sq(fabsf(sinf(theta)));
   return v;
  },.0021f+.0047f*f,lit(col,.19f+.71f*f),103,4,.11f);
 }
 depth.ball(S(1.15f),Paint{rgb(0x040508),.94f,0},80,54);
 depth.torus({},1.22f,.021f,lit(calcium,1.9f),122,8);
 c.make("t22_orbits",std::move(disk)); c.make("t22_shadow",std::move(depth));
}
inline void build(Cast& c){cables(c);plate(c);atmosphere(c);}
}
