 // 2025 的出线口、β 线仪表、未来录影机共用同一套空间坐标。
 // 仪表压在返看支臂左边。世界线从左前方的绝缘套引入，末端直接焊在小数点底座。
 static T betaRack(){return onrecord::panel()*P(-4.226f,.027f,-.139f)*S(.344f);}
 static T betaRail(){
   return P(-4.562f,-.758f,.848f)*RY(-.704f)*S(.188f)*P(-causality::activePath(1));
 }
 static V betaLead(float v){
   V a={-4.562f,-.758f,.848f},b={-4.284f,-1.183f,.685f};
   V d={-3.768f,-.879f,.619f},e={-3.39f,-.923f,.551f};
   if(v<=.482f)return yearrun::cubic(a,b,d,e,sat(v/.482f));
   return yearrun::cubic(e,V{-2.931f,-.978f,.481f},V{-2.369f,-.937f,.643f},V{-2.3775f,-.527f,.039f},sat((v-.482f)/.518f));
 }
 static V betaPoint(float u){
   if(u<=1.f)return causality::activePath(u);
   return travel::inverse(betaRail()).pt(betaLead((u-1.f)/.191f));
 }
 void buildBeta(){
   // 仅在终端将旁路的截带束紧，中心绞线以及年轮出口的所有几何保持原位。
   using namespace recorder;
   for(string part:{"ribbons","tabs"}){
     Geo g=c.all.at(c.names.at("cs23_"+part)).geo;
     for(auto& v:g.v){
       float u=sat((18.f-v.p.z)/68.f);
       if(u<=.80f)continue;
       // 靠上侧的分支分成两组走线，中间留出镜头上升和回望接头的空间。
       V offset=v.p.xyz-causality::spine(u);
       V normal=RZ(causality::twist(.861f)-causality::twist(u)).v(unit(offset));
       float spread=sm(.808f,.85f,u)*(1-sm(.878f,.926f,u));
       v.p.x+=.569f*spread*sm(.436f,.835f,normal.y)*(2*sm(.036f,.317f,normal.x)-1);
       if(u<=.893f)continue;
       V spine=causality::activePath(u);
       float neck=sm(.893f,.998f,u);
       v.p.xyz=mix(v.p.xyz,spine,.954f*neck);
     }
     c.make("bt23_"+part,std::move(g));
   }
   Geo body,lead;
   T plug=P(-4.562f,-.758f,.848f)*RY(-.704f);
   body.disc(plug*P(0,0,-.089f),.18f,.171f,black,32,.016f);
   body.ring(plug,.141f,.183f,.037f,nickel,38,.005f);
   body.ring(plug*P(0,0,.027f),.133f,.167f,.026f,brasswork,36,.004f);
   for(int n=0;n<17;n++)body.box(plug*RZ(n*tau/17)*P(.173f,0,-.077f),{.026f,.022f,.121f},cast,.004f);
   body.rod(plug.pt({0,0,-.104f}),V{-4.198f,-1.302f,.758f},.114f,charcoal,18);
   body.block({-4.156f,-1.341f,.755f},{.282f,.225f,.31f},nickel,.034f);
   screw(body,P(-4.169f,-1.343f,.91f),.073f);
   lead.curve([](float u){return betaLead(u);},.012f,lit(rgb(0xff5419),1.84f),96,9);
   body.curve([](float u){return betaLead(u)+V{.013f,-.015f,-.004f};},.011f,brasswork,96,9);
   // 深色背板与抽出的继电器挡板，背面支臂夹住原返看台的立柱。
   body.block({0,-.193f,-1.212f},{8.084f,2.681f,.277f},charcoal,.061f);
   body.block({0,.056f,-1.058f},{7.97f,2.094f,.076f},leather,.031f);
   for(int i=-3;i<=3;i++){
     float x=i*.951f;
     for(int j=0;j<9;j++)body.block({x+.073f*(j-4),.134f,-1.013f},{.023f,1.276f,.027f},black);
     body.block({x,-.853f,-1.004f},{.594f,.091f,.046f},cast,.012f);
     for(int sg:{-1,1})screw(body,P(x+.306f*sg,.941f,-1.015f),.046f);
   }
   for(int j:{-1,1}){
      float x=3.84f*j;
      body.block({x,.033f,-.918f},{.142f,2.21f,.186f},nickel,.014f);
      screw(body,P(x,.941f,-.814f),.071f);
      screw(body,P(x,-.91f,-.814f),.071f);
      body.block({x,-1.228f,-1.144f},{.24f,.653f,.54f},black,.013f);
   }
   T inv=travel::inverse(betaRack());
   V column=inv.pt(V{-4.144f,1.719f,-3.37f}),turn={-.116f,-1.604f,column.z};
   V front={-.116f,-1.604f,-.056f};
   for(int i:{-1,1}){
     body.line(turn+Y*(.191f*i),column+Y*(.191f*i),.244f,.213f,cast);
     body.line(turn+X*(.197f*i),front+X*(.197f*i),.237f,.213f,charcoal);
   }
   for(V p:{front,turn,column}){
     body.disc(P(p)*RX(piF*.5f),.447f,.586f,black,34,.056f);
     body.disc(P(p+Y*.298f)*RX(piF*.5f),.312f,.04f,alu,26);
   }
   body.block({0,-1.653f,-.123f},{7.558f,.247f,1.376f},black,.031f);
   // 右边的同轴跳线在两件设备的金属端口内收口，镜头沿这个弯移入监视器。
   V tail=inv.pt(onrecord::panel().pt({-2.235f,-.264f,-.276f}));
   V base={4.087f,-1.314f,-.426f};
   for(int i:{0,1}){
      T b=P(i?tail:base)*RY(i?-piF*.5f:piF*.5f);
      body.disc(b,.152f,.208f,alu,14,.015f);
      body.disc(b*P(0,0,.205f),.108f,.294f,black,18,.012f);
      for(int n=0;n<5;n++)body.ring(b*P(0,0,.224f+.037f*n),.055f,.119f-.009f*n,.023f,charcoal,18);
   }
   onrecord::rig::wire(body,{base+.282f*X,base+.521f*X,mix(base,tail,.48f)-Y*.223f+Z*.031f,
                             tail-.519f*X,tail-.267f*X},.058f,oxide);
   c.make("bt25_rack",std::move(body));c.make("bt25_feed",std::move(lead));
 }
 static void betaMove(Stage& s,float t){
   using K=recorder::Shot;
   auto end=[](float u){
      auto b=onrecord::begin(u);auto inv=travel::inverse(betaRack());
      return K{u,inv.pt(b.eye),inv.pt(b.look),b.fov,b.roll,b.blur*len(inv.x)};
   };
   auto rail=[](float time,float u){
      T r=betaRail();
      return K{time,r.pt(causality::pathEye(u)),r.pt(causality::pathAim(u)),59.62f,-17.14f,.000564f};
   };
   K path[]={
      rail(185.445f,.947f),rail(185.651f,1.f),
      {185.909f,{-5.261f,-.187f,1.873f},{-4.704f,-.806f,1.016f},56.88f,-13.87f,.00187f},
      {186.107f,{-4.184f,-.037f,2.097f},{-4.306f,-.813f,.786f},51.12f,-4.28f,.0025f},
      {186.333f,{-3.022f,.314f,3.315f},{-2.568f,-.423f,.063f},41.006f,4.62f,.0042f},
      {186.753f,{-1.67f,.642f,8.237f},{-.084f,-.196f,.033f},31.934f,2.53f,.007f},
      {187.285f,{-1.048f,.232f,8.293f},{-.103f,-.167f,.031f},31.113f,1.037f,.005f},
      {187.862f,{.064f,.128f,8.014f},{-.054f,-.16f,.018f},31.072f,-1.287f,.0054f},
      {188.502f,{.788f,.474f,8.181f},{.026f,-.205f,.026f},30.349f,-3.053f,.0064f},
      {189.039f,{1.422f,.496f,8.538f},{.115f,-.208f,.016f},29.914f,-2.957f,.0058f},
      {189.312f,{2.932f,.532f,8.968f},{1.766f,-.106f,.811f},34.183f,-1.841f,.0075f},
      {189.615f,{7.482f,.599f,9.277f},{7.017f,.117f,.878f},38.161f,-2.283f,.0081f},
      end(189.991f),end(190.365f),end(190.544f)
   };
   int i=0,n=std::size(path);while(i<n-2&&t>path[i+1].t)i++;
   auto& a=path[std::max(0,i-1)];auto& b=path[i];auto& d=path[i+1];auto& e=path[std::min(n-1,i+2)];
   float q=ramp(b.t,d.t,t),dt=d.t-b.t;
   auto cubic=[&](auto field){
       auto v=(d.*field-a.*field)*(dt/(d.t-a.t)),z=(e.*field-b.*field)*(dt/(e.t-b.t));
       return mix(b.*field,d.*field,sm(q))+q*(1-q)*((1-q)*v-q*z);
   };
   V eye=cubic(&K::eye),aim=cubic(&K::look);
   float f=sm(185.445f,185.651f,t)*(1-sm(189.973f,190.306f,t));
   float focus=mix(s.focus>0?s.focus:len(s.eye-s.look),len(aim-eye),f);
   s.cam(mix(s.eye,eye,f),mix(s.look,aim,f),mix(s.fov,cubic(&K::fov),f),mix(s.bank/deg,cubic(&K::roll),f),mix(s.aperture,cubic(&K::blur),f),focus);
 }
 void carryBeta(Stage& s,float t,Music m,float beat){
   if(t>=190.585f){onrecord::play(c,s,t,m);return;}
   bool early=t<yearrun::last;
   if(early)yearrun::play(c,s,t,m);
   if(t<182.10f)return;
   T rack=betaRack(),rail=betaRail();
   Stage a,b,d;
   float u=ramp(yearrun::last,185.651f,t),phase=.385f*u+.615f*sm(u)-.168f*u*u*(1-u);
   auto finishRail=[&](){
     for(string part:{"ribbons","tabs"}){
       auto& source=c.all.at(c.names.at("cs23_"+part)).inst;
       c.all.at(c.names.at("bt23_"+part)).inst.push_back(source.back());source.pop_back();
     }
   };
   if(early&&t>182.136f)finishRail();
   travel::Set all(c);
   if(!early&&t<188.231f){
     travel::Set way(c);
     yearrun::relay(c,a,m,phase);
     finishRail();
     float through=std::max(t-185.651f,0.f);
     float cursor=causality::flight(phase)+.061f+through*.175f+.023f*sq(through)+.147f*sm(186.103f,186.374f,t);
     auto& dots=c.all.at(c.names.at("cs23_point")).inst;
     for(int i=0;i<12;i++){
       float pos=cursor-i*.00097f;auto& spot=dots[dots.size()-12+i];
       spot.p.xyz=betaPoint(pos);
       float power=1-sm(186.282f,186.446f,t);
       if(pos>1){
          T r=face(unit(betaPoint(std::min(1.188f,pos)+.0002f)-betaPoint(std::min(1.188f,pos)-.0002f)));
          spot.x.xyz=r.x*len(spot.x.xyz);spot.y.xyz=r.y*len(spot.y.xyz);spot.z.xyz=r.z*len(spot.z.xyz);
       }
       spot.tint.xyz*=power;spot.tint.w*=power;
     }
     a.fov-=5.38f*u;a.bank-=34.74f*deg*sm(u);
     a.point(1,betaPoint(cursor)+V{.33f,.22f,.41f},waveform::heat*5.31f,1.91f);
     flow::dust(c,P(0,.4,-27.6)*S(.42f,.42f,2.34f),981,13.1f,t,.66f*sm(0,.11f,u)*(1-sm(185.274f,185.854f,t)));
     way.pose(a,rail);
   }
   // 复用原存档的三次换数和每一位的放电延迟。在返看屏旁用实体支臂固定仪表。
   {
     travel::Set tape(c);
     betaArchive(b,t,ramp(186.45f,189.8f,t),m,beat);
     for(size_t k=0;k<c.all.size();++k){
       auto& g=c.all[k];
       // 关闭的灯丝只用暗阴极模型。发光材质即使功率为零也可能接收反射光。
       if(g.name.starts_with("m25_live")){
          for(auto& v:g.inst)v.tint.xyz*=sm(.0001f,.715f,v.tint.w);
       }
       if(g.name.starts_with("m25_")||g.name.starts_with("~m25_"))continue;
       g.inst.resize(tape.count[k]);
     }
     c.show("bt25_rack");
     float fired=sm(186.096f,186.346f,t);
     float current=.017f+fired*(1-.982f*sm(186.336f,186.692f,t));
     c.show("bt25_feed",{},W*current,fired*(.71f+.296f*beat));
   }
   {
     travel::Set room(c);
     onrecord::play(c,d,t,m);
     room.pose(d,travel::inverse(rack));
   }
   if(early){
     all.put(travel::inverse(rail));return;
   }
   s=t<187.521f?travel::track(a,b,ramp(185.242f,186.548f,t),O):travel::track(b,d,ramp(188.802f,189.776f,t),O);
   if(t<186.548f){
     s.skyMode=t<186.177f?a.skyMode:b.skyMode;
     s.up=Y;
     s.cam(a.eye,a.look,a.fov,a.bank/deg,a.aperture,len(a.look-a.eye));
     s.aimShadow=mix(a.aimShadow,b.aimShadow,sm(185.438f,186.548f,t));
   }
   betaMove(s,t);
   // 还原外层拍摄坐标，早段保留原飞行机位的焦平面尺度。
   float grow=sm(185.812f,186.687f,t),shrink=sm(188.894f,189.939f,t);
   T inv=travel::inverse(rail);
   T target=P(inv.p*(1-grow))*RY(.704f*(1-grow))*S(powf(len(inv.x),1-grow));
   if(shrink>0)target=P(rack.p*shrink)*RY(.179f*shrink)*RX(-.061f*shrink)*S(powf(len(rack.x),shrink));
   all.pose(s,target);
 }
