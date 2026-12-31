// 46.45–57.21。水滴落到报告，认出名字，空座在后景，来电留在前景。
// 房间和支架的位置从亮屏到转向论文都不变化，前后景分离只靠机位与焦点。
inline void device(Cast& c,float t){
 if(t<57.674f){
   T floor=roomSet();
   auto show=[&](const char* n,T pos){c.show(string("bl36_")+n,pos,W,.873f);};
   for(auto n:{"floor","interior","stack","curtains","age","papers","leftovers"})show(n,floor);
   show("chair",officeChair());
   show("sofa",floor*P(-5.192f,0,3.172f)*RY(.5f*piF));
   show("tea",floor*P(-4.043f,.006f,3.317f)*RY(.48f*piF));
   auto wall=floor*P(-2.188f,1.313f,6.074f)*RY(piF);
   show("board",wall);show("notes",wall);
   show("storage",floor*P(1.431f,0,3.253f)*RY(-.5f*piF));
   T counter=floor*P(-.087f,0,5.812f)*RY(piF);
   show("kitchen",counter);show("microwave",counter*P(-.597f,.874f,0));
   terminal::computer(c,table()*room::terminalRig(),0,.638f);
   c.show("lab5_scope",table()*P(-7.983f,1.94f,-.524f)*RY(.261f)*S(.884f));
 }
 c.show("rm13_table",table());
 c.show("lab29_paper");c.show("~lab29_cover");c.show("lab29_cup");
 auto onPage=[&](T page,float y,float width,float height,const char32_t* text,int ink=letter::Paper){
   letter::put(c,page*P(.129f,y,.004f)*S(width),text,ink,height/width);
 };
 onPage(report(),.892f,3.112f,.316f,U"神経科学会");
 onPage(report(),-.719f,2.791f,.131f,U"記憶の保存と再生");
 onPage(report(),-.052f,2.946f,.476f,U"牧瀬 紅莉栖");
 onPage(chart(),1.42f,3.115f,.243f,U"記憶データ");
 cel::put(c,chart()*P(.021f,-.066f,.003f),3.672f,2.0655f,"SG0_IBG005C",1.46f,1);
 if(t<46.788f)return;
 T phone=pane(t);
 c.show("lab29_cradle");livecall::body(c,phone);c.show("lc01_lcd",phone);
 float power=sm(50.021f,50.413f,t);
 if(power<.00001f)return;
 T lcd=phone*P(0,livecall::y0,.2f);
 cel::ink(c,lcd,livecall::width,livecall::height,"rawphone",897/3072.f,0,1353/3072.f,759/1536.f,.728f*power);
 if(t<50.687f){
    cel::put(c,lcd*P(0,0,.006f),1.887f,1.308f,"Amadeus_原标记",power*.85f);
 }else{
    float u=sm(50.686f,51.08f,t);
    string face=t<52.466f?"CRS_JLD_01_0":"CRS_JLD_12_0";
    cel::put(c,lcd*P(0,-.074f,.009f),2.482f,3.9712f,face,.079f+.835f*u);
 }
}
struct Pose{float t;V eye,look;float fov,bank,iris;};
inline Pose camera(float t){
 const Pose k[]={
  {46.41f,{-1.194f,2.231f,2.061f},{-.99f,.603f,.756f},40.4f,-4.5f,.0038f},
  {46.81f,{-1.387f,2.817f,2.104f},{-.937f,.602f,.731f},39.25f,-4.1f,.0043f},
  {47.32f,{-1.392f,4.281f,2.217f},{-.721f,.559f,.581f},36.55f,-3.1f,.0047f},
  {48.13f,{-1.966f,5.871f,2.567f},{-.788f,.508f,.126f},36.9f,-2.7f,.009f},
  {48.61f,{-2.28f,6.41f,3.01f},{-1.177f,.988f,-1.971f},39.8f,-1.88f,.016f},
  {49.27f,{-3.16f,6.339f,3.428f},{-.948f,.371f,-9.551f},41.1f,.038f,.022f},
  {49.95f,{-3.453f,4.758f,4.912f},{-1.432f,.498f,-10.732f},39.23f,1.29f,.016f},
  {50.47f,{-2.846f,3.727f,5.456f},{-1.143f,1.5f,-7.693f},35.28f,1.1f,.032f},
  {51.13f,{-1.114f,2.965f,4.877f},{.206f,2.39f,-2.816f},32.48f,.448f,.018f},
  {51.844f,{-.338f,2.882f,3.027f},{.216f,2.63f,-2.197f},32.17f,.088f,.016f},
  {52.602f,{.118f,2.687f,2.173f},{.202f,2.693f,-2.175f},31.328f,-.49f,.01f},
  {53.21f,{1.046f,2.655f,2.61f},{.085f,2.554f,-2.497f},33.11f,-.514f,.016f},
  {54.245f,{3.879f,4.459f,4.798f},{-.514f,1.621f,-5.672f},38.54f,-.62f,.009f},
  {55.095f,{4.538f,5.404f,5.801f},{-.631f,1.313f,-6.652f},39.16f,-.861f,.008f},
  {55.568f,{4.79f,5.617f,4.731f},{.602f,1.317f,-3.032f},38.42f,-.917f,.015f},
  {56.191f,{4.919f,5.854f,3.278f},{3.18f,.592f,.519f},36.54f,-1.99f,.009f},
  {56.82f,{4.108f,4.598f,2.195f},{3.565f,.497f,.878f},35.82f,-2.98f,.004f},
  {57.56f,{3.32f,3.966f,1.72f},{3.601f,.497f,.899f},34.06f,-3.576f,.004f}
 };
 int n=std::size(k),i=0;
 while(i<n-2&&t>=k[i+1].t)i++;
 auto& a=k[std::max(0,i-1)];auto& b=k[i];auto& d=k[i+1];auto& e=k[std::min(n-1,i+2)];
 float u=ramp(b.t,d.t,t),h=d.t-b.t;
 auto v=[&](auto member){auto m=(d.*member-a.*member)*(h/(d.t-a.t)),q=(e.*member-b.*member)*(h/(e.t-b.t));
   return mix(b.*member,d.*member,sm(u))+u*(1-u)*(m*(1-u)-q*u);};
 return {t,v(&Pose::eye),v(&Pose::look),v(&Pose::fov),v(&Pose::bank),v(&Pose::iris)};
}
inline void play(Cast& c,Stage& s,float t,Music m){
 device(c,t);auto p=camera(t);
 s=art::winter(.488f,.152f);s.depth=.0023f;s.other.y=1;s.other.z=0;
 s.sun=unit(V{-.566f,.572f,.597f});s.keyPower=1.692f;
 s.key=rgb(0xf8e2bc);s.env=.63f;s.exposed=.925f;s.halo=.25f;s.shafts=.033f;
 s.bloom=.046f+.013f*m.attack;s.fringe=.00031f;s.streak=.018f;s.vignette=.272f;
 float awake=sm(50.034f,50.751f,t);
 s.point(0,{-5.13f,7.99f,6.197f},rgb(0xffce8d)*2.423f,7.62f);
 s.point(1,{-8.56f,11.914f,-15.582f},rgb(0x88caff)*4.535f,16.14f);
 s.point(2,{.238f,2.655f,-1.656f},rgb(0x78c6ff)*(.051f+1.545f*awake),2.95f);
 s.aimShadow=p.look;s.span=mix(4.812f,18.761f,sm(47.51f,49.58f,t)*(1-sm(55.16f,56.41f,t)));
 s.cam(p.eye,p.look,p.fov,p.bank,p.iris);
 s.up=face(p.eye-p.look).y;
 // 对焦先交给椅背，手机亮起后才落回玻璃面。摇到侧面时再次看穿空位。
 V q=officeChair().pt({0,.787f,.209f});
 float chair=sm(48.614f,49.343f,t)*(1-sm(50.093f,50.935f,t))+sm(53.736f,54.438f,t)*(1-sm(55.279f,55.884f,t));
 float hand=sm(50.315f,51.196f,t)*(1-sm(53.433f,54.229f,t));
 V focus=mix(mix(p.look,pane(t).pt({0,.741f,.209f}),hand),q,chair);
 s.focus=std::max(.175f,dot(focus-p.eye,unit(p.look-p.eye)));
}
