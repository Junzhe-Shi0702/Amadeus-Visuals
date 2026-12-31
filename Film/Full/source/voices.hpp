#pragma once
#include "letterpress.hpp"
#include "cels.hpp"
#include "audio.hpp"
#include "travel.hpp"

// 40　桌面高为零，朝来访者的一侧是 +Z。一单位 10 cm。
// 画面由同一间白墙会谈室里的同一块面板给出，所有文字和波形都在玻璃下。
namespace voices {
constexpr float first=86.144f,again=90.951f,record=96.441f,last=98.820f;
constexpr float width=5.296f,height=2.979f;
struct View {T frame;float width,height;};
inline T display(){return P(0,2.687f,-1.146f)*RX(-.078f);}
inline View screen(){return {display()*P(0,0,.010f),width,height};}
inline View portrait(){return {display()*P(1.314f,.172f,.017f),1.878f,2.358f};}
inline T camera(){return display()*P(.147f,1.979f,.058f)*RX(.124f);}
inline T lens(){return camera()*P(0,0,.184f);}
inline T upward(V p){return P(p)*RX(-.5f*piF);}
inline T idcard(){return P(-2.49f,.197f,3.548f)*RY(-.213f)*RX(-1.435f);}
inline T receiver(){return P(-3.193f,0,1.633f)*RY(.516f);}
inline T board(){return P(.162f,0,1.971f)*RY(-.065f)*RX(.067f);}
inline T mug(){return P(3.078f,.016f,.286f)*RY(-.17f);}
inline V aqua(){return rgb(0x86daed);}
inline V rust(){return rgb(0xed814f);}
inline float pulse(float x,float a,float w){return expf(-sq((x-a)/w));}
inline void type(Cast& c,T t,const char32_t* str,int style,float w,float h,float power=1.f,float reveal=1.f){
    letter::put(c,t*S(w),str,style,h/w,reveal,power);
}
// 从母带的 8 ms 窗口取强弱和短时变化。用绝对秒寻址，快切、分片渲染也得到同一条曲线。
namespace envelope {
constexpr float at=84.f;
struct Point {float dry,held,front;};
inline std::array<Point,962> power{};
inline void read(){
    using Row=std::array<float,49>;
    std::ifstream file("score/handset-full.bin",std::ios::binary);
    file.seekg((int)(at*60)*sizeof(Row));
    float held=0,previous=0;
    for(Point& pt:power){
        Row e;if(!file.read((char*)e.data(),sizeof(Row)))throw std::runtime_error("第40镜缺少声轨包络");
        float sum=0;
        for(int j=43;j<49;j++)sum+=sq(e[j]);
        float dry=sat((sqrtf(sum/6.f)-.072f)*3.79f);
        held=mix(held,dry,dry>held?.385f:.125f);
        pt={dry,held,std::min(1.f,5.1f*std::abs(dry-previous))};
        previous=dry;
    }
}
inline Point get(float t){
    float u=std::clamp((t-at)*60,0.f,float(power.size()-1)-.001f);
    int i=int(u);const auto& a=power[i];const auto& b=power[i+1];u-=i;
    return {mix(a.dry,b.dry,u),mix(a.held,b.held,u),mix(a.front,b.front,u)};
}
}
namespace model {
const Paint abs{rgb(0x1b2227),.483f,.084f},seam{rgb(0x0e1318),.713f,.013f};
const Paint edge{rgb(0x373f43),.396f,.225f,0,Alloy},al{rgb(0x989b95),.363f,.753f,0,Alloy};
const Paint shell{rgb(0x879492),.485f,.193f,0,Shell},dark{rgb(0x27353a),.322f,.537f,0,Alloy};
const Paint cord{rgb(0x13151a),.628f,.05f},oxide{rgb(0x8f3324),.47f,.173f};
const Paint ceramic{rgb(0xe1dbca),.384f,.088f,0,Porcelain},paper{rgb(0xe5ddc6),.747f,.013f};
const Paint forest{rgb(0x176061),.43f,.158f},ink{rgb(0x363333),.72f,.026f};
const Paint wood{rgb(0x77503c),.541f,.083f,0,Rock},leather{rgb(0x39413b),.592f,.05f,0,Rock};
const Paint plum{rgb(0x83242b),.544f,.06f,0,Fabric},linen{rgb(0x889690),.738f,.04f,0,Fabric};
inline void screw(Geo& g,T t,float r=.016f){
    g.disc(t,r,r*.33f,al,16,r*.119f);
    for(int j=0;j<2;j++)g.box(t*RZ(.684f+j*piF*.5f)*P(0,0,r*.17f),{r*1.18f,r*.193f,r*.084f},seam);
}
inline void cable(Geo& g,std::initializer_list<V> in,float r=.022f,Paint mat=cord){
    vector<V> p(in),path;
    for(int i=0,n=p.size();i<n-1;i++){
        V a=p[i],b=p[i+1],v=.5f*(b-p[std::max(0,i-1)]),w=.5f*(p[std::min(n-1,i+2)]-a);
        for(int j=0;j<10;j++){
            float f=j*.1f;
            path.push_back(mix(a,b,sm(f))+f*(1-f)*((1-f)*v-f*w));
        }
    }
    path.push_back(p.back());g.wire(path,r,mat,10);
}
inline void housing(Cast& c){
    Geo g;T a=display();
    // 24 英寸磨砂边框。分开压条与塑壳，四边开口留出完整的可用面。
    g.box(a*P(0,-.039f,-.277f),{5.623f,3.392f,.416f},abs,.082f);
    g.box(a*P(0,-.039f,-.095f),{5.614f,3.382f,.065f},seam,.018f);
    g.box(a*P(0,-.063f,-.513f),{4.159f,2.623f,.36f},edge,.153f);
    g.box(a*P(0,-.056f,-.717f),{2.905f,2.047f,.138f},abs,.057f);
    for(int i=-36;i<=36;i++){
        g.box(a*P(i*.052f,1.139f,-.673f),{.025f,.13f,.02f},seam,.002f);
        g.box(a*P(i*.057f,1.654f,-.24f),{.033f,.009f,.16f},seam);
    }
    for(int side:{-1,1}){
        g.box(a*P(side*2.732f,-.046f,-.012f),{.166f,3.376f,.129f},edge,.018f);
        g.box(a*P(side*2.659f,0,.013f),{.023f,3.054f,.054f},seam,.006f);
        g.box(a*P(0,side*1.501f,.012f),{5.319f,.023f,.054f},seam,.006f);
        g.box(a*P(0,side*1.523f,.038f),{5.318f,.009f,.005f},al);
        for(int k:{-1,1})screw(g,a*P(side*2.692f,k*1.539f,-.47f)*RY(piF),.023f);
    }
    g.box(a*P(0,1.574f,-.012f),{5.314f,.151f,.129f},edge,.014f);
    g.box(a*P(0,-1.618f,-.011f),{5.315f,.232f,.128f},edge,.016f);
    g.box(a*P(0,-1.712f,.052f),{5.564f,.009f,.006f},al);
    for(int i=0;i<5;i++){
        T f=a*P(1.639f+i*.172f,-1.654f,.055f);
        g.box(f,{.145f,.056f,.016f},seam,.005f);
        g.box(f*P(0,0,.014f),{.121f,.037f,.025f},shell,.009f);
        g.box(f*P(0,.056f,0),{.038f,.005f,.005f},shell);
        if(i==2)g.box(f*P(0,.056f,.001f),{.005f,.035f,.005f},shell);
    }
    T button=a*P(2.556f,-1.615f,.052f);
    g.disc(button,.086f,.021f,seam,44,.006f);
    g.disc(button*P(0,0,.013f),.072f,.018f,edge,44,.006f);
    g.torus(button*P(0,0,.024f),.033f,.0047f,shell,24,8,2.03f,5.321f);
    g.box(button*P(0,.028f,.024f),{.008f,.038f,.006f},shell);
    for(int i=0;i<36;i++)g.box(a*P(-2.532f+i*.027f,-1.624f,.053f),{.012f,.091f,.004f},seam);
    // 双层旋转盘、隐藏的压重块、可调高支架及穿线长孔。
    T foot=upward(V{0,0,-1.511f});
    g.disc(foot*P(0,0,.032f)*S(1.26f,.843f,1),1.193f,.061f,cord,80,.013f);
    g.lathe(foot*S(1.26f,.843f,1),{{0,.058f},{1.213f,.058f},{1.227f,.092f},{1.196f,.156f},{.92f,.186f},{.386f,.212f},{0,.216f}},edge,88);
    g.torus(foot*P(0,0,.097f)*S(1.26f,.843f,1),1.222f,.009f,al);
    g.ring(foot*P(0,0,.212f),.32f,.628f,.105f,seam,60,.015f);
    g.disc(foot*P(0,0,.279f),.589f,.102f,dark,64,.015f);
    for(int sign:{-1,1}){
        g.block({sign*.287f,1.317f,-1.977f},{.219f,2.373f,.382f},abs,.039f);
        g.block({sign*.287f,1.442f,-1.777f},{.116f,2.037f,.051f},al,.013f);
    }
    g.block({0,1.918f,-1.979f},{.475f,1.36f,.33f},abs,.033f);
    g.block({0,.421f,-1.979f},{.44f,.374f,.326f},abs,.037f);
    g.disc(P(0,2.554f,-2.015f)*RY(.5f*piF),.231f,.943f,dark,42,.014f);
    // DVI 接头两侧是带滚花的手拧螺丝，线从支架背后穿到主机。
    T dvi=a*P(-.934f,-1.06f,-.556f)*RX(.5f*piF);
    g.box(dvi,{.53f,.219f,.155f},edge,.018f);
    g.box(dvi*P(0,0,.093f),{.458f,.194f,.055f},al,.008f);
    g.box(dvi*P(0,0,.232f),{.441f,.186f,.244f},ceramic,.026f);
    for(int i:{-1,1}){
        T screw=dvi*P(.226f*i,0,.208f);
        g.disc(screw,.026f,.278f,steel,14);
        g.disc(screw*P(0,0,.162f),.041f,.186f,paper,18,.004f);
        for(int j=0;j<12;j++)g.box(screw*RZ(j*tau/12)*P(.042f,0,.159f),{.007f,.006f,.154f},shell);
    }
    for(int i=0;i<5;i++)g.disc(dvi*P(0,0,.36f+i*.028f),.079f-i*.007f,.022f,ceramic,22);
    cable(g,{dvi.pt({0,0,.458f}),V{-.93f,.707f,-1.642f},V{-.687f,.493f,-1.553f},V{-.226f,.52f,-1.524f},
             V{0,.729f,-1.952f},V{.176f,.523f,-2.803f},V{1.41f,.112f,-3.092f},V{3.586f,.04f,-3.186f},V{4.461f,-.391f,-3.727f},V{5.371f,-6.28f,-3.08f}},.035f,linen);
    cable(g,{a.pt({1.183f,-.913f,-.622f}),V{1.2f,.817f,-1.638f},V{1.1f,.378f,-1.83f},V{.816f,.168f,-2.53f},V{.8f,.031f,-3.274f},V{1.f,-.141f,-3.664f},V{1.2f,-6,-3.7f}},.031f);
    c.make("vc40_monitor",std::move(g));
}
inline void optics(Cast& c){
    Geo g;T t=camera();
    T base=display()*P(.147f,1.684f,-.169f);
    g.box(base,{.571f,.078f,.496f},abs,.017f);
    g.box(base*P(0,-.071f,.242f),{.49f,.168f,.057f},edge,.013f);
    g.box(base*P(0,-.144f,-.342f)*RX(.296f),{.543f,.332f,.083f},abs,.025f);
    g.box(base*P(0,-.248f,-.331f),{.376f,.127f,.129f},seam,.014f);
    for(int side:{-1,1}){
        g.box(base*P(.146f*side,.115f,.107f)*RX(.265f),{.066f,.212f,.123f},dark,.018f);
        g.disc(base*P(.148f*side,.16f,.126f)*RY(.5f*piF),.089f,.152f,edge,36,.007f);
        screw(g,base*P(.224f*side,.16f,.126f)*RY(.5f*piF*side),.037f);
    }
    g.disc(base*P(0,.159f,.126f)*RY(piF*.5f),.056f,.39f,al,32);
    g.box(t*P(0,0,-.077f),{1.03f,.351f,.283f},abs,.076f);
    g.box(t*P(0,0,.041f),{.995f,.325f,.071f},dark,.027f);
    for(int side:{-1,1}){
        T f=t*P(.369f*side,0,.081f);
        g.box(f,{.196f,.259f,.024f},seam,.009f);
        for(int i=-5;i<=5;i++)g.box(f*P(0,i*.022f,.012f),{.179f,.007f,.009f},edge,.002f);
        for(int i=-3;i<=3;i++)g.box(f*P(i*.022f,0,.013f),{.006f,.242f,.009f},edge);
        g.box(f*P(side*.094f,0,.008f),{.013f,.248f,.016f},al,.003f);
        screw(g,t*P(side*.401f,0,-.22f)*RY(piF),.022f);
    }
    g.lathe(t,{{0,.057f},{.188f,.057f},{.192f,.082f},{.183f,.091f},{.179f,.131f},{.162f,.153f},{.134f,.166f},{.109f,.166f},{.102f,.161f},{.102f,.118f}},abs,80);
    for(int j=0;j<64;j++)g.box(t*RZ(j*tau/64)*P(.182f,0,.113f),{.01f,.008f,.037f},dark,.002f);
    g.ring(t*P(0,0,.145f),.155f,.171f,.016f,al,84,.004f);
    g.torus(t*P(0,0,.167f),.129f,.0039f,edge,96);
    for(int j=0;j<3;j++)g.torus(t*P(0,0,.168f),.108f+.005f*j,.0015f,edge,100);
    for(int j=0;j<31;j++)g.box(t*RZ(j*piF/41+.464f)*P(.146f,0,.161f),{j%5?.005f:.01f,.0017f,.006f},shell);
    g.disc(t*P(-.229f,.014f,.08f),.024f,.015f,seam,28,.004f);
    g.disc(t*P(.227f,.012f,.083f),.019f,.006f,edge,28,.003f);
    // 光阑后片看见深暖色镀膜，前片接住窗百叶与桌灯的弧光。中心与下一镜杯心相接。
    auto tint=[](unsigned hue,float strength){return Paint{rgb(hue),.238f,.398f,strength,Alloy};};
    Paint amber=tint(0xc7753e,.76f),black=tint(0x482111,.294f);
    g.disc(t*P(0,0,.119f),.108f,.003f,black,116);
    for(int i=0;i<11;i++){
        T b=t*RZ(tau*i/11);
        V a=b.pt({.024f,-.008f,.123f}),v=b.pt({.024f,.008f,.123f}),
          w=b.pt({.047f,.071f,.123f}),x=b.pt({.077f,.024f,.123f});
        g.plane(a,x,w,v,b.z,black.shade(.92f+.36f*rnd(i+5)));
        g.rod(v,w,.00024f,tint(0x835136,.22f),6);
    }
    g.disc(t*P(0,0,.124f),.0226f,.003f,tint(0x30160d,.193f),96);
    for(float r:{.0236f,.033f,.036f,.049f,.074f,.0855f,.087f,.098f}){
        float z=.127f+r*.169f;
        g.torus(t*P(0,0,z),r,r<.04f?.00086f:.00146f,amber.shade(r==.033f?.76f:(r==.036f||r==.049f?.084f:.294f)),108,8);
        g.torus(t*P(0,0,z+.0006f),r,.00043f,amber.light(.911f),56,7,.94f,1.44f);
    }
    for(int j=0;j<6;j++){
        float a=-.386f-.113f*j;
        g.ball(t*P(polar(a)*.078f+Z*.166f)*S(.0012f,.0011f,.0006f),tint(0xffad63,2.51f));
    }
    g.ball(t*P(-.016f,.011f,.161f)*S(.0025f,.00124f,.0008f),tint(0xd1fcff,2.5f));
    cable(g,{t.pt({.269f,-.04f,-.155f}),t.pt({.35f,-.061f,-.464f}),t.pt({.368f,-.276f,-.737f}),
             V{.462f,3.36f,-2.114f},V{.39f,2.13f,-2.319f},V{.754f,.908f,-2.729f},V{1.384f,.185f,-2.802f},V{3.622f,.035f,-2.842f},V{4.843f,-.281f,-3.832f},V{5.684f,-5.8f,-3.662f}},.0164f);
    c.make("vc40_optics",std::move(g));
    Geo front;
    // 透镜外片有 1.8 mm 的矢高。透过它看见同一台设备内的光阑和四圈镀膜。
    constexpr float aperture=.102f;
    front.patch([&](float r,float u){
        float q=aperture*r;
        return t.pt(polar(tau*u)*q+Z*(.189f-1.805f*q*q));
    },117,532,{rgb(0x795136),.176f,.136f,0,24},.19f);
    for(auto& q:front.v){
        float r=aperture*q.p.w;
        q.n.xyz=t.v(unit(polar(tau*q.n.w)*(3.61f*r)+Z));
        q.m.w=.082f+.124f*(r/aperture);
        // 镀膜前片收进冷窗，后片收进了桌面暖灯，亮度在曲面上连续变化。
        float theta=tau*q.n.w;
        V p=r*polar(theta);
        float u=.797f*p.x+.604f*p.y,v=.797f*p.y-.604f*p.x;
        float cold=pulse(u,-.009f,.021f)*pulse(v,.061f,.019f)*1.267f
                  +pulse(theta,2.24f,.643f)*pulse(r,.082f,.004f)*.937f
                  +pulse(theta,2.546f,.204f)*pulse(r,.04f,.0023f)*.512f;
        float warm=pulse(theta,5.302f,.559f)*pulse(r,.072f,.0041f)*.529f
                  +(pulse(theta,.519f,.452f)+pulse(theta,.519f+tau,.452f))*pulse(r,.032f,.0023f)*.912f
                  +pulse(theta,4.947f,.641f)*pulse(r,.024f,.0016f)*.811f;
        q.c.xyz=mix(q.c.xyz,rgb(0x7adfff),sat(cold*2.37f));
        q.c.xyz=mix(q.c.xyz,rgb(0xffc481),sat(warm*2.43f));
        q.m.z=cold+warm;
    }
    c.make("~vc40_front",std::move(front));
}
inline void microphone(Cast& c){
    Geo g;
    T base=upward(O);
    g.disc(base*P(0,0,.039f),.432f,.074f,seam,56,.016f);
    g.lathe(base,{{0,.052f},{.457f,.052f},{.469f,.082f},{.452f,.12f},{.325f,.164f},{.124f,.176f},{0,.176f}},dark,60);
    g.ring(base*P(0,0,.145f),.36f,.391f,.013f,al,60,.006f);
    for(int j=0;j<3;j++)screw(g,base*RZ(j*tau/3+.71f)*P(.283f,0,.167f));
    g.lathe(base,{{.129f,.147f},{.127f,.221f},{.078f,.277f},{.058f,.676f},{.083f,.691f},{.08f,.778f}},edge,28);
    for(int j=0;j<4;j++)g.torus(base*P(0,0,.71f+.018f*j),.081f,.005f,al,28,6);
    for(int sign:{-1,1}){
        float x=.281f*sign;
        g.wire({V{0,.717f,0},V{x*.826f,.717f,0},V{x,.772f,0},V{x,1.18f,0}},.028f,al,12);
        g.disc(P(x,1.156f,0)*RY(.5f*piF),.069f,.104f,abs,28,.01f);
        screw(g,P(x+.052f*sign,1.156f,0)*RY(sign*.5f*piF),.038f);
    }
    T t=P(0,1.15f,0)*RX(-1.197f);
    g.lathe(t,{{0,-.348f},{.168f,-.348f},{.203f,-.292f},{.203f,.072f},{.222f,.106f},{.206f,.129f},{.199f,.423f},{.174f,.49f},{.129f,.534f},{.067f,.557f},{0,.563f}},edge,48);
    for(float h:{-.279f,-.246f,.073f,.116f})g.torus(t*P(0,0,h),.204f,.008f,h>0?al:abs,48);
    g.disc(t*P(0,0,.021f),.207f,.079f,seam,56,.009f);
    g.disc(t*P(0,0,-.204f),.207f,.019f,oxide,56);
    for(int k=0;k<16;k++){
        float v=k/15.f,a=sm(.65f,1,v)*1.15f,r=.198f*cosf(a);
        g.torus(t*P(0,0,.145f+std::min(v,.65f)*.414f+.139f*sinf(a)),r,.0052f,al,48,6);
    }
    for(int j=0;j<48;j++){
        T w=t*RZ(j*tau/48);
        g.curve([&](float v){
            float a=sm(.65f,1,v)*1.15f;
            return w.pt({.201f*cosf(a),0,.145f+std::min(v,.65f)*.414f+.138f*sinf(a)});
        },j%12?.0036f:.012f,j%12?dark:shell,12,6);
    }
    g.disc(t*P(0,0,.55f),.112f,.018f,seam,32,.005f);
    cable(g,{V{0,.102f,-.408f},V{-.125f,.026f,-.856f},V{.099f,.022f,-1.294f},V{.55f,.023f,-1.964f},V{.608f,.028f,-3.374f},V{1.002f,.022f,-4.62f},V{1.4f,-.33f,-5.626f},V{1.596f,-5.37f,-5.857f}},.019f);
    c.make("vc40_microphone",std::move(g));
}
inline void badge(Cast& c){
    Geo g;
    // 软套的热封压边、未扣回去的夹子和落到桌面上的两股扁绳。
    g.box(P(0,0,-.023f),{1.014f,.682f,.04f},forest,.015f);
    g.box(P(0,0,-.001f),{.97f,.634f,.018f},paper,.006f);
    g.box(P(0,.252f,.009f),{.969f,.124f,.005f},forest);
    g.box(P(0,-.154f,.009f),{.841f,.006f,.003f},shell);
    g.box(P(-.44f,.249f,.012f),{.008f,.061f,.004f},ceramic);
    for(int k=0;k<4;k++)g.box(P(-.409f+.015f*k,.254f,.011f),{.009f,.033f+.026f*rnd(k),.004f},ceramic);
    for(int i=0;i<52;i++)g.box(P(.136f+.0059f*i,-.229f,.011f),{.002f+.003f*rnd(i+7),.064f+.013f*rnd(i),.003f},ink);
    for(int j:{-1,1}){
        g.box(P(.496f*j,0,.007f),{.017f,.669f,.013f},shell,.004f);
        g.box(P(0,.328f*j,.007f),{.966f,.015f,.01f},shell,.003f);
        g.box(P(.481f*j,0,.009f),{.004f,.628f,.003f},al);
        g.box(P(0,.313f*j,.008f),{.939f,.004f,.003f},al);
    }
    for(int j=0;j<13;j++){
        float x=.466f-.011f*rnd(5*j),y=.095f+.083f*rnd(9*j);
        g.facet({x,y,.012f},{x-.023f,y-.049f*rnd(j+77),.012f},{x,y+.006f,.012f},shell.shade(.95f),Z);
    }
    g.box(P(-.069f,.373f,-.009f),{.23f,.148f,.038f},edge,.009f);
    g.box(P(-.067f,.37f,.016f),{.211f,.13f,.022f},al,.008f);
    g.box(P(-.066f,.37f,.024f),{.134f,.067f,.009f},seam,.002f);
    g.box(P(-.062f,.425f,.045f)*RX(.11f),{.093f,.242f,.028f},plum,.006f);
    g.torus(P(-.062f,.518f,.058f)*RX(-.16f),.077f,.0092f,steel,44);
    g.disc(P(-.062f,.366f,.06f),.03f,.009f,al,24,.003f);
    g.disc(P(-.062f,.366f,.066f),.017f,.005f,dark,24,.002f);
    c.make("vc40_visitor",std::move(g));
    Geo ribbon;
    // 扁绳从钢圈穿出，越过纸叠的外沿再贴到皮垫上，另一股从外面绕回来。
    const V path[]={
        idcard().pt({-.085f,.552f,.058f}),
        {-2.749f,.239f,2.986f},{-3.286f,.123f,2.896f},{-3.983f,.122f,2.798f},
        {-4.576f,.127f,2.708f},{-4.795f,.086f,2.532f},{-4.957f,.023f,2.353f},
        {-5.34f,.018f,1.79f},{-5.453f,.019f,1.217f},{-5.264f,.024f,1.027f},
        {-4.948f,.03f,1.289f},{-4.683f,.028f,1.984f},{-4.468f,.11f,2.439f},
        {-4.127f,.134f,2.613f},{-3.546f,.123f,2.669f},{-2.889f,.143f,2.77f},
        {-2.603f,.249f,2.936f},idcard().pt({-.038f,.553f,.056f})
    };
    auto spline=[&](float x){
        constexpr int n=std::size(path);
        float a=sat(x)*(n-1);int i=std::min(n-2,int(a));float f=a-i;
        return mix(path[i],path[i+1],sm(f))+.5f*f*(1-f)*((1-f)*(path[i+1]-path[std::max(0,i-1)])-f*(path[std::min(i+2,n-1)]-path[i]));
    };
    auto curve=[&](float x,float v){
        V tangent=unit(spline(x+.001f)-spline(x-.001f)),side=unit(cross(tangent,Y));
        float twist=.617f*pulse(x,.307f,.067f)+.851f*pulse(x,.912f,.057f);
        V across=cosf(twist)*side+sinf(twist)*cross(side,tangent);
        return spline(x)+(v-.5f)*.082f*across;
    };
    ribbon.patch(curve,180,3,plum);
    for(float v:{.103f,.897f})ribbon.curve([&](float x){return curve(x,v)+Y*.002f;},.002f,oxide.shade(2.1f),165,6);
    c.make("vc40_strap",std::move(ribbon));
}
template<class F> inline void layout(F cap){
    for(int i=0;i<6;i++){
        float z=i?.552f-(5-i)*.19f:-.566f;
        float x=-2.087f;int n=i==0?14:(i==5?10:15);
        for(int j=0;j<n;j++){
            if(i==0&&j%4==1)x+=.058f;
            float w=.19f;
            if(i>1&&j==0)w+=.038f*(i-1);
            if(i==5&&j==3)w=.997f;
            if(i&&j==n-1)w=.929f-x;
            if(w>.01f)cap(x+.5f*w,z,w,i,j);
            x+=w;
        }
        for(int j=0;j<5;j++)if(j||i<3||i==5)cap(1.137f+j*.192f,z,.19f,i,j+15);
    }
}
inline void legends(Cast& c){
    const char32_t* rows[]={
        U"    1 2 3 4 5 ",U" 1234567890-^  ",U" QWERTYUIOP@[] ",U" ASDFGHJKL;:   ",U" ZXCVBNM,./    ",U"          "
    };
    const char32_t* pad[]={U"  /-*",U" 789+",U" 456+",U" 123 ",U" 0.  ",U"     "};
    layout([&](float x,float z,float w,int row,int j){
        float h=.327f+.018f*sq((row-3)*.5f);
        T t=board()*P(x,h,z)*RX((row-2)*.019f)*P(.067f-.5f*w,.0418f,-.014f)*RX(-piF*.5f);
        char32_t ch=j<15?rows[row][j]:pad[row][j-15];
        const char32_t name[]={ch,0};
        if(row==0&&j<14){
            if(j==0)type(c,t,U"Esc",letter::Etch,.101f,.046f,.843f);
            else if(j<13){
                const char32_t number[]={U'F',j<10?char32_t(U'0'+j):U'1',j<10?U'\0':char32_t(U'0'+(j%10)),0};
                type(c,t,number,letter::Etch,.106f,.044f,.743f);
            }
        }else if(ch!=' ')type(c,t,name,letter::Etch,.087f,.054f,.88f);
        else if(j==0&&row>=2){
            const char32_t* special[]={U"",U"",U"Tab",U"Caps",U"Shift",U"Ctrl"};
            type(c,t,special[row],letter::Etch,.144f,.043f,.739f);
        }
    });
}
inline void keyboard(Cast& c){
    Geo g;
    g.block({0,.138f,0},{4.357f,.136f,1.564f},abs,.049f);
    g.block({0,.205f,0},{4.294f,.039f,1.499f},edge,.009f);
    g.block({0,.225f,.086f},{4.198f,.034f,1.172f},seam,.007f);
    for(int a:{-1,1})for(int b:{-1,1})g.disc(upward(V{1.89f*a,.054f,-.68f*b}),.081f,.119f+.076f*b,cord,20);
    auto cap=[&](float x,float z,float w,int row,int j){
        float h=.327f+.018f*sq((row-3)*.5f);
        T t=P(x,h,z)*RX((row-2)*.019f);
        Paint mat=row==0&&j==0?oxide:(j>=15||row==0?edge:abs.shade(1.31f+.271f*rnd(19*j+row)));
        g.box(t*P(0,-.036f,0),{w-.009f,.101f,.178f},mat,.016f);
        g.box(t*P(0,.017f,0),{w-.029f,.046f,.152f},mat,.011f);
        if(row==3&&(j==4||j==7))g.box(t*P(0,.042f,.048f),{.041f,.006f,.01f},shell);
    };
    layout(cap);
    for(int j=0;j<3;j++)g.block({1.877f+j*.075f,.242f,-.328f},{.034f,.008f,.018f},j?seam:lit(aqua(),1.15f));
    cable(g,{V{.139f,.158f,-.76f},V{.445f,.095f,-1.04f},V{1.393f,.026f,-1.22f},V{1.723f,-.094f,-2.158f},V{2.639f,-.193f,-3.842f},V{3.618f,-.317f,-5.66f},V{4.003f,-.842f,-5.98f}},.017f);
    c.make("vc40_keyboard",std::move(g));
    Geo m;
    m.ball(P(0,.084f,0)*S(.315f,.09f,.498f),abs,32,11);
    m.ball(P(0,.133f,.027f)*S(.308f,.174f,.469f),edge,32,13);
    m.box(P(0,.274f,-.139f)*RX(-.09f),{.095f,.044f,.178f},seam,.012f);
    m.disc(P(0,.302f,-.133f)*RY(.5f*piF),.059f,.055f,al,24,.011f);
    c.make("vc40_mouse",std::move(m));
}
inline void coffee(Cast& c){
    Geo g;T a=upward(O);
    g.disc(a*P(0,0,.03f),.556f,.06f,leather,66,.009f);
    g.torus(a*P(0,0,.059f),.519f,.004f,brass,72,6);
    g.lathe(a,{{0,.078f},{.321f,.078f},{.346f,.104f},{.367f,.154f},{.414f,.996f},{.408f,1.013f},{.379f,1.013f},{.371f,.993f},{.326f,.236f},{.283f,.184f},{0,.171f}},ceramic,72);
    g.curve([](float u){float x=piF*u;return V{.369f+.333f*sinf(x),.587f+.281f*cosf(x),0};},.054f,ceramic,42,12);
    for(int i=0;i<2;i++)g.torus(a*P(0,0,.873f-.047f*i),.404f,.009f,i?forest:gold,64);
    g.lathe(a,{{0,.719f},{.339f,.719f},{.366f,.736f}},{rgb(0x481c0d),.164f,.284f,.097f},66);
    for(int j=0;j<24;j++)g.bead(a.pt(polar(.418f+.024f*j)*.344f+Z*.731f),.004f+.008f*rnd(j),brass);
    c.make("vc40_mug",std::move(g));
}
inline T folder(){return P(-3.291f,.018f,3.61f)*RY(-.121f);}
inline void office(Cast& c){
    Geo g;
    const Paint worktop{rgb(0x40494d),.56f,.094f,.041f};
    g.block({0,-.211f,.57f},{15.965f,.42f,8.012f},worktop,.042f);
    g.block({0,-.058f,.57f},{16,.104f,8.041f},worktop.shade(1.13f),.015f);
    g.block({0,-.328f,4.574f},{15.923f,.026f,.019f},al,.003f);
    for(int q:{-1,1}){
        for(int k:{-1,1}){
            T f=P(7.212f*q,-3.748f,.62f+3.416f*k);
            g.box(f,{.531f,6.696f,.47f},edge,.043f);
            g.disc(f*RX(.5f*piF)*P(0,0,3.369f),.267f,.144f,abs,28,.024f);
            g.box(f*P(0,3.187f,0),{.816f,.211f,.859f},dark,.032f);
        }
        g.block({q*7.216f,-.673f,.623f},{.464f,.464f,6.837f},edge,.044f);
    }
    g.block({0,-2.106f,-2.546f},{14.005f,3.43f,.179f},worktop.shade(.72f),.062f);
    g.box(P(5.692f,-4.768f,-.807f),{2.167f,4.641f,4.947f},abs,.077f);
    for(int j=0;j<2;j++)g.block({5.691f,-2.865f-j*.528f,1.684f},{1.765f,.394f,.082f},edge,.01f);
    for(int j=0;j<21;j++)g.block({5.69f,-4.573f-j*.077f,1.674f},{1.663f,.034f,.077f},seam);
    // 身份证件在早先的跟读镜头可见。保留原放置高度，撤去两叠文件和笔。
    g.box(folder(),{3.14f,.177f,1.981f},leather,.032f);
    g.box(folder()*P(0,.09f,0),{3.058f,.011f,1.898f},edge,.004f);
    // EV005A/B 中，黑色监视器后只露一段有冷色漫反射的白墙。
    // 未入画的三面以同种墙面围合。用顶点记录顶部漫射及墙脚、转角处的环境遮蔽。
    const Paint resin{rgb(0x85949a),.84f,.025f,.179f};
    const Paint edging{rgb(0xc7d2d6),.68f,.071f,.36f};
    constexpr float hx=16.34f,hz=14.905f,cz=2.845f,base=-7.131f,top=16.151f;
    g.block({0,base-.143f,cz},{2*hx+.25f,.286f,2*hz+.25f},resin);
    g.block({0,top+.156f,cz},{2*hx+.25f,.313f,2*hz+.25f},edging);
    auto wall=[&](T f,float half,bool side){
        constexpr int cols=40,rows=26;
        for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
            float u=float(i)/cols,v=float(j)/rows;
            float x=half*(2*u-1),y=mix(base,top,v);
            float mid=expf(-sq((x-1.92f)/(half*.844f))-sq((y-6.72f)/11.16f));
            float corner=expf(-(half-std::abs(x))*.811f);
            float floor=expf(-(y-base)*.741f);
            float bounce=(side?.56f:.704f)+.643f*mid-.148f*corner-.163f*floor;
            V tint=mix(rgb(0xabbfce),rgb(0xf5faf8),.183f+.795f*mid);
            auto q=g.vert(f.pt({x,y,0}),f.z,{tint,.953f,.012f,bounce,Plain},u,v);
            if(i&&j)g.quad(q-cols-2,q-cols-1,q,q-1);
        }
        g.box(f*P(0,base+.25f,.025f),{2*half,.5f,.066f},edging,.013f);
    };
    wall(P(0,0,cz-hz),hx,false);wall(P(0,0,cz+hz)*RY(piF),hx,false);
    wall(P(-hx,0,cz)*RY(.5f*piF),hz,true);wall(P(hx,0,cz)*RY(-.5f*piF),hz,true);
    c.make("vc40_room",std::move(g));
}
inline void pixels(Cast& c){
    Geo surface;constexpr int columns=184,rows=88;
    for(int j=0;j<=rows;j++)for(int i=0;i<=columns;i++){
        float x=i/float(columns),y=j/float(rows),k=x+.121f*y;
        float edge=sm(.0f,.032f,std::min({x,y,1-x,1-y}));
        float glare=.421f*pulse(k,.178f,.109f)+.051f*pulse(k,.932f,.041f);
        float fall=.74f*pulse(y,.007f,.189f)+.41f*pulse(y,.931f,.15f);
        float window=sm(.68f,1.11f,y)*(.036f+.964f*glare)*(.593f+.174f*std::cos(71.f*y-.943f*x));
        V tint=rgb(0x102130)+rgb(0x31547e)*fall+rgb(0x9dd6cd)*window+
            rgb(0x548ead)*(.082f*glare+.038f*pulse(x,.36f,.19f)*pulse(y,.31f,.165f));
        tint*=.92f+.046f*rnd(i+columns*j)+.115f*edge;
        auto q=surface.vert({(x-.5f)*width,(y-.5f)*height,0},Z,{tint,.371f,.246f,.752f,Plain},x,y);
        if(i&&j)surface.quad(q-columns-2,q-columns-1,q,q-1);
    }
    c.make("~vc40_black",std::move(surface));
    Geo unit;
    unit.plane({-.5f,-.5f,0},{.5f,-.5f,0},{.5f,.5f,0},{-.5f,.5f,0},Z,lit(W,.831f));
    c.make("~vc40_pixel",std::move(unit));
    Geo stripe;
    for(int j=0;j<=14;j++){
        float f=j/14.f;
        for(int q=0;q<2;q++){
            auto k=stripe.vert({q-.5f,f-.5f,0},Z,lit(W*(.26f+.8f*sq(sinf(piF*f))),.843f));
            if(j&&q)stripe.quad(k-3,k-2,k,k-1);
        }
    }
    c.make("~vc40_light",std::move(stripe));
    Geo orb;orb.disc({},1,.003f,lit(W,1.314f),32);
    c.make("~vc40_led",std::move(orb));
    Geo halo;halo.torus({},1,.019f,lit(W,1.365f),108,6);
    c.make("~vc40_circle",std::move(halo));
}
} // model

#include "visitors.inc"
inline void build(Cast& c){
    observers(c);
    if(!c.names.count("~jp_type"))letter::build(c);
    envelope::read();
    model::housing(c);model::optics(c);model::microphone(c);
    model::keyboard(c);model::badge(c);model::coffee(c);model::office(c);model::pixels(c);
}
inline void desk(Cast& c,float t,bool =false){
    c.show("vc40_room");
    c.show("vc40_monitor");c.show("vc40_optics");c.show("~vc40_front");
    c.show("vc40_visitor",idcard());
    c.show("vc40_strap");c.show("vc40_microphone",receiver());c.show("vc40_mug",mug());
    c.show("vc40_keyboard",board());c.show("vc40_mouse",P(2.973f,.007f,2.179f)*RY(-.107f));
    T card=idcard();
    type(c,card*P(-.172f,.252f,.018f),U"VISITOR",letter::Milk,.374f,.071f,1.16f);
    type(c,card*P(.312f,.252f,.018f),U"017",letter::Milk,.173f,.064f,1.18f);
    type(c,card*P(.0f,.018f,.018f),U"岡部 倫太郎",letter::Paper,.817f,.132f);
    type(c,card*P(-.231f,-.235f,.018f),U"R. OKABE",letter::Paper,.379f,.057f);
    model::legends(c);
    float on=sm(88.232f,88.439f,t);
    c.show("~vc40_led",camera()*P(-.229f,.014f,.092f)*S(.016f,.016f,1),mix(rgb(0x27302d),rgb(0x54f1ae),on),1.873f);
    c.show("~vc40_led",display()*P(2.556f,-1.722f,.064f)*S(.024f,.007f,1),mix(rust(),aqua(),on),1.82f);
}
#include "meeting.inc"
#include "answer_05h.inc"
inline void light(Stage& s,float t,Music m){
    s=Stage{};
    float awake=sm(88.153f,88.762f,t),close=sm(98.151f,98.772f,t);
    s.sun=unit(V{-.326f,.904f,.31f});s.key=rgb(0xf3fafe);
    s.keyPower=(2.794f-.941f*awake)*(1-.863f*close);
    s.aimShadow=mix(V{-1.32f,.644f,2.177f},V{0,2.613f,-.694f},sm(87.381f,89.25f,t));
    s.span=6.317f;s.sky=rgb(0xb3cad6);s.horizon=rgb(0xc0d0d6);s.fog=rgb(0x89acb8);
    s.accent=rgb(0x44bac8);s.depth=.0064f;s.env=.627f-.441f*close;s.halo=.028f;s.shafts=.0f;
    s.bloom=.102f+.054f*pulse(t,again,.178f)+.128f*close;s.streak=.023f;
    s.exposed=1.089f-.096f*awake;s.contrast=1.045f;s.vignette=.296f;s.grain=.72f;s.fringe=.00043f;
    s.point(0,{-4.36f,4.117f,2.78f},rgb(0xa6ebf9)*2.421f*(1-close),3.629f);
    s.point(1,{2.371f,5.14f,-1.216f},rgb(0xe0f4ff)*2.117f*(1-close),2.87f);
    s.point(2,{-.824f,1.868f,-.617f},aqua()*(.431f+awake*.39f+.171f*m.lead),1.75f);
}
inline void play(Cast& c,Stage& s,float t,Music m){
    light(s,t,m);frame(s,t);desk(c,t,true);
    const int f=lroundf(60*t);
    answer05h::compose(s,t,f);
    // 先从肩后看等待的人。只提前取静候姿态，肖像显现和开口仍按原时间。
    audience(c,f>=5126?std::max(86.82f,t):t);
    answer05h::connect(c,t,f);
    answer05h::strings(c,t,f);
    if(t>87.2f){
        float a=sm(87.2f,89.12f,t),loom=sm(97.82f,98.67f,t);
        s.vignette=mix(s.vignette,.226f,a);
        s.bloom=mix(s.bloom,.051f+.123f*loom,a);s.streak=.011f+.023f*loom;
        s.exposed=mix(s.exposed,.904f+.094f*loom,a);s.other.y=1.f;
        s.aimShadow=mix(s.aimShadow,lens().p,loom);
        s.span=mix(s.span,1.108f,loom);
    }
}
} // voices
