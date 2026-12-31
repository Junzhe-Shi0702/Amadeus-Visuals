 void removePrefix(std::initializer_list<std::string_view> prefix){
   for(auto& o:c.all)for(auto n:prefix)if(o.name.starts_with(n)){o.inst.clear();break;}
 }
 void doorway(Stage& s,float t,Music m){
   float entry=ramp(.233f,9.514f,t);
   float power=.66f+.193f*sm(.62f,1.09f,t)+.145f*accent(t,.311f);
   blocklab::lighting(s,power);blocklab::draw(c,t,power);
   blocklab::camThrough(s,entry);s.fade=sm(.012f,.666f,t);
   if(t<2.36f){
      float f=sm(.579f,2.36f,t);
      float u=sm(-.39f,2.81f,t);
      T site=blocklab::site();
      V from=site.pt(V{1.386f-1.302f*u,1.548f+.413f*u,-3.503f+.153f*u});
      V focus=site.pt(V{.815f-.779f*u,1.606f+.635f*u,-.025f});
      s.eye=mix(from,s.eye,f); s.look=mix(focus,s.look,f);
      s.bank=mix((.96f-2.15f*u)*deg,s.bank,f);s.fov=mix(65.54f,s.fov,f);
      s.focus=len(s.look-s.eye);
      s.exposed+=.15f*(1-f);
      s.point(1,mix(site.pt(V{.826f,2.026f,-1.608f}),s.lamp[1],f),
                mix(rgb(0xffcc94)*3.76f,s.radiance[1],f),mix(2.64f,s.lr[1],f));
   }
   // The monitor types the seven letters on the ascending notes, in the same
   // room in which the name on the physical telephone will immediately appear.
   T desk=blocklab::roomRoot(),crt=desk*pc88::tube(),hand=desk*room::phoneRig();
   pc88::desk(c,desk,power);
   // 横机箱的实物高度为 150 毫米。向桌面转过来时，把视线一起抬到显像管中心。
   V follow=desk.v(V{0,pc88::rise,-.17f})*sm(5.55f,8.17f,t);
   s.eye+=follow*.64f;s.look+=follow;
   removePrefix({"crt10_","m3_"});
   float letters=0;
   for(float at:{6.395f,6.965f,7.440f,7.810f,8.470f,8.730f,8.930f})letters+=sm(at-.014f,at+.078f,t);
   terminal::text(c,crt,letters/7,.99f);
   float r=sm(9.626f,9.783f,t);
   livecall::ring(c,s,hand,t,m);
   float turn=sm(8.851f,10.461f,t),approach=sm(10.127f,12.466f,t);
   float ping=sm(12.319f,12.498f,t),push=sm(12.592f,13.451f,t);
   float focus=sm(9.21f,10.59f,t);
   V eyeLocal=mix(V{-1.59f,-3.41f,10.48f},V{.617f,-.947f,6.754f},approach);
   V read=mix(V{-.04f,.107f,.212f},V{-.057f,.713f,.206f},approach);
   eyeLocal=mix(eyeLocal,V{-.14f,1.03f,3.971f},push);
   read=mix(read,V{.036f,1.096f,.206f},push);
   V dst=hand.pt(eyeLocal);
   V pos=mix(s.eye,dst,turn)+V{.046f,.061f,-.027f}*(turn*(1-turn)*4);
   V aim=mix(s.look,hand.pt(read),turn);
   s.up=unit(mix(Y,unit(hand.y),sm(9.211f,10.527f,t)));
   auto fmt=mix(s.fov,43.2f-5.021f*approach+2.83f*push,turn);
   float roll=mix(s.bank/deg,7.44f-11.18f*approach-3.21f*push,turn)+4.066f*sinf(piF*turn);
   float ff=mix(len(s.look-pos),dot(hand.p-pos,unit(aim-pos)),focus);
   s.cam(pos,aim,fmt,roll,.0031f+.0045f*turn+.0052f*sinf(piF*turn),std::max(.034f,ff));
   s.aimShadow=mix(s.aimShadow,hand.p,turn);s.span=mix(s.span,.509f,turn);
   s.point(2,hand.p+Y*.072f,rgb(0x6ccdda)*(.03f+r*(.82f+.28f*accent(t,.29f))),.175f);
   if(t>12.507f){
     // Glide up the copper badge and fill the same optical axis as the first
     // element of the next lens. All measurements remain in phone space.
     float fly=sm(12.507f,13.179f,t),close=sm(12.801f,13.369f,t);
     V sensor={0,livecall::shell::v(74),.2008f};
     V at=hand.pt(sensor);
     V from=hand.pt(sensor+V{.032f,.064f,1.762f});
     s.eye=mix(s.eye,from,fly);s.look=mix(s.look,at,fly);
     s.fov=expf(mix(logf(s.fov),logf(.93f),close));
     s.focus=mix(s.focus,len(s.eye-at),fly);
     s.bank=mix(s.bank,-7.f*deg,fly);
     s.aperture*=1-.975f*fly;
     s.point(1,hand.pt(sensor+V{.12f,.418f,.61f}),rgb(0x83cbff)*(.63f+1.7f*close),.019f);
   }
   s.exposed*=1-.161f*turn;s.other.w=1;
   s.bloom+=.032f*r+.041f*(ping-push);
 }
 void optical(Stage& s,float t,float u,Music m,float beat){
   s=art::bench();
   // Six attacks are the mechanical detents of the barrel. The zoom continues
   // across the release of the springs and through the clear central aperture.
   float expand=0,ring=0;
   for(float at:{13.220f,13.385f,13.560f,13.735f,13.9f,14.07f}){
     float age=std::max(0.f,t-at);expand+=sm(at-.048f,at+.098f,t)/6;
     ring+=sinf(age*36.7f)*expf(-age*11.7f);
   }
   float scan=.06f+.83f*sm(13.508f,15.611f,t),z=sm(14.194f,14.92f,t);
   float transit=sm(14.758f,15.862f,t),side=sm(13.087f,14.316f,t);
   mobile::lens(c,{},sat(expand+.015f*ring),scan);

   flow::dust(c,P(0,0,-1.2f),447,5.91f,t,.231f+.19f*beat,.0042f);
   s.other.y=1;s.keyPower=3.14f;s.bloom=.125f;
   s.point(2,V{0,-.41f,-3.2f},waveform::aquaLight*(1.97f+beat*2.64f),2.9f);
   s.point(1,V{-1.847f,.94f,1.84f},rgb(0xff6934)*(1.71f+1.81f*beat),1.91f);
   V a=V{.574f,1.341f,4.26f},b=V{5.52f,1.62f,5.92f},d=V{.002,.005,-4.887};
   V pos=mix(mix(a,b,side),V{.07f,.006f,5.89f},z);
   pos=mix(pos,d,transit);
   V target=mix(V{0,.03f,.637f},V{0,0,-8.067f},sm(14.195f,15.395f,t));
   s.cam(pos,target,38.9f+10.77f*side-1.21f*ring,-7-18*side+35*z+26*transit+.47f*ring,.0065f);
   s.span=6.76f;s.exposed=.934f;
 }
 void micrograph(Stage& s,float t,int k,float u,Music m,float beat){
   if(k==Chip||k==Gate){
     float a=u*.21f+.79f*sm(u);
     aperture(s,t,m,k==Chip?cut::Die:cut::Gate,a,beat);
     if(k==Chip){
       s.point(2,s.look+V{-.069f,.231f,.24f},waveform::heat*(.531f+.457f*beat),.63f);
       s.span=4.66f;s.aimShadow=s.look;s.bloom=.127f;
       s.fov+=7.1f*sinf(piF*a);
     }else{
       float on=sm(17.86f,18.018f,t);
       s.point(1,s.look+Y*.32f,waveform::aquaLight*(1.257f+1.37f*on),1.18f);
       s.fov+=5.78f*sinf(piF*u);s.aimShadow=s.look;
     }
     s.exposed*=.91f;
   }else if(k==Fiber){
     float reach=.635f*u+.365f*sm(u);
     sequence(s,t,m,cut::Pair,reach,beat);
     s.cam(s.eye,s.look,s.fov+7.27f*sinf(piF*u),s.bank/deg+13.51f*sinf(piF*reach),.007f);
     s.exposed*=1.15f;
   }else{
     float engage=sm(21.553f,22.717f,t),lock=sm(22.895f,23.053f,t),light=sm(23.566f,23.747f,t);
     s=art::bench();s.aimShadow=V{.29f,.1f,.48f};s.span=4.7f;
     lab::relay(c,{},engage,light*(.793f+.203f*beat));
     for(int i:{-1,1})lab::relay(c,P(0,i*3.27f,-1.34f),1,.12f);
     micro::pcb(c,P(0,0,-3.36f)*S(2.28f),u);
     V target=lab::tip(engage)+V{.13f,.31f,.12f};
     V led=V{.753f,.398f,.51f};
     float push=sm(21.319f,23.371f,t),ret=sm(23.747f,25.842f,t);
     V eye=mix(V{1.508f,2.142f,5.912f},V{1.26f,.87f,1.68f},push);
     eye=mix(eye,V{.794f,.46f,.731f},ret)+Y*(.11f*sinf(piF*lock));
     s.cam(eye,mix(target,led,sm(22.013f,23.428f,t)),36+2.8f*push+7*ret,-10+16*push,.014f);
     s.exposed=.973f-.45f*push+.257f*light;
     s.point(2,led+Z*.24f,mix(waveform::aquaLight,rgb(0xffa84c),ret)*(.24f+3.421f*light),.29f);
     s.bloom=.14f+.095f*ret;
     s.point(0,V{3,2,2},rgb(0x55badd)*1.43f,2.3);
     flow::dust(c,P(1.0,.8,1.07),116,1.77f,t,.68f,.0024f);
   }
 }
