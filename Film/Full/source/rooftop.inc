// 一处天台，一次选择。继电器已经拨向继续的那边，直至舱门打开，
// 踏板才落到人能踏上的高度。摄影机顺着踏板向上追入舱内的记忆导线。
inline T base(){return P(-1.924f,0,3.337f)*RY(-.31f);}
inline T meter(){return base()*P(0,1.211f,.013f)*S(.097f);}
inline T tether(){return P(.239f,2.108f,1.451f)*RY(1.256f)*S(.086f)*P(-cortex::inlet(0));}
inline float openAt(float t){return inout(ramp(66.403f,67.47f,t));}
inline float stepsAt(float t){return inout(ramp(66.897f,67.861f,t));}
inline void rooftop(Cast& c,Stage& s,float t,Music music,float hit){
 const float door=openAt(t),stair=stepsAt(t),spark=sm(66.24f,66.72f,t);
 const float enter=sm(68.24f,68.935f,t),ready=sm(67.31f,67.853f,t);
 const T f=tether();
 travel::Set scene(c);
 capsule::sky(c);
 depart::assemble(c,T{},t,door,stair,.108f+.869f*spark);
 if(t<67.911f)c.show("roof23_post",base());
 capsule::sunlight(s,t,door,0);
 s.sun=unit(V{-.718f,.324f,.507f});
 s.keyPower=3.618f+.587f*door;s.shafts=.087f;s.aimShadow=V{0,1.9f,1.131f};s.span=6.541f;
 s.halo=.41f;s.streak=.025f;s.exposed=.956f;s.bloom=.081f+.02f*hit;
 s.point(2,V{0,2.39f,.69f},mix(capsule::straw,capsule::blue,ready)*(.064f+2.616f*door),1.053f);
 // 镜头先越过栏杆看清屋顶和闭合的门，再斜向舱门收紧。
 const auto last=cortex::glide(69.06f);
 const depart::View k[]={
  {64.89f,{-3.27f,1.891f,5.614f},{-.574f,1.84f,1.681f},45.42f,-1.3f},
  {65.675f,{-3.762f,2.467f,7.141f},{-.369f,2.054f,.51f},44.37f,-1.644f},
  {66.202f,{-3.331f,2.887f,8.074f},{-.218f,2.017f,.16f},42.36f,-.981f},
  {66.773f,{-2.256f,2.192f,7.918f},{-.141f,1.939f,.543f},41.34f,-.32f},
  {67.319f,{-1.116f,1.235f,7.057f},{.06f,1.751f,1.107f},40.68f,.68f},
  {67.817f,{-.47f,.978f,5.536f},{.039f,1.554f,1.792f},45.36f,.462f},
  {68.155f,{-.19f,1.488f,4.131f},{.056f,1.937f,1.445f},42.37f,-.672f},
  {68.523f,{.029f,2.062f,2.828f},{.077f,2.04f,1.364f},41.89f,-2.714f},
  {68.813f,{.096f,2.133f,1.718f},{.031f,2.006f,1.259f},44.48f,-6.939f},
  {68.979f,f.pt(last.eye)+V{.003f,.017f,.041f},f.pt(last.look)+V{.025f,.022f,.025f},42.32f,-9.27f},
  {69.06f,f.pt(last.eye),f.pt(last.look),last.fov,last.roll},
  {69.127f,f.pt(cortex::glide(69.127f).eye),f.pt(cortex::glide(69.127f).look),39.223f,-8.48f}
 };
 auto cam=depart::dolly(k,t);
 s.cam(cam.eye,cam.look,cam.fov,cam.bank,mix(.0027f,.0011f,enter));
 // 脚灯装在每层伸缩梯的金属侧条上，随梯同步落位。
 if(stair>.257f)for(int j=0;j<3;++j){
   T p=capsule::stairs(j,stair);
   float q=sm(67.448f+.131f*j,67.579f+.131f*j,t);
   for(float d:{-1.f,1.f}){
     V a=p.pt({d*(.341f-.018f*j),.025f,.515f});
     travel::speck(c,a,.0167f,rgb(0xffc781),.083f+q*2.281f);
   }
 }
 if(t<66.15f)return;
 V port=f.pt(cortex::inlet(0)),socket={.348f,2.1f,1.366f};
 T plug=P(port)*face(f.v(cortex::inlet(.001f)-cortex::inlet(0)));
 c.show("roof23_guide",plug);
 travel::line(c,socket,port,.0093f,rgb(0x244044),.07f);
 // 在光纤的坐标系里拍微距。只变总体比例和朝向，三维机位与舱内相对关系完全不变。
 float aperture=s.aperture;
 float origin=1-sm(68.41f,68.959f,t);
 T here=P(f.pt(cortex::inlet(0))*origin)*RY(1.256f*origin)*S(powf(.086f,origin))*P(-cortex::inlet(0)*origin);
 scene.pose(s,here*travel::inverse(f));
 // 散焦核只使用焦距和景深之比。单位从米换成光纤空间时保持弥散圈不变。
 s.aperture=aperture;
 // 切入光纤尺度。机舱按同一光心扩大，投影和透视保持原样，远处座椅隐入深蓝色雾。
 // 先让神经元出现在导线后方，副歌起拍时只移出已经越过焦深的远景。
 float macro=sm(68.808f,69.037f,t);
 if(macro>0){
    T away=P(s.eye)*S(1+9.4f*macro*macro)*P(-s.eye);
    scene.each([&](const string& name,Item& i){
       if(name=="roof23_guide"||name=="film_ray")return;
       travel::move(i,away);i.tint.w*=1-.983f*macro;
    });
 }
 Stage inner;
 travel::Set signal(c);
 cortex::play(c,inner,t,music);
 float u=ramp(68.489f,69.06f,t),p=.169f*(sm(u)+.266f*u*u*(u-1));
 int j=0;
 signal.each([&](const string& name,Item& i){
   auto place=[&](T pose){i.x.xyz=pose.x;i.y.xyz=pose.y;i.z.xyz=pose.z;i.p.xyz=pose.p;};
   if(name=="cx_head")place(cortex::along(p)*S(.021f,.021f,.341f));
   if(name=="cx_soma"){
     float v=p-(j+++.5f)*.0038f;
     place(between(cortex::inlet(v-.002f),cortex::inlet(v+.002f))*S(.003f,.003f,.83f));
   }
   if(name=="cx_head"||name=="cx_soma")i.tint.w*=sm(68.421f,68.586f,t);
 });
 signal.pose(inner,here);
 Stage fixed=s;
 s=travel::track(s,inner,ramp(68.483f,69.055f,t),O);
 s.eye=fixed.eye;s.look=fixed.look;s.fov=fixed.fov;s.bank=fixed.bank;
 s.focus=len(s.eye-s.look);
 if(t>68.527f)s.skyMode=inner.skyMode;
 s.fog=mix(s.fog,rgb(0x070f24),macro);
}
