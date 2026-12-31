#pragma once
#include "sunset.hpp"
#include "jr_05h.hpp"

// 05j。站钟、高架、快门都以原来的桥面为坐标系。山手线先头车的原点是司机室前沿。
namespace express05j {
constexpr float swing=149.42f,crossing=9411.5f/60.f;
constexpr V core={121.46f,2.39f,.57f};
constexpr float radius=4.36f;
constexpr V lastEye={-10.431f,2.989f,2.357f};

inline void build(Cast& c){
    if(!c.names.contains("j5_head"))jr05h::build(c);
    Geo sun=causality::kernel(lit(W,1.18f),96,64);
    for(auto& v:sun.v){
        float h=sm(.04f,.96f,-v.p.x);
        v.c.xyz=mix(rgb(0xff8c31),rgb(0xffe3a2),h);
        v.m.z*=.64f+1.53f*h;
    }
    c.make("ex5_sun",std::move(sun));
    // 只改本段桥面的钢轨和接触线。轨头对齐 1067 mm 轨距，导线下缘落在受电弓上。
    Geo deck=c.all.at(c.names.at("sk09_span")).geo;
    for(auto& v:deck.v){
        float z=fabsf(v.p.z);
        if(v.p.y>-.243f&&v.p.y<.011f&&z>.57f&&z<.74f){
            v.p.z=copysignf(.567f+(z-.655f)*(.067f/.15f),v.p.z);
            if(v.p.y>0)v.p.y=0;
        }
        if(v.p.y>5.f)v.p.y-=.346f;
    }
    c.make("ex5_span",std::move(deck));
}

// 车头掠过机位以后短暂同速，再加速进门。对速度积分，变速点不改变位置和切速。
inline float front(float t){
    auto cruise=[](float q){
        float elapsed=std::max(0.f,q-swing);
        float brake=elapsed<.72f?sq(elapsed)/1.44f:elapsed-.36f;
        return skyline::speed*(q-railpass::headOn)-5.58f*brake;
    };
    // 在第 9412 帧的快门前将眼点送到光球外侧，别让已经在球内的车厢重新显露。
    constexpr float launch=152.25f;
    static const float contact=core.x-lastEye.x-sqrtf(sq(radius+.085f)-sq(core.y-lastEye.y)-sq(core.z-lastEye.z));
    // 余下的行程按二次和三次位移分配，末段加速度持续增加，抵达球面的时刻不变。
    float u=std::max(0.f,(t-launch)/(crossing-launch));
    return cruise(t)+(contact-cruise(crossing))*sq(u)*mix(.36f,1.f,u);
}
inline depart::View follow(float t){
    auto mark=[](float q){
        auto k=railpass::view(q);
        return depart::View{q,k.eye,k.aim,k.fov,k.bank};
    };
    static const depart::View keys[]={
        mark(149.18f),mark(swing),
        {149.784f,{-14.213f,2.412f,3.564f},{-14.373f,2.432f,1.445f},40.9f,-1.45f},
        {150.166f,{-15.194f,2.436f,3.982f},{-14.527f,2.414f,1.411f},41.1f,1.31f},
        {150.741f,{-15.963f,2.67f,5.436f},{-12.541f,2.33f,1.24f},46.7f,2.78f},
        {151.483f,{-14.476f,3.618f,7.241f},{-5.414f,2.168f,.447f},44.24f,1.42f},
        {152.274f,{-12.617f,4.986f,7.974f},{2.427f,2.432f,.245f},39.72f,-2.79f},
        {152.885f,{-12.676f,5.862f,6.603f},{7.746f,2.895f,.237f},34.35f,-4.41f},
        {153.728f,{-9.868f,4.206f,4.518f},{10.233f,2.609f,.874f},30.54f,-3.8f},
        {154.462f,{-5.946f,2.677f,3.696f},{11.811f,2.463f,.861f},28.716f,-1.35f},
        {155.098f,{-4.389f,1.685f,3.469f},{13.245f,2.447f,1.007f},32.44f,2.43f},
        {155.678f,{-7.194f,2.145f,4.113f},{12.46f,2.266f,1.331f},39.28f,4.41f},
        {156.207f,{-10.658f,3.472f,4.129f},{6.811f,2.252f,1.316f},45.98f,2.34f},
        {156.463f,{-11.364f,3.62f,3.716f},{3.444f,2.303f,.524f},48.4f,-.86f},
        {crossing,lastEye,{.273f,2.599f,.342f},52.8f,-1.84f}
    };
    return depart::dolly(keys,t);
}
inline void gate(Cast& c,T road,float t,float x,float beat){
    using namespace railpass;
    T iris=road*P(exitPos)*RY(-piF*.5f);
    float opening=inout(ramp(153.64f,155.61f,t)),light=sm(153.75f,156.51f,t);
    c.show("rp37_gate",iris,W,.7f+.85f*light);
    for(int j=0;j<18;j++){
        T pin=iris*RZ(j*tau/18.f)*P(5.11f,0,-.363f-.019f*j);
        c.show("rp37_shutter",pin*RZ(1.424f*opening),W,.76f+.63f*opening);
    }
    c.show("ex5_sun",road*P(core)*S(radius),W,1.04f+.59f*light+.044f*beat);
    for(int i=0;i<9;i++){
        float site=74.71f+4.202f*i;
        T p=road*P(site,0,0);
        c.show("rp37_gantry",p);c.show("rp37_walk",p);
        float on=.06f+sm(153.819f+i*.122f,154.365f+i*.131f,t);
        c.show("rp37_stripe",p,mix(dusk(),rgb(0xffda99),light),on*(.84f+2.39f*hit(x,site,2.53f)+.14f*beat));
    }
}
// 原高架还带一列旧车。保留站棚和城市，只让新车及其玻璃、车铭、轮对占据这条轨道。
inline void clearOld(Cast& c){
    c.all.at(c.names.at("sk09_span")).inst.swap(c.all.at(c.names.at("ex5_span")).inst);
    for(auto& o:c.all){
        auto& n=o.name;
        if((n.starts_with("rp37_")&&n!="rp37_roof"&&n!="rp37_barrier")||n=="~rp37_glass"||
           n=="sk09_coach"||n=="sk09_cab"||n=="sk09_pantograph"||n.starts_with("cs20_"))o.inst.clear();
    }
}
// 在门框后方设一段实际可穿行的短筒。两场按眼点、门轴和站钟对准，换景时叶片仍闭合。
constexpr float transfer=8736.5f/60.f;
constexpr float axisY=2.316f;
inline T toRail(){
    const auto eye=sunset::railEye(sunset::clock).eye;
    return P(eye)*RY(piF*.5f+.291f)*S(3.56f)*P(0,-axisY,.361f);
}
inline depart::View entry(float t){
    // 在同一舱体坐标里插值。穿过快门后继续向前滑，目光从站钟移向列车。
    auto station=[](float q){return sunset::place(travel::inverse(toRail()),sunset::railEye(q));};
    static const depart::View keys[]={
        {8545.f/60.f,{-1.64f,1.69f,7.03f},{-.06f,2.08f,.83f},36.7f,2.15f},
        {8593.f/60.f,{-1.026f,1.903f,5.852f},{-.037f,2.21f,1.083f},36.75f,1.21f},
        {144.036f,{-.379f,2.039f,4.479f},{.052f,2.303f,1.254f},38.21f,-2.31f},
        {144.711f,{-.066f,2.204f,3.123f},{.018f,2.287f,.919f},41.73f,-4.75f},
        {145.072f,{.037f,2.281f,2.171f},{-.019f,2.309f,.531f},46.89f,-3.35f},
        {145.301f,{.022f,2.312f,1.523f},{-.012f,axisY,.312f},51.13f,-.68f},
        {145.541f,{.004f,axisY,.907f},{0,axisY,.244f},55.77f,4.11f},
        {145.765f,{0,axisY,.456f},{0,axisY,-.254f},57.28f,8.3f},
        {145.968f,{-.007f,2.323f,.026f},{.02f,2.38f,-1.562f},46.63f,7.24f},
        {146.195f,{-.008f,2.32f,-.284f},{.172f,2.399f,-1.786f},36.31f,5.034f},
        station(sunset::clock),station(sunset::platform),station(146.78f)
    };
    return depart::dolly(keys,t);
}
inline void passage(Cast& c,Stage& s,float t,float beat){
    const bool rail=t>=transfer;
    travel::Set tunnel(c);
    float charge=sm(143.93f,145.543f,t),spark=railpass::hit(t,145.71f,.132f);
    if(!rail){
        capsule::sky(c);
        depart::assemble(c,{},t,depart::opening(t),depart::steps(t),.121f+.674f*charge);
    }
    auto v=entry(t);
    Stage local;
    capsule::sunlight(local,t,depart::opening(t),0);
    float focus=mix(len(v.eye-v.look),std::max(.27f,v.eye.z-.291f),sm(144.72f,145.365f,t));
    local.cam(v.eye,v.look,v.fov,v.bank,.0023f-.00184f*charge,focus);
    local.span=mix(local.span,1.73f,charge);local.aimShadow={0,axisY,.862f};
    local.point(2,{0,axisY,.754f},mix(capsule::straw,depart::cold,charge)*(.43f+3.04f*charge+3.4f*spark),1.194f);
    local.streak+=.079f*charge;local.bloom+=.077f*charge;local.fringe+=.00121f*charge;
    // 同一副高架快门缩到舱内。轮缘和刻度沿纵深排开，灯带从近至远依次点亮。
    if(v.eye.z>.184f){
        T barrel=P(0,axisY,.588f);
        c.show("rp37_gate",barrel*S(.052f,.052f,1.096f),W,.36f+charge);
        // 用内压圈盖住叶片根部，开门前不能从筒壁缝隙提前看到站台。
        c.show("rp37_gate",P(0,axisY,.315f)*S(.0453f),W,.56f+.46f*charge);
        T iris=P(0,axisY,.304f)*S(.052f);
        float open=inout(ramp(145.611f,145.853f,t));
        for(int j=0;j<18;j++){
            T pin=iris*RZ(j*tau/18.f)*P(5.11f,0,-.363f-.019f*j);
            c.show("rp37_shutter",pin*RZ(1.424f*open),W,.392f+charge+.615f*spark);
        }
        for(int i=0;i<6;i++){
            float on=sm(144.52f+.148f*i,144.83f+.148f*i,t);
            V light=mix(capsule::straw,depart::cold,i*.2f);
            c.show("rp37_wake",P(0,axisY,.835f-.099f*i)*S(.256f,.256f,.192f),light,
                   .054f+on*(.433f+.16f*beat+1.14f*railpass::hit(t,145.146f+.098f*i,.109f)));
        }
    }
    // 叶片让开后，光点穿过透孔落到秒针轴端。沿用站钟自身的坐标和朝向。
    float glow=sm(144.216f,145.565f,t)*(1-sm(145.903f,146.028f,t));
    if(glow>.001f){
        float fly=inout(ramp(145.706f,145.914f,t));
        V pin=travel::inverse(toRail()).pt(railpass::dialPos+X*.232f);
        V light=mix(V{0,axisY,.322f},pin,fly);
        c.show("cs20_head",P(light)*S(mix(.087f,.009f,fly)*glow),mix(depart::cold,W,.38f),4.6f*glow);
    }
    if(!rail){s=local;return;}
    tunnel.pose(local,skyline::viaduct()*toRail());
    // 叶片间先露出表针，对焦越过门内的三十厘米，落到真实的站钟上。
    float u=sm(145.706f,145.914f,t),join=sm(sunset::clock,sunset::platform,t);
    Stage station=s;
    s=travel::track(local,station,ramp(transfer,146.196f,t),O);
    s.cam(mix(local.eye,station.eye,join),mix(local.look,station.look,join),
          mix(local.fov,station.fov,join),mix(local.bank,station.bank,join)/deg,
          mix(local.aperture,station.aperture,sm(145.81f,146.24f,t)));
    V dial=skyline::viaduct().pt(railpass::dialPos);
    s.focus=mix(local.focus,dot(dial-s.eye,unit(s.look-s.eye)),u);
    s.impact+=.132f*spark;
}
inline void roof(Cast& c,Stage& s,float t,Music m){
    depart::play(c,s,t,m);
    if(t>158.66f)return;
    static const depart::View keys[]={
        {crossing,{-6.276f,3.311f,13.824f},{-.247f,2.163f,.073f},52.47f,-1.84f},
        {157.078f,{-4.93f,2.436f,10.447f},{-.254f,2.063f,.139f},43.2f,-1.26f},
        {157.44f,{-3.987f,1.937f,8.726f},{-.156f,2.174f,.269f},38.16f,.73f},
        depart::approach(157.936f),depart::approach(158.66f),depart::approach(159.18f)
    };
    auto a=depart::dolly(keys,t);
    float join=sm(157.936f,158.66f,t);
    s.cam(mix(a.eye,s.eye,join),mix(a.look,s.look,join),mix(a.fov,s.fov,join),mix(a.bank,s.bank/deg,join),s.aperture);
    // 由刚穿过球面的强光回落到夕照。直接恢复镜头的曝光和光圈，不在屋顶前加遮挡物。
    float heat=1-sm(crossing,157.183f,t);
    s.impact+=34.f*heat*heat*heat;
    s.aperture+=.018f*heat;s.streak+=.073f*heat;s.bloom+=.069f*heat;
    s.vignette*=1-heat;
}
inline void play(Cast& c,Stage& s,float t,Music m,float beat){
    if(t>=crossing){roof(c,s,t,m);return;}
    if(t<transfer){passage(c,s,t,beat);return;}
    T road=skyline::viaduct();
    if(t<swing)railpass::play(c,s,t,m);
    else{
        art::city(c,{},railpass::clockTime(t),.79f);
        c.show("rp37_roof",road);c.show("rp37_barrier",road);
    }
    clearOld(c);
    float x=front(t);
    jr05h::stationClock(c,road*P(railpass::dialPos)*RY(piF*.5f)*S(1.446f),t);
    travel::Set coaches(c);
    jr05h::service(c,t,0.f,0.f,4);
    coaches.put(road*P(x,0,0)*RY(piF));
    T side=road*P(x-jr05h::first-jr05h::pitch*.5f,1.337f,1.488f);
    jr05h::label(c,side*P(-.98f,.008f,.002f),U"JR",.153f,letter::Paper);
    jr05h::label(c,side,U"E230-522",.058f,letter::Paper);
    gate(c,road,t,x,beat);
    if(t<sunset::platform)passage(c,s,t,beat);
    if(t<swing)return;
    auto v=follow(t);
    T head=road*P(x,0,0);
    float warm=sm(150.19f,156.46f,t),rush=sm(154.38f,156.6f,t),inside=sm(156.282f,crossing,t);
    s=art::winter(.226f+.529f*warm,.317f*(1-warm));s.other={0,1,0,0};
    s.cam(head.pt(v.eye),head.pt(v.look),v.fov,v.bank,.002f-.001f*rush);
    s.key=mix(rgb(0xffcc8e),rgb(0xffd796),warm);
    s.sky=mix(rgb(0x17395c),rgb(0x756586),warm);s.fog=mix(rgb(0x40576c),rgb(0xd78954),warm);
    s.horizon=mix(rgb(0x88bac7),rgb(0xffbb73),warm);
    s.sun=unit(road.v(V{.814f,.247f,-.427f}));s.span=std::clamp(len(v.eye-v.look)*1.2f+3.11f,3.92f,29.f);
    s.aimShadow=s.look;s.halo=.526f+.14f*warm;s.shafts=.178f+.226f*warm;s.keyPower=2.451f;
    s.env=.614f+.167f*warm;s.depth=.031f-.022f*sm(149.61f,152.576f,t);
    s.exposed=.891f+.08f*(.29f*m.attack+.52f*m.kick+.19f*m.lead)+.129f*inside;
    s.grain=.761f;s.fringe=.00061f;s.vignette=.412f-.306f*inside;s.bloom=.151f+.045f*rush;
    s.streak=.058f+.074f*rush;s.brilliance=1.169f-.113f*warm;s.contrast=1.063f;
    s.point(0,head.pt({.262f,1.087f,.951f}),rgb(0xffdca6)*5.62f,2.56f);
    s.point(1,head.pt({-14.72f,3.175f,3.681f}),rgb(0xffdca6)*(1.93f*sm(swing,149.663f,t)),3.89f);
    s.point(2,road.pt(core-X*4.22f),rgb(0xffca78)*(8.f+19.68f*rush),12.87f);
}
} // namespace express05j
