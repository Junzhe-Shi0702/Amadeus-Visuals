 #include "tower_05k.inc"
 // 红灯和塔身始终在左景。片头的红机从右下抬起，先亮信号格，再亮收件箱。
 void lastSignal(Stage& s,float t,Music m,float beat){
   if(t<towerTurn){carryVoice(s,t,m,beat);return;}
   toTower(s,t,m,beat);
   constexpr float send=221.163f,receive=221.948f;
   if(t<send)return;
   const V beacon=roof::beacon,cyan=waveform::aquaLight;
   T camera=P(s.eye)*face(s.eye-s.look,s.up)*RZ(s.bank);
   float raise=sm(221.124f,221.768f,t),read=sm(221.878f,222.684f,t);
   float push=sm(222.821f,223.723f,t);
   float opening=sm(223.046f,223.463f,t),present=sm(223.293f,223.854f,t);
   float pulse=art::pulse(t,receive,222.093f,.079f)+art::pulse(t,222.684f,222.809f,.066f);
   float shake=pulse*sinf((t-receive)*tau*13.7f);
   V grip=mix(V{.129f,-.299f,-.357f},V{.069f,-.008f,-.287f},raise);
   grip=mix(grip,V{.047f,.0015f,-.257f},read);
   grip=mix(grip,V{0,-.0127f-.0184f*present,-.177f},push)+V{.0011f,.00027f,0}*shake;
   T phone=camera*P(grip)*RY(-.242f+.146f*read-.37f*(1-raise)+.095f*push)*
      RX(-.09f-.267f*(1-raise)+.091f*push)*RZ(-.162f+.068f*read+.092f*push+.013f*shake)*S(season::phoneScale);
   livecall::body(c,phone);c.show("lc01_lcd",phone);
   T lcd=phone*P(0,livecall::y0,livecall::faceZ);
   // 街景离原点逾 60 米，面板与黑玻璃之间留约 0.22 毫米，避免深度精度不足。
   V bars=lcd.pt({-1.019f,1.92f,.022f});
   float power=sm(receive-.014f,receive+.066f,t);
   if(power>0){
     c.show("rn26_lcd",lcd*S(1,1,6),W*power,.83f+.33f*pulse);
     T text=lcd*P(0,0,.023f);
     if(opening<.999f)duet::prop::ink(c,text*P(0,1.45f,0),U"受信箱",1.939f,.413f,letter::Tube,power*(1.f-opening));
     if(opening<.999f)duet::prop::ink(c,text*P(0,-.726f,0),U"未読",1.31f,.461f,letter::Amber,power*(1.f-opening));
     duet::prop::ink(c,text*P(-.818f,-1.889f,0),U"保存",.61f,.235f,letter::Milk,power);
     duet::prop::ink(c,text*P(0,-1.889f,0),U"開く",.64f,.246f,letter::Frost,power);
     duet::prop::ink(c,text*P(.813f,-1.889f,0),U"戻る",.61f,.235f,letter::Milk,power);
     float size=1.67f*(.768f+.232f*power+.073f*pulse);
     T env=text*P(0,.265f,0)*S(size)*P(0,-.3305f,0);
     if(t<223.04f)c.show("d41_env",env,W*power,1.03f+.347f*pulse);
     else{
       c.show("d41_pocket",env,W*power,1.03f);
       c.show("d41_fold",env*P(0,.614f,.0022f)*RX(-opening*3.133f)*P(0,-.614f,-.002f),
              W*power,1.03f-.219f*sinf(piF*opening));
     }
   }
   // 镜头通道保存三维塔灯和屏幕位置。波前在景深处理时读取场景深度，按距离照亮楼顶。
   const float farZ=dot(camera.z,s.eye-beacon);
   if(t<223.f){
     s.glow=to4(beacon,5311.f);
     s.ages=to4(bars,(t-send)/(receive-send));
   }
   float rack=sm(221.557f,221.964f,t);
   s.focus=1.f/mix(1.f/farZ,1.f/dot(camera.z,s.eye-lcd.p),rack);
   s.point(1,phone.pt({-2.19f,2.9f,3.792f}),rgb(0xffbc7a)*2.617f,.196f);
   s.point(2,bars+camera.z*.031f,cyan*(.043f+1.041f*art::pulse(t,receive-.041f,receive+.143f,.119f)),.073f);
   s.exposed*=1-.15f*rack;
   s.shafts*=1-.876f*rack;
   // 信封盖翻开，手机跟着抽出的信纸略微下沉。
   s.fov=mix(s.fov,13.28f,push);
 }
