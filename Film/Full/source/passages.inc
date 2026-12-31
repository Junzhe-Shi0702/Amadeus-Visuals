 // 推演的慢拍和原速在约 60.026 秒相交。前后各用四分之一秒匀加速，
 // 让同一台相机在「ノイズ」起音前回到原速，接收板始终留在桌上。
 static float inferenceTime(float t){
   constexpr float cue=57.213f,entry=58.02f,rate=.71317f,half=.25f;
   constexpr float cross=cue+(entry-cue)/(1-rate);
   if(t<=cross-half)return entry+(t-cue)*rate;
   if(t>=cross+half)return t;
   return t+(1-rate)*sq(cross+half-t)/(4*half);
 }
 // 2 physical assemblies sit on one plinth. The transfer starts in the last
 // half-beat of the originating action. Both remain live for the dolly.
 void sendAcross(Stage& s,float t,Music m,float beat){

   if(t>64.636f){meterToRoof(s,t,m,beat);return;}
   Stage a,b;T mat=P(7.66f,.072f,-2.343f)*RY(-.442f);
   T panel=mat*P(7.163f,.397f,-.305f)*RY(-.276f)*S(1.06f);
   if(t<63.654f){
      travel::Set old(c);net(a,t,m,beat);
      float clear=sm(62.98f,63.638f,t);
      old.put(P(mat.v(V{-4.31f,.13f,-1.96f})*clear));
   }
   travel::Set mark(c);
   telegram::receive(c,b,t,m,beat);
   mark.pose(b,panel);
   if(t<63.654f){
     float x=ramp(62.462f,63.365f,t);
     s=travel::track(a,b,x,mat.v(V{.131f,.39f,.893f}),-5.53f,-.037f);
     // Detail of two fibre conductors. On the trailing edge the red tip
     // reaches a different socket from the one that emitted the amber tip.
     for(int d:{-1,1}){
       V p=mat.pt(infer::readout(1.f)+Y*(d*.057f)),q=panel.pt(V{-2.695f,.007f+d*.201f,.118f});
       V last=p;
       for(int i=1;i<=59;++i){
         float z=i/59.f;
         V at=mix(p,q,z)+V{.1f,-.197f,.23f}*sinf(piF*z)+Y*(d*.172f*sinf(z*piF*2));
         float light=expf(-sq((z-1.45f*(x-.137f-.039f*d))*6.71f));
         V col=d>0?waveform::heat:waveform::aquaLight;
         travel::line(c,last,at,.0178f,col,.126f+light*3.12f);
         last=at;
       }
     }
   }else s=b;
 }
 void meterToRoof(Stage& s,float t,Music m,float beat){
   Stage roof;
   if(t>=67.911f){promise(s,t,m,beat);return;}
   Stage dial;
   travel::Set device(c);
   telegram::receive(c,dial,t,m,beat);
   // 印刷板在台背的黑色罩壳内。外景未再给它独立的背景面。
   if(t>65.003f){
     for(auto& item:c.all)if(!item.name.starts_with("d24_")&&
        item.name!="~d24_prism"&&item.name!="m24_RINE"&&item.name!="~jp_type")item.inst.clear();
   }
   device.pose(dial,silverwire::meter());
   promise(roof,t,m,beat);
   s=travel::track(dial,roof,ramp(64.994f,65.969f,t),V{-.255f,.416f,.333f},2.18f,-.048f);
 }
 // 报告右页的图表在观众眼前直接接向读出电路。纸张始终钉在桌面。
 void lesson(Stage& s,float t,Music m,float beat){
   if(t<56.923f){puzzle::play(c,s,t,m);lastdrop::water(c,t);return;}
   if(t>=58.91f){sendAcross(s,t,m,beat);return;}
   Stage a,b;
   T page=P(-10.261f-2.87f*sm(57.818f,58.844f,t),.154f,-2.281f)*RY(.193f+1.119f*sm(57.58f,58.638f,t))*RZ(.016f);
   T lab=page*travel::inverse(puzzle::chart());
   travel::Set pupils(c);
   puzzle::play(c,a,t,m);lastdrop::water(c,t);
   pupils.pose(a,lab);
   // 只取靠左的桌沿。纸面离开焦点之后，镜头沿图表的箭头走向神经节点。
   travel::Set circuits(c);sendAcross(b,t,m,beat);
   float look=ramp(57.261f,58.753f,t);
   s=travel::track(a,b,look,V{-.103f,.451f,1.134f},-4.17f,-.057f);
 }
