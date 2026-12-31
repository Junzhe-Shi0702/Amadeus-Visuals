#pragma once
#include "onrecord.hpp"
#include "duet.hpp"

// 摄录机的右侧接数字转录底座。新旧两张桌子一直同处一个空间。
// 接口从 200.955 的红灯进入，到 211.4 已完全回到翻盖机的原取景。
namespace envelope {
constexpr float unitRatio=2.36f;   // 录影机的十厘米在双槽机坐标下的尺度
inline T stage(){return P(-6.973f*unitRatio,.818f*unitRatio,-1.079f)*RX(.5f*piF)*S(unitRatio);}
inline T output(){
    return recorder::camera()*P(1.055f,-.059f,-.161f)*RY(piF*.5f)*P(-.514f,.195f,.073f);
}
inline T writer(){return P(-5.292f,-.827f,.025f);}
inline T inlet(){return writer()*P(-1.248f,0,-.167f)*RY(-.5f*piF);}
inline V drive(V offset=O){return writer().pt(offset);}
inline V source(V offset){return stage().pt(offset);}

inline void build(Cast& c){
    using namespace recorder;
    Geo g,core,leader,dot,strip;
    T plug=stage()*output()*S(1.f/unitRatio);
    // 机身右侧的数据口，不碰下方握带。扁插头末端有一圈防折套和两枚止退卡簧。
    for(auto f:{plug,inlet()}){
        g.box(f,{.488f,.329f,.079f},charcoal,.028f);
        g.box(f*P(0,0,.039f),{.401f,.234f,.094f},nickel,.018f);
        g.box(f*P(0,0,.124f),{.319f,.176f,.192f},alu,.013f);
        g.box(f*P(0,0,.337f),{.329f,.213f,.363f},black,.032f);
        for(float side:{-1.f,1.f}){
            g.box(f*P(side*.16f,.007f,.238f),{.043f,.111f,.227f},alu,.011f);
            for(int i=0;i<7;i++)g.box(f*P(0,side*.108f,.222f+i*.038f),
                {.207f,.014f,.019f},cast,.003f);
        }
        g.disc(f*P(0,0,.541f),.106f,.161f,leather,20,.009f);
        g.ring(f*P(0,0,.533f),.069f,.109f,.038f,nickel,24);
        for(int j=0;j<5;j++)g.disc(f*P(0,0,.64f+.049f*j),.093f-.004f*j,.043f,black,22,.006f);
        g.box(f*P(0,.118f,.354f),{.158f,.021f,.102f},oxide,.009f);
    }
    auto end=[&](float z){return inlet().pt({0,0,z});};
    onrecord::rig::wire(g,{plug.pt({0,0,.585f}),plug.pt({0,0,1.147f}),
        source(V{1.879f,2.517f,.366f}),source(V{2.224f,1.478f,.51f}),
        source(V{2.622f,.731f,.517f}),source(V{3.164f,.389f,.729f}),
        source(V{3.579f,.387f,1.087f}),end(1.133f),end(.572f)},.068f,
        Paint{rgb(0xb33620),.471f,.182f,0,Shell});
    // 转录底座与双槽机共用侧梁和锁紧片。
    T d=writer();
    g.box(d*P(0,0,-.26f),{2.525f,1.538f,.447f},charcoal,.066f);
    g.box(d*P(.03f,0,-.043f),{2.432f,1.444f,.131f},nickel,.034f);
    g.box(d,{2.393f,1.411f,.083f},teal,.027f);
    for(float y:{-.634f,.629f}){
        g.box(d*P(1.212f,y,-.345f),{.363f,.156f,.723f},cast,.016f);
        g.box(d*P(.053f,y,.046f),{2.158f,.031f,.019f},alu);
        for(float x:{-1.111f,1.086f})screw(g,d*P(x,y,.053f),.049f);
    }
    g.box(d*P(.023f,-.024f,.069f),{2.084f,1.093f,.123f},black,.055f);
    g.box(d*P(.046f,-.031f,.121f),{1.948f,.939f,.031f},leather,.016f);
    // 送带、收带盘的轴心都带三枚卡榫。两边的磁带卷径由同一段卷入量决定。
    for(float x:{-.452f,.466f}){
        T pivot=d*P(x,0,.138f);
        g.disc(pivot,.397f,.019f,cast,40,.008f);
        g.ring(pivot,.373f,.407f,.052f,alu,44,.005f);
        g.disc(pivot*P(0,0,.072f),.076f,.151f,nickel,24);
        screw(g,pivot*P(0,0,.148f),.051f);
    }
    core.ring({},.074f,.177f,.072f,cream,40,.006f);
    core.ring(P(0,0,.025f),.146f,.159f,.031f,nickel,32,.004f);
    for(int i=0;i<6;i++){
        T f=RZ(tau*i/6);
        core.box(f*P(.113f,0,.039f),{.036f,.033f,.024f},i?cast:oxide,.005f);
        if(i%2==0)core.box(f*P(.086f,0,.029f),{.037f,.041f,.046f},cream,.008f);
    }
    leader.ring({},.41f,1.f,.088f,leatherette,56,.005f);
    for(int j=0;j<7;j++)leader.ring(P(0,0,.044f),.635f+.049f*j,.648f+.049f*j,.008f,black,52);
    // 读头的抛光面压紧下方的直线带段，导带柱的两个台肩限定带宽。
    g.box(d*P(.0175f,-.428f,.203f),{1.741f,.009f,.086f},leatherette);
    g.box(d*P(.012f,-.373f,.198f),{.361f,.097f,.124f},nickel,.022f);
    g.box(d*P(.012f,-.415f,.195f),{.237f,.019f,.104f},alu,.006f);
    g.box(d*P(.012f,-.376f,.263f),{.289f,.041f,.009f},teal);
    for(float x:{-.094f,.091f})screw(g,d*P(x,-.378f,.263f),.019f);
    strip.block(O,{1,.009f,.086f},leatherette);
    c.make("env41_strip",std::move(strip));
    for(float x:{-.853f,.888f}){
        g.disc(d*P(x,-.333f,.192f),.093f,.107f,alu,28,.008f);
        g.ring(d*P(x,-.333f,.202f),.088f,.096f,.087f,leatherette,28);
        g.ring(d*P(x,-.333f,.249f),.031f,.051f,.013f,black,19);
    }
    T led=d*P(.027f,.382f,.164f);
    g.disc(led,.123f,.067f,nickel,24,.008f);
    g.ring(led*P(0,0,.042f),.089f,.113f,.033f,charcoal,24);
    dot.disc({},.087f,.059f,lit(W,1.f),40,.014f);
    dot.disc(P(0,0,.03f),.039f,.006f,lit(W,.913f),32,.002f);
    c.make("env41_dub",std::move(g));c.make("env41_core",std::move(core));
    c.make("env41_tape",std::move(leader));c.make("env41_status",std::move(dot));
}
inline void spool(Cast& c,float t){
    c.show("env41_dub");
    // 同一长度经过两盘，匀速走带，最后 0.208 秒制动。磁带到导轮取外公切线。
    float coast=ramp(203.428f,203.636f,t);
    float advance=std::max(0.f,std::min(t,203.428f)-201.721f)+.208f*(coast-coast*coast*coast+.5f*sq(sq(coast)));
    float through=sat(advance/(203.428f-201.721f+.104f));
    for(int i=0;i<2;i++){
        float r0=i?.236f:.365f,r1=i?.365f:.236f;
        float radius=sqrtf(mix(sq(r0),sq(r1),through));
        float angle=through*10.53f/(r0+radius);
        float x=i?.466f:-.452f;
        T f=writer()*P(x,0,.221f)*RZ(angle);
        c.show("env41_tape",f*P(0,0,-.018f)*S(radius,radius,1));
        c.show("env41_core",f);
        V hub=drive(V{x,0,.203f}),guide=drive(V{i?.888f:-.853f,-.333f,.203f});
        V u=unit(guide-hub);
        float k=(radius-.096f)/len(guide-hub);
        V n=k*u+(i?1.f:-1.f)*sqrtf(1.f-k*k)*cross(Z,u);
        V a=hub+n*radius,b=guide+n*.096f;
        c.show("env41_strip",T{b-a,cross(Z,unit(b-a)),Z,.5f*(a+b)});
    }
    float saved=sm(203.463f,203.604f,t);
    c.show("env41_status",writer()*P(.027f,.382f,.22f),mix(recorder::redlight,duet::prop::mint,saved),2.21f-.851f*saved);
}
// 红灯上轻微呼吸后向右退开，循线下到滚轮。所有位置在同一物理坐标系内插。
inline duet::prop::Node track(float t){
    using K=duet::prop::Node;
    auto early=[](float t,V eye,V aim,float fov,float roll,float blur){
        return K{t,source(eye),source(aim),fov,roll,unitRatio*blur};
    };
    auto old=[&](float t){
        auto q=recorder::shot(t);
        return early(t,q.eye,q.look,q.fov,q.roll,q.blur);
    };
    const K keys[]={
        old(200.887f),old(200.955f),
        early(201.052f,V{.567f,3.013f,1.884f},V{.546f,3.008f,.623f},35.6f,.08f,.008f),
        early(201.251f,V{.914f,3.057f,1.947f},V{.642f,2.972f,.574f},35.784f,.416f,.009f),
        early(201.581f,V{1.731f,3.244f,2.006f},V{.956f,2.843f,.376f},36.073f,1.74f,.009f),
        early(201.884f,V{2.641f,3.337f,2.117f},V{1.603f,2.681f,.386f},38.763f,1.379f,.011f),
        early(202.208f,V{3.439f,3.091f,2.54f},V{2.172f,1.876f,.413f},38.741f,-4.613f,.014f),
        early(202.513f,V{3.735f,2.854f,2.463f},V{2.826f,.878f,.673f},37.831f,-4.135f,.01f),
        {202.905f,{-7.68f,-3.947f,4.04f},{-6.519f,-.713f,.081f},35.16f,-1.88f,.022f},
        {203.214f,{-6.179f,-2.043f,2.744f},{-5.307f,-.84f,.183f},34.461f,2.531f,.016f},
        {203.472f,{-5.231f,-1.672f,2.354f},{-5.075f,-.776f,.189f},35.18f,1.3f,.014f},
        {203.871f,{-3.711f,-1.862f,3.148f},{-2.889f,-.631f,.313f},34.13f,-4.75f,.014f},
        duet::prop::camera(204.126f),duet::prop::camera(204.406f),duet::prop::camera(204.698f)
    };
    int i=0,n=std::size(keys);while(i<n-2&&keys[i+1].sec<t)i++;
    auto& a=keys[std::max(0,i-1)];auto& b=keys[i];auto& d=keys[i+1];auto& e=keys[std::min(i+2,n-1)];
    float u=ramp(b.sec,d.sec,t),dt=d.sec-b.sec;
    auto cubic=[&](auto field){
        auto v=(d.*field-a.*field)*(dt/(d.sec-a.sec)),z=(e.*field-b.*field)*(dt/(e.sec-b.sec));
        return mix(b.*field,d.*field,sm(u))+u*(1-u)*((1-u)*v-u*z);
    };
    return {t,cubic(&K::eye),cubic(&K::to),cubic(&K::lens),cubic(&K::roll),cubic(&K::blur)};
}
inline void bridge(Stage& s,Stage old,float t){
    float blend=sm(201.254f,203.862f,t);
    T a=stage();
    if(t<204.399f){
        auto q=track(t);
        float k=sm(204.076f,204.399f,t);
        V aim=mix(q.to,s.look,k),eye=mix(q.eye,s.eye,k);
        float f=mix(old.focus*unitRatio,len(eye-aim),sm(200.955f,201.087f,t));
        s.cam(eye,aim,mix(q.lens,s.fov,k),mix(q.roll,s.bank/deg,k),mix(q.blur,s.aperture,k),f);
        s.up=unit(mix(Z,Y,sm(201.643f,202.945f,t)));
        s.aimShadow=mix(a.pt(old.aimShadow),aim,sm(201.231f,202.343f,t));
    }
    if(t>=203.862f)return;
    s.sun=unit(mix(unit(a.v(old.sun)),s.sun,blend));
    s.span=mix(old.span*unitRatio,s.span,blend);
    s.depth=mix(old.depth/unitRatio,s.depth,blend);
    s.fog=mix(old.fog,s.fog,blend);s.sky=mix(old.sky,s.sky,blend);
    s.horizon=mix(old.horizon,s.horizon,blend);s.accent=mix(old.accent,s.accent,blend);
    s.key=mix(old.key,s.key,blend);s.keyPower=mix(old.keyPower,s.keyPower,blend);
    s.env=mix(old.env,s.env,blend);s.halo=mix(old.halo,s.halo,blend);
    s.exposed=mix(old.exposed,s.exposed,blend);s.vignette=mix(old.vignette,s.vignette,blend);
    s.grain=mix(old.grain,s.grain,blend);s.brilliance=mix(old.brilliance,s.brilliance,blend);
    s.fringe=mix(old.fringe,s.fringe,blend);s.contrast=mix(old.contrast,s.contrast,blend);
    s.streak=mix(old.streak,s.streak,blend);s.bloom=mix(old.bloom,s.bloom,blend);
    s.shafts=mix(old.shafts,s.shafts,blend);s.other=mix(old.other,s.other,blend);
    for(int i=0;i<3;i++)
        s.point(i,mix(a.pt(old.lamp[i]),s.lamp[i],blend),mix(old.radiance[i],s.radiance[i],blend),mix(old.lr[i]*unitRatio,s.lr[i],blend));
    float gleam=sm(201.863f,202.919f,t)*(1-sm(203.42f,203.862f,t));
    s.point(2,mix(s.lamp[2],drive(V{.59f,-.338f,1.131f}),gleam),mix(s.radiance[2],rgb(0xffa478)*2.943f,gleam),mix(s.lr[2],1.584f,gleam));
}
inline void transport(Cast& c,T root,const vector<size_t>& begin){
    for(size_t j=0;j<c.all.size();++j){
        auto& v=c.all[j].inst;
        for(size_t k=begin[j];k<v.size();++k){
            auto& item=v[k];
            item.x.xyz=root.v(item.x.xyz);item.y.xyz=root.v(item.y.xyz);item.z.xyz=root.v(item.z.xyz);item.p.xyz=root.pt(item.p.xyz);
        }
    }
}
inline void playback(Cast& c,Stage& s,float t){
    auto f=duet::prop::screen(t);
    if(t>=209.663f)cel::put(c,f*P(0,.783f,.0037f),1.536f,.864f,"SG0_EV082A",1.011f);
    float rise=sm(209.237f,209.931f,t),fall=sm(210.288f,211.127f,t);
    float a=rise*(1.f-fall);
    if(a<=0)return;
    float push=sm(209.657f,210.31f,t)*(1.f-sm(210.31f,210.821f,t));
    V aim=s.look+f.y*(a*.614f)+f.x*.043f*a;
    V eye=s.eye+f.y*(a*.559f)-f.z*(.948f*push);
    s.cam(eye,aim,s.fov-1.571f*a,s.bank/deg,s.aperture,len(eye-aim));
}
inline void play(Cast& c,Stage& s,float t,Music m){
    if(t<=200.955f){onrecord::play(c,s,t,m);return;}
    if(t>=211.4f){duet::play(c,s,t,m);return;}
    duet::prop::illuminate(s,t,m);
    if(t<206.1f){
        Stage old;
        vector<size_t> start;start.reserve(c.all.size());
        for(auto& g:c.all)start.push_back(g.inst.size());
        recorder::play(c,old,t,m);
        bridge(s,old,t);
        T a=stage();V d=s.eye-a.p;
        old.eye=V{dot(unit(a.x),d),dot(unit(a.y),d),dot(unit(a.z),d)}/unitRatio;
        onrecord::parallax(c,old);
        transport(c,a,start);
        spool(c,t);
    }
    duet::prop::machine(c,t,m);
    duet::prop::receive(c,t,true);
    playback(c,s,t);
}
}
