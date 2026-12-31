// 访客证、桌面、监听者和屏幕处在同一间真实摄影棚中。下一个景别直达监视器顶端的摄像机。
inline T meetingLens(){return lens();}
inline float hello(float t){return sm(record,97.254f,t);}
inline int syllable(float t){
 // 只在「始まる」起音之后回应，句末闭口。两次收音之间不由音乐包络驱动嘴型。
 const float h=t-record;
 if(h<=0||h>=.729f||(h>.223f&&h<.291f)||(h>.458f&&h<.516f))return 0;
 return h<.115f||(h>.324f&&h<.417f)||h>.616f?1:2;
}
inline string expression(float t){
 if(t<record)return "CRS_JLE_06_0";
 if(t>=97.239f&&t<97.746f)return "CRS_JLD_06_0";
 return "CRS_JLD_01_"+std::to_string(syllable(t));
}
// 模型册仍可单独看屏板。正片只采用下方已经落到见面现场的摄像机。
inline void conversation(Cast& c,float t,Music,bool drawPrint=true){
 T d=display();
 c.show("~vc40_black",d);
 if(drawPrint){
   auto im=expression(t);const auto& st=cel::stock(im);
   cel::put(c,d*P(0,-.039f,.012f),2.9f*st.width/st.height,2.9f,im,.787f);
 }
}
inline float portraitHeight(float t){
 const float bow=sm(record,record+.386f,t)*(1-sm(97.09f,97.51f,t));
 return 2.743f+.0043f*sinf((t-89.24f)*2.537f)-.042f*bow;
}
inline void audience(Cast& c,float t){
 // 摄影机先从两人之间探过去看桌上的证件，之后从原路径退回来。
 // 两个独立的听众在屏幕前约 60 厘米；细微的前倾不改变原画的形状。
 float listen=sm(90.43f,92.97f,t)-sm(96.46f,97.55f,t);
 float breath=.0061f*sinf(2.03f*t);
 if(t>86.81f&&t<98.45f){
    c.show("~cel#SG0_EV005A!visitor",P(-.694f+.051f*listen,2.042f+breath,5.237f-.117f*listen)*RZ(-.021f*listen),
           V{.912f,3,1},1,0,0,1,1);
    c.show("~cel#SG0_EV005A!host",P(.759f,1.971f-.68f*breath,5.032f)*RZ(.016f),V{.874f,3,1},1,0,0,1,1);
 }
 T d=display();
 c.show("~vc40_black",d);
 float awake=sm(89.022f,89.667f,t);
 float awakeScreen=.164f+sm(87.93f,88.681f,t)*.766f;
 // 早期实验室应用的标题条和低亮度滚动数据，全部位于真实机框内。
 auto line=[&](float x,float y,float w,float h,V color,float gain){
     c.show("~vc40_pixel",d*P(x,y,.008f)*S(w,h,1),color,gain*awakeScreen);
 };
 line(0,1.4f,5.27f,.147f,rgb(0xb3d0cf),.669f);
 type(c,d*P(0,1.397f,.011f),U"Amadeus.system",letter::Paper,1.188f,.109f,1.14f);
 for(int i=0;i<3;i++)line(2.274f+.136f*i,1.394f,.063f,.071f,rgb(0x434d57),.481f);
 for(float side:{-1.f,1.f})for(int i=0;i<32;++i){
    float a=1.196f-.0792f*i;
    float w=.198f+.879f*rnd(i+(side>0?432:713));
    float p=.267f+.36f*expf(-sq((fmodf(.814f*t,4.3f)-2.1f+a)*6));
    line(side*(2.343f-.5f*w),a,w,.013f,rgb(0x66919b),p);
    line(side*2.43f,a,.031f,.014f,rgb(0x77b9c9),p);
 }
 if(awake<=.0001f)return;
 string face=expression(t);
 const auto& art=cel::stock(face);
 float h=portraitHeight(t);
 T lcd=d*P(.037f,-1.484f+.5f*h,.017f);
 cel::put(c,lcd,h*art.width/art.height,h,face,.043f+.773f*awake,0,awake);
 float startName=sm(90.951f,91.802f,t),endName=sm(93.886f,94.152f,t);
 float speak=hello(t);
 float request=sm(90.938f,91.117f,t)*(1-endName);
 float answer=sm(record,96.591f,t)*(1-sm(97.718f,97.966f,t));
 if(request+answer>.0001f){
   float a=sat(request+answer);
   T row=d*P(.074f,-.992f,.032f);
   auto text=request>.0001f?U"紅莉栖……":U"はじめまして。";
   auto who=request>.0001f?U"R. OKABE":U"Amadeus";
   int ink=request>.0001f?letter::Amber:letter::Tube;
   c.show("~vc40_pixel",row*S(1.987f,.484f*a,1),rgb(0x0a1927),.83f);
   float gain=sm(.79f,.97f,a);
   if(gain>.057f){
     type(c,row*P(-.651f,.127f,.012f),who,ink,.54f,.103f,gain*1.04f);
     type(c,row*P(.047f,-.076f,.012f),text,letter::Frost,1.83f,.228f,gain,request>.0001f?startName:speak);
   }
   c.show("~vc40_pixel",row*P(-.984f,0,.006f)*S(.018f,.479f*a,1),request>.0001f?rust():aqua(),a*1.16f);
 }
}
struct Pose{float time;V eye,aim;float fov,bank,iris;};
inline void frame(Stage& s,float t){
 T l=meetingLens();V end=l.pt({0,0,-.045f});
 auto view=[](float t,float x,float y,float z,float h,float shift,float bank){
    V aim=display().pt({x,y,0});
    V eye=V{x+shift,3.971f+.134f*shift,z};
    return Pose{t,eye,aim,2*atanf(.5f*h/len(eye-aim))/deg,bank,.00267f};
 };
 const Pose keys[]={
   {85.8f,{-2.69f,.759f,4.337f},{-2.558f,.231f,3.583f},30.6f,-8.3f,.0014f},
   {86.144f,{-2.532f,.996f,4.692f},{-2.557f,.199f,3.562f},30.6f,-6.9f,.0018f},
   {86.785f,{-2.177f,1.285f,4.986f},{-2.421f,.194f,3.52f},32.7f,-5.3f,.0027f},
   {87.30f,{-1.172f,1.691f,5.631f},{-1.771f,.293f,3.038f},32.21f,-4.51f,.0049f},
   {87.824f,{-.104f,2.433f,5.937f},{-.213f,.871f,.917f},30.63f,-3.74f,.0053f},
   {88.341f,{.018f,3.455f,7.131f},{-.046f,2.273f,-.768f},26.32f,-1.93f,.0043f},
   {88.933f,{.027f,3.754f,10.44f},{-.009f,2.964f,-1.121f},21.23f,-.59f,.0034f},
   view(89.722f,-.056f,.295f,12.83f,4.063f,-.067f,-.21f),
   view(90.951f,-.052f,.273f,12.32f,3.949f,-.046f,.02f),
   view(92.967f,-.389f,.145f,11.797f,3.579f,.228f,.461f),
   view(94.125f,-.374f,.135f,11.638f,3.499f,.206f,.408f),
   view(95.786f,-.288f,.115f,11.313f,3.42f,.135f,.322f),
   view(96.441f,-.126f,.078f,11.08f,3.386f,.072f,.178f),
   view(97.298f,.052f,-.009f,10.232f,3.135f,.027f,.036f),
   view(97.683f,.067f,-.004f,9.713f,3.062f,.019f,-.14f),
   {97.981f,{.067f,4.079f,7.644f},{.084f,3.142f,-1.154f},17.23f,-1.15f,.00247f},
   {98.192f,{.086f,4.51f,3.536f},{.133f,4.33f,-1.159f},22.647f,-2.613f,.00261f},
   {98.336f,l.pt({-.056f,-.027f,1.639f}),end,34.14f,-4.82f,.0025f},
   {98.613f,l.pt({-.012f,-.009f,.508f}),end,33.3f,-5.85f,.0016f},
   {98.82f,l.pt({.003f,.002f,.207f}),end,32.86f,-6.19f,.00068f},
   {99.13f,l.pt({.006f,.004f,.157f}),end,32.35f,-6.43f,.00067f}
 };
 constexpr int count=std::size(keys);int i=0;
 while(i<count-2&&keys[i+1].time<t)i++;
 auto &a=keys[std::max(0,i-1)],&b=keys[i],&d=keys[i+1],&e=keys[std::min(count-1,i+2)];
 float h=d.time-b.time,x=ramp(b.time,d.time,t);
 auto cubic=[&](auto member){
    auto v=((d.*member)-(a.*member))*(h/(d.time-a.time));
    auto w=((e.*member)-(b.*member))*(h/(e.time-b.time));
    return mix(b.*member,d.*member,sm(x))+x*(1-x)*((1-x)*v-x*w);
 };
 s.cam(cubic(&Pose::eye),cubic(&Pose::aim),cubic(&Pose::fov),cubic(&Pose::bank),cubic(&Pose::iris));
}
