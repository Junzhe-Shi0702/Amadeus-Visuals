 Stage frame(float t,float center,int forced=-1){
   c.reset();Stage s=art::bench();Music m=track.at(center);letter::audit={};
   if(forced==-7||forced==-12){
     passage05n::play(c,s,t,m,forced==-12);
     return s;
   }
   int k=forced==-1?partAt(lroundf(center*60)):forced;
   auto a=start[k]/60.f,b=start[k+1]/60.f;
   float u=ramp(a,b,t);
   float beat=sat(.76f*accent(t)+.24f*m.attack);
   const int f=int(lroundf(center*60));
   if(k<=Array)teardown(s,openClock(t),m,beat);
   else if(k>=Chip&&k<=GlassMemory)hall(s,t,m,beat,k);
   else if(k==Unsent||k==Lid)lastdrop::play(c,s,mix(center,t,1-.646f*sm(46.141f,46.207f,center)*(1-sm(46.57f,46.687f,center))),m);
   else if(k>=Latch&&k<=Net){
      if(f<3424||(f<3444&&k!=Net)){
         puzzle::play(c,s,t,m);lastdrop::water(c,t);
      }else sendAcross(s,inferenceTime(t),m,beat);
   }
   else if(k==Keys||k==Principle||k==Promise){
      if(f<3854||(f<3882&&k!=Promise))sendAcross(s,t,m,beat);
      else if(f<4008)crossing05k::fly(c,s,t,m,beat);
      else remember(s,68.964f+.096f*ramp(67.5f,69.06f,t),m,beat);
   }
   else if(k>=Cortex&&k<=Introduce)remember(s,t,m,beat);
   else if(k==Familiar||k==NewName){
      if(f<5660)voices::play(c,s,t,m);
      else if(f<5860||k==Familiar)return05m::room(c,s,t,m);
      else return05m::optics(c,s,t,m);
   }
   else if(k==Together&&f>=6307)cafe05l::expose(c,s,t,m);
   else if(k==Cup||k==Maho||k==Together)colleagues(s,k,t,m);
   else if(k>=Correction&&k<=Farewell){
       if(f>=7798||(f>=7770&&k==Salieri))darkroom05j::play(c,s,t,m);
       else cabinet(s,t,m,beat);
   }
   else if(k==OneWay&&f<8122)darkroom05j::play(c,s,t,m);
   else if(k>=OneWay&&f<9624){
     express05j::play(c,s,t,m,beat);
     if(f<8545){
       // 相纸下面从一开始就有真实舱体。纸角揭开时相机已在向门口运动。
       auto q=express05j::entry(8545.f/60.f),r=express05j::entry(8546.f/60.f);
       float d=std::clamp(8545.f/60.f-t,0.f,2.8f);
       V p=q.eye+(q.eye-r.eye)*(60*d)+V{-.096f,.022f,.145f}*sq(d);
       V aim=q.look+(q.look-r.look)*(60*d);
       s.cam(p,aim,q.fov+(q.fov-r.fov)*60*d,q.bank+(q.bank-r.bank)*60*d,.0023f);
     }
   }
   else if(k>=LaunchPad&&k<=Companions){
      if(f>=10016&&k==Companions){
          const float p=ramp(166.94f,169.78f,t);
          original(s,"SG0_EV074A",.437f+.018f*p,.379f+.025f*p,1.42f+.031f*p);
      }else embark(s,t,m,beat);
   }
   else if(t>=182.10f&&k<=Future&&k>=Years)carryBeta(s,t,m,beat);
   else if(k==Years||k==Outside||k==Vanish){
     chronicle::play(c,s,t,m);
     if(t<171.718f)inDoor(chronicle::projection(),t);
   }
   else if(k==Future||k==Recording||k==Shutter)onrecord::play(c,s,t,m);
   else if(k==Packet||k==Relay||k==Received)envelope::play(c,s,t,m);
   else if(k==Parallax||k==Dawn||k==Run)lastSignal(s,t,m,beat);
   else if(k>=Title)closing::title(c,s,t);
   else if(k>=Run){
     float sceneTime=closing::storyTime(t);
     farewell(s,sceneTime,m,beat);
     closing::departure(c,s,t,sceneTime,launchSite());
   }
   else vignette::scene(c,s,k,t,u,m,beat);
   if(k==Fiber||k==Link)port::traffic(c);
   period_lab::apply(c,t);
   period_record::apply(c,t);
   finishLight(s,k,t,m,beat);
   if(k==NewName&&f>=5860&&f<5948)return05m::locate(s);
   if(f>=5504&&f<5660&&k==Familiar)
     sight05m::approach(s,sight05m::avatarTarget(t),voices::display().z,t*60.f,false);
   if(f>=13562&&f<13730){
     auto site=launchSite();
     sight05m::approach(s,sight05m::irisTarget(site),site.z,t*60.f,true);
   }
   if((k==Mayuri||k==Companions)&&f>=9960&&f<10230){
     const bool top=k==Mayuri;
     sight05m::panels(s,top?cabinFilm().pt({0,0,.0004f}):O,top,t*60.f);
   }
   if(f>=11088&&f<11317){
     // 三次曝光都落在当前摄影机里的实物上。转弯前的光束沿入口，后两次落到不同管芯。
     const auto& pieces=c.all.at(c.names.at("bt25_rack")).inst;
     if(pieces.empty())throw std::runtime_error("世界线仪表未入场");
     const auto& z=pieces.back();T mount{z.x.xyz,z.y.xyz,z.z.xyz,z.p.xyz};
     auto project=[&](V p){return sight05m::screen(s,mount.pt(p));};
     V2 upper,lower;
     if(f<11190){
         float a=sm(11124.f,11157.f,t*60.f);
         V2 plug={.552f,.426f};
         if(a>0){
            V2 dest=project(betaLead(sm(11154.f,11180.f,t*60.f)));
            plug={mix(plug.x,dest.x,a),mix(plug.y,dest.y,a)};
         }
         upper=lower=plug;
     }else{
         float side=f<11250?1.f:-1.f;
         upper=project(V{side*.951f,.488f,.194f});
         lower=project(V{side*1.902f,-.548f,.165f});
     }
     s.ages=Q{upper.x,upper.y,lower.x,lower.y};
   }
   if((f>=6411&&f<6483&&(k==Together||k==Correction))||(f>=13396&&f<13456)){
     T a=face(s.eye-s.look,s.up)*RZ(s.bank);
     auto screen=[&](V v)->V2{V d=v-s.eye;float r=-.5f/(dot(a.z,d)*tanf(s.fov*.5f*deg));
          return {.5f+.5625f*r*dot(d,a.x),.5f-r*dot(d,a.y)};};
     if(k==Together){
       V2 p=screen(V{0,0,cafe05l::lip}),x=screen(V{cafe05l::rim,0,cafe05l::lip});
       V2 y=screen(V{0,-cafe05l::rim,cafe05l::lip});
       s.glow=Q{p.x,p.y,x.x,x.y};s.ages=Q{y.x,y.y,0,0};
     }else{
       if(k==Correction){
          T a=notes05n::origin();
          V2 p=screen(a.p),x=screen(a.pt({.522f,0,0})),y=screen(a.pt({0,-.522f,0}));
          s.glow=Q{p.x,p.y,x.x,x.y};s.ages=Q{y.x,y.y,0,0};
          return s;
       }
       // 读取已经摆在场内的两件实物。连同舞台缩放和最终镜头起伏投影各自四角。
       auto& pieces=c.all.at(c.names.at(k==Run?"d41_pocket":"a42_cell")).inst;
       if(pieces.empty())throw std::runtime_error("片尾的信封或铭牌缺失");
       const auto& z=pieces.back();T x{z.x.xyz,z.y.xyz,z.z.xyz,z.p.xyz};
       V o=k==Run?V{0,0,.003f}:V{0,.046f,.214f};
       float w=k==Run?.446f:.3185f,h=k==Run?0.f:.0785f;
       float y=k==Run?.614f:h,lo=k==Run?.047f:-h;
       V2 ul=screen(x.pt(o+V{-w,y,0})),ur=screen(x.pt(o+V{w,y,0}));
       V2 bl=screen(x.pt(o+V{-w,lo,0})),br=screen(x.pt(o+V{w,lo,0}));
       s.glow=Q{ul.x,ul.y,ur.x,ur.y};s.ages=Q{bl.x,bl.y,br.x,br.y};
     }
   }
   return s;
 }
