#pragma once
#include "letterpress.hpp"
#include "audio.hpp"
#include "cels.hpp"
#include "../../source/phone.hpp"

// 手机沿用原有手掌和桌面坐标。原图的上护板与下插槽是独立的折面件。
namespace livecall {
constexpr float width=2.5f,top=2.194f,base=-1.95f,height=top-base,y0=(top+base)*.5f,faceZ=.196f;
namespace shell {
using mobile::plate;
const Paint red{rgb(0xc53829),.329f,.283f,.041f,Shell},deep{rgb(0x8a241a),.351f,.322f,.023f,Shell};
const Paint burn{rgb(0xcc4726),.355f,.414f,.034f,Alloy},verm{rgb(0xf83e31),.283f,.395f,.047f,Alloy};
const Paint black{rgb(0x12161a),.432f,.09f},seal{rgb(0x070709),.772f,.008f},bronze{rgb(0x662716),.353f,.552f,0,Alloy};
const Paint alloy{rgb(0x646164),.281f,.769f,0,Alloy},chrome{rgb(0xd4c6ba),.289f,.832f,0,Alloy};
const Paint anod{rgb(0x242629),.417f,.538f,0,Alloy},grip{rgb(0x302729),.61f,.074f};
const Paint mirror{rgb(0x2d5670),.119f,.667f,.035f,Alloy};
inline float u(float x){return (x-345.f)*(1.25f/228);}
inline float v(float y){return y<=124.f?top+(124.f-y)*.00554f:base+(920.f-y)*.00616f;}
inline void face(Geo& g,int sign,std::initializer_list<V2> xy,float z,float depth,Paint mat){
    vector<V2> verts;
    for(auto const& p:xy)verts.push_back({u(p.x)*sign,v(p.y)});
    if(sign<0)std::reverse(verts.begin(),verts.end());
    g.extrude(verts,P(0,0,z-depth*.5f),depth,mat);
}
inline void screw(Geo& g,T t,float r){
    g.disc(t,r,r*.369f,anod,24,r*.064f);
    g.ring(t*P(0,0,r*.198f),r*.871f,r*.99f,r*.072f,chrome,24);
    for(int j=0;j<2;j++)g.box(t*RZ(j*piF*.5f+.493f)*P(0,0,r*.194f),{r*1.325f,r*.166f,r*.096f},seal);
}
inline void front(Cast& c){
    Geo g;
    // 腰边保留两道压缝。左右镀铬护轨只在极窄的倒角上反光。
    plate(g,P(0,0,-.034f),2.951f,5.561f,.081f,.301f,.042f,grip);
    plate(g,P(0,0,.032f),2.977f,5.558f,.076f,.103f,.015f,anod);
    plate(g,P(0,0,.092f),2.929f,5.53f,.058f,.092f,.018f,black);
    plate(g,P(0,y0,.145f),2.692f,height+.147f,.056f,.052f,.014f,bronze);
    plate(g,P(0,y0,.174f),2.58f,height+.083f,.045f,.032f,.004f,seal);
    for(int side:{-1,1}){
        g.block({side*1.277f,y0,.178f},{.031f,height+.031f,.032f},bronze,.005f);
        g.block({side*1.329f,y0,.153f},{.076f,height+.048f,.073f},anod,.012f);
        g.block({side*1.37f,y0,.154f},{.028f,height+.037f,.062f},chrome,.007f);
        g.block({side*1.428f,y0,.052f},{.094f,height+.111f,.178f},anod,.017f);
        g.block({side*1.479f,y0,.051f},{.023f,height+.123f,.053f},alloy,.008f);
        for(float edge:{top,base})g.block({side*1.424f,edge,.064f},{.111f,.037f,.19f},seal,.007f);
    }
    // 原图 rawphone 左上护罩的两道红色折角与铜色菱面，避开真正屏幕开口。
    plate(g,P(0,2.487f,.107f),2.956f,.593f,.067f,.121f,.026f,deep);
    plate(g,P(0,-2.281f,.101f),2.954f,.672f,.066f,.141f,.028f,deep);
    g.block({0,2.718f,.172f},{1.581f,.133f,.027f},anod,.008f);
    g.block({0,2.682f,.187f},{1.381f,.013f,.012f},chrome,.003f);
    face(g,1,{{233,38},{457,38},{417,123},{273,123}},.19f,.038f,burn);
    for(int s:{-1,1}){
        face(g,s,{{97,34},{108,19},{226,19},{270,123},{102,123}},.195f,.081f,deep);
        face(g,s,{{97,29},{108,19},{226,19},{232,31},{188,122},{97,122}},.224f,.066f,red);
        face(g,s,{{97,29},{108,19},{226,19},{231,26},{109,27},{97,36}},.227f,.029f,verm);
        face(g,s,{{189,122},{228,39},{271,122}},.211f,.044f,seal);
        face(g,s,{{197,122},{230,55},{264,122}},.215f,.028f,burn);
        face(g,s,{{226,19},{233,31},{275,123},{266,123},{225,34}},.217f,.031f,verm);
        g.block({s*1.418f,2.481f,.115f},{.127f,.554f,.171f},deep,.029f);
        g.block({s*1.384f,2.478f,.191f},{.059f,.531f,.043f},red,.014f);
        g.block({s*1.443f,2.475f,.197f},{.024f,.501f,.021f},verm,.006f);
    }
    T speaker=P(0,v(106),.195f);
    plate(g,speaker,.313f,.078f,.037f,.018f,.004f,bronze);
    plate(g,speaker*P(0,0,.009f),.283f,.059f,.028f,.011f,.003f,seal);
    for(int j=-1;j<2;j++)for(int k=-8;k<=8;k++){
        T spot=speaker*P(.0141f*k,.0141f*j,.015f);
        g.ring(spot,.003f,.0051f,.0033f,anod,7);
    }
    T sensor=P(0,v(74),.19f);
    g.disc(sensor,.027f,.013f,seal,27,.002f);
    g.ring(sensor*P(0,0,.008f),.017f,.023f,.006f,bronze,26);
    g.disc(sensor*P(0,0,.01f),.016f,.004f,mirror,24);
    g.bead(sensor.pt({-.005f,.008f,.013f}),.0033f,chrome,10,6);
    // 下沿为内缩的插槽、实体环键和三角形的双扬声器。每侧 5-4-3-2 枚冲孔。
    face(g,1,{{188,921},{501,921},{459,1008},{231,1008}},.191f,.052f,deep);
    for(int s:{-1,1}){
        face(g,s,{{96,921},{190,921},{231,999},{224,1018},{105,1018},{96,1008}},.227f,.074f,red);
        face(g,s,{{96,921},{188,921},{191,925},{97,925}},.229f,.032f,verm);
        face(g,s,{{189,921},{269,921},{225,1003}},.201f,.03f,burn);
        face(g,s,{{267,921},{279,921},{232,1018},{224,1018}},.217f,.042f,seal);
        face(g,s,{{264,921},{272,921},{229,1018},{223,1018}},.229f,.054f,verm);
        for(int j=0;j<4;j++)for(int k=0;k<5-j;k++){
            T hole=P(s*u(206.f+10.116f*(k+j*.5f)),v(943.f+8.47f*j),.204f);
            g.lathe(hole,{{.014f,0},{.019f,.003f},{.018f,.005f},{.014f,.006f}},bronze,13);
            g.disc(hole,.0146f,.004f,seal,13);
        }
        g.block({s*1.408f,-2.268f,.113f},{.143f,.618f,.207f},deep,.029f);
        g.block({s*1.377f,-2.266f,.195f},{.055f,.575f,.051f},red,.012f);
        g.block({s*1.431f,-2.272f,.207f},{.033f,.554f,.029f},verm,.007f);
    }
    T home=P(0,v(951),.194f);
    g.disc(home,.164f,.031f,seal,60,.006f);
    g.ring(home*P(0,0,.017f),.114f,.15f,.024f,anod,64,.004f);
    g.disc(home*P(0,0,.034f),.112f,.027f,burn,60,.012f);
    g.torus(home*P(0,0,.036f),.112f,.005f,bronze,60,7);
    g.ring(home*P(0,0,.031f),.135f,.142f,.005f,alloy,24,.001f,.62f,1.096f);
    face(g,1,{{289,1018},{307,983},{384,983},{403,1018}},.205f,.042f,bronze);
    face(g,1,{{294,1018},{310,987},{380,987},{396,1018}},.207f,.038f,seal);
    g.block({0,-2.546f,.212f},{.341f,.043f,.019f},anod,.007f);
    g.block({0,-2.674f,.116f},{2.721f,.177f,.117f},black,.014f);
    for(int s:{-1,1})g.block({s*.982f,-2.665f,.134f},{.672f,.169f,.128f},deep,.021f);
    c.make("lc01_shell",std::move(g));
}
inline void rear(Cast& c){
    Geo g;
    // 镜圈和下端两处落桌点沿用 room::phoneRig 的 0.01506 弧度仰角。
    T back=RY(piF);
    plate(g,back*P(0,0,.178f),2.878f,5.46f,.102f,.036f,.009f,deep,10);
    plate(g,back*P(0,.071f,.193f),2.737f,4.483f,.066f,.013f,.005f,bronze,8);
    plate(g,back*P(0,.071f,.198f),2.683f,4.439f,.045f,.009f,.004f,red,9);
    for(int side:{-1,1}){
        T f=back*P(side*1.294f,0,.199f);
        g.box(f,{.064f,4.111f,.013f},deep,.004f);
        for(float y:{-2.478f,2.492f})screw(g,back*P(side*1.255f,y,.1951f),.044f);
        plate(g,back*P(.852f*side,-2.581f,.195f),.529f,.126f,.042f,.016f,.006f,grip);
        g.box(back*P(side*1.191f,1.838f,.203f)*RZ(.341f*side),{.087f,.561f,.009f},burn,.003f);
    }
    T camera=back*P(.812f,2.369f,.194f);
    plate(g,camera*P(-.317f,0,.013f),1.172f,.498f,.097f,.048f,.008f,anod,7);
    g.lathe(camera,{{.055f,.021f},{.201f,.021f},{.211f,.032f},{.208f,.061f},{.193f,.079f},{.132f,.079f},{.126f,.05f}},seal,44);
    g.ring(camera*P(0,0,.079f),.154f,.192f,.007f,alloy,48,.001f);
    g.ring(camera*P(0,0,.078f),.13f,.151f,.005f,deep,36);
    g.disc(camera*P(0,0,.056f),.128f,.013f,black,42,.003f);
    for(int i=0;i<3;i++)g.torus(camera*P(0,0,.065f+i*.002f),.06f+.021f*i,.004f,i?anod:mirror,48,8);
    g.ball(camera*P(0,0,.062f)*S(.082f,.082f,.012f),mirror,32,9);
    g.ring(camera*P(0,0,.074f),.046f,.054f,.003f,chrome,15,0,1.74f,.972f);
    plate(g,camera*P(-.499f,0,.039f),.254f,.189f,.042f,.023f,.007f,chrome);
    for(int i=-2;i<=2;i++)g.box(camera*P(-.499f+.042f*i,0,.052f),{.017f,.127f,.007f},alloy,.002f);
    for(int j=0;j<3;j++){
        T f=back*P(-.719f,2.322f+.065f*j,.199f);
        plate(g,f,.679f,.043f,.021f,.023f,.008f,bronze);
        plate(g,f*P(0,0,.009f),.601f,.027f,.012f,.011f,.004f,seal);
        for(int i=-7;i<=7;i++)g.box(f*P(.036f*i,0,.017f),{.009f,.021f,.003f},alloy);
    }
    c.make("lc01_rear",std::move(g));
}
inline void edge(Cast& c){
    Geo g;
    T side=P(-1.484f,1.513f,0)*RY(-piF*.5f);
    plate(g,side,.181f,.601f,.041f,.038f,.008f,grip);
    for(int i:{-1,1}){
        T f=side*P(0,i*.171f,.032f);
        plate(g,f,.131f,.23f,.029f,.041f,.009f,alloy);
        g.box(f*P(0,0,.021f),{.015f,.072f,.007f},seal);
        if(i>0)g.box(f*P(0,0,.021f),{.075f,.015f,.007f},seal);
    }
    plate(g,P(1.495f,1.488f,.004f)*RY(.5f*piF),.132f,.585f,.033f,.063f,.011f,anod);
    for(float x:{-.934f,1.083f}){
        T f=P(x,2.777f,-.029f)*RX(-.5f*piF);
        g.disc(f,.107f,.025f,chrome,32,.004f);
        g.disc(f*P(0,0,.012f),.081f,.014f,seal,32);
        g.ring(f*P(0,0,.018f),.062f,.077f,.007f,bronze,27,.002f);
    }
    T port=P(0,-2.783f,.008f)*RX(.5f*piF);
    plate(g,port,.556f,.217f,.042f,.035f,.008f,alloy);
    plate(g,port*P(0,0,.019f),.469f,.149f,.029f,.013f,.004f,seal);
    plate(g,port*P(0,.016f,.028f),.356f,.059f,.011f,.008f,.002f,anod);
    for(int i=-2;i<3;i++)g.box(port*P(i*.062f,.015f,.032f),{.028f,.042f,.007f},gold);
    for(int s:{-1,1}){
        screw(g,port*P(s*.981f,0,0),.053f);
        for(int i=-2;i<3;i++)g.disc(port*P(s*.58f+i*.078f,0,.008f),.021f,.013f,seal,12);
    }
    // 右下角天线座向右倾斜，锁环和绝缘头沿实体轴分开加工。
    T stem=P(1.338f,-2.445f,.016f)*::face(V{.654f,-.787f,.117f},Z);
    g.lathe(stem,{{.085f,-.085f},{.149f,-.065f},{.155f,.059f},{.123f,.099f},{.115f,.204f},{.146f,.228f},{.146f,.251f},{.121f,.276f}},red,43);
    g.ring(stem*P(0,0,.27f),.026f,.146f,.038f,alloy,48,.005f);
    g.disc(stem*P(0,0,.31f),.128f,.071f,anod,36,.009f);
    for(int i=0;i<34;i++)g.box(stem*RZ(i*tau/34)*P(.129f,0,.314f),{.011f,.012f,.073f},black,.002f);
    g.disc(stem*P(0,0,.358f),.078f,.041f,seal,25,.007f);
    g.disc(stem*P(0,0,.388f),.042f,.053f,alloy,20,.009f);
    c.make("lc01_keys",std::move(g));
}
inline void screen(Cast& c){
    Geo g;
    plate(g,P(0,y0,.187f),width+.009f,height+.009f,.032f,.018f,.004f,Paint{rgb(0x111a24),.21f,.357f,.137f,Shell});
    c.make("lc01_lcd",std::move(g));
}
} // shell
inline void build(Cast& c){
    shell::front(c);shell::rear(c);shell::edge(c);shell::screen(c);
}
inline void body(Cast& c,T hand){
    c.show("lc01_shell",hand);c.show("lc01_rear",hand);c.show("lc01_keys",hand);
}
// 原图中的连续差分每格 246 px。末列到原图右边界只剩 243 px，
// 显示时保持左边缘与格距不动，避免裁掉的透明边缘被重新拉长。
inline int logoFrame(float t){
    if(t<9.685f||t>=10.549f)return -1;
    if(t<10.195f)return std::max(0,std::min(30,int((t-9.685f)*31/.510f)));
    return 31+std::min(6,int((t-10.195f)*7/.354f));
}
inline void start(Cast& c,T hand,float t){
    int i=logoFrame(t);
    if(i>=0){
        int a=1353+246*(i%7),b=246*(i/7),w=std::min(246,3072-a);
        float size=2.442f;
        float x=.5f*size*(w/246.f-1);
        cel::ink(c,hand*P(x,.293f,.204f),size*w/246.f,size,"rawphone",
                 a/3072.f,b/1536.f,(a+w)/3072.f,(b+246)/1536.f,.977f);
    }else if(t>=10.549f){
        cel::put(c,hand*P(0,.296f,.204f),1.936f,1.3424f,"Amadeus_原标记",1.009f);
    }
    if(t>=9.926f&&t<11.348f){
        int y=t<10.775f?86:14;
        cel::ink(c,hand*P(0,-.971f,.208f),1.169f,.29225f,"Amadeus_连接状态",220/455.f,y/324.f,
                440/455.f,(y+55)/324.f,1.012f,0,sm(9.926f,10.166f,t));
    }
}
// 接通后只听。抱臂时转身，随后闭眼一次，三张均为闭口原图。
inline string pose(float t){
    if(t<11.988f)return "CRS_JSD_03_0";
    if(t>=12.208f&&t<12.425f)return "CRS_JSE_07_0";
    return "CRS_JSE_06_0";
}
inline void answer(Cast& c,T hand,float t,Music /*m*/){
    string frame=pose(t);
    auto& image=cel::stock(frame);
    float lean=sm(11.361f,11.825f,t)-sm(11.825f,12.061f,t);
    float close=sm(12.338f,13.123f,t);
    float w=std::min(image.width-1.f,t<11.988f?433.f-24.72f*lean:389.f-54.661f*close);
    float x=t<11.988f?240.f-.5f*w:2.77f*close;
    x=std::min(x,image.width-w);
    float y=(t<11.988f?3.27f*lean:6.4f*sm(12.346f,12.562f,t)*(1-sm(12.702f,12.971f,t)));
    float h=w*height/width;
    // 保持源图长宽比，镜头靠近时只改变视频通话的实像取窗，不拉伸脸部。
    cel::ink(c,hand*P(0,y0,.209f),width,height,frame,x/image.width,y/image.height,
             (x+w)/image.width,(y+h)/image.height,.863f);
}
inline void ring(Cast& c,Stage& s,T hand,float t,Music m){
    body(c,hand);
    c.show("lc01_lcd",hand);
    if(t<9.626f)return;
    float power=sm(9.626f,9.783f,t);
    cel::ink(c,hand*P(0,y0,.199f),width,height,"rawphone",897/3072.f,0,1353/3072.f,759/1536.f,.963f,0,power);
    if(t<11.351f)start(c,hand,t);
    else answer(c,hand,t,m);
}
} // livecall
