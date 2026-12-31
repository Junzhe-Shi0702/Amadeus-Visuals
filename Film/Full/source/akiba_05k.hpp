#pragma once
#include "kaikan_05k.hpp"
#include "west_05k.hpp"
#include "crossroads_05k.hpp"
#include "cels.hpp"
#include "electric_05k.hpp"
#include "sotokan_05k.hpp"

// 从秋叶原电气街口南侧旧会馆绕过总武线，到中央通り东侧向西看。
// 复原的是高架、街道和建筑之间的关系。原画没有完整测量记录，街宽与间距按镜头取近似值。
namespace crossing05k {
constexpr float grade=-12.f;
inline void build(Cast& c){
    kaikan05k::build(c);west05k::build(c);roads05k::build(c);electric05k::build(c);north05k::build(c);
}
struct Place{float frame;V eye,look;float fov,bank;};
inline Place route(float f){
    // 投影原点位于中央通り东侧行人入口。越过屋顶时机位在铁路和沿街楼上方，再从高架北面下降。
    static constexpr Place poses[]={
        {3850,{-16.9,93.3,126.2},{-21.8,4.3,55.4},53.82,-9.94},
        {3872,{-14.7,65.3,100.07},{-25.5,6.1,46.8},52.9,-9.83},
        {3886,{-10.47,45.08,83.87},{-27.99,8.31,44.17},50.4,-7.21},
        {3899,{-9.66,29.57,64.32},{-27.47,8.62,34.69},53.4,-4.63},
        {3910,{-4.982,23.35,45.53},{-10.49,4.98,8.06},57.24,-1.02},
        {3919,{1.578,18.48,30.87},{.309,2.74,-12.13},59.3,1.02},
        {3928,{4.531,11.61,17.64},{1.31,.743,-15.26},59.52,1.85},
        {3936,{5.064,6.86,9.18},{1.03,.114,-15.08},56.71,.32},
        {3946,{4.983,3.428,3.201},{.683,1.235,-21.703},52.54,-.696},
        {3957,{4.721,1.98,.275},{.329,1.806,-25.22},48.616,-.289},
        {3983,{4.452,1.635,-.863},{.149,2.031,-26.54},43.578,.19},
        {4007,{4.342,1.596,-1.141},{.058,2.14,-26.66},42.467,0}
    };
    int n=int(std::size(poses)),i=0;
    while(i<n-2&&poses[i+1].frame<f)i++;
    auto a=poses[std::max(0,i-1)],b=poses[i],q=poses[i+1],e=poses[std::min(n-1,i+2)];
    float x=ramp(b.frame,q.frame,f),h=q.frame-b.frame;
    auto at=[&](auto v,auto w,auto y,auto z){
        return mix(w,y,sm(x))+(y-v)*(x*sq(1-x)*h/(q.frame-a.frame))-(z-w)*(sq(x)*(1-x)*h/(e.frame-b.frame));
    };
    return {f,at(a.eye,b.eye,q.eye,e.eye),at(a.look,b.look,q.look,e.look),at(a.fov,b.fov,q.fov,e.fov),at(a.bank,b.bank,q.bank,e.bank)};
}
inline void skylineOnly(Cast& c,float t){
    // 保留远处的城市地块，清空新街道、桥面与车站的建筑占地；近处楼层另外逐栋摆放。
    skyline::district(c,{},t,.485f);
    for(auto& obj:c.all)if(obj.name.starts_with("sk09_")){
        auto& list=obj.inst;
        list.erase(std::remove_if(list.begin(),list.end(),[&](const Item&i){
            V p=i.p.xyz;
            if(obj.name=="sk09_base")return false;
            if(obj.name=="sk09_coach"||obj.name=="sk09_cab"||obj.name=="sk09_pantograph"||
               obj.name=="sk09_span"||obj.name=="sk09_truss"||obj.name=="sk09_pier"||
               obj.name=="sk09_under"||obj.name=="sk09_crossing")return true;
            // 原景各屋顶散件按母楼一起撤出近街。新地段的屋顶件由各自建筑安放。
            if(obj.name=="sk09_fan"||obj.name=="sk09_billboard"||obj.name=="sk09_antenna")return true;
            // 带旋转的远楼也要让开中央通り，不能只看近街中心点。
            if(p.z>-33.f&&p.z<7.f)return true;
            if(p.x>103.f&&p.z>-51&&p.z<17)return true;
            if(p.z< -109&&p.x>-29&&p.x<24)return true;
            if(p.z<-57.f&&p.x>-17.5f&&p.x<10.3f)return true;
            return (p.x>-63&&p.x<51&&p.z>-115&&p.z<128)||
                   (p.x>=39&&p.x<245&&p.z>14&&p.z<131)||
                   (p.z>-57&&p.z<17&&p.x>-143&&p.x<133)||
                   (p.z>97&&p.z<142&&p.x>-226&&p.x<264)||
                   (p.z>121&&p.z<218&&p.x>-23&&p.x<16);
        }),list.end());
    }
}
inline void streetwall(Cast& c){
    auto building=[&](float x,float z,float y,float theta,int variant,float w=1.f,float d=1.f){
        int k=variant%6;
        T root=P(x,grade,z)*RY(theta)*S(w,y,d);
        c.show("sk09_mid"+std::to_string(k),root,W*(.862f+.127f*rnd(variant+9)),.548f);
        float top=(4+k)*3.16f;
        c.show("sk09_fan",root*P(-2.202f,top+3.042f,-3.623f));
        if(variant%3)c.show("sk09_antenna",root*P(-4.771f,top+3.035f,-2.926f));
        c.show("city9_chiller",root*P(3.7f,top,-3.66f)*S(.714f));
        if(variant%2==1)c.show("city9_tank",root*P(2.14f,top,2.919f)*S(.682f));
    };
    // 北侧楼列之间留出东西向商店街。高架南侧是旧会馆正面的街道。
    for(int j=0;j<7;j++){
        if(j<5)building(15.61f,9.361f+j*13.26f,j%3?.83f:.953f,-piF*.5f,2+3*j,.93f,.91f);
        if(j<4)building(29.61f,9.46f+j*13.26f,1.11f,0,7+j);
        if(j<2||j==6)building(-43.52f,9.1f+j*13.364f,1.014f,piF*.5f,3+j,.945f,.972f);
        if(j==2||j==3)building(-45.01f,-38.72f-13.46f*j,1.07f,0,1+j);
    }
    for(int sign:{-1,1}){
        for(int j=0;j<6;j++)building(sign*(34.835f+j*13.25f),-33.63f,.93f+(.10f*(j%2)),0,5+j+(sign+1));
        for(int j=0;j<(sign<0?2:5);j++)building(sign*(15.48f+j*13.56f),-51.52f,.776f+.153f*(j%3),0,6+j);
        for(int j=0;j<4;j++)building(sign*15.426f,-64.671f-13.38f*j,1.124f,-sign*piF*.5f,3+j,.952f,.971f);
    }
    for(int j=0;j<4;j++)building(-52.61f,39.49f+j*15.525f,.813f,piF*.5f,3+j,.88f,.395f);
    // 高架延续至西侧下一街段。侧路留出 8 米净宽，两排橱窗近窄远密。
    for(int j=0;j<4;j++){
        building(28.46f,-65.927f-j*13.39f,.9f+.116f*(j%2),piF*.5f,8+j,.963f,.82f);
        building(-28.81f,-65.927f-j*13.39f,.795f+.154f*(j%2),piF*.5f,3+j,.923f,.896f);
    }
    for(int j=0;j<6;j++){
        building(46.626f+j*13.49f,8.86f,.71f+.067f*(j%4),piF,1+j,.936f,.907f);
        if(j>0)building(-45.574f-13.453f*j,-48.873f,.85f+.164f*(j%2),piF,4+j,.957f,.911f);
    }
    // 北口大楼以西的沿街小楼。给远端车道留通向画外的开口。
    for(int j=0;j<6;j++){
        building(-60.41f-13.43f*j,9.78f,.834f+.106f*(j%4),piF,4+j,.947f,.878f);
        if(j<1)building(-58.62f-j*13.71f,-63.46f,1.023f,0,8+j,.994f,.932f);
    }
    // 延伸中央通り两侧商住楼的外墙。街心保留视廊，最远几排落到雾里。
    auto fringe=[&](float x,float z,float w,float h,float d,int code,bool far=false){
        c.show(string(far?"sk09_far":"sk09_fringe")+std::to_string(code%5),
             P(x,grade,z)*S(w,h,d),W*(.727f+.173f*rnd(107+code)),.708f);
    };
    for(int j=0;j<15;j++){
        float x=113.67f+j*14.67f;
        if(j!=4&&j!=11)fringe(x,-34.825f,13.66f,15.2f+rnd(115+j)*17.12f,14.12f,48+j);
        if(j&&j!=4&&j!=11)fringe(x,8.774f,13.23f,16.354f+rnd(439+j)*17.87f,12.2f,41+3*j);
    }
    for(int j=0;j<11;j++){
        float z=-118.506f-j*16.44f;
        for(int k:{-1,1})if(j!=2&&j!=8)fringe(k*15.587f,z,12.5f,13.74f+17.27f*rnd(270+j+9*k),14.611f,3*j+8+k);
    }
    for(int j=0;j<9;j++)for(int i=0;i<4;++i){
        int id=207+j+19*i;
        fringe(350.f+i*28.42f,-152.f+j*31.4f+14.317f*rnd(id),21.808f,
               17.f+32.f*rnd(23+id)+28.f*rnd(1061+id),16.203f,id,true);
    }
    neighborhood::craft::addTowers(c);
}
inline T frontage(){return P(-32.82f,grade+.07f,49.62f)*RY(.5f*piF);}
inline void district(Cast& c,float t,float night){
    V base=Y*grade;
    skylineOnly(c,t);streetwall(c);
    T root=P(base);
    kaikan05k::place(c,frontage());
    west05k::place(c,root);
    electric05k::place(c,root,.46f+.514f*night);
    north05k::place(c,root,night);
    c.show("ak5_road",root);c.show("ak5_lights",root);c.show("ak5_sobu",root);
    for(int k=0;k<3;k++){
        c.show("st09_cycle",root*P(10.3f+1.72f*k,.114f,-23.63f)*RY(-.21f+.24f*k));
        c.show("st09_cycle",root*P(-30.774f,.01f,44.f+k*.95f)*RY(1.93f));
    }
    c.show("st09_delivery",root*P(-23.11f,.006f,-18.85f)*RY(piF*.5f));
    c.show("st09_compact",root*P(13.96f,.006f,-6.56f)*RY(-piF*.5f));
    c.show("st09_compact",root*P(21.586f,.006f,-10.72f)*RY(-piF*.5f));
    c.show("st09_delivery",root*P(-30.7f,.006f,-14.724f)*RY(piF*.5f));
    // 近车按信号停在停止线外，远处的小型厢车沿通行方向移动。
    for(int j=0;j<8;j++){
        float sign=j%2?1.f:-1.f;
        float x=47.18f+j*14.37f+sign*(night>.5f?std::clamp(t-218.8f,-5.f,3.2f):t-65.6f)*(4.1f+1.4f*rnd(j+58));
        float z=-12.57f-sign*(j%4>=2?6.14f:2.05f);
        c.show(j%3?"st09_delivery":"st09_compact",root*P(x,.003f,z)*RY(sign*piF*.5f),W*(.608f+.382f*rnd(66+j)),.44f+.59f*night);
    }
}
inline void sunset(Cast& c,Stage& s,float t,Music m,float beat){
    // 剧情线路在电气街口西行。只把整座城市平移到原电线坐标，不单独拉伸屋顶、地面或灯塔。
    travel::Set streets(c);
    district(c,t,.872f);
    streets.put(P(electric05k::offset));
    broadcast::flyBy(c,s,t,m,beat);
    s.aimShadow=V{-.2f,-4.f,-17.9f};s.span=39.118f;
    s.depth=.0057f;
    s.sky=mix(s.sky,rgb(0x696d91),.28f);s.horizon=mix(s.horizon,rgb(0xf1b785),.17f);
}
inline void fly(Cast& c,Stage& s,float t,Music m,float beat){
    auto v=route(t*60.f);V base=Y*grade;
    district(c,t,0.f);
    T mast=P(base+electric05k::origin+roof::beacon+12.f*Y);
    c.show("city9_broadcast",mast);c.show("city9_ladder",mast);
    c.show("city9_lantern",mast,rgb(0xee4a33)*.54f,.184f);
    s=art::winter(.417f,0);s.other.y=1;
    art::sunOnCity(s,base+v.eye,base+v.look,v.fov,v.bank);
    s.key=rgb(0xfff1da);s.horizon=rgb(0xd7eced);s.fog=rgb(0xa8c9de);s.sky=rgb(0x5daccd);
    s.sun=unit(V{-.443f,.758f,.481f});s.keyPower=3.419f;s.env=1.109f;s.exposed=.979f;
    s.depth=.0031f+.0012f*sm(3918,3950,t*60);s.streak=.021f;s.halo=.293f;s.shafts=.119f;
    s.bloom=.113f;s.aperture=.0013f;s.grain=.703f;s.fringe=.00061f;s.vignette=.179f;
    // 两人冲入前景才转焦，先前的梁底、店招与地面仍按世界距离成像。
    float rack=sm(3960.f,3981.f,t*60.f);
    s.focus=1.f/mix(1.f/len(v.look-v.eye),1.f/1.16f,rack);
    s.aperture=mix(.0013f,.00837f,rack*rack);
    s.span=std::clamp(22.f+v.eye.y*1.11f,34.f,118.f);
    s.aimShadow=mix(v.look+base,v.eye+base,.29f);s.aimShadow.y=grade+3.2f;
}
}
