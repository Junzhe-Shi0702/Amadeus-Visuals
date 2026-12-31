// 两台摄影机只在 RX 灯罩范围内合成。旧景停在有线网口，新景从二楼实验室内的红机开始。
void hall(Stage& s,float t,Music m,float beat,int part=Link) {
  if(t<23.232f){circuit(s,t,m,beat);return;}
  if(part>=Rain){
    // 菜单在灯罩外停到确认，手机、视线、伞柄共用这个步时。首阶落在 30.765 秒。
    float q=t-.585f*sm(26.723f,29.198f,t)*(1-sm(30.765f,33.50f,t));
    shelter::longTake(c,s,q,m);
    blocklab::replaceStreet(c);
    if(t<34.688f){
       Stage lab=s;
       season::play(c,lab,q);
       s=travel::track(lab,s,ramp(33.712f,34.688f,t),O);
    }
    return;
  }
  Stage bay;
  travel::Set box(c);
  constexpr float hold=1447.f/60.f;
  micrograph(bay,std::min(t,hold),Link,ramp(21.53f,25.4f,std::min(t,hold)),m,beat);
  for(auto& ob:c.all){
     if(ob.inst.empty())continue;
     if(!ob.name.starts_with("lab7_"))ob.inst.clear();
     else if(ob.name=="lab7_traffic")ob.inst.resize(4);
     else if(ob.name=="lab7_link")ob.inst.resize(2);
     else ob.inst.resize(1);
  }
  T bracket=port::bay();c.show("link26_back");
  box.pose(bay,bracket);port::response(c,t);
  s=bay;
  const V glass=port::transmit().pt(Z*.0115f);
  // 停在第 1447 帧的取景点。先让原地的灯棱透出二楼实验室，再沿灯罩法线穿入。
  const float close=t>=hold?1.f:sm(23.735f,hold,t);
  const float push=sm(25.195f,26.033f,t);
  const float faceOn=sm(25.20f,25.925f,t);
  if(t>23.735f){
    const V ray=unit(mix(unit(V{.508f,.17f,.861f}),Z,faceOn));
    float dist=expf(mix(logf(len(bay.eye-bay.look)),mix(logf(.00594f),logf(.001094f),push),close));
    V at=mix(bay.look,glass,close);
    V dir=unit(mix(unit(bay.eye-bay.look),ray,close));
    s.cam(at+dir*dist,at,mix(bay.fov,34.f,close),bay.bank/deg*(1-close),
          mix(bay.aperture,.000027f,close),dist);
    float warm=sm(24.49f,25.088f,t);
    s.point(2,mix(s.lamp[2],glass+V{.0004f,.00074f,.0016f},close),
            mix(s.radiance[2],mix(rgb(0x77efbe),rgb(0xffb25a),warm)*.78f,close),mix(s.lr[2],.0035f,close));
    s.bloom=mix(s.bloom,.081f-.052f*warm,close);
    s.aimShadow=mix(s.aimShadow,at,close);
    s.span=mix(s.span,std::max(.014f,dist*1.65f),close);
  }
  // 与原来的微距段相同，等比例换成镜头局部单位以避开近裁平面。
  T zoom=S(1.f/port::pitch)*P(-bracket.p);
  box.pose(s,zoom);
  if(t>24.4f)s.glow=to4(zoom.pt(glass),5306.f);
}
