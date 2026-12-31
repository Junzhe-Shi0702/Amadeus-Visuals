 void skylineBehind(float t,float depth=-21,float rise=-9,float scale=.606f){
   T urban=P(.063f,rise-2.57f,depth)*RY(.19f)*S(scale);
   roof::city(c,urban,t,.84f);street::town(c,urban,t,.86f);
 }
 void archive(T root,float power=.27f){
    flow::record(c,root,.64f,power);
 }
 void sequence(Stage& s,float t,Music a,int id,float p,float e){
   float u=easeMix(p),v=sm(p);
   auto clock=[&](float A,float B){return ramp(A,B,t);};
   const auto hand=room::phoneRig();
   auto tick=[&](float at){return kick(t,at,.17f);};
   auto aimScope=room::scopeRig().pt(V{-.93f,.264f,1.007f});
   auto air=[&](float amount,T xf={}){flow::dust(c,xf,526,8.4f,t,amount);};
   if(id==cut::Quiet||id==cut::Weather||id==cut::Voice||id==cut::Other){
     float q=clock(23.435f,32.96f);
     float answer=sm(29.44f,33.21f,t)*.613f;
     labLight(s,.61f);
     desk(t,a,id==cut::Weather,0,answer,-1,frac(t*.155f));
     if(id==cut::Quiet){
       // The active phosphor is just a few cm from the face of the lens.
       V eye=mix(V{4.36f,3.43f,3.13f},V{3.78f,4.65f,8.93f},u);
       s.cam(eye,aimScope+X*(-.52f+.38f*v),39,6.8f-9*u,.014);
     }else if(id==cut::Weather){
       reflection(s,t,.03f+.84f*u,.6f+.10f*a.lead,.14f);
       cameraPhone(s,V{-.9f-1.46f*u,-3.91f+.92f*u,6.76f-3.27f*u},V{-.07f,1.12f*u,0},47,-15+19*u,.009f);
     }else if(id==cut::Voice){
       s.cam(V{-.47f-3.1f*u,4.5f+1.76f*u,10.68f+u*3.27f},mix(hand.p,V{1.86f,2.86f,.12f},sm(u)),39,4.8f-8*u,.013);
     }else{
       V eye=mix(V{3.28,4.27,8.64},V{7.28,2.48,2.37},easeMix(p,.59f));
       s.cam(eye,aimScope+V{.27f-u*.795f,.30f-.58f*u,0},34+6*u,4+9*u,.006f);
       s.point(1,V{3.82f,6.43f,5.31f},rgb(0xffdcaa)*2.8f,3.46f);
       s.aimShadow=aimScope;s.span=5.71f;
     }
     return;
   }
   if(id==cut::Sample||id==cut::Answer){
     // Sampling carrier lifts from the lower scope trace and meets the returning one.
     float h=clock(32.96f,38.385f);
     s=vault();s.other.y=1;
     s.sky=rgb(0x120e21);s.horizon=rgb(0x432136);s.fog=rgb(0x432638);
     infer::sample(c,{},h,e);
     lab::scope(c,P(0,-.39,-4.85)*RX(.07)*S(3.41f),t,.77f,.35f+.654f*h,h);
     flow::signal(c,P(3.62,3.44,-1.18)*RY(1.43)*S(.61f),u,e,true);
     air(.6f);
     float at=infer::scanAt(h);
     V q=infer::samplePoint(h<.55f?0:1,at,h);
     V eye=q+V{-.87f,.61f,1.69f};
     float wide=sm(.008f,.353f,h)*(1-sm(.639f,.99f,h));
     V from=mix(eye,V{(h-.51f)*4,1.06f,8.13f},wide);
     s.cam(from,mix(q,V{-.01f,.23f,0},wide),41-9*wide,-14+24*h,.007f+.004f*(1-wide));
     s.point(1,q+V{.42f,-.36f,.67f},rgb(0xff5731)*(1.63f+e),.897);
     return;
   }
   if(id==cut::ReturnCall){
     float call=sm(39.002f,39.226f,t);
     desk(t,a,false,call,1,-1,p);
     labLight(s,.83f);
     V cam=mix(V{-.93,-1.06,4.82},V{.38f,-.27f,2.93f},sm(.012f,.745f,p));
     cam+=V{.81f,.56f,1.84f}*sm(.741f,1.f,p);
     cameraPhone(s,cam,mix(V{0,.99f,.118f},V{0,-.259f,.183f},sm(.31f,.91f,p)),40,12-18*u,.006f);
     s.aimShadow=hand.p;s.span=3.62f;s.bloom=.088f;s.exposed=1.12f;
     s.point(2,hand.pt(V{.65f,1.49f,.89f}),mix(waveform::heat,waveform::aquaLight,call)*.36f,.71f);
     return;
   }
   if(id==cut::Pair||id==cut::Transfer){
      s=vault();s.other.y=1;
      flow::signal(c,{},p,e);
      // A real patchbay ahead. The row behind it is in a separate depth plane.
      for(int i=0;i<4;i++)lab::relay(c,P(0,(i-1.44f)*3.94f,-16.4f)*S(1.18f),1,e);
      for(int i=0;i<3;i++)micro::substrate(c,P(-3.89f,.3f,-2-5.f*i)*RY(piF/2),frac(.361f*i+p));
      for(int i=0;i<3;i++)micro::substrate(c,P(3.87f,-.21f,-2-5.f*i)*RY(-piF/2),frac(.387f*i+p));
      air(.54f,P(0,0,-4));
      float q=.017f+u*.863f;
      V eye=mix(flow::wireAt(q,0),flow::wireAt(q,1),.48f)+V{-.39f,.53f,3.12f};
      V look=mix(flow::wireAt(q+.143f,0),flow::wireAt(q+.143f,1),.33f);
      s.cam(eye,look,54.25f+11.f*u,(id==cut::Pair?-17.f:18.f)+26.f*sm(.18f,.92f,u),.007f);
      s.point(1,flow::wireAt(q,1)+X*.36f,rgb(0xff5337)*2.64f,1.63f);
      s.echo=u*.121f;
      return;
   }
   if(id==cut::Window){
      s=winter(.17f,.31f);city(c,{},t,1);
      V eye=V{-1.12f,-4.12f,.894f}+V{.6f,3.91f,-6.086f}*u;
      V aim=mix(V{-4.751,-4.58,-8.54},V{-.44,2.14,-16.73},u);
      sunOnCity(s,eye,aim,44+17*u,-9+17*u);
      return;
   }
   if(id==cut::Box||id==cut::Misfit||id==cut::Drift||id==cut::Rebuild){
      bool last=id==cut::Rebuild;
      float q=last?u:clock(45.335f,54.655f);
      s=winter(last?.48f:.13f,.34f);s.other.z=0;s.other.y=1;s.depth=.024f;s.span=9.82;s.shafts=.19f;
      float mis=last?.671f*(1-u):.15f+.744f*sm(.055f,.498f,q)-.721f*sm(.589f,.808f,q)+.71f*sm(.82f,.99f,q);
      float lift=last?.628f*(1-u):.312f*sq(sinf(q*piF));
      s.keyPower=1.78;s.halo=.42f;
      waveform::skyPlates(c,{},mis,lift);
      skylineBehind(t,-17.13f,-1.90f,.451f);
      flow::grains(c,{},last?u:(.89f-.883f*q),.46f*e,last?1414:382);
      flow::signal(c,P(2.13f,3.81f,-.56f)*RZ(.29f)*RY(1.43f)*S(.68f),q,e,false);
      if(last){
       V eye=mix(V{-3.62f,1.86f,5.77f},V{.012f,.015f,8},u);
       s.cam(eye,V{0,0,0},49-14*u,16*(1-u),.0037f);
      }else{
       V eye=V{.316f+4.66f*sinf(q*1.37f*piF),1.25f*sinf(q*2.1f*piF),8.58f-2.1f*sm(.23f,.49f,q)};
       V aim=V{1.21f*sinf(2*q*piF-.16f),.615f*sinf(q*piF),.32f};
       float near=sm(.79f,1.f,q);
       eye=mix(eye,V{-1.21f,.05f,2.19f},near);aim=mix(aim,V{.4f,.15f,-1.3f},near);
       s.cam(eye,aim,39+12*q,12-26*sm(.1f,.65f,q)+24*near,.008f);
      }
      return;
   }
   if(id==cut::Predict||id==cut::Weight||id==cut::Noise){
      s=vault();s.other.y=1;
      bool n=id==cut::Predict,w=id==cut::Weight;
      // The three electronic assemblies share a backplane. The outgoing
      // carrier is already visible when its neighbour enters focus.
      if(n||w){
       T net=n?T{}:P(-6.8f,.28f,-5.6f)*RY(.23f);
       T mat=w?T{}:P(6.13f,0,-5.72f)*RY(-.64f);
       infer::network(c,net,n?p:1,e);infer::attention(c,mat,w?p:0.f,e);
       for(int i=-1;i<=1;i++)micro::substrate(c,P(i*8.77f,-.5f,-8.1f)*RZ(i*.087f)*S(1.87f),sat(p));
       for(int j:{-1,1})flow::signal(c,P(2.1,j*3.24f,-3.67)*RY(1.34f)*S(.91f),p,e,false);
       V hot=n?infer::follow(p):infer::readout(p);
       float follow=n?(1-sm(.031f,.438f,p)+.63f*sm(.676f,1,p)):sm(.57f,.99f,p);
       V eye=n?mix(V{-2.24f,-.771f,8.23f},V{1.46f,.236f,6.7f},u):mix(V{1.52f,1.68f,8.6f},V{-3.11f,.25f,7.91f},u);
       V close=n?V{-1.01f,.372f,1.47f}:V{-1.58f,.73f,1.48f};
       s.cam(mix(eye,hot+close,follow),mix(O,hot,follow),36+10*follow,(n?-7:8)+(n?19:-24)*u,.008f+.007f*follow);
       s.point(0,hot+Y,rayColor(n)*2.1f,1.376f);
       air(.56f);
      }else{
       s.other.y=0;
       flow::grains(c,{},1-sm(0,.84f,p),e,1676);
       causality::paths(c,P(0,-.15,-2.36)*S(.52f),.15f+.31f*p,e);
       flow::record(c,P(.62f,-2.9f,-5.21f)*RX(.47f)*S(1.72f),.86f-p*.51f,e);
       s.cam(mix(V{1.06f,-.72f,7.81f},V{-.74f,1.54f,.71f},u),V{-.23f,-.027f,-3.99f},56+11*p,13+32*u,.006f);
       s.echo=.18f*sm(.1f,.89f,p);
      }
      return;
   }
   if(id==cut::Dates){
     s=bench();s.span=5.88f;s.aimShadow=O;
     micro::substrate(c,P(0,0,-1.54)*RZ(-.12f)*S(1.51f),p);
     for(int i=0;i<2;i++)flow::signal(c,P(2.53f,i?3.31f:-3.47f,-1.46f)*RY(1.58f)*S(.67f),u,e,false);
     lab::dates(c,{},sm(.13f,.82f,p));
     c.show("m24_RINE",P(1.55f,1.33f,.757f)*RY(.026f)*S(.956f),rgb(0xffd9b1),.24f+e*.53f);
     s.cam(mix(V{-2.3f,.64f,4.11f},V{.984f,1.33f,7.46f},sm(0,.82f,u)),
            mix(V{-1.45f,0,.2f},V{.11f,-.12f,.09f},u),41-5*sm(.7f,1,u),-11+20*u,.009);
     s.point(1,V{1.37f,1.86f,4.29f},rgb(0xffe3ac)*3.08f,3.f);
     return;
   }
   if(id==cut::Contact||id==cut::Breath||id==cut::Reply){
     float q=sm(66.34f,67.37f,t);
     float a1=sm(68.414f,68.55f,t);
     s=bench();s.aimShadow=V{.29f,.1f,.48f};s.span=4.7f;
     lab::relay(c,{},q,a1*(.65f+.33f*e));
     for(int i:{-1,1})lab::relay(c,P(0,i*3.27f,-1.34f),1,.12f);
     micro::pcb(c,P(0,0,-3.36f)*S(2.28f),u);
     float push=sm(66.13f,67.91f,t),returning=sm(68.47f,69.47f,t);
     V target=lab::tip(q)+V{.13f,.31f,.12f};
     V led=V{.753f,.398f,.51f};
     V eye=mix(V{3.56f,2.646f,5.91f},V{1.26f,.87f,1.68f},push);
     eye=mix(eye,V{.794f,.46f,.731f},returning);
     s.cam(eye,mix(target,led,sm(66.68f,67.898f,t)),36+2.8f*push+7*returning,-10+16*push,.014f);
     s.exposed=.938f-.45f*push+.34f*a1;
     s.point(2,led+Z*.24f,waveform::aquaLight*(.24f+3.891f*a1),.29f);
     s.bloom=.169f+.173f*returning;
     s.point(0,V{3,2,2},rgb(0x55badd)*1.43f,2.3);
     flow::dust(c,P(1.0,.8,1.07),116,1.77f,t-66.015f,.68f,.0024f);
     return;
   }
   lastAct(s,t,a,id,p,e);
 }
 V rayColor(bool red){return red?waveform::heat:waveform::aquaLight;}
 void lastAct(Stage& s,float t,Music a,int id,float p,float e){
    float u=easeMix(p);
    if(id==cut::Run||id==cut::Above||id==cut::Begin||id==cut::Beyond){
      rooftop(c,s,t,a);
      // Blue, single-frame data samples trail the already visible transmission line.
      if(t>69.31f&&t<71.83f){
        float q=ramp(69.35f,71.82f,t);
        for(int k=0;k<86;k++){
          float w=q-k*.0028f;
          if(w<-.02f)continue;
          float d=.029f+.63f*(.80f*w+.2f*w*w)+.079f;
          V x=roof::fly(d)+V{.63f*cosf(7.29f*d),.68f*sinf(4.25f*d),0};
          float r=.039f*(1-k*.0102f)*(1+e*.73f);
          c.show("t11_seed",P(x)*face(roof::fly(d+.01f)-x)*S(r,r,.131f*(1-k*.009f)),k?waveform::heat:waveform::calcium,2.9f);
        }
      }
      if(t>96.3f&&t<101.743f){
        float q=sm(96.525f,101.765f,t);
        flow::dust(c,P(s.eye+unit(s.look-s.eye)*13),169,14.f,t-96.525f,(1.f-q)*.71f,.015f);
      }
      return;
    }
    if(id==cut::Light){
      s=vault();s.sky=rgb(0x0b1626);s.horizon=rgb(0x4a435c);s.fog=rgb(0x37485c);
      causality::clocks(c,{},p,e);
      // Continuing a pair of lit rails from the passing train, no intervening eyelid.
      T tracks=P(.12f,-2.84f,-7.47f)*RY(1.19)*RX(.09f)*S(.115f)*P(-1.5,2.34,102);
      skyline::district(c,tracks,t,.412f);
      for(auto& o:c.all)if(o.name.starts_with("sk09_")){
        if(o.name!="sk09_coach"&&o.name!="sk09_cab"&&o.name!="sk09_pantograph"&&o.name.find("rail")==string::npos)o.inst.clear();
        for(auto& v:o.inst){v.tint.xyz*=.35f;v.tint.w*=.4f;}
      }
      for(int m:{-1,1})flow::signal(c,P(2.86,m*3.16f,-4.28)*RY(1.57)*S(.89f),u,e,false);
      flow::dust(c,{},441,8.15f,t,.87f);
      V cam=causality::clockEye(p),target=causality::clockAim(p);
      V point=causality::photon(true,p*10.f);
      float close=.32f*sm(.63f,.956f,p);
      s.cam(mix(cam,point+V{.13f,.42f,2.39f},close),mix(target,point,close),37.2f,-12+23*u,.006f);
      s.point(1,point+V{-.18f,.21f,.4f},waveform::heat*2.75f,.82f);return;
    }
    if(id==cut::Cone){
      s=vault();causality::cones(c,{},p,e);
      flow::dust(c,{},670,11.9f,t,.88f);
      V eye=causality::coneEye(p),aim=causality::coneAim(p);
      for(int i=0;i<2;i++)c.show("t22_orbits",P(0,-5.2f+10.4f*i,0)*RX(piF*.5f)*S(1.51f),i?waveform::cyanide:waveform::calcium,.59f);
      float f=sm(.724f,1,p);
      s.cam(mix(eye,unit(eye)*1.61f,f),aim,51.f+16*f,14-37*u,.0038f);
      s.point(1,Y*(p*9.16f-4.58f)+Z*.3f,waveform::heat*3.27f,2.31f);
      s.echo=.19f*f;return;
    }
    if(id==cut::Horizon){
      s=vault();s.skyMode=3;s.sky=rgb(0x020612);s.accent=rgb(0x455a9a);
      float size=.245f+.223f*u+.812f*powf(sm(.676f,1.f,p),2.83f);
      s.ages={p,size,.217f*(1-u),-.092f*(1-u)};
      s.cam(V{-.21f,0,7},O,48,-13*u,.004f);
      T ring=P(.66f*(1-u),-.35f*(1-u),0)*RZ(.177f+.13f*u)*S(size*2.24f);
      c.show("t22_orbits",ring*RY(.51f*u),W*.21f,.043f);
      // Dust shears along the outer arcs, never over the shadow itself.
      for(int k=0;k<808;k++){
        float r=1.57f+4.72f*rnd(k+25);
        float theta=tau*rnd(17+k*7)+p*5.3f/powf(r,1.5f);
        V q=polar(theta)*r+Z*(rnd(k*61)*1.32f-.6f);
        float x=.0026f+.0146f*sq(rnd(k*142));
        c.show("t11_seed",ring*P(q)*RZ(theta)*RX(piF*.5f)*S(x,x,.036f+.06f/r),
           k%3?waveform::calcium:waveform::cyanide,.52f+e);
      }
      s.depth=.005f;s.streak=.059f;s.bloom=.106f;s.echo=.136f*sm(.64f,.974f,p);
      return;
    }
    if(id==cut::Converge){
      s=vault();causality::paths(c,{},p,e);
      V eye=causality::pathEye(p),aim=causality::pathAim(p);
      V spot=causality::activePath(causality::flight(p)+.061f);
      s.cam(eye,aim,65.f-4.96f*u,17.6f-34.f*u,.003f);
      s.point(1,spot+V{.33,.22,.41},waveform::heat*5.31f,1.91f);
      s.aimShadow=aim;s.echo=.126f*u;s.depth=.027f;s.span=12.29f;
      flow::dust(c,P(0,.4,-27.6)*S(.42f,.42f,2.34f),981,13.1f,t,.79f);
      return;
    }
    if(id==cut::Message){
      s=bench();s.other.y=1;s.sky=rgb(0x111829);s.fog=rgb(0x192936);s.bloom=.126f;s.streak=.047f;
      discharge::show(c,{},sm(0,.365f,p),e);
      // First show the divergence readout. The delayed recording is on the top
      // shelf and enters only as the camera tilts up. No graphic is laid over the digits.
      T info=P(0,3.661f,-1.98f)*RX(-.095f)*S(1.031f,1.05f,.53f);
      flow::record(c,info,sm(.33f,.966f,p),.19f+.33f*e);
      correspondence::memory(c,info,true);
      for(int r:{-1,1})c.show("t06_strands"+std::to_string(r>0),P(r*3.77,-3.58f,-2.24f)*RY(1.52f)*S(.73f),W*.37f,.38f);
      micro::substrate(c,P(0,-1.626,-.3)*RX(-piF*.5f)*S(1.37f),u);
      c.show("lab7_switch",P(0,-1.76f,-5.13f)*S(1.43f));
      for(auto& v:c.all[c.names.at("lab7_switch")].inst)v.tint.xyz*=.33f;
      float x=sm(.0f,.381f,p),rise=sm(.524f,.882f,p);
      V from=mix(V{4.83f,.294f,3.35f},V{.12f,.39f,8.77f},x);
      V to=mix(V{.968f,-.2f,0},V{0,-.27f,-.151f},x);
      from=mix(from,V{-.191f,4.12f,5.85f},rise);
      to=mix(to,V{0,3.592f,-1.84f},rise);
      s.cam(from,to,30.1f+1.27f*rise,6.4f-6.4f*x-3*rise,.008f);
      s.point(2,V{0,.31f,1.49f},waveform::heat*.65f,3.18f);
      return;
    }
    if(id==cut::Evidence||id==cut::Reveal||id==cut::Again){
      float f=sm(90.255f,93.641f,t);
      float progress=mix(.041f,.439f,sm(87.535f,90.f,t))+.441f*f;
      evidence(s,t,87.535f,90.f,progress,.41f+e*.49f,f);
      if(f>.011f)flow::grains(c,{},1-f*.73f,e,836);
      return;
    }
    if(id==cut::After){
      labLight(s,.44f,1);
      desk(t,a,false,1,1,-1,.923f);
      cameraPhone(s,V{-.43f,-1.81f,4.93f+p*.43f},V{.086f,.16f,.14f},41,12-2*p,.007);
      s.point(1,V{-4.7f,4.9f,7.74f},rgb(0xffbe8a)*2.89f,5.49f);
      s.exposed=1.12;
      return;
    }
    throw std::runtime_error("未定义镜头"+std::to_string(id));
 }
