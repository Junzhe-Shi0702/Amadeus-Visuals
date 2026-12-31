 // 末根电杆留在左景。片头的红机从右下抬起，先亮信号格，再亮收件箱。
 void lastSignal(Stage& s,float t,Music m,float beat){
   carryVoice(s,t,m,beat);
   constexpr float send=220.907f,receive=221.948f;
   if(t<send)return;
   const V pole=voicePole(2),cyan=waveform::aquaLight;
   T camera=P(s.eye)*face(s.eye-s.look,s.up)*RZ(s.bank);
   float raise=sm(221.124f,221.768f,t),read=sm(221.878f,222.684f,t);
   float push=inout(ramp(222.892f,223.396f,t));
   float pulse=art::pulse(t,receive,222.093f,.079f)+art::pulse(t,222.684f,222.809f,.066f);
   float shake=pulse*sinf((t-receive)*tau*13.7f);
   V grip=mix(V{.129f,-.299f,-.357f},V{.069f,-.008f,-.287f},raise);
   grip=mix(grip,V{.047f,.0015f,-.257f},read);
   grip=mix(grip,V{0,-.0133f,-.177f},push)+V{.0011f,.00027f,0}*shake;
   T phone=camera*P(grip)*RY(-.242f+.146f*read-.37f*(1-raise))*
      RX(-.09f-.267f*(1-raise))*RZ(-.162f+.068f*read+.117f*push+.013f*shake)*S(season::phoneScale);
   livecall::body(c,phone);c.show("lc01_lcd",phone);
   T lcd=phone*P(0,livecall::y0,livecall::faceZ);
   // 街景离原点逾 30 米，面板与黑玻璃之间留约 0.22 毫米，避免深度精度不足。
   V bars=lcd.pt({-1.019f,1.92f,.022f});
   float power=sm(receive-.014f,receive+.066f,t);
   if(power>0){
     c.show("rn26_lcd",lcd*S(1,1,6),W*power,.83f+.33f*pulse);
     T text=lcd*P(0,0,.023f);
     duet::prop::ink(c,text*P(0,1.45f,0),U"受信箱",1.939f,.413f,letter::Tube,power);
     duet::prop::ink(c,text*P(0,-.726f,0),U"未読",1.31f,.461f,letter::Amber,power);
     duet::prop::ink(c,text*P(-.818f,-1.889f,0),U"保存",.61f,.235f,letter::Milk,power);
     duet::prop::ink(c,text*P(0,-1.889f,0),U"開く",.64f,.246f,letter::Frost,power);
     duet::prop::ink(c,text*P(.813f,-1.889f,0),U"戻る",.61f,.235f,letter::Milk,power);
     float size=1.67f*(.768f+.232f*power+.073f*pulse);
     c.show("d41_env",text*P(0,.265f,0)*S(size)*P(0,-.3305f,0),W*power,1.03f+.347f*pulse);
   }
   // 信号从瓷瓶跃到屏幕左上角。按透视深度分配行程，避免最后几厘米一帧掠完。
   const float farZ=dot(camera.z,s.eye-pole),nearZ=dot(camera.z,s.eye-bars);
   auto point=[&](float u){
     float k=u*farZ/mix(nearZ,farZ,u);
     // 最后半掌距离从护框前方绕入，让落点停在信号格上。
     float d=mix(farZ,nearZ,k)-nearZ*1.73f*(1-u)*sm(.61f,.89f,u);
     V ray=mix((pole-s.eye)/farZ,(bars-s.eye)/nearZ,u);
     return s.eye+d*(ray+camera.y*(.116f*u*(1-u)));
   };
   constexpr float flight=.511f,interval=(13365.f/60.f-receive)*.5f;
   auto phase=[&](int i){return 1.f+(t-receive-interval*i)/flight;};
   float tail=sm(222.785f,222.945f,t),head=sat(phase(0));
   if(head>tail){
     V last=point(tail);
     for(int j=1;j<=60;j++){
       float u=mix(tail,head,sm(j/60.f)),strength=0;
       for(int i=0;i<3;i++){
         float behind=phase(i)-u;
         if(behind>=0)strength=std::max(strength,1-sm(0,.38f,behind));
       }
       V p=point(u);
       float w=dot(camera.z,s.eye-p)*(.00172f+.0034f*strength);
       travel::line(c,last,p,w,cyan,1.08f+1.34f*strength);
       last=p;
     }
   }
   // 波前从下横担向接收端展开，收尾时只收窄线径，不在天空留下黑边。
   for(int i=-1;i<3;i++){
     float q=(t-(i<0?send:receive-flight+interval*i))/.754f;
     if(q>0&&q<1){
       V last{};
       for(int j=0;j<=28;j++){
         float a=-1.08f+2.16f*j/28;
         V p=pole+camera.z*.096f+(camera.x*cosf(a)+camera.y*sinf(a))*(.12f+.734f*q);
         if(j)travel::line(c,last,p,.014f*sinf(piF*q)*cosf(a),cyan,1.526f);
         last=p;
       }
     }
     if(i<0||phase(i)<0||phase(i)>=1.12f)continue;
     V p=point(sat(phase(i)));
     float r=.0118f*dot(camera.z,s.eye-p)*(1-sm(.941f,1.12f,phase(i)));
     if(r>.0001f)c.show("d41_spark",P(p)*S(r),waveform::calcium,2.74f);
   }
   float rack=sm(221.557f,221.964f,t);
   s.focus=1.f/mix(1.f/farZ,1.f/dot(camera.z,s.eye-lcd.p),rack);
   s.point(1,phone.pt({-2.19f,2.9f,3.792f}),rgb(0xffbc7a)*2.617f,.196f);
   s.point(2,bars+camera.z*.031f,cyan*(.043f+1.041f*pulse),.073f);
   s.exposed*=1-.15f*rack;
   s.shafts*=1-.876f*rack;
   // 推近暖色信封，接 #13404 同位置的 C204 封签。
   s.fov=mix(s.fov,13.28f,push);
 }
