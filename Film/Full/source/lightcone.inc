// Two mutually exclusive observations, represented by photographs hung from
// two different possible rays. Both are physically above the same open notebook.
void alternate(Stage& s,float t,Music m,float beat){
    proofsheet::play(c,s,t,m);
    if(t>=106.496f&&t<111.9f)notes05n::comparison(c,t);
    if(t<114.567f)return;
    T page=proofsheet::frame();
    T base=proofsheet::iris();
    if(t<119.791f){
      for(int branch=0;branch<2;branch++){
        float side=branch?1.f:-1.f;
        float shift=branch?.375f:0.f;
        float flight=inout(ramp(114.623f+shift,116.087f+shift,t));
        float open=sm(114.761f+shift,115.673f+shift,t);
        float part=inout(ramp(117.298f+shift*.52f,119.662f,t));
        float arch=sinf(piF*flight);
        float r=(.177f-.09f*flight)+.355f*part;
        float height=.196f+.034f*flight-.016f*part;
        float h=side*(.104f*(1-flight)+.061f*arch+.114f*part);
        float scale=(.43f+.57f*open)*(1-.17f*part);
        if(open<.0001f)continue;
        float width=.154f*scale;
        T q=page*P(side*r,h,height)*RY(-side*(1.43f-1.321f*flight+.89f*part))*RZ(-side*(.106f*(1-flight)+.036f+.337f*part));
        V color=branch?rgb(0xff9e4b):rgb(0x75dfff);
        float z=width*.575f;
        if(!branch)cel::ink(c,q,width,2*z,"SG0_EV023A",.218f,.001f,.559f,.34959f,.891f,3,open);
        else cel::ink(c,q,width,2*z,"SG0_EV074A",.050f,.394f,.338f,.9828f,1.06f,3,open);
        for(float i:{-1.f,1.f}){
           travel::line(c,q.pt({-.506f*width,z*i,.0008f}),q.pt({.506f*width,z*i,.0008f}),.00066f*scale,color,.953f*open);
           travel::line(c,q.pt({.506f*width*i,-z,.0008f}),q.pt({.506f*width*i,z,.0008f}),.00054f*scale,color,.78f*open);
        }
        // Alpha and beta are etched on the film rebate, never on a subtitle layer.
        T tag=q*P(-.355f*width,-.747f*z,.00133f);
        for(int j=0;j<15;j++){
          float t0=(j-7.f)*.00178f*scale;
          travel::line(c,tag.pt({-.014f*scale,t0,-.00074f}),tag.pt({.014f*scale,t0,-.00074f}),.00136f*scale,rgb(0x0b1722),.04f);
        }
        letter::put(c,tag*P(0,0,.0022f)*S(.025f*scale),branch?U"β":U"α",branch?letter::Amber:letter::Tube,1.f,1.f,1.14f*open);
        V tail=page.pt({0,0,.141f}),edge=q.pt({-side*.501f*width,0,.0001f});
        for(int i=0;i<20;i++){
           auto at=[&](float u){return mix(tail,edge,u)+page.v(V{0,.031f*side,.014f})*sinf(u*piF);};
           travel::line(c,at(i/20.f),at((i+1)/20.f),.00051f*open,color,.536f);
        }
      }
    }
    if(t<117.053f)return;
    float born=inout(ramp(117.065f,119.358f,t));
    float progress=ramp(118.315f,123.916f,t);
    float wind=sm(118.21f,120.357f,t);
    if(born<=.0005f)return;
    T light=page*P(0,0,.164f)*RY(.917f-.073f*wind)*S(.0233f*born);
    travel::Set cone(c);
    Stage h=art::vault();
    causality::cones(c,{},progress,beat);
    for(int j:{-1,1})c.show("t22_orbits",P(0,5.2f*j,0)*RX(.5f*piF)*S(1.51f),j>0?waveform::cyanide:waveform::calcium,.37f);
    flow::dust(c,{},451,9.6f,t,.513f,.009f);
    V eye=causality::coneEye(progress),aim=causality::coneAim(progress);
    float ex=sm(121.117f,123.889f,t);
    eye=mix(eye,unit(eye)*3.23f,ex);
    h.cam(eye,aim,45.19f+8.3f*ex,4.371f-28.84f*sm(progress),.0067f);
    h.aimShadow=aim;h.span=11.3f;
    h.keyPower=.288f;h.env=.121f;h.sky=rgb(0x080c23);h.horizon=rgb(0x26243a);h.key=rgb(0x396f9c);h.depth=.07f;
    h.point(0,V{.371f,.213f,1.524f},waveform::aquaLight*.82f,1.495f);
    h.point(1,Y*(progress*9.16f-4.58f)+Z*.3f,waveform::heat*2.71f,2.31f);
    cone.pose(h,light);
    if(t>117.956f){
       s=travel::track(s,h,ramp(117.974f,120.142f,t),page.v(V{.025f,.009f,.012f}),5.196f);
    }
}
