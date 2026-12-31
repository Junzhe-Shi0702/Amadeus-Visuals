 #include "leap.inc"
 // Clockwork to headband to a signal line. Axis changes all happen within
 // one constructed set. The insulator over the die shares the bond pads.
 void circuit(Stage& s,float t,Music m,float beat){
   const T pkg=P(0,0,-8.352f)*S(.651f);
   const T section=pkg*P(-.064f,.115f,.971f)*S(.0671f);
   float f=ramp(15.649f,17.455f,t),g=ramp(17.455f,18.643f,t);
   float scan=.027f+sm(15.671f,17.39f,t)*.968f;
   float close=sm(14.994f,15.862f,t);
   float rise=inout(ramp(16.831f,17.695f,t));
   if(t<20.934f){
     travel::Set backplane(c);
     micro::package(c,pkg,sm(14.817f,15.934f,t),scan);
     micro::substrate(c,pkg*P(-2.34f,-.36f,-.15f)*S(3.f),.852f);
     // 追线时保留晶片到离开视野。照明范围随光点收窄，后方金属走线退到暗部。
     if(t>18.424f)backplane.each([&](const string&,Item& item){
        item.tint.xyz*=1.f-.61f*sm(18.424f,19.19f,t);
     });
   }
   if(t<16.834f){
     Stage a;optical(a,t,ramp(13.215f,15.649f,t),m,beat);s=a;
   }
   if(t>14.859f&&t<17.917f){
     float p=f*.21f+.79f*sm(f);
     Stage b=art::bench();b.exposed=.91f;
     b.span=4.77f;b.bloom=.127f;
     V q=mix(V{-2.361f,-.197f,.711f},V{-.056f,.118f,.868f},p);
     b.cam(q+mix(V{-1.474f,-2.069f,4.78f},V{.033f,-.22f,.68f},p),q,47-10*sm(p)+7.1f*sinf(piF*p),-11+24*p,.0061f);
     b.point(1,V{1.4f,-2.4f,4.9f},rgb(0xfff2dc)*4.6f,2.9f);
     b.point(2,b.look+V{-.069f,.231f,.24f},waveform::heat*(.531f+.457f*beat),.63f);
     travel::Set pose(c);pose.pose(b,pkg);
     s=t<16.81f?travel::track(s,b,ramp(15.381f,15.969f,t),V{.013f,.163f,-.134f},-5.84f,.019f):b;
   }
   if(t<16.065f)return;
   if(t<20.934f){
     float v=ramp(17.189f,18.615f,t),u=.31f*v+.69f*sm(v);
     float conduct=sm(17.458f,18.176f,t);
     travel::Set board(c);
     Stage b=art::bench();
     T wafer=P(0,0,-3.18f*(1.f-rise));
     micro::fet(c,wafer,conduct);
     for(int i=1;i<=2;i++)micro::fet(c,wafer*P(-7.76f*i,.04f,-.31f),sat(conduct+.16f*i));
     for(int i=-1;i<2;i++)micro::fet(c,wafer*P(7.76f*i,4.52f,-.708f),sat(.24f+conduct*.63f));
     V look=mix(V{-1.611f,.083f,-.088f},V{2.693f,.021f,-.041f},u);
     V eye=look+mix(V{2.916f,3.312f,7.74f},V{-2.168f,1.031f,3.73f},sm(u));
     b.cam(eye,look,43+5.62f*sinf(piF*u),-11+27*u,.0112f);
     b.point(1,look+Y*.32f,waveform::aquaLight*(1.257f+1.37f*sm(17.82f,18.025f,t)),1.18f);
     b.aimShadow=look;b.span=4.6f;b.exposed=.967f;
     board.pose(b,section);
     if(t>=17.912f)s=b;else s=travel::track(s,b,ramp(17.092f,17.844f,t),section.v(V{.1f,.817f,.439f}),-1.628f,-.025f);
   }
   if(t<17.341f)return;
   // 接头随晶体管截面升起，从画外滑入，到栅压稳定时压住漏极焊盘。
   float engage=1-inout(ramp(17.341f,17.972f,t));
   const T device=section*P(5.82f*engage,0,-3.18f*(1-rise))*leapRig();
   if(t<20.934f){
     travel::Set assembly(c);
     leapPulse(t,beat);
     Stage b=art::bench();
     float reveal=sm(18.585f,19.109f,t),ride=sm(19.223f,19.908f,t);
     // 从晶体管的漏极攀上架空铜线，掠过顶层电路，再沿排线降至耳罩的应力套。
     V focus=mix(V{.426f,1.519f,.49f},V{.886f,-.051f,.478f},reveal);
     V eye=mix(V{-.166f,4.531f,5.663f},V{4.06f,3.71f,7.522f},reveal);
     eye=mix(eye,V{3.286f,-.442f,5.334f},ride);
     focus=mix(focus,V{3.151f,-1.312f,1.585f},ride);
     b.cam(eye,focus,40.1f+2.3f*reveal-1.8f*ride,-3.144f+4.31f*reveal-4.931f*ride,.0036f);
     b.sun=unit(V{.323f,.738f,.617f});b.keyPower=2.671f;b.env=.861f;
     b.point(0,V{-2.98f,2.337f,1.74f},rgb(0xa6d9ff)*3.43f,4.418f);
     b.point(1,V{1.425f,1.04f,2.543f},rgb(0xffb35e)*(.34f+.831f*sm(18.641f,18.845f,t)),1.98f);
     b.point(2,leapRibbon(sm(18.991f,19.497f,t))+Z*.314f,waveform::aquaLight*(1.359f+.252f*beat),1.69f);
     b.aimShadow=focus;b.span=6.44f;b.bloom=.117f;b.exposed=1.044f;
     assembly.pose(b,device);
     if(t<18.865f)s=travel::track(s,b,ramp(18.146f,18.814f,t),section.v(V{0,.591f,1.136f}),1.93f,-.038f);
     else s=b;
   }
   if(t<18.56f)return;
   T base=section*leapHarness();
   float p=ramp(19.922f,21.61f,t),r=.637f*p+.363f*sm(p);
   float u=art::easeMix(r);
   if(t<24.389f){
     travel::Set pair(c);Stage a=art::vault();a.other.y=1;
     flow::signal(c,{},r,beat);
     for(int i=0;i<3;i++){
       micro::substrate(c,P(-3.912f,.302f,-2-5.f*i)*RY(piF/2),frac(.361f*i+r));
       micro::substrate(c,P(4.792f+.477f*i,-.209f,-2-5.f*i)*RY(-piF/2),frac(.387f*i+r));
     }
     flow::dust(c,P(0,0,-5.1f),191,7.54f,t,.41f);
     float q=.017f+u*.847f;
     V eye=mix(flow::wireAt(q,0),flow::wireAt(q,1),.48f)+V{-.39f,.53f,3.12f};
     V aim=mix(flow::wireAt(q+.143f,0),flow::wireAt(q+.143f,1),.33f);
     a.cam(eye,aim,54.25f+10.94f*u+6.13f*sinf(piF*r),-17.f+26.f*sm(.18f,.92f,u)+9.61f*sinf(piF*r),.0068f);
     a.point(1,flow::wireAt(q,1)+X*.36f,rgb(0xff5337)*2.64f,1.63f);
     a.aimShadow=aim;a.span=4.38f;a.exposed*=1.169f;a.echo=.119f*u;
     pair.pose(a,base);
     if(t<20.889f)s=travel::track(s,a,ramp(19.692f,20.201f,t),device.v(V{-.241f,.064f,.791f}),3.41f,.032f);
     else s=a;
   }
   if(t<19.343f)return;
   travel::Set sockets(c);
   Stage d;
   micrograph(d,t,Link,ramp(21.53f,25.4f,t),m,beat);
   T tray=base*P(1.61f,-.587f,-16.508f)*S(1.03f);
   sockets.pose(d,tray);
   for(int k:{0,1}){
     V start=base.pt(flow::wireAt(1,k));
     V end=tray.pt(lab::tip(sm(21.553f,22.717f,t))+V{(k-.5f)*.159f,-.045f,.827f});
     auto line=[&](float z){return mix(start,end,z)+tray.v(V{(k-.5f)*.272f,-.213f,.0587f})*sinf(piF*z);};
     float light=sm(21.103f,21.778f,t);
     for(int i=0;i<44;i++){
       V p=line(i/44.f),q=line((i+1)/44.f);
       travel::line(c,p,q,.00213f,k?waveform::heat:waveform::aquaLight,.037f+.64f*expf(-sq((i/44.f-light)*7.f)));
     }
   }
   if(t<24.337f)s=travel::track(s,d,ramp(21.043f,22.139f,t),base.v(V{-.087f,.657f,1.29f}),-4.f,-.017f);
   else s=d;
   // At the near end retain three centimetres of clipping distance by
   // working in jack coordinates. The angular camera is unchanged.
   if(t>21.626f){
     auto b=travel::inverse(tray);
     for(auto& o:c.all)for(auto& i:o.inst)travel::move(i,b);
     s.eye=b.pt(s.eye);s.look=b.pt(s.look);s.up=unit(b.v(s.up));s.sun=unit(b.v(s.sun));
     s.aimShadow=b.pt(s.aimShadow);s.span*=len(b.x);s.depth/=len(b.x);s.aperture*=len(b.x);
     for(int j=0;j<3;j++){s.lamp[j]=b.pt(s.lamp[j]);s.lr[j]*=len(b.x);}
     if(s.focus>0)s.focus*=len(b.x);
   }
 }
