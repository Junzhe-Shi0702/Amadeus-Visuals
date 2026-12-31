 // 使用原曲时钟。仅局部动画重排采样时间，切点按整帧确定，快门两侧从同一张原画取景。
 static float openClock(float t){
   const V2 a[]={{0,0},{9.625f,9.625f},{10.185f,10.185f},{11.415f,11.351f},
         {12.574f,11.988f},{13.22f,12.469f},{13.900f,13.215f},{14.58f,14.118f},
         {15.649f,15.649f},{16.91f,16.91f}};
   for(int i=1;i<int(std::size(a));i++)if(t<a[i].x) return mix(a[i-1].y,a[i].y,ramp(a[i-1].x,a[i].x,t));
   return t;
 }
 // 画幅按原图宽度定义，相机向原画平面投影。长幅不会被挤成 16:9。
 void original(Stage& s,const char* key,float cx,float cy,float mag,float tilt=0,float gain=1.f){
   const auto &im=cel::stock(key);
   float aspect=float(im.height)/im.width;
   float w=16, h=w*aspect;
   float dy=.5f*9/h/mag,dx=.5f/mag;
   float ex=.008f+fabsf(tilt)*.009f;
   cx=std::clamp(cx,dx+ex,1.f-dx-ex);
   cy=std::clamp(cy,dy+ex,1.f-dy-ex);
   V target={(cx-.5f)*w,(.5f-cy)*h,0};
   s=art::bench();s.env=.31f;s.keyPower=1.171f;s.depth=0;s.shafts=.009f;s.other.w=1;
   s.bloom=.049f;s.grain=.612f;s.halo=.18f;s.streak=.014f;s.fringe=.00019f;
   s.exposed=.974f;s.vignette=.124f;s.contrast=1.018f;s.span=16;
   s.cam(target+Z*(4.5f/(tanf(18.f*deg)*mag)),target,36,tilt,0.f);
   cel::put(c,{},w,h,key,gain,3);
 }
 // 复用 05g 的街道段直到 05h 回望的切口，保证声纹、架空线和天际线的速度连续。
 static float streetTime(float t){
   if(t<=220.872f)return t;
   using Cue=closing::Cue;
   static constexpr Cue keys[]={{220.872f,220.872f,1.f},{221.292f,221.584f,2.03f},{221.804f,222.71f,2.43f}};
   for(int j=1;j<3;j++)if(t<=keys[j].t){
      auto a=keys[j-1],b=keys[j];
      float h=b.t-a.t,q=(t-a.t)/h;
      return mix(a.action,b.action,sm(q))+h*q*(1-q)*((1-q)*a.rate-q*b.rate);
   }
   return keys[2].action;
 }
