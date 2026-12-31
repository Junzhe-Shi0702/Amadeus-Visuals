 void remember(Stage& s,float t,Music m,float beat){
   if(t<77.561f){animateArchive(s,t,m,beat);return;}
   const int f=lroundf(t*60);
   if(f>=5055){
     voices::play(c,s,t,m);
     if(t<90.f)reader::show(c,reader::desk(),t);
     return;
   }
   Stage a,b;
   float slide=sm(79.918f,81.063f,t),rise=inout(ramp(77.849f,79.209f,t));
   if(t<81.526f){
     travel::Set world(c);animateArchive(a,t,m,beat);world.put(P(0,-9.63f*slide,-.512f*slide));
   }
   T mount=reader::large();
   T display=mount*P(0,9.28f*(1-rise),-.019f);
   reader::show(c,display,t);
   if(t>79.13f){
     // 读出器与证件共用一张桌子，桌面从接收器后方升起。
     Stage lab;
     travel::Set office(c);voices::play(c,lab,t,m);
     T home=mount*travel::inverse(reader::desk());
     office.put(P(0,0,-16.42f*(1-inout(ramp(79.141f,81.366f,t))))*home);
   }
   b=art::bench();
   b.sky=rgb(0x132332);b.keyPower=1.527f;b.depth=.008f;b.span=13.119f;
   b.aimShadow=mount.p;b.bloom=.081f;b.streak=.054f;b.env=.48f;
   b.exposed=.961f;b.fringe=.000572f;
   V p=mount.p;
   b.point(1,p+V{-4.41f,2.024f,3.52f},rgb(0x7fdaff)*(.742f+.671f*reader::power(t)),5.18f);
   b.point(2,p+V{5.153f,3.112f,4.36f},rgb(0xffc276)*.77f,4.317f);
   // 从波形的缺口切到档案肖像。复归后姓名在与桌上证件相同的位置。
   if(f>=4871){
      V focus,offset;float bank;
      if(f<4923){
         float drag=ease(ramp(81.19f,82.045f,t));
         focus=mix(V{1.16f,-1.612f,.179f},V{2.128f,-1.381f,.179f},drag);
         offset=mix(V{-.721f,-.251f,4.106f},V{-.55f,-.21f,3.96f},drag);
         bank=5.38f-3.7f*drag;
      }else if(f<5007){
         float read=sm(82.045f,82.638f,t),settle=ease(ramp(82.885f,83.456f,t));
         focus={-3.57f-.14f*read,1.607f-.142f*settle,.16f};
         offset={-.46f+.52f*read,.24f-.28f*read,3.682f-.46f*read-.174f*settle};
         bank=-3.8f+3.65f*read;
      }else{
         float name=ease(ramp(83.455f,84.255f,t));
         focus={1.591f+.351f*name,.422f+.083f*name,.17f};
         offset={-.41f+.371f*name,-.74f+.33f*name,6.91f-.998f*name};
         bank=4.39f-3.68f*name;
      }
      b.cam(mount.pt(focus+offset),mount.pt(focus),35.35f,bank,.004f);
      s=b;return;
   }
   float u=sm(79.394f,80.914f,t);
   V eye=mix(V{-2.12f,-2.115f,6.546f},V{-1.147f,-1.19f,11.372f},u);
   V target=mix(V{-.148f,-2.018f,.21f},V{-.016f,.069f,.17f},u);
   b.cam(mount.pt(eye),mount.pt(target),40.647f,-3.54f+5.34f*u,.009f);
   s=travel::track(a,b,ramp(79.237f,80.675f,t),V{.693f,.378f,.418f},2.131f,.02f);
 }
