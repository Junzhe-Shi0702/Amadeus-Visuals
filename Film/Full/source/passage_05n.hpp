#pragma once
#include "vault_05n.hpp"
#include "return_05m.hpp"

// 会谈室使用真实桌面坐标，1 单位为 10 cm。把数字内景缩到摄像头后方，取代遮住视线的后壳。
// 光阑内半径 2.043 × .04985，等于 05m 机头中央的 0.102。保持一个世界、一个透视投影和一张深度缓冲。
namespace passage05n {
constexpr float pupil=.102f/2.043f;
inline T exit(){
    V origin=voices::camera().pt({0,0,.168f});
    T pose=face(origin-V{-.071f,2.533f,5.543f},Y);
    pose.p=origin;return pose;
}
inline T rig(){return exit()*S(pupil)*P(0,0,-vault05n::gateZ);}
inline void play(Cast& c,Stage& s,float t,Music m,bool last){
    if(last){vault05n::play(c,s,t,m,true);return;}
    float f=60.f*t;
    travel::Set tunnel(c);
    vault05n::play(c,s,t,m,false);
    tunnel.pose(s,rig());
    // 将反打里的桌椅、同两张原画及白墙放到出瞳另一侧。机内视角剖开外壳，留下环形镜座。
    Stage room;return05m::room(c,room,t,m);
    for(const char* name:{"vc40_optics","~vc40_front"})c.all.at(c.names.at(name)).inst.clear();
    // 镜筒内曝光跟随视距，出瞳一侧的光线逐渐成为室内的三盏灯。轨迹始终沿镜头法线向前。
    Stage bore=s;
    V direction=unit(bore.look-bore.eye),departure=unit(room.look-room.eye);
    float p=sm(5778,5799,f),aim=sm(5743,5799,f);
    float illumination=ramp(5680,5785,f);
    s=travel::track(bore,room,illumination,O,0);
    s.eye=mix(bore.eye,room.eye,p);
    s.look=s.eye+unit(mix(direction,departure,aim))*mix(len(bore.eye-bore.look),len(room.eye-room.look),p);
    s.up=unit(mix(bore.up,room.up,aim));
    s.fov=mix(bore.fov,room.fov,sm(5730,5786,f));
    s.bank=mix(bore.bank,room.bank,aim);
    s.aperture=room.aperture*p;
    s.focus=len(s.look-s.eye);
    s.depth=mix(.149f,room.depth,sm(5693,5773,f));
    s.ages=f<5799?Q{0,0,1.f-sm(5776,5799,f),5326}:room.ages;
    if(f>=5799)s=room;
}
}
