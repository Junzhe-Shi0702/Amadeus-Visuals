 // Pull away from the calculation to the file box. The magnification change
 // is made entirely by dollying over the open research paper.
 void cabinet(Stage& s,float t,Music m,float beat){
   if(t<121.795f){alternate(s,t,m,beat);return;}
   if(t>125.23f){ledgerRoom(s,t,m,beat);return;}
   Stage a,b;
   T room=P(-2.417f,-2.77f,8.163f)*RX(-1.5707963f)*S(.782f);
   travel::Set table(c);
   alternate(a,std::min(123.806f,t),m,beat);
   removePrefix({"mh30_lab"});
   // A continuous mat is large enough for both cups. Keep only models from
   // this desk in the near field so that the shelf occupies the opposite wall.
   c.show("folder30_table",P(0,0,-.124f));
   table.pose(a,room);
   ledgerRoom(b,t,m,beat);
   Stage wide=a;
   float wt=sm(122.31f,124.273f,t);
   T f=room*proofsheet::frame();
   wide.cam(f.pt({-.316f-.644f*wt,-1.66f+.72f*wt,1.648f+.69f*wt}),
      f.pt({-.055f-.457f*wt,.028f+.575f*wt,.067f}),43.71f,-8.8f+6.83f*wt,.0053f);
   wide.up=unit(f.y);wide.focus=len(wide.eye-wide.look);
   wide.aimShadow=f.p;wide.span=4.627f;wide.env=.433f;
   wide.sun=unit(f.v({-.42f,.62f,.67f}));wide.key=rgb(0xffcd87);wide.keyPower=2.471f;
   wide.point(1,f.pt({-1.1f,.37f,2.4f}),rgb(0xffdfaf)*1.16f,1.524f);
   wide.exposed=.928f;wide.depth=.013f;wide.bloom=.124f;
   if(t<123.421f){
     float u=ramp(122.196f,123.402f,t);
     s=travel::track(a,wide,powf(u,2.435f),f.v({.073f,-.031f,.063f}),-3.234f,.01f);
     s.aperture=std::min(s.aperture,len(s.eye-s.look)*.00192f);
     s.depth=mix(a.depth,wide.depth,inout(powf(u,1.31f)));
   }else{
     s=travel::track(wide,b,ramp(123.516f,124.902f,t),V{-.539f,.761f,.052f},2.627f,.015f);
   }
 }
 void buildShelf(){
    Geo g;
    g.block({0,.023f,-.241f},{11.65f,.0f+7.392f,.461f},maho::dark,.109f);
    g.block({0,.023f,-.002f},{11.59f,7.32f,.024f},maho::cloth,.007f);
    c.make("folder30_table",std::move(g));
    emergency::build(c);
 }
 inline T cardGlass(float t){return maho::panel(1,t)*P(.011f,.08f,.122f);}
 void ledgerRoom(Stage& s,float t,Music m,float beat){
   colleagues(s,Keepsake,t,m);
   removePrefix({"mh30_clasp","mh30_rail","~mh30_partition"});
   const T card=cardGlass(t);
   cel::put(c,card,2.051f,1.1537f,"SG0_EV052A",1.476f,1);

   if(t<128.17f){
       // The pen name and the two hands remain legible before the hinge turns.
       if(t>123.46f&&t<126.591f){
         float pace=sm(123.461f,124.933f,t)*(1-sm(125.028f,126.582f,t));
         s.eye+=V{.173f*pace,-.047f*pace,-.65f*pace};
         s.look+=V{-.093f,.02f,-.083f}*pace;
       }
       return;
   }
   // 把相纸铺满视场，让原画四个边角落到房间的同名基准点。换机后连续朝屏幕移动。
   float h=sm(128.398f,129.814f,t);
   Stage flat=s;
   float lens=darkroom05j::lens;
   float dist=1.1537f*lens/540.f;
   V p=card.pt({-.158f*(1-h),.013f*(1-h),0});
   flat.cam(p+card.z*(dist*(1.211f-.212f*h))+card.x*(-.287f*(1-h)),p,
       2.f*atanf(270.f/lens)/deg,2.311f*(1-h),.0011f);
   flat.up=unit(card.y);flat.bloom=.038f;flat.streak=.017f;
   flat.env=.708f;flat.exposed=1.f;flat.aimShadow=card.p;flat.span=3.451f;
   flat.point(1,card.pt({.113f,.623f,1.33f}),rgb(0xf9eac5)*1.604f,1.27f);
   s=travel::track(s,flat,ramp(128.17f,129.624f,t),V{.207f,.049f,.143f},-.962f,.012f);
 }
