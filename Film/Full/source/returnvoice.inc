 // 42—43 号。翻盖机的声纹仍是 d41_trace，追加的片面只含断点后的实测峰谷。
 // 屏前沿局部 Z 抬升，前视投影不改变。桌面和街道统一用米制，手机局部单位为 8.8 cm。
 static constexpr float voiceAt=211.65f,voiceGap=waveform::gap,voiceHeight=.354f;
 static T voiceTable(){
   T axes{X,-Z,Y,O};
   return P(-6.489f,1.727f,1.705f)*axes*RZ(-.084f)*S(.088f)*P(-duet::prop::screen(voiceAt).p);
 }
 static T voiceFace(){return voiceTable()*duet::prop::screen(voiceAt);}
 static V voicePole(int j){return roof::block::poles[j]+V{1.342f,4.361f,0};}
 static V voiceLead(int span,float u){
   auto arc=[&](V a,V b,V d,V e){float v=1-u;return a*v*v*v+3.f*b*v*v*u+3.f*d*v*u*u+e*u*u*u;};
   if(span==0){
     V a=voiceFace().pt({duet::prop::lineW*.5f,0,voiceHeight+.0041f});
     // 从夹口水平引出，在街檐外侧爬向第一只瓷瓶，回避上层横担。
     return arc(a,a+V{1.514f,.021f,-.01f},V{-2.477f,2.847f,.207f},voicePole(0));
   }
   // 沿用 roof::block::lines 的下横担、垂度和 22 段弦线。
   auto wire=[&](float q){return mix(voicePole(span-1),voicePole(span),q)-Y*(4*q*(1-q)*(.591f+.22f*1.342f));};
   float z=22*sat(u);int j=std::min(21,int(z));
   return mix(wire(j/22.f),wire((j+1)/22.f),z-j);
 }
 void buildReturnVoice(){
   using namespace duet::prop;
   Geo tail,deck,outlet;
   const Paint jacket{rgb(0x202733),.493f,.176f,0,Shell};
   const Paint brass{rgb(0xc0833e),.224f,.719f,0,Alloy};
   const Paint oxide{rgb(0x28666a),.452f,.33f,0,Shell};
   // 段首零幅度，末端保留实际波峰。两个外沿和薄面都在同一纵深截面内。
   const int first=int(ceilf(voiceGap*4095.f));
   const float half=lineW/4095.f*.53f;
   for(int j=first;j<4096;j++){
     auto v=waveform::data[j];float u=j/4095.f;
     float k=sm(voiceGap,voiceGap+.014f,u);
     float x=lineW*(u-.5f);
     float a=v.lo*lineH*k,b=v.hi*lineH*k;
     float rms=sat(v.rms*2.037f);
     Paint edge=lit(mix(rgb(0x63c7d4),rgb(0xacdddf),rms),.59f+.27f*rms);
     float m=.5f*(a+b);
     V left={x-half,0,0},right={x+half,0,0};
     auto band=[&](float l,float h,Paint paint){
       tail.plane(left+Z*l,right+Z*l,right+Z*h,left+Z*h,-Y,paint);
     };
     band(a,mix(a,m,.343f),edge);
     band(mix(a,m,.343f),mix(b,m,.272f),lit(rgb(0x41849a),.731f));
     band(mix(b,m,.272f),b,edge);
   }
   for(int sign:{-1,1}){
     vector<V> contour;
     for(int j=0;j<=576;j++){
       float u=mix(voiceGap,1.f,j/576.f);
       contour.push_back(V{lineW*(u-.5f),0,sign*1.274f*lineH*waveform::env(u,-1)*sm(voiceGap,voiceGap+.014f,u)});
     }
     tail.wire(contour,.00221f,lit(sign>0?rgb(0xc7fff6):rgb(0x84d8ef),1.12f),7);
   }
   c.make("rv42_depth",std::move(tail));
   // 屏幕边缘两支接线柱和端头压环固定在屏框上。
   for(int sign:{-1,1}){
     T p=P(sign*lineW*.5f,0,0);
     outlet.disc(p*P(0,0,.021f),.045f,.037f,gun,22,.004f);
     outlet.ring(p*P(0,0,.04f),.014f,.031f,.01f,brass,20);
     outlet.disc(p*P(0,0,.19f),.0082f,.321f,nick,16,.002f);
     outlet.ball(p*P(0,0,voiceHeight+.003f)*S(.017f),brass,18,10);
   }
   T port=P(lineW*.5f,0,voiceHeight+.0041f)*RY(piF*.5f);
   outlet.disc(port*P(0,0,.099f),.037f,.196f,jacket,24,.006f);
   for(int j=0;j<6;j++)outlet.ring(port*P(0,0,.018f+.029f*j),.035f,.043f,.009f,j?nick:brass,24,.002f);
   c.make("rv42_post",std::move(outlet));
   T table=voiceTable();
   deck.box(table*P(1.3f,-2.9f,-1.655f),{30.84f,24.83f,.243f},gun,.042f);
   for(float x:{-12.6f,15.2f})for(float y:{-14.04f,8.24f}){
     V knee=table.pt({x,y,-1.69f}),foot=knee;foot.y=.037f;
     deck.rod(foot,knee,.033f,gun,14);
     deck.disc(P(foot)*RX(-.5f*piF),.064f,.069f,nick,16,.011f);
   }
   deck.curve([](float u){return voiceLead(0,u);},.00084f,jacket,96,10,15.31f);
   for(int j=0;j<3;j++){
     V p=voicePole(j);
     T cap=P(p)*RX(-.5f*piF);
     deck.disc(cap*P(0,0,-.047f),.087f,.117f,oxide,24,.012f);
     deck.ring(cap*P(0,0,.032f),.062f,.084f,.033f,brass,24);
     deck.disc(cap*P(0,0,.059f),.045f,.026f,gun,18);
   }
   c.make("rv42_stand",std::move(deck));
 }
 struct VoiceView{float time;V eye,aim;float lens,roll,blur;};
 static VoiceView voiceRoute(float t){
   T f=voiceFace();auto first=duet::prop::camera(voiceAt);
   auto macro=[&](float sec,V eye,V aim,float fov,float roll,float blur){
     return VoiceView{sec,f.pt(eye),f.pt(aim),fov,roll,blur*.088f};
   };
   const VoiceView keys[]={
     {voiceAt,voiceTable().pt(first.eye),voiceTable().pt(first.to),first.lens,0,.0000088f},
     macro(212.218f,V{0,0,1.276f},V{0,0,.143f},33.44f,0,.0008f),
     macro(212.731f,V{0,0,2.532f},V{0,0,.354f},34.968f,0,.001f),
     macro(213.337f,V{-.31f,-1.094f,2.941f},V{-.043f,0,.356f},33.421f,2.43f,.002f),
     macro(214.075f,V{-.461f,-2.341f,1.532f},V{-.062f,0,.368f},29.43f,4.616f,.0037f),
     macro(214.748f,V{-.313f,-2.327f,.821f},V{-.08f,0,.356f},26.85f,1.807f,.003f),
     macro(215.087f,V{-.165f,-2.185f,.861f},V{-.047f,.004f,.356f},27.923f,-.421f,.0027f),
     macro(215.6f,V{.107f,-1.796f,.831f},V{.394f,0,.36f},29.57f,-4.74f,.002f),
     macro(215.944f,V{.644f,-1.145f,.664f},V{.894f,0,.358f},34.143f,-6.901f,.0019f),
     macro(216.125f,V{1.417f,-1.659f,.832f},V{2.594f,-.016f,.397f},41.1f,-7.925f,.0028f),
     {216.442f,{-5.669f,2.121f,2.416f},{-4.902f,2.044f,1.412f},46.27f,-7.16f,.00061f},
     {216.798f,{-3.813f,2.561f,2.033f},{-3.222f,2.99f,.496f},53.98f,-9.653f,.001f},
     {217.174f,{-2.217f,3.442f,1.899f},{-2.096f,4.283f,-1.187f},59.68f,-10.729f,.0018f},
     {217.818f,{-.288f,3.167f,-1.803f},{-2.079f,3.675f,-5.887f},63.54f,-8.69f,.0021f},
     {218.504f,{.328f,2.437f,-6.315f},{-2.127f,3.412f,-10.546f},63.87f,-1.252f,.0021f},
     {219.48f,{-.314f,1.973f,-13.729f},{-2.168f,4.291f,-17.619f},59.31f,4.137f,.0021f},
     {220.091f,{.128f,2.775f,-18.438f},{-2.31f,3.532f,-24.713f},56.41f,6.419f,.0021f},
     {220.848f,{-.536f,3.286f,-26.35f},{-2.279f,4.54f,-36.f},43.82f,4.741f,.0021f},
     {221.228f,{.012f,2.996f,-31.314f},{-1.483f,4.498f,-38.04f},40.52f,1.356f,.0021f},
     {221.782f,{.263f,2.96f,-33.456f},{-1.064f,3.511f,-38.365f},38.9f,-1.17f,.0016f},
     {222.363f,{.29f,3.14f,-33.79f},{-.939f,3.881f,-38.769f},36.215f,-2.76f,.0018f},
     {223.4f,{.33f,3.205f,-34.04f},{-.924f,3.91f,-39.1f},35.32f,-3.94f,.0037f}};
   int n=std::size(keys),j=0;
   while(j<n-2&&t>keys[j+1].time)++j;
   auto a=keys[std::max(0,j-1)],b=keys[j],d=keys[j+1],e=keys[std::min(n-1,j+2)];
   float h=d.time-b.time,z=ramp(b.time,d.time,t);
   auto blend=[&](auto A,auto B,auto D,auto E){
     auto l=(D-A)*(h/(d.time-a.time)),r=(E-B)*(h/(e.time-b.time));
     if(j==0)l*=0;
     if(j==1)r=(D-B)*(h/(d.time-b.time));
     if(j==2)l=(B-A)*(h/(b.time-a.time));
     // 从厘米级的屏边过渡到米制街景。限制首个远点对近处切线的牵拉。
     if(d.time==216.125f)r=(D-B)*1.61f;
     if(b.time==216.125f)l=(B-A)*(1.61f*h/(b.time-a.time));
     return mix(B,D,sm(z))+l*z*sq(1-z)+r*sq(z)*(z-1);
   };
   return {t,blend(a.eye,b.eye,d.eye,e.eye),blend(a.aim,b.aim,d.aim,e.aim),
       blend(a.lens,b.lens,d.lens,e.lens),blend(a.roll,b.roll,d.roll,e.roll),
       blend(a.blur,b.blur,d.blur,e.blur)};
 }
 // 只改变翻盖机已显示的波形、进度条和那个红游标。机壳、日期、播放键仍在原位。
 void voiceReceiver(Stage& s,float t,Music m){
   T local=duet::prop::screen(t);
   travel::Set table(c);
   duet::play(c,s,t,m);
   float u=sm(212.151f,212.933f,t),x=mix(voiceGap,1.f,sm(215.043f,215.943f,t));
   float w=duet::prop::lineW;
   T lifted=local*P(0,0,voiceHeight*u);
   auto move=[&](const string& id,T dest){
      auto &it=c.all.at(c.names.at(id)).inst.back();
      it.x.xyz=dest.x;it.y.xyz=dest.y;it.z.xyz=dest.z;it.p.xyz=dest.p;
   };
   move("d41_trace",lifted);
   move("d41_cursor",lifted*P((x-.5f)*w,0,.006f));
   move("d41_line",local*P(-.5f*w,-.629f,.002f)*S(w*x,.016f,.001f));
   if(u>.0001f)c.show("rv42_depth",lifted*P(0,0,.0041f)*S(1,1,u));
   c.show("rv42_post",local);
   float play=sm(214.776f,215.26f,t)*(1-sm(215.94f,216.09f,t));
   if(play>0)c.show("d41_spark",lifted*P((x-.5f)*w,0,.012f)*S(.011f),duet::prop::fire,2.74f*play);
   // 斜看液晶时，日期和功能键留在原屏幕上，避开投向空中的光。
   float oblique=sm(213.006f,214.637f,t);
   table.each([&](const string& key,Item& it){
      if(key=="~jp_type"||key=="d41_play"||key=="d41_line")it.tint.xyz*=1-.879f*oblique;
   });
   table.pose(s,voiceTable());
 }
 // 无缝跨过电杆。把传输前端按时间放在铜线上；每一段的余光仍沿刚走过的路径。
 static V voicePacket(float t,int& span,float& u){
   constexpr float time[]={215.943f,217.141f,219.501f,220.907f};
   span=0;while(span<2&&t>time[span+1])++span;
   u=ramp(time[span],time[span+1],t);
   if(span==0)u=u*u*(1.84f-.84f*u);
   return voiceLead(span,u)+electric05k::curb;
 }
 void voiceOnLine(Stage& s,float t,float beat){
   if(t<215.943f||t>=221.65f)return;
   int span=0;float u=0;
   V now=voicePacket(t,span,u),last=now;
   float escape=sm(215.94f,216.514f,t);
   float radius=std::max(.00108f+.014f*sm(215.943f,217.282f,t),.034f*sm(216.178f,216.925f,t));
   float power=1-sm(221.381f,221.65f,t);
   float reach=.084f+.243f*escape+.168f*sm(218.964f,220.835f,t);
   for(int j=1;j<=60;j++){
     int leg;float phase,l=1.f-j/61.f;
     V p=voicePacket(t-reach*j/60.f,leg,phase);
     float w=radius*(1+.33f*l);
     V color=mix(rgb(0x2888a5),waveform::aquaLight,l)*(.233f+.767f*l)*power;
     travel::line(c,last,p,w,color,1.62f+.94f*l);
     last=p;
   }
   float size=radius*(1.491f+.506f*beat+1.426f*sm(217.713f,220.61f,t));
   c.show("d41_spark",P(now)*S(size),mix(waveform::calcium,rgb(0xffc67e),sm(220.87f,221.36f,t))*power,3.374f);
   float travelLight=sm(215.945f,216.174f,t)*power;
   s.point(0,mix(s.lamp[0],now+Y*(radius*1.224f),travelLight),
       mix(s.radiance[0],waveform::aquaLight*(1.037f+.716f*beat),travelLight),mix(s.lr[0],radius*12,travelLight));
 }
 void carryVoice(Stage& s,float t,Music m,float beat){
   if(t<voiceAt){envelope::play(c,s,t,m);return;}
   Stage desk,street;
   if(t<217.793f){
     travel::Set room(c);voiceReceiver(desk,t,m);room.pose(desk,P(electric05k::curb));
   }
   auto view=voiceRoute(t);view.eye+=electric05k::curb;view.aim+=electric05k::curb;
   if(t>=212.718f){
     crossing05k::sunset(c,street,t,m,beat);
     if(t<219.17f)c.show("rv42_stand",P(electric05k::curb));
     if(t<217.793f){
       float k=ramp(213.417f,217.148f,t);
       s=travel::track(desk,street,k,O);s.skyMode=street.skyMode;
       s.aimShadow=mix(view.aim,street.aimShadow,sm(216.626f,217.323f,t));
       s.span=mix(.84f,street.span,sm(215.871f,217.182f,t));
     }else s=street;
   }else s=desk;
   s.up=unit(mix(unit(voiceFace().y),Y,sm(212.731f,215.307f,t)));
   s.cam(view.eye,view.aim,view.lens,view.roll,view.blur);
   voiceOnLine(s,t,beat);
 }
 #include "signal_05k.inc"
