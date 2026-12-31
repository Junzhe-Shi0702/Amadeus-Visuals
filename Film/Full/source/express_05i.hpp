#pragma once
#include "sunset.hpp"
#include "jr_05h.hpp"

// 05i。站钟、高架、快门都以原来的桥面为坐标系。山手线先头车的原点是司机室前沿。
namespace express05i {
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
    static const float rate=(contact-cruise(crossing))/sq(crossing-launch);
    return cruise(t)+rate*sq(std::max(0.f,t-launch));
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
    T road=skyline::viaduct();
    if(t<sunset::platform){
        sunset::toStation(c,s,t,m);
        if(t<sunset::onRoof)return;
        road=sunset::coordinates(sunset::west(),sunset::westAngle,1-inout(ramp(144.511f,146.46f,t)))*road;
    }else if(t<swing)railpass::play(c,s,t,m);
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
} // namespace express05i
