 // 沿 05j 架空线追到第二跨，再越过街心升向交换局屋顶。机位与灯塔共用米制街景。
 static constexpr float towerTurn=219.657f,towerLift=219.794f,towerOn=220.962f;
 static V towerPacket(float t){
   int span;float u;
   if(t<towerLift)return voicePacket(t,span,u);
   V a=voicePacket(towerLift,span,u),b=a+V{.39f,-.65f,-6.71f};
   V d={.19f,18.74f,-52.51f};
   float k=ramp(towerLift,towerOn,t),l=1-k;
   return a*(l*l*l)+b*(3*k*l*l)+d*(3*k*k*l)+roof::beacon*(k*k*k);
 }
 static depart::View towerView(float t){
   auto street=[](float time){
     auto v=voiceRoute(time);
     return depart::View{time,v.eye+electric05k::curb,v.aim+electric05k::curb,v.lens,v.roll};
   };
   auto mast=[](float time,V offset,float right,float below,float field,float roll){
     T view=face(offset);
     return depart::View{time,roof::beacon+offset,roof::beacon+view.x*right-view.y*below,field,roll};
   };
   static const depart::View keys[]={
     street(219.485f),street(towerTurn),
     {219.812f,{.02f,-6.265f,-16.62f},{-1.922f,-4.796f,-23.208f},57.03f,5.137f},
     {220.065f,{.13f,-5.318f,-20.866f},{-1.57f,-1.428f,-30.704f},54.85f,5.648f},
     {220.333f,{.481f,-1.731f,-27.422f},{.863f,6.117f,-42.477f},53.14f,2.431f},
     {220.608f,{.682f,6.753f,-37.65f},{5.413f,15.821f,-52.383f},50.104f,-2.836f},
     {220.881f,{1.28f,16.664f,-47.047f},{9.758f,22.557f,-62.913f},45.32f,-5.115f},
     mast(221.214f,V{-7.732f,-3.147f,8.118f},.561f,1.844f,43.2f,-3.71f),
     mast(221.552f,V{-7.342f,-.104f,3.854f},1.544f,1.221f,41.27f,-2.01f),
     mast(221.925f,V{-6.325f,1.355f,1.786f},1.872f,1.134f,38.03f,-.823f),
     mast(222.541f,V{-5.862f,1.986f,.378f},1.824f,.961f,35.982f,-2.527f),
     mast(223.4f,V{-5.553f,2.161f,-.288f},1.795f,.916f,35.32f,-3.94f)};
   return depart::dolly(keys,t);
 }
 void toTower(Stage& s,float t,Music m,float beat){
   // 两段共享电气街口的全部近景和天际线。灯塔没有第二份实例。
   crossing05k::sunset(c,s,t,m,beat);
   auto v=towerView(t);
   float climb=sm(220.24f,221.462f,t);
   s.cam(v.eye,v.look,v.fov,v.bank,mix(.0021f,.0016f,climb));
   s.aimShadow=mix(s.aimShadow,roof::beacon,climb);
   s.span=mix(s.span,6.511f,climb);
   s.shafts*=1-.76f*climb;
   s.depth=mix(s.depth,.00876f,sm(221.06f,221.814f,t));
   s.halo*=1-.51f*climb;
   s.exposed*=1-.087f*climb;
   // 声纹在塔顶收束。红灯蓄亮一次，向两侧铺开后缓慢回落。
   float light=sm(towerOn-.025f,towerOn+.108f,t);
   float power=light*(.632f+.353f*(1-sm(221.178f,221.53f,t)));
   power+=.435f*art::pulse(t,221.121f,221.254f,.112f);
   auto& lamp=c.all.at(c.names.at("city9_lantern")).inst.back();
   lamp.tint=to4(V{1,.104f,.083f}*(.042f+power),.13f+2.21f*power);
   V source=roof::beacon+unit(s.eye-roof::beacon)*.281f;
   s.point(0,source,rgb(0xff2015)*power*3.24f,.708f);
   if(t>towerOn+.161f)return;
   float rise=sm(towerLift,220.389f,t),land=sm(220.817f,towerOn,t);
   float width=.034f+.036f*rise-.044f*land;
   // 离线后加速，缩短余辉时间，让入塔光尾始终在镜头前方。
   float tail=mix(.327f+.168f*sm(218.964f,220.835f,t),.161f,sm(towerLift,220.174f,t));
   V head=towerPacket(t),last=head;
   for(int j=1;j<=60;j++){
     V p=towerPacket(t-tail*j/60.f);
     float l=1-j/61.f;
     V color=mix(rgb(0x2888a5),waveform::aquaLight,l)*(.233f+.767f*l);
     float r=width*(1+.33f*l)*mix(1.f,.12f+.88f*sm(l),rise);
     travel::line(c,last,p,r,color,1.62f+.94f*l);
     last=p;
   }
   if(t<towerOn){
     float size=width*(1.491f+.506f*beat+1.426f*sm(217.713f,220.61f,t));
     c.show("d41_spark",P(head)*S(size),mix(waveform::calcium,rgb(0xff8863),land),3.374f);
     s.point(0,mix(head+Y*(width*1.224f),source,land),
             mix(waveform::aquaLight*(1.037f+.716f*beat),rgb(0xff2015)*power*3.24f,land),width*12);
   }
 }
