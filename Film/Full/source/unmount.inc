 void teardown(Stage& s,float t,Music m,float beat){
    if(t<12.801f){doorway(s,t,m);return;}
    if(t>13.966f){hall(s,t,m,beat);return;}
    // Zoom from millimetres into the actual optical train in the top cap.
    // Normalise distances about its first element, then lift it clear of
    // the housing along the optical axis. The six detents share the lift.
    Stage a,b;
    const T rig=blocklab::roomRoot()*room::phoneRig();
    const V sensor={0,livecall::shell::v(74),.2137f};
    const T lens=rig*P(sensor)*S(.0163f)*P(0,0,-1.06f);
    if(t<13.871f){
        travel::Set phone(c);
        doorway(a,t,m);phone.pose(a,travel::inverse(lens));
        float up=inout(ramp(13.178f,13.826f,t));
        T bench=P(-11.41f*up,-86.974f*up,-.116f*up)*RX(-.048f*up);
        phone.put(bench);
    }
    circuit(b,t,m,beat);
    if(t>13.752f){s=b;return;}
    const float fly=inout(ramp(13.069f,13.725f,t));
    s=travel::track(a,b,ramp(13.06f,13.696f,t),O,0);
    V da=a.eye-a.look,db=b.eye-b.look;
    float h1=len(da)*tanf(a.fov*deg*.5f);
    float h2=len(db)*tanf(b.fov*deg*.5f);
    float distance=expf(mix(logf(len(da)),logf(len(db)),fly));
    float height=mix(h1,h2,fly);
    s.look=mix(a.look,b.look,fly);
    s.eye=s.look+unit(mix(unit(da),unit(db),fly))*distance;
    s.fov=atanf(height/distance)*2/deg;
    s.focus=distance;
    s.aperture=mix(.00074f,.0065f,fly);
    s.aimShadow=s.look;
    s.span=7.2f+21.f*(1-fly);
    s.depth=std::min(s.depth,.017f);
 }
