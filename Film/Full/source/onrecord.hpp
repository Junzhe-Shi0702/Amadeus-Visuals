#pragma once
#include "recorder.hpp"
#include "cels.hpp"

// 现场返看。仍用上一版摄录机、台式电平表和同一百叶窗。
// 一个单位是十厘米，桌面 y=0。只使用用户交付的 SG0_EV082A 原始附件。
namespace onrecord {
constexpr float w=4.096f,h=w*9.f/16;
inline T panel(){return P(-4.056f,2.842f,-1.164f)*RY(.179f)*RX(-.061f);}
inline T input(){return panel()*P(2.268f,-.487f,-.214f)*RY(piF*.5f);}
inline T output(){return recorder::camera()*P(-.481f,-.059f,-.161f)*RY(-piF*.5f)*P(-.464f,-.173f,.108f);}
namespace rig {
using namespace recorder;
inline void wire(Geo& g,std::initializer_list<V> data,float r,Paint m){
    vector<V> pts(data);
    auto fn=[&](float s){
        float x=s*(pts.size()-1);
        int j=std::min(int(pts.size())-2,int(x));float u=x-j;
        V p=pts[j],q=pts[j+1],a=pts[j?j-1:0],b=pts[std::min(j+2,int(pts.size())-1)];
        return mix(p,q,sm(u))+.5f*u*(1-u)*((q-a)*(1-u)-(b-p)*u);
    };
    g.curve(fn,r,m,12*(pts.size()-1),8);
}
inline void switcher(Cast& c){
    Geo g;
    // 护框与遮光斗前缘错开，橡胶挡边始终在有效像素之外。
    g.block({0,-.086f,-.258f},{4.466f,2.786f,.362f},black,.073f);
    g.block({0,-.076f,-.181f},{4.479f,2.771f,.151f},nickel,.047f);
    g.block({0,-.071f,-.114f},{4.442f,2.751f,.173f},charcoal,.037f);
    g.block({0,0,-.044f},{4.193f,2.404f,.073f},black,.022f);
    g.block({0,0,-.013f},{4.116f,2.324f,.014f},leather,.004f);
    for(float s:{-1.f,1.f}){
        g.box(P(s*2.127f,0,.003f)*RY(-s*.128f),{.157f,2.423f,.065f},black,.016f);
        g.block({s*2.214f,-.059f,.009f},{.043f,2.656f,.027f},cast,.007f);
        g.box(P(0,s*1.195f,.003f)*RX(s*.117f),{4.094f,.087f,.071f},black,.011f);
        g.block({0,s*1.154f,.014f},{4.094f,.009f,.021f},nickel);
        g.block({s*2.053f,0,.016f},{.009f,h,.022f},nickel);
        // 遮光斗两翼有折回的挡片与通风孔，里侧为吸光绒布。
        g.extrude({{1.249f,-.018f},{1.251f,.423f},{.961f,.433f},{-.552f,.186f},{-.767f,.084f},{-.806f,-.021f}},
                  P(s*2.162f,0,.021f)*RY(piF*.5f)*RZ(piF*.5f),.039f,black);
        g.line({s*2.17f,1.271f,.455f},{s*2.17f,-.561f,.207f},.025f,.031f,cast);
        for(float y:{1.263f,-1.359f})
            screw(g,P(s*2.103f,y,.002f),.028f);
        for(int i=0;i<13;i++){
            T slit=P(s*2.238f,.317f+.064f*i,-.282f)*RY(s*piF*.5f);
            g.box(slit,{.158f,.023f,.021f},leather);
            g.box(slit*P(0,-.015f,.014f),{.149f,.008f,.011f},nickel);
        }
        T mount=P(s*2.244f,-.858f,-.195f)*RY(s*piF*.5f);
        g.disc(mount,.108f,.087f,black,26,.012f);
        g.disc(mount*P(0,0,.047f),.081f,.034f,alu,24,.007f);
        screw(g,mount*P(0,0,.067f),.037f);
        g.block({s*1.949f,-1.479f,-.214f},{.37f,.065f,.258f},leather,.016f);
    }
    g.box(P(0,1.247f,.219f)*RX(-.017f),{4.357f,.05f,.491f},black,.012f);
    g.block({0,1.249f,.456f},{4.383f,.088f,.052f},charcoal,.015f);
    g.block({0,1.267f,.482f},{4.241f,.007f,.008f},nickel);
    // 上沿的提手，收在朝后的两个铰链上。
    for(float x:{-1.148f,1.148f}){
        g.disc(P(x,1.333f,-.266f)*RY(piF*.5f),.106f,.146f,charcoal,24,.011f);
        g.rod({x,1.341f,-.271f},{x,1.628f,-.362f},.036f,nickel,10);
    }
    g.rod({-1.148f,1.628f,-.362f},{1.148f,1.628f,-.362f},.043f,alu,12);
    g.disc(P(0,1.628f,-.362f)*RY(piF*.5f),.082f,1.731f,leather,28,.018f);
    for(int i=-8;i<=8;i++)g.ring(P(.093f*i,1.628f,-.362f)*RY(piF*.5f),.078f,.086f,.012f,black,16);
    g.block({0,-1.344f,-.016f},{4.264f,.214f,.081f},cast,.015f);
    g.block({.014f,-1.336f,.027f},{4.097f,.171f,.033f},charcoal,.007f);
    for(int j=0;j<14;j++)g.block({-1.994f+.039f*j,-1.346f,.047f},{.012f,.104f,.008f},black);
    for(int j=0;j<6;j++){
        T f=P(-1.29f+j*.196f,-1.344f,.051f);
        g.box(f,{.175f,.093f,.023f},black,.01f);
        g.box(f*P(0,0,.014f),{.139f,.074f,.029f},j==2?oxide:cast,.009f);
        g.box(f*P(0,.007f,.029f),{.057f,.009f,.004f},cream);
        if(j==3)g.box(f*P(0,.007f,.029f),{.009f,.044f,.005f},cream);
    }
    g.block({.476f,-1.337f,.044f},{1.099f,.152f,.031f},leather,.006f);
    for(int i=0;i<2;i++)for(int j=0;j<16;j++)
        g.block({.016f+j*.06f,-1.367f+.056f*i,.06f},{.043f,.037f,.009f},black);
    for(int i=0;i<3;i++){
        T f=P(1.231f+.224f*i,-1.336f,.067f);
        g.disc(f,.09f,.078f,black,24,.004f);
        for(int k=0;k<18;k++)g.box(f*RZ(k*tau/18)*P(0,.082f,.031f),{.014f,.019f,.061f},nickel);
        g.disc(f*P(0,0,.061f),.079f,.037f,cast,32,.008f);
        g.box(f*P(0,0,.081f)*RZ(.784f*i-.663f)*P(0,.041f,0),{.009f,.053f,.006f},cream);
    }
    g.disc(P(1.928f,-1.336f,.059f),.055f,.041f,leather,24,.009f);
    g.block({0,1.292f,.486f},{.472f,.096f,.052f},black,.012f);
    g.block({0,1.297f,.514f},{.415f,.061f,.02f},oxide,.008f);
    // 背面独立电池槽、压簧、散热盖与排孔。
    g.block({0,.049f,-.473f},{3.847f,2.303f,.209f},charcoal,.072f);
    for(int i=-14;i<=14;i++){
        g.block({i*.105f,.862f,-.589f},{.067f,.428f,.029f},black);
        g.block({i*.105f,-.938f,-.589f},{.067f,.326f,.028f},black);
    }
    g.block({-.961f,-.117f,-.599f},{1.144f,1.072f,.061f},nickel,.012f);
    g.block({-.961f,-.079f,-.747f},{1.012f,.987f,.301f},black,.075f);
    for(int i=-4;i<=4;i++)g.block({-.963f+i*.109f,-.066f,-.894f},{.031f,.701f,.031f},charcoal,.005f);
    g.block({1.241f,-.21f,-.587f},{1.183f,.81f,.031f},black);
    for(int i=0;i<6;i++)g.block({1.236f,-.441f+.093f*i,-.606f},{.894f-rnd(i)*.381f,.032f,.016f},alu);
    model::rub(g,P(1.529f,-1.438f,.023f),.84f,.019f,.061f,29,141);
    model::rub(g,P(-.956f,1.254f,.484f),1.146f,.021f,.121f,26,645);
    c.make("or34_monitor",std::move(g));
}
inline void mounting(Cast& c){
    Geo g;
    // 后桌缘 C 夹。下爪螺杆顶在原有木桌底面，伸臂从磁带堆后方绕过。
    const float anchor=-4.144f;
    g.block({anchor,.048f,-3.458f},{.808f,.094f,.978f},charcoal,.033f);
    g.block({anchor,-.313f,-3.901f},{.792f,.798f,.122f},nickel,.023f);
    g.block({anchor,-.647f,-3.601f},{.766f,.112f,.608f},charcoal,.023f);
    for(int i:{-1,1}){
        float x=anchor+.227f*i;
        g.disc(up(V{x,-.672f,-3.463f}),.049f,.379f,alu,12);
        g.disc(up(V{x,-.508f,-3.463f}),.096f,.065f,black,20,.011f);
        g.disc(up(V{x,-.841f,-3.463f}),.113f,.131f,leather,12,.012f);
        for(int j=0;j<9;j++)g.torus(up(V{x,-.652f+.016f*j,-3.463f}),.05f,.0046f,cast,12,6);
    }
    T seat=up(V{anchor,.093f,-3.37f});
    g.disc(seat,.241f,.139f,cast,24,.017f);
    for(int j=0;j<4;j++)screw(g,seat*RZ(j*.5f*piF)*P(.179f,0,.074f),.029f);
    g.disc(seat*P(0,0,.953f),.112f,1.942f,black,24,.027f);
    for(int j:{0,1,2})g.disc(seat*P(0,0,1.681f+.106f*j),.149f,.082f,j==1?alu:charcoal,28,.009f);
    V a={anchor,1.959f,-3.37f},b={-3.756f,2.665f,-2.57f},d=panel().pt({0,0,-.648f});
    for(int i:{-1,1}){
        g.line(a+.106f*i*X,b+.106f*i*X,.133f,.173f,cast);
        g.line(b+.098f*i*X,d+.098f*i*X,.138f,.153f,charcoal);
    }
    for(V p:{a,b,d}){
        g.disc(P(p)*RY(.5f*piF),.164f,.403f,black,28,.019f);
        for(int i:{-1,1})screw(g,P(p+i*.205f*X)*RY(i*.5f*piF),.087f);
    }
    g.box(panel()*P(0,0,-.631f),{.646f,.773f,.09f},cast,.027f);
    for(float u:{-.239f,.239f})for(float v:{-.293f,.293f})screw(g,panel()*P(u,v,-.683f)*RY(piF),.041f);
    g.box(input()*P(0,0,-.049f),{.374f,.846f,.105f},charcoal,.021f);
    for(int j=-1;j<=1;j++){
        T q=input()*P(0,.23f*j,0);
        g.disc(q,.095f,.078f,nickel,12,.009f);
        g.disc(q*P(0,0,.059f),.071f,.07f,j==0?black:brasswork,19,.005f);
        g.disc(q*P(0,0,.096f),.046f,.019f,leather,19);
        g.disc(q*P(0,0,.107f),.016f,.008f,brasswork,18);
        for(float i:{-1.f,1.f})g.box(q*P(i*.071f,0,.054f),{.031f,.027f,.032f},alu);
    }
    // 监看返送线接到已有机身的第一个 AV 孔。接头有锁环、线尾保护套和凹槽。
    for(auto q:{input(),output()}){
        g.lathe(q,{{.043f,.015f},{.098f,.015f},{.101f,.047f},{.084f,.098f},{.088f,.171f},{.061f,.189f},{.049f,.341f}},black,24);
        g.ring(q*P(0,0,.093f),.062f,.102f,.076f,nickel,22,.006f);
        for(int k=0;k<16;k++)g.box(q*RZ(k*tau/16)*P(.102f,0,.093f),{.009f,.014f,.073f},alu);
        for(int j=0;j<4;j++)g.torus(q*P(0,0,.219f+.031f*j),.054f-.002f*j,.007f,cast,16,6);
    }
    V left=input().pt({0,0,.322f}),right=output().pt({0,0,.322f});
    wire(g,{left,left+input().z*.132f,V{-1.247f,2.118f,-1.384f},V{-1.245f,1.958f,-1.217f},
            V{-1.149f,2.068f,-1.023f},right+output().z*.133f,right},.026f,black);
    // 备用电池由两片箍带固定在桌板下，直流线从支臂处绕过 C 夹。
    T bank=P(-5.071f,-.714f,-3.289f)*RY(piF);
    g.box(bank,{.956f,.416f,.797f},charcoal,.034f);
    g.box(bank*P(0,.019f,.396f),{.898f,.331f,.043f},leather,.018f);
    for(float x:{-.317f,.317f}){
        for(float z:{-.431f,.431f})g.box(bank*P(x,.001f,z),{.094f,.475f,.021f},nickel,.005f);
        g.box(bank*P(x,-.226f,0),{.094f,.031f,.862f},nickel,.005f);
    }
    for(int i=0;i<5;i++)g.box(bank*P(-.231f+.038f*i,0,.421f),{.018f,.139f,.011f},black);
    T socket=bank*P(.034f,.009f,.43f);
    g.disc(socket,.085f,.056f,nickel,16,.004f);
    g.disc(socket*P(0,0,.079f),.061f,.191f,black,18,.008f);
    for(int i=0;i<3;i++)g.torus(socket*P(0,0,.076f+i*.035f),.063f,.007f,cast,16,6);
    T plug=panel()*P(-.602f,-.361f,-.895f)*RY(piF);
    g.disc(plug,.074f,.038f,nickel,16,.004f);
    g.disc(plug*P(0,0,.073f),.058f,.119f,black,20,.006f);
    g.torus(plug*P(0,0,.094f),.053f,.008f,cast,18,6);
    wire(g,{plug.pt({0,0,.117f}),plug.pt({0,0,.199f}),V{-4.858f,2.185f,-2.471f},V{-4.549f,1.729f,-2.876f},
            a+V{-.116f,-.695f,.062f},V{anchor-.146f,.427f,-3.353f},V{anchor-.283f,.19f,-3.593f},
            V{anchor-.528f,.062f,-3.965f},V{-4.812f,-.481f,-4.104f},V{-4.978f,-.728f,-4.091f},
            socket.pt({0,0,.273f}),socket.pt({0,0,.143f})},.024f,leather);
    g.disc(seat*P(0,0,.974f),.151f,.071f,teal,22,.014f);
    c.make("or34_support",std::move(g));
}
}
inline void build(Cast& c){
    rig::switcher(c);rig::mounting(c);
    Geo light;light.block(O,{1,1,1},lit(W,1.621f));c.make("or34_light",std::move(light));
}
inline void monitor(Cast& c,float t){
    T f=panel();
    c.show("or34_monitor",f);c.show("or34_support");
    cel::put(c,f*P(0,0,.002f),w,h,"SG0_EV082A",1.021f);
    float fire=recorder::on(t);
    auto reading=recorder::meter(t);
    V mint=rgb(0x5bdeb1);
    c.show("or34_light",f*P(0,1.297f,.528f)*S(.381f,.042f,.006f),recorder::redlight*(.037f+.957f*fire),2.12f*fire);
    c.show("or34_light",f*P(1.928f,-1.336f,.082f)*S(.067f,.041f,.007f),mint,.882f);
    for(int row=0;row<2;row++)for(int i=0;i<16;i++){
        float v=row?reading.peak:reading.level;
        float a=sm(-20.7f+i*1.569f,-19.569f+i*1.569f,recorder::db(v));
        V color=i<11?mint:i<14?recorder::honey:recorder::redlight;
        c.show("or34_light",f*P(.016f+i*.06f,-1.367f+row*.056f,.067f)*S(.041f,.034f,.007f),color*(.037f+.953f*a),a*.762f);
    }
    recorder::legend(c,f*P(-1.217f,-1.235f,.051f),U"LINE",.173f,.049f,letter::Milk,.721f);
    recorder::legend(c,f*P(1.463f,-1.223f,.052f),U"R   G   B",.56f,.05f,letter::Milk,.659f);
}
// 前半段从监看信号移到录影机，摄影机沿接线方向横移。随后接回已有录制键的两次行程。
inline recorder::Shot begin(float t){
    using Key=recorder::Shot;
    T p=panel();
    auto local=[&](float time,V eye,V aim,float fov,float roll,float blur){
        return Key{time,p.pt(eye),p.pt(aim),fov,roll,blur};
    };
    const Key keys[]={
        local(189.45f,V{-.902f,.25f,2.325f},V{-.883f,.27f,.005f},38.451f,-4.155f,.0024f),
        local(189.795f,V{-.712f,.24f,2.653f},V{-.747f,.251f,.004f},38.398f,-3.76f,.0029f),
        local(190.277f,V{-.221f,.149f,3.541f},V{-.156f,.072f,.005f},38.34f,-2.143f,.0032f),
        local(190.823f,V{-.048f,.11f,3.855f},V{-.009f,.019f,.003f},38.327f,-.929f,.0037f),
        local(191.295f,V{.191f,.127f,4.204f},V{.018f,-.005f,.003f},38.742f,-.33f,.0042f),
        local(191.635f,V{.708f,.309f,4.906f},V{.309f,-.046f,0},39.699f,.671f,.0062f),
        {192.106f,{-1.292f,3.385f,4.756f},{-1.261f,2.541f,-.518f},40.397f,2.883f,.0091f},
        {192.571f,{-.214f,3.626f,5.18f},{-.142f,2.524f,.268f},35.771f,2.187f,.0112f},
        {192.883f,{.389f,3.774f,4.897f},{.24f,2.117f,.81f},36.518f,1.833f,.0115f},
        {193.309f,{1.082f,3.403f,4.011f},{1.099f,1.062f,1.558f},36.559f,3.578f,.0113f},
        recorder::shot(193.674f),
        recorder::shot(194.124f),
        recorder::shot(194.382f)
    };
    int i=0,n=std::size(keys);while(i<n-2&&keys[i+1].t<t)i++;
    auto& a=keys[std::max(0,i-1)];auto& b=keys[i];auto& d=keys[i+1];auto& e=keys[std::min(i+2,n-1)];
    float u=ramp(b.t,d.t,t),dt=d.t-b.t;
    auto cubic=[&](auto field){
        auto v=(d.*field-a.*field)*(dt/(d.t-a.t)),z=(e.*field-b.*field)*(dt/(e.t-b.t));
        return mix(b.*field,d.*field,sm(u))+u*(1-u)*((1-u)*v-u*z);
    };
    return {t,cubic(&Key::eye),cubic(&Key::look),cubic(&Key::fov),cubic(&Key::roll),cubic(&Key::blur)};
}
inline void parallax(Cast& c,const Stage& s){
    // 机位改变时，镜上的百叶窗亮边跟随视差移动。
    T f=recorder::camera();
    V view=unit(s.eye-f.pt({0,0,1.226f}));
    float x=dot(f.x,view),y=dot(f.y,view);
    auto& glint=c.all.at(c.names.at("v34_virtualLight")).inst.back();
    glint.p.xyz=f.pt({-.043f*x,-.027f*y,0});
}
inline void play(Cast& c,Stage& s,float t,Music m){
    recorder::play(c,s,t,m);
    if(t>=199.9f)return;
    monitor(c,t);
    // 按键回升后镜头跟着指针，斜退约七厘米，保留三脚架上下两端作为视线参照。
    if(t>196.969f&&t<197.949f){
        float u=sm(196.969f,197.47f,t)*(1-sm(197.47f,197.949f,t));
        V delta={-.224f*u,.089f*u,.706f*u};
        V aim=s.look+V{-.123f*u,.028f*u,-.015f*u};
        float focus=s.focus+len(aim-s.eye-delta)-len(s.look-s.eye);
        s.cam(s.eye+delta,aim,s.fov+4.109f*u,s.bank/deg,s.aperture-.006f*u,focus);
        parallax(c,s);
    }
    if(t>=194.124f)return;
    auto q=begin(t);
    float original=sm(193.479f,194.124f,t);
    V eye=mix(q.eye,s.eye,original),aim=mix(q.look,s.look,original),dir=unit(aim-eye);
    float focusOnScreen=dot(dir,panel().p-eye);
    float focusOnGlass=dot(dir,recorder::camera().pt({-.048f,0,1.229f})-eye);
    float focus=mix(focusOnScreen,focusOnGlass,sm(191.712f,192.447f,t));
    focus=mix(focus,len(aim-eye),sm(192.685f,193.342f,t));
    s.cam(eye,aim,mix(q.fov,s.fov,original),mix(q.roll,s.bank/deg,original),mix(q.blur,s.aperture,original),mix(focus,s.focus,original));
    float depart=sm(191.354f,192.859f,t);
    s.point(1,mix(panel().pt({.473f,.459f,.585f}),s.lamp[1],depart),mix(rgb(0xcef4d4)*2.661f,s.radiance[1],depart),mix(1.98f,s.lr[1],depart));
    s.aimShadow=mix(panel().p,s.aimShadow,depart);
    s.exposed=mix(.951f,s.exposed,depart);s.bloom=mix(.061f,s.bloom,depart);
    s.vignette=mix(.253f,s.vignette,depart);s.grain=mix(.689f,s.grain,depart);
    parallax(c,s);
}
} // onrecord
