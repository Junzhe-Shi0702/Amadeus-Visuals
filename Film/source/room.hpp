#pragma once
#include "palette.hpp"
#include "lab.hpp"

// 实验桌，单位约 5 cm。防静电垫上表面 y=0，+Z 指向坐在桌前的人。
// 主设备由舞台调用者单独显示，以下变换已包含缩放和落桌高度。
namespace room {
inline T terminalRig(){return P(0,4.251f,0);}
inline T scopeRig(){return P(7.92f,2.1865f*.89f,-.29f)*RY(-.246f)*S(.89f);}
inline T phoneRig(){
    // 镜圈最高点和机背下缘支承手机，相差 0.076 个手机模型单位。
    return P(-1.48f,.2441f*.425f,5.91f)*RY(-.214f)*RX(-.5f*piF+.01506f)*S(.425f);
}
inline T diskRig(){return P(-5.64f,.415f*.70f,2.85f)*RY(.159f)*RX(-.5f*piF)*S(.70f);}
namespace work {
const Paint wall{rgb(0x99a39c),.83f,.035f,0,Stone},shade{rgb(0x606e70),.74f,.08f,0,Stone},
    clay{rgb(0x86877b),.63f,.11f}, casing{rgb(0xbab6a4),.405f,.071f,0,Shell},
    pale{rgb(0xd2ceb7),.438f,.095f,0,Shell},gray{rgb(0x737c78),.51f,.21f},
    rim{rgb(0x909a97),.28f,.76f,0,Alloy},metal{rgb(0x596569),.31f,.64f,0,Alloy},
    dark{rgb(0x182025),.56f,.15f},rubber{rgb(0x24292a),.68f,.034f},
    mat{rgb(0x3b6561),.633f,.053f},beech{rgb(0x995f39),.47f,.069f},
    stripe{rgb(0x552f22),.65f,.082f},insulator{rgb(0x24517c),.37f,.14f},
    rust{rgb(0x733826),.59f,.14f},copper{rgb(0xb07c42),.394f,.72f,0,Alloy},
    power{rgb(0x83db9b),.34f,.13f,1.1f},orange{rgb(0xf69c54),.29f,.17f,1.69f};
inline void cap(Geo& g,T t,float r,float h,Paint paint,int n=12){
    g.rod(t.pt(-Z*h*.5f),t.pt(Z*h*.5f),r,paint,n);
    for(float d:{1.f,-1.f})for(int j=0;j<n;j++){
        auto p=[&](int i){return t.pt(polar(tau*i*d/n)*r+Z*(d*h*.5f));};
        g.facet(t.pt(Z*(d*h*.5f)),p(j),p(j+1),paint,t.z*d);
    }
}
inline void screw(Geo& g,T t,float r,float angle){
    cap(g,t,r,.32f*r,rim,9);
    for(float turn:{0.f,1.571f})
        g.box(t*RZ(turn+angle)*P(0,0,r*.16f),{r*1.43f,r*.211f,r*.06f},dark);
}
inline void cord(Geo& g,vector<V> pts,float radius,Paint material,int slices=8){
    // 二次样条保持在控制点凸包内，过桌面时不会切入胶垫。
    pts.insert(pts.begin(),pts.front());pts.push_back(pts.back());
    vector<V> path;
    for(size_t k=0;k+2<pts.size();k++)for(int j=0;j<slices;j++){
        float u=float(j)/slices;
        V a=mix(pts[k],pts[k+1],.5f+.5f*u),b=mix(pts[k+1],pts[k+2],.5f*u);
        path.push_back(mix(a,b,u));
    }
    path.push_back(pts.back());
    g.wire(path,radius,material,9);
}
inline void cableBoot(Geo& g,T t,float r,Paint p){
    g.rod(t.p,t.pt(-Z*r*4.3f),r*1.7f,p,14,.71f);
    for(int i=0;i<5;i++)g.ring(t*P(0,0,-r*(.56f+.713f*i)),r,r*(1.806f-.081f*i),r*.298f,p,14);
}
inline void dataPlug(Geo& g,T t){
    // 两排九针 D-sub，防错梯形、压铆边、两根滚花锁杆和尾端应力护套。
    g.box(t*P(0,0,-.323f),{.726f,.364f,.641f},gray,.068f);
    g.box(t*P(0,0,-.329f),{.743f,.041f,.552f},metal,.013f);
    g.box(t*P(0,0,-.047f),{.815f,.371f,.095f},casing,.023f);
    g.box(t*P(0,0,.012f),{.817f,.353f,.029f},rim,.01f);
    vector<V2> d={{-.236f,.131f},{-.267f,.103f},{-.214f,-.107f},{-.187f,-.131f},
                  {.187f,-.131f},{.214f,-.107f},{.267f,.103f},{.236f,.131f}};
    g.extrude(d,t*P(0,0,.037f),.039f,insulator);
    for(int k=0;k<8;k++){
        V a={d[k].x,d[k].y,.108f},b={d[(k+1)%8].x,d[(k+1)%8].y,.108f};
        g.box(t*P((a+b)*.5f)*RZ(atan2f(b.y-a.y,b.x-a.x)),{len(b-a),.016f,.161f},rim);
        g.box(t*P((a+b)*.5f)*P(0,0,.078f)*RZ(atan2f(b.y-a.y,b.x-a.x)),{len(b-a),.026f,.013f},rim,.003f);
    }
    for(int row=0;row<2;row++)for(int j=0;j<5-row;j++){
        T h=t*P((j-2+row*.5f)*.093f,.046f-row*.094f,.104f);
        g.ring(h*P(0,0,-.044f),.011f,.026f,.011f,dark,10);
        cap(g,h,.011f,.11f,copper,8);
        g.rod(h.pt(Z*.051f),h.pt(Z*.061f),.011f,copper,8,.52f);
    }
    for(float s:{-1.f,1.f}){
        T axis=t*P(s*.339f,0,0);
        cap(g,axis*P(0,0,.081f),.023f,.164f,metal);
        g.ring(axis*P(0,0,.029f),.029f,.061f,.025f,metal,16,.004f);
        g.ring(axis*P(0,0,.043f),.023f,.047f,.019f,rim,6,.003f);
        g.curve([&](float u){return axis.pt(polar(u*8*tau)*.023f+Z*(.053f+.106f*u));},.004f,rim,96,5);
        cap(g,axis*P(0,0,-.497f),.083f,.611f,casing);
        for(int j=0;j<15;j++)g.box(axis*RZ(tau*j/15)*P(0,.086f,-.67f),{.012f,.016f,.247f},gray);
        for(int i=0;i<2;i++)g.ring(axis*P(0,0,-.524f-.272f*i),.076f,.092f,.016f,rim,16);
        screw(g,axis*P(0,0,-.81f)*RY(piF),.061f,.3f*s);
    }
    for(int k=0;k<4;k++)g.box(t*P(0,.184f,-.176f-.053f*k),{.397f,.017f,.022f},casing,.005f);
    auto top=t*P(0,.183f,-.46f)*RX(-piF*.5f);
    lab::work::print(g,top,.381f,.14f,gray.shade(.72f));
    lab::work::print(g,top*P(0,0,.001f),.367f,.126f,gray);
    lab::work::label(g,top*P(0,0,.002f),"DE-9",.066f,pale,.14f);
    cableBoot(g,t*P(0,0,-.618f),.065f,gray);
}
inline void mainsPlug(Geo& g,T t){
    g.box(t*P(0,0,-.253f),{.501f,.324f,.521f},pale,.091f);
    g.box(t*P(0,0,-.041f),{.55f,.357f,.095f},casing,.035f);
    g.box(t*P(0,0,-.228f),{.511f,.024f,.346f},gray);
    for(float s:{-1.f,1.f}){
        T pin=t*P(s*.127f,0,0);
        g.box(pin*P(0,0,.032f),{.042f,.145f,.056f},gray,.005f);
        g.box(pin*P(0,0,.176f),{.031f,.131f,.273f},rim,.01f);
        cap(g,pin*P(s*.015f,0,.248f)*RY(s*piF*.5f),.03f,.003f,metal);
    }
    for(int j=0;j<3;j++)g.box(t*P(0,.165f,-.15f-j*.046f),{.305f,.018f,.021f},casing,.005f);
    auto label=t*P(0,.1628f,-.336f)*RX(-piF*.5f);
    lab::work::print(g,label,.32f,.114f,casing);
    lab::work::print(g,label*P(0,0,.0009f),.305f,.106f,pale.shade(.90f));
    lab::work::label(g,label*P(0,0,.0018f),"7A 125V",.044f,clay,.158f);
    for(float s:{-1.f,1.f}){
        for(int j=0;j<7;j++){
            T f=t*P(s*.127f,.066f,.105f+.027f*j)*RX(-piF*.5f);
            lab::work::scuff(g,f*RZ(.2f*rnd(j+23)),.003f,.022f,j%2?metal:rim.shade(.67f));
        }
    }
    cableBoot(g,t*P(0,0,-.458f),.062f,casing);
}
inline void benchWear(Geo& g){
    // 深压主线和浅压副线焊在同一张垫面上。修理区两厘米一格，常用位置的油墨已磨薄。
    using lab::work::print;
    T b=P(-1.35f,.00052f,5.87f)*RX(-piF*.5f);
    auto stripe=[&](T base,float len,int axis){
        for(int j=0;j<16;j++){
            float u=(j+.5f)/16-.5f;
            T t=base*P(u*len,0,0);
            float f=.69f+.26f*rnd(137*j+axis*79);
            bool major=axis%5==0;
            float w=major?.0084f:.0057f;
            print(g,t,len/16,w,mat.shade(1.f+f*(major?.42f:.25f)));
            if(major)print(g,t*P(0,-.0076f,0),len/16,.0052f,mat.shade(.80f));
        }
    };
    for(int i=-15;i<=15;i++)stripe(b*P(.4f*i,.8f,.00013f)*RZ(.5f*piF),7.2f,i);
    for(int i=-7;i<=11;i++)stripe(b*P(0,.4f*i,0),12.f,i);
    for(int sign:{-1,1}){
        auto t=b*P(0,sign<0?-2.874f:4.474f,.00023f);
        print(g,t,12.f,.014f,mat.shade(.61f));
        print(g,t*P(0,.012f,0),12.f,.007f,mat.shade(1.57f));
        for(int j=-149;j<=149;j++){
            float h=(j%10==0)?.082f:(j%5==0)?.058f:.031f;
            print(g,t*P(.04f*j,sign*(.024f+h*.5f),0),.006f,h,mat.shade(1.6f));
        }
    }
    // 插头在桌面反复拖动，沿同一方向留下发青的擦白与压黑，断续的弧线成束。
    for(int k=0;k<48;k++){
        T center=b*P((k%2?1:-1)*(.73f+1.68f*rnd(891+k)),rnd(k+231)*3.24f-1.33f,.00068f)
                     *RZ((rnd(k+53)-.5f)*1.92f);
        for(int j=0;j<3;j++){
            T p=center*P(.063f*rnd(680+k*5+j),.011f*j,.00007f*j);
            auto worn=mat.shade(j==1?1.39f:(k%2?.67f:.78f));
            worn.rough=.44f+.21f*rnd(k*9+j+311);
            lab::work::scuff(g,p,.004f+.004f*rnd(745+j*k),.053f+.54f*rnd(879+j*k),worn);
        }
    }
    for(int j=0;j<6;j++){
        auto f=b*P(j%2?1.63f:-1.97f,(j/2)*.82f-.9f,.00081f);
        for(int i=0;i<69;i++){
            float a=.094f*i,rr=.357f+.197f*j+.008f*rnd(i+397);
            if(rnd(i+27*j)<.61f)continue;
            T u=f*RZ(a)*P(rr,0,0)*RZ(piF*.5f);
            lab::work::scuff(g,u,.004f+.008f*rnd(i+156),rr*.101f,mat.shade(i%4?.72f:1.42f));
        }
    }
    for(int i=0;i<258;i++){
        T f=b*P(-2.67f+5.34f*rnd(i+239),-1.61f+3.41f*rnd(i+1295),.0012f)*RZ(5*rnd(i+23));
        lab::work::scuff(g,f,.002f+.008f*rnd(i+675),.007f+.021f*rnd(i+169),
                        i%7?mat.shade(i%3?.42f:2.f):gray);
    }
}
inline Geo tabletop(){
    Geo g;
    g.block({0,-.423f,1.365f},{31.53f,.729f,18.991f},beech,.102f);
    g.block({0,-.031f,1.23f},{29.87f,.062f,17.577f},mat,.024f);
    benchWear(g);
    g.block({0,-.287f,10.839f},{31.385f,.351f,.099f},metal,.027f);
    g.block({0,-.281f,10.876f},{31.179f,.229f,.059f},rubber);
    for(float y:{-.408f,-.158f})g.block({0,y,10.896f},{31.248f,.035f,.053f},rim);
    for(int j=-5;j<=5;j++)screw(g,P(j*2.96f,-.281f,10.91f),.045f,.61f*j);
    Random r{903};
    for(int i=0;i<148;i++){
        float x=r.f(-14.f,14.f),z=r.f(10.065f,10.72f);
        g.block({x,-.0575f,z},{r.f(.51f,2.3f),.004f,r.f(.005f,.016f)},i%3?stripe:beech.shade(1.14f));
    }
    for(float s:{-1.f,1.f}){
        for(float z:{-7.25f,9.87f}){
            g.block({14.61f*s,-7.446f,z},{.798f,13.327f,.865f},metal,.044f);
            g.block({14.61f*s,-1.038f,z},{1.562f,.571f,1.452f},rim,.069f);
            g.block({14.61f*s,-14.289f,z},{.861f,.487f,.903f},rubber,.07f);
        }
        g.block({14.61f*s,-1.721f,1.32f},{.516f,1.883f,17.977f},metal);
        T earth=P(14.441f*s,.022f,9.273f)*RX(-piF*.5f);
        cap(g,earth,.149f,.06f,rim,18);screw(g,earth*P(0,0,.041f),.081f,.23f*s);
        // 键盘自带倾角，前后脚垫支撑高度不同。
        g.block({s*2.558f,.0135f,2.751f},{.51f,.027f,.083f},rubber,.004f);
        g.block({s*2.558f,.196f,.951f},{.414f,.392f,.193f},rubber,.021f);
    }
    // 胶垫的细小划痕以成组擦痕出现，镜头正下方只留零星短划。
    for(int i=0;i<184;i++){
        float x=r.f(-12.81f,12.81f),z=r.f(-4.f,9.78f);
        int marks=1+int(3*r.f());
        float a=r.f(-1.33f,1.33f);
        for(int j=0;j<marks;j++){
            T t=P(x,.001f,z)*RY(a+.041f*r.s())*P(.036f*r.s(),0,.012f*j);
            float w=r.f(.023f,.294f);
            g.facet(t.pt(-X*w),t.pt(Z*r.f(.003f,.009f)),t.pt(X*w),mat.shade(i%3?.82f:1.29f),Y);
        }
    }
    // 经常拖动插头的位置留下两道不连续弧痕。极细的磨痕用窄三角形收尾。
    for(int j=0;j<3;j++)for(int i=0;i<37;i++){
        float a=r.f(-.63f,1.34f),radius=r.f(1.19f,1.224f);
        V pivot=j==0?V{-3.612f,.001f,6.953f}:j==1?V{.189f,.001f,5.814f}:V{-5.312f,.001f,1.564f};
        V p=pivot+spin(a+piF*j)*radius,q=pivot+spin(a+piF*j+.007f+.043f*r.f())*radius;
        V d=spin(a+piF*j)*r.f(.004f,.011f);
        g.facet(p-d,p+d,q,mat.shade(i%4?.69f:1.57f),Y);
    }
    return g;
}
inline Geo foreground(){
    Geo g;
    T data=P(-3.394f,.191f,5.229f)*RY(.761f);
    dataPlug(g,data);
    cord(g,{data.pt(-Z*.846f),data.pt(-Z*1.072f),V{-4.32f,.115f,4.429f},
        V{-4.312f,.071f,3.823f},V{-3.288f,.068f,3.805f},V{-2.692f,.068f,4.242f},
        V{-2.594f,.073f,4.711f},V{-3.308f,.084f,4.694f},V{-4.111f,.237f,3.90f},
        V{-4.43f,.213f,3.486f},V{-4.947f,.069f,3.049f},
        V{-5.524f,.067f,4.555f},V{-6.427f,.069f,5.461f},
        V{-7.23f,.067f,6.357f}},.064f,gray);
    g.curve([](float u){
        float a=tau*2.785f*u;
        return V{-8.711f+1.481f*cosf(a),.067f+.426f*u,6.357f+1.542f*sinf(a)};
    },.064f,gray,159,10);
    cord(g,{V{-8.388f,.493f,4.852f},V{-7.436f,.52f,5.11f},V{-6.973f,.402f,6.779f},
        V{-7.141f,.067f,8.78f},V{-11.233f,.067f,8.169f},V{-11.176f,.067f,1.941f},
        V{-11.211f,1.443f,-.818f},V{-10.821f,1.481f,-1.491f}},.064f,gray);
    T plug=P(.361f,.179f,6.475f)*RY(-1.026f);
    mainsPlug(g,plug);
    cord(g,{plug.pt(-Z*.71f),plug.pt(-Z*.927f),V{1.45f,.072f,5.887f},V{1.661f,.067f,5.386f},
        V{1.477f,.067f,4.116f},V{2.927f,.067f,3.536f},V{4.917f,.067f,4.333f},
        V{4.453f,.067f,6.76f},V{4.229f,.069f,7.521f},V{3.528f,.069f,8.64f},
        V{1.346f,.066f,9.241f},V{1.437f,.066f,10.112f},V{1.461f,.027f,10.926f},
        V{1.463f,.013f,11.09f},V{1.421f,-.838f,11.142f},V{1.461f,-9.761f,11.168f},V{1.462f,-14.44f,11.204f},
        V{2.026f,-14.46f,11.802f},V{3.941f,-14.46f,16.19f}},.061f,rubber);
    return g;
}
inline Geo surround(){
    Geo g;
    // 窗洞保持贯通，薄百叶只落到上半扇，下面留出大片真实天空。
    g.block({0,-15.089f,0},{62,1.103f,56},shade);
    g.block({-26.48f,10,0},{1,50,52},wall);
    g.block({26.48f,10,0},{1,50,52},wall);
    g.block({0,-6.375f,-14.36f},{52,16.43f,.97f},wall);
    g.block({0,29.062f,-14.36f},{52,13.88f,.97f},wall);
    g.block({-23.252f,11.981f,-14.36f},{5.496f,20.33f,.97f},wall);
    g.block({13.625f,11.981f,-14.36f},{24.75f,20.33f,.97f},wall);
    g.block({0,-13.92f,-13.814f},{52,1.189f,.149f},gray);
    for(float y:{1.998f,22.061f})g.block({-9.625f,y,-13.58f},{22.7f,.434f,1.701f},casing,.037f);
    g.block({-9.625f,1.882f,-12.57f},{23.191f,.487f,.642f},beech,.031f);
    for(float x:{-20.395f,-9.625f,1.146f}){
        g.block({x,12,-13.935f},{.434f,20.192f,1.228f},metal);
        g.block({x,12,-13.283f},{.288f,20.117f,.217f},rim);
        for(int j=0;j<4;j++)screw(g,P(x,2.61f+6.283f*j,-13.171f),.047f,1.41f*j);
    }
    g.block({-9.625f,21.517f,-12.542f},{22.4f,.767f,1.127f},rim,.07f);
    g.block({-9.601f,11.746f,-13.718f},{21.608f,.211f,.465f},metal);
    for(int k=0;k<27;k++){
        T tr=P(-9.625f,20.914f-k*.496f,-12.601f)*RX(-.423f-.014f*cosf(k*.782f));
        g.box(tr,{22.094f,.039f,.626f},k%4?casing:clay);
        for(float d:{-1.f,1.f})
            g.box(tr*P(0,-.026f,.302f*d)*RX(d*.218f),{22.094f,.024f,.09f},pale);
    }
    g.block({-9.625f,7.675f,-12.674f},{22.25f,.193f,.832f},rim,.025f);
    for(float x:{-19.192f,-11.042f,-.18f})for(float z:{-12.208f,-12.984f})
        g.rod({x,7.626f,z},{x,21.561f,z},.016f,pale,6);
    for(float x:{.716f,.817f}){
        g.rod({x,21.35f,-12.24f},{x-.394f,5.489f,-11.939f},.017f,clay,6);
        cap(g,P(x-.394f,5.386f,-11.939f)*RX(.5f*piF),.079f,.225f,gray);
    }
    // 灰墙上固定的外走线盒、未用插座和墙脚接线槽。
    for(float x:{-23.58f,3.64f,22.67f}){
        g.block({x,1.568f,-13.774f},{.454f,28,.256f},shade);
        for(int j=-2;j<=3;j++)g.block({x,4.37f*j,-13.566f},{.61f,.19f,.227f},metal);
        g.block({x,4.144f,-13.576f},{1.633f,2.409f,.466f},casing,.086f);
        for(int j=0;j<2;j++){
            float y=3.762f+j*.839f;
            g.block({x,y,-13.317f},{1.016f,.704f,.088f},pale,.07f);
            for(float s:{-1.f,1.f})g.block({x+s*.129f,y,-13.269f},{.042f,.203f,.013f},dark);
        }
        for(float s:{-1.f,1.f})screw(g,P(x,4.149f+s*1.016f,-13.324f),.064f,s*.2f);
    }
    g.block({0,-2.217f,-13.552f},{52,.714f,.278f},gray);
    return g;
}
inline Geo rack(){
    Geo g;
    // 四根冲孔角铁和带折边层板。层间给电源线和背板伸出的插头留出缝隙。
    for(float x:{-5.44f,5.44f})for(float z:{-2.131f,2.131f}){
        g.block({x,1.301f,z},{.326f,31.451f,.109f},metal,.022f);
        g.block({x+copysignf(.144f,x),1.301f,z-copysignf(.167f,z)},{.091f,31.451f,.388f},metal);
        if(z>0)for(int j=-25;j<30;j++)g.block({x,.571f*j,z+.059f},{.078f,.162f,.022f},dark);
        g.block({x,-14.322f,z},{.584f,.43f,.691f},rubber);
    }
    for(int j=-2;j<4;j++){
        float y=.591f+5.21f*j;
        g.block({0,y,0},{11.11f,.154f,4.229f},gray);
        g.block({0,y-.091f,2.111f},{11.28f,.318f,.199f},rim);
        for(float x:{-5.44f,5.44f})screw(g,P(x,y-.091f,2.221f),.092f,.7f*x);
    }
    for(float s:{-1.f,1.f})g.line({-5.42f,s*14.07f,-2.176f},{5.42f,-s*14.07f,-2.176f},.154f,.119f,metal);
    return g;
}
inline Geo backPanel(int style){
    Geo g;
    Paint paint=style==0?casing:style==1?metal:gray;
    g.block({0,1.507f,0},{4.878f,2.796f,3.61f},paint,.116f);
    g.block({0,1.476f,1.789f},{4.793f,2.511f,.114f},rim,.06f);
    g.block({0,1.458f,1.846f},{4.574f,2.344f,.039f},metal);
    for(float s:{-1.f,1.f}){
        for(float z:{-1.334f,1.334f})g.block({s*1.826f,.076f,z},{.527f,.152f,.372f},rubber);
        for(float y:{.448f,2.482f})screw(g,P(s*2.181f,y,1.878f),.075f,s*y);
        for(int j=0;j<15;j++)g.block({2.442f*s,1.334f,-.542f+.118f*j},{.022f,.915f,.039f},dark);
    }
    if(style!=1){
        T hub=P(-.983f,1.469f,1.879f);
        cap(g,hub,.871f,.031f,dark,32);
        for(int j=0;j<5;j++)g.box(hub*RZ(j*tau/5)*P(.47f,0,.03f)*RZ(.273f),{.676f,.249f,.022f},gray);
        for(int k=1;k<=6;k++)g.torus(hub*P(0,0,.081f),.131f*k,.016f,rim,30,5);
        for(int k=0;k<3;k++)g.box(hub*P(0,0,.096f)*RZ(k*piF/3),{1.716f,.031f,.026f},rim);
        cap(g,hub*P(0,0,.102f),.184f,.069f,metal);
    }else{
        for(int k=0;k<7;k++){
            g.block({-1.084f,.604f+.282f*k,1.898f},{1.937f,.179f,.116f},dark);
            g.block({-1.084f,.646f+.282f*k,1.948f},{1.937f,.119f,.117f},rim);
        }
    }
    g.block({1.177f,1.619f,1.878f},{1.73f,1.641f,.057f},paint);
    for(int j=0;j<3;j++){
        T jack=P(.784f,1.049f+.501f*j,1.929f);
        g.box(jack,{.756f,.318f,.077f},metal,.046f);
        g.box(jack*P(0,0,.043f),{.57f,.199f,.054f},j==1?insulator:rubber,.039f);
        for(int k=0;k<5;k++)g.box(jack*P(.079f*(k-2),0,.071f),{.038f,.046f,.01f},rim);
        g.box(jack*P(.862f,0,.016f),{.519f,.243f,.114f},dark);
        g.box(jack*P(.862f,.066f,.076f),{.491f,.084f,.018f},gray);
    }
    for(int i=0;i<8;i++)g.block({.454f+.196f*i,.591f,1.88f},{.119f,.044f,.033f},i==style?power:dark);
    return g;
}
inline Geo feeds(){
    Geo g;
    g.block({-5.432f,.358f,-6.659f},{5.94f,.68f,1.098f},casing,.119f);
    g.block({-5.432f,.326f,-6.659f},{5.955f,.052f,1.112f},gray,.024f);
    for(int i=0;i<5;i++){
        float x=-7.249f+i*.957f;
        g.block({x,.701f,-6.659f},{.832f,.074f,.809f},pale,.032f);
        for(float d:{-1.f,1.f})g.block({x+d*.128f,.739f,-6.659f},{.042f,.013f,.157f},dark);
        if(i==2||i==4)mainsPlug(g,P(x,.745f,-6.659f)*RX(.5f*piF));
    }
    g.block({-8.007f,.704f,-6.659f},{.461f,.098f,.623f},rubber,.041f);
    g.box(P(-8.007f,.756f,-6.659f)*RX(.117f),{.377f,.134f,.5f},orange,.044f);
    cord(g,{V{-8.28f,.336f,-6.663f},V{-9.624f,.159f,-6.721f},V{-9.848f,.112f,-7.795f},
        V{-9.742f,-.192f,-9.057f},V{-9.742f,-2.21f,-10.557f},V{-9.746f,-2.21f,-13.513f}},.09f,casing);
    // 两只台式设备各有一根交流线，末端接入后盖；示波器前面两根同轴线独立走向桌边。
    cord(g,{V{-3.421f,1.398f,-6.659f},V{-3.418f,2.26f,-6.659f},V{-2.191f,1.891f,-6.62f},
        V{-2.224f,.38f,-6.121f},V{-1.882f,.72f,-5.157f},V{-1.91f,.724f,-4.436f}},.067f,rubber);
    g.block({-1.91f,.724f,-4.527f},{.484f,.353f,.311f},rubber,.033f);
    auto osc=scopeRig();
    V port=osc.pt({1.63f,0,-1.624f});
    cord(g,{V{-5.335f,1.398f,-6.659f},V{-5.332f,2.818f,-6.681f},V{-2.553f,2.211f,-7.08f},
        V{-.356f,.088f,-7.172f},V{3.629f,.073f,-6.734f},V{6.437f,.073f,-5.224f},
        V{9.921f,.073f,-5.371f},port-Z*1.312f,port},.069f,rubber);
    g.box(P(port)*RY(-.246f),{.442f,.366f,.332f},dark,.029f);
    for(int i=0;i<2;i++){
        T tip=osc*P(-.72f+1.13f*i,-1.555f,1.171f);
        cap(g,tip,.138f,.317f,rim,16);
        g.ring(tip*P(0,0,.053f),.135f,.163f,.193f,metal,32,.008f);
        for(int j=0;j<28;j++)
            g.box(tip*RZ(tau*j/28)*P(.163f,0,.055f),{.012f,.016f,.132f},rim);
        for(int j:{-1,1})g.ring(tip*P(0,0,.055f+.079f*j),.152f,.169f,.019f,rim,24);
        g.ring(tip*P(0,0,.19f),.063f,.129f,.098f,i?insulator:rust,16);
        cableBoot(g,tip*P(0,0,.225f)*RY(piF),.063f,rubber);
        cord(g,{tip.pt(Z*.459f),tip.pt(Z*.879f),V{7.89f+i,.119f,2.335f+i*.375f},
            V{10.693f,.058f+.184f*i,2.4f+1.263f*i},V{12.343f,.059f+.16f*i,3.776f+1.551f*i},
            V{11.848f,.059f,6.992f+i},V{9.662f,.081f,7.036f+i}},.054f,rubber);
        T probe=P(9.662f,.091f,7.036f+i)*RY(-piF*.5f);
        cap(g,probe*P(0,0,.518f),.082f,1.061f,rubber);
        cap(g,probe*P(0,0,.857f),.091f,.153f,i?insulator:rust);
        g.rod(probe.pt(Z*1.017f),probe.pt(Z*1.295f),.069f,gray,10,.23f);
        g.rod(probe.pt(Z*1.278f),probe.pt(Z*1.437f),.014f,rim,8,.16f);
    }
    return g;
}
inline Geo loom(){
    Geo g;
    for(int j=0;j<5;j++)for(int i=0;i<3;i++){
        float h=.668f+5.21f*(j-1);
        V p=V{(j%2?2.66f:-2.66f)+.784f,h+1.049f+.501f*i,1.995f};
        V q=V{(j%2?-2.66f:2.66f)+1.646f,h+1.049f+.501f*(2-i),1.995f};
        cord(g,{p,p+Z*.345f,V{p.x,h-.297f-.552f*i,2.69f},V{0,h-.761f-.5f*i,2.704f},
            V{q.x,h-.68f+.336f*i,2.634f},q+Z*.51f,q},.048f,i==2?clay:rubber);
        for(V end:{p,q})g.block(end,{.4f,.211f,.314f},dark,.035f);
    }
    return g;
}
} // namespace work
inline void build(Cast& c){
    using namespace work;
    c.make("rm13_table",tabletop());c.make("rm13_small",foreground());
    c.make("rm13_walls",surround());c.make("rm13_rack",rack());c.make("rm13_cord",feeds());
    c.make("rm13_loom",loom());
    for(int i=0;i<3;i++)c.make("rm13_panel"+std::to_string(i),backPanel(i));
    Geo dust;
    for(float s:{-1.f,1.f})for(int j=0;j<4;j++)
        dust.facet(polar(j*piF*.5f),polar((j+1)*piF*.5f),s*Z,lit(rgb(0xc9d8cf),.58f),Z*s);
    c.make("rm13_dust",std::move(dust));
}
inline void set(Cast& c,T root,float time,float lamp){
    auto show=[&](const string& name,T local=T{},float f=1){
        c.show("rm13_"+name,root*local,W,sat(lamp)*f);
    };
    show("table");show("small");show("walls");show("cord");
    show("panel0",P(-11.605f,0,-3.523f));
    T shelf=P(11.014f,0,-10.771f);
    show("rack",shelf);show("loom",shelf);
    for(int k=0;k<5;k++)for(int side:{-1,1}){
        int model=(k+side+1)%3;
        show("panel"+std::to_string(model),shelf*P(2.66f*side,.668f+5.21f*(k-1),0),.59f+.29f*sq(sinf(time+k*3.04f)));
    }
    Random dust{3914};
    for(int j=0;j<256;j++){
        V p={dust.f(-14,2),dust.f(.48f,11.64f),dust.f(-9.561f,3.571f)};
        float a=dust.f(0,tau)+.487f*time;
        p+=V{.64f*sinf(a),.357f*cosf(.763f*a),.13f*cosf(a)};
        float r=dust.f(.002f,.012f);
        show("dust",P(p)*S(r),.12f+.68f*sq(cosf(a)));
    }
}
} // namespace room
