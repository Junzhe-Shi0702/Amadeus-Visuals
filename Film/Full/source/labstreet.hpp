#pragma once
#include "../source/rain.hpp"
#include "weatherplay.hpp"
#include "../source/letterpress.hpp"
#include "../../source/room.hpp"

// 36　世界坐标沿用街市。楼体坐标的 +Z 通往后墙；从主街拐入支巷沿 -X 行进。
// 既有西排第一栋楼止于 z=8，檐口与新楼之间留约五米，不挪旧街的店铺。
namespace blocklab {
constexpr float floor2=3.195f, ceiling=5.824f, width=5.82f, back=6.27f;
constexpr float inner=1.798f, deskX=-2.463f, frontage=13.218f;
constexpr float entryX=2.47f;
inline T site(){return P(-11.74f,-11.868f,frontage);}
inline T roomRoot(){return site()*P(deskX,floor2+.726625f,.74225f)*S(.05f);}
inline T entranceRoot(){return site()*P(entryX,0,0);}
inline T corridor(){return site()*P(inner,floor2,.969f);}
inline T windowRoot(){return roomRoot()*P(-9.625f,12,-13.88f);}
inline T avenueFace(){return site()*P(5.514f,3.516f,-.974f)*RY(piF*.5f);}

namespace detail {
const Paint mortar{rgb(0x747b6e),.745f,.021f,0,Stone},paint{rgb(0x9ea99c),.66f,.068f,0,Stone};
const Paint jade{rgb(0x36685c),.36f,.279f,0,Alloy},dark{rgb(0x263034),.491f,.33f};
const Paint tile{rgb(0xa0744d),.55f,.093f,0,Stone},wood{rgb(0x804932),.46f,.14f,0,Rock};
const Paint white{rgb(0xb6beae),.409f,.06f,0,Shell},gum{rgb(0x252227),.732f,.028f};
const Paint copper{rgb(0xac6332),.366f,.632f,0,Alloy},blue{rgb(0x1b405b),.448f,.193f};
const Paint tin{rgb(0x85827b),.391f,.691f,0,Alloy},nickel{rgb(0xbcbdb1),.236f,.873f,0,Alloy};
const Paint wine{rgb(0xa63320),.48f,.174f},lemon{rgb(0xd5a042),.493f,.12f},teal{rgb(0x368785),.441f,.076f};
const Paint paper{rgb(0xefe7c8),.631f,.019f},lamp=lit(rgb(0xffd799),2.36f),cool=lit(rgb(0xc9f3ff),1.761f);
const Paint rubber{rgb(0x161a1b),.69f,.026f},steelBlue{rgb(0x46555e),.352f,.46f,0,Alloy};
const Paint book[]={blue,white,jade,wood,lemon,teal,dark,wine,paper,tin};
inline T up(V p){return P(p)*RX(-piF*.5f);}
inline T outward(float x,float y,float z){return P(x,y,z)*RY(piF);}
inline void bolt(Geo& g,T t,float radius){
    g.disc(t,radius,radius*.5f,nickel,10);
    g.box(t*P(0,0,radius*.266f)*RZ(.31f),{radius*1.562f,radius*.204f,radius*.086f},gum);
}
inline void cable(Geo& g,V a,V b,float sag,float r,Paint m=gum){
    g.curve([&](float u){return mix(a,b,u)-Y*(4.f*sag*u*(1.f-u));},r,m,24,6);
}
inline void beam(Geo& g,V a,V b,float w,float h,Paint m){
    V center=(a+b)*.5f,axis=unit(b-a);
    V v=unit(cross(axis,X));
    g.box(T{X,v,axis,center},{w,h,len(a-b)},m,.003f);
}
inline void slab(Geo& g,float x0,float x1,float z0,float z1,float y,float h,Paint m){
    g.block({.5f*(x0+x1),y-h*.5f,.5f*(z0+z1)},{x1-x0,h,z1-z0},m);
}
inline void panel(Geo& g,T frame,float w,float h,Paint color,float depth=.084f){
    // 局部 +Z 为牌面法线，文字面位于 z=0。
    g.box(frame*P(0,0,-depth*.574f),{w+.06f,h+.06f,depth},dark,.01f);
    g.box(frame*P(0,0,-.012f),{w,h,.022f},color,.005f);
    for(float s:{-1.f,1.f}){
        g.box(frame*P(0,s*(h*.5f+.014f),-.001f),{w+.062f,.023f,.024f},tin,.004f);
        g.box(frame*P(s*(w*.5f+.012f),0,-.001f),{.02f,h,.024f},tin,.003f);
        for(float y:{-.38f,.38f})bolt(g,frame*P(s*(w*.5f+.012f),h*y,.013f),.0067f);
    }
}
inline void framedWindow(Geo& g,T r,float w,float h,int count,bool blinds=false){
    for(float s:{-1.f,1.f}){
        g.box(r*P(0,s*h*.5f,.025f),{w+.068f,.067f,.184f},steelBlue,.006f);
        g.box(r*P(0,s*h*.5f,.118f),{w+.094f,.041f,.023f},tin,.003f);
    }
    for(int j=0;j<=count;j++){
        float x=w*(float(j)/count-.5f);
        g.box(r*P(x,0,.032f),{.051f,h,.116f},dark,.004f);
        g.box(r*P(x,0,.096f),{.027f,h,.018f},tin,.002f);
        for(float y:{-.472f,.472f})bolt(g,r*P(x,y*h,.106f),.0062f);
    }
    if(blinds)for(int j=0;j<14;j++){
        g.box(r*P(0,h*.41f-.043f*j,-.076f)*RX(.548f),{w-.039f,.004f,.061f},j%5?white:paint);
    }
}
inline Geo shell(){
    Geo g;
    slab(g,-width,width,0,back,0,.137f,mortar);
    // 楼梯靠在实验室隔墙外侧，楼板开口对应直梯水平投影。
    const float left=entryX-.585f,right=entryX+.585f;
    slab(g,-width,left,0,back,floor2,.178f,mortar.shade(.431f));
    slab(g,left,right,0,.318f,floor2,.178f,paint);
    slab(g,left,right,4.355f,back,floor2,.178f,paint);
    slab(g,right,width,0,back,floor2,.178f,paint);
    slab(g,-width-.108f,width+.108f,-.127f,back+.123f,ceiling+.184f,.184f,mortar);
    g.block({0,ceiling*.5f,back-.065f},{2*width,ceiling,.13f},paint);
    for(float side:{-1.f,1.f}){
        g.block({side*(width-.061f),ceiling*.5f,back*.5f},{.122f,ceiling,back},mortar);
        g.block({side*(width-.043f),ceiling+.31f,back*.5f},{.174f,.291f,back},mortar);
        g.block({side*(width-.043f),ceiling+.46f,back*.5f},{.197f,.026f,back+.12f},tin);
        g.block({0,ceiling+.318f,back*.5f+side*(back*.5f-.035f)},{2*width,.29f,.182f},mortar);
        g.block({0,ceiling+.466f,back*.5f+side*(back*.5f-.035f)},{2*width+.112f,.027f,.204f},tin);
        g.block({side*(width-.182f),2.912f,.066f},{.212f,5.824f,.245f},paint);
    }
    // 楼下工房与敞开的窄楼梯分开，工房左侧留有真正的顾客入口。
    g.block({-.271f,1.512f,back*.5f},{.142f,3.024f,back},mortar);
    g.block({-3.062f,2.658f,.047f},{5.479f,.711f,.144f},paint);
    g.block({2.77f,2.763f,.044f},{6.01f,.518f,.117f},mortar);
    for(float x:{-5.61f,-1.748f,-.422f})g.block({x,1.206f,.049f},{.105f,2.418f,.178f},jade,.008f);
    g.block({-3.716f,.233f,.056f},{3.832f,.466f,.146f},jade);
    framedWindow(g,outward(-3.701f,1.387f,.059f),3.791f,1.796f,3);
    // 可滑门停在左半边，门槛和上轨仍横跨洞口。
    for(float y:{.008f,2.252f})g.block({-1.693f,y,-.053f},{2.423f,.016f,.084f},tin,.003f);
    framedWindow(g,outward(-2.338f,1.119f,-.089f),1.137f,2.193f,1);
    framedWindow(g,outward(-1.118f,1.119f,-.021f),1.112f,2.193f,1);
    g.rod({-1.889f,.761f,-.243f},{-1.889f,1.229f,-.243f},.016f,nickel,14);
    for(float y:{.771f,1.218f})g.rod({-1.889f,y,-.243f},{-1.807f,y,-.172f},.016f,nickel,10);
    // 原桌后窗占 x=deskX±1.30，窗台、压条和二十七条活动叶片的纵深不变。
    auto wall=[&](float x0,float x1,float y0,float y1){
        g.block({.5f*(x0+x1),floor2+.5f*(y0+y1),.059f},{x1-x0,y1-y0,.118f},paint);
    };
    wall(-width,-5.358f,0,2.629f);
    wall(-5.358f,deskX-1.30f,0,.82f);wall(-5.358f,deskX-1.30f,1.84f,2.63f);
    framedWindow(g,outward(-4.5605f,floor2+1.33f,.047f),1.552f,1.007f,2,true);
    wall(deskX-1.30f,deskX+1.30f,2.475f,2.63f);
    // 原布景外侧补金属泛水和接缝，开口尺寸完全相同。
    for(float x:{deskX-1.025f,deskX+.0625f})
        g.block({x,floor2+1.326f,-.016f},{.038f,1.042f,.041f},tin,.003f);
    for(float y:{.819f,1.835f})g.block({deskX-.48125f,floor2+y,-.046f},{1.182f,.044f,.128f},steelBlue,.004f);
    wall(deskX+1.30f,1.914f,0,2.63f);
    wall(1.914f,4.935f,0,.806f);wall(1.914f,4.935f,1.904f,2.63f);
    wall(4.935f,width,0,2.63f);
    framedWindow(g,outward(3.419f,floor2+1.355f,.042f),2.987f,1.061f,4,true);
    // 二层走廊里侧的门，全开后靠墙停住，身后是贯通的实验室。
    for(auto v:{V{.081f,.417f,2.629f},V{1.521f,back,2.629f},V{.417f,1.521f,.534f}}){
        g.block({inner,ceiling-.5f*v.z,.5f*(v.x+v.y)},{.134f,v.z,v.y-v.x},paint);
    }
    for(float z:{.439f,1.508f})g.block({inner,floor2+1.049f,z},{.18f,2.098f,.059f},jade,.004f);
    g.block({inner,floor2+2.095f,.965f},{.182f,.068f,1.147f},jade,.005f);
    g.block({inner,floor2+.006f,.965f},{.161f,.012f,1.057f},tin);
    T f=P(inner-.076f,floor2,1.482f)*RY(1.42f);
    g.box(f*P(0,1.035f,-.501f),{.047f,2.039f,1.006f},jade,.007f);
    g.box(f*P(.025f,1.366f,-.501f),{.012f,.711f,.794f},steelBlue,.003f);
    g.disc(f*P(.051f,1.013f,-.914f)*RY(piF*.5f),.046f,.087f,brass,21,.006f);
    for(int j=0;j<9;j++)g.box(f*P(.027f,.184f+.026f*j,-.506f),{.008f,.013f,.502f},dark);
    return g;
}
// 按几何范围提取既有窗墙，去掉原近景的临时侧墙和过宽底板。
inline Geo windowBay(const Geo& src){
    Geo g;
    vector<int> index(src.v.size(),-1);
    for(size_t j=0;j<src.v.size();j++){
        V p=src.v[j].p.xyz;
        if(p.z< -14.91f||p.z> -11.49f||p.y< -14.61f)continue;
        auto v=src.v[j];
        if(len(v.c.xyz-room::work::wall.c)<.0001f){
            v.c=to4(paint.c,float(paint.type));v.m.x=paint.rough;v.m.y=paint.metal;
        }
        index[j]=int(g.v.size());g.v.push_back(v);
    }
    for(size_t j=0;j<src.idx.size();j+=3){
        int a=index[src.idx[j]],b=index[src.idx[j+1]],d=index[src.idx[j+2]];
        if(a>=0&&b>=0&&d>=0)g.tri(a,b,d);
    }
    if(g.idx.empty())throw std::runtime_error("二层窗墙未闭合");
    return g;
}
inline Geo signs(){
    Geo g;
    // 连续卷篷由十三幅拼接的旧帆布组成，纵缝下垂；两侧滑轨把布边压在檐下。
    auto canvas=[](float x,float v){
        float y=2.792f-.431f*v-.024f*sinf(piF*v)*sq(sinf(x*5.831f));
        return V{x,y+.004f*sinf(x*22.184f)*v,-.123f-1.064f*v};
    };
    const Paint cloth{rgb(0x538c79),.662f,.041f,0,Fabric};
    for(int j=0;j<13;j++){
        float x=-5.682f+j*.531f;
        auto strip=[=](float u,float v){return canvas(x+.531f*u,v);};
        g.patch(strip,8,7,cloth.shade(.812f+.236f*rnd(671+j)));
        g.curve([&](float v){return strip(.003f,v);},.0043f,cloth.shade(.63f),13,5);
        auto lip=[&](float u,float v){
            return strip(u,1)+V{0,-.114f*v-.017f*sinf(piF*u)*v,.009f*sinf(piF*v)};
        };
        g.patch(lip,10,4,cloth.shade(.665f+.142f*rnd(821+j)));
        for(float v:{.066f,.93f})g.curve([&](float u){return lip(u,v);},.0041f,paint,17,5);
        for(int i=0;i<4;i++){
            float p=rnd(757+4*j+i);
            g.curve([&](float v){return strip(p,.652f+.34f*v)+.001f*Y;},.0016f,cloth.shade(.583f),7,4,.21f);
        }
    }
    g.rod({-5.738f,2.327f,-1.154f},{1.24f,2.327f,-1.154f},.026f,tin,12);
    for(float x:{-5.65f,-3.693f,-1.831f,-.452f,1.195f}){
        g.rod({x,1.894f,-.048f},{x,2.327f,-1.155f},.013f,iron,10);
        g.rod({x,2.729f,-.053f},{x,2.327f,-1.155f},.016f,iron,10);
        g.block({x,2.301f,-.112f},{.052f,.96f,.072f},tin,.005f);
        for(float h:{1.893f,2.729f})bolt(g,outward(x,h,-.155f),.013f);
    }
    // 将街面竖管留在窗框和外墙交接处。
    for(float x:{-5.559f,-.364f,5.091f}){
        float r=x>4?.045f:.028f;
        g.rod({x,.045f,-.097f},{x,6.313f,-.097f},r,x<0?tin:copper,15);
        for(int j=0;j<8;j++){
            V p={x,.163f+.777f*j,-.097f};
            g.disc(up(p),r+.007f,.028f,iron,16);
            g.block(p+Z*.044f,{.076f,.029f,.104f},iron);
        }
    }
    // 主街朝向的山墙配管，有支架才安装外机。
    for(float z:{.266f,.404f,3.419f,4.934f}){
        g.rod({5.925f,.01f,z},{5.925f,6.164f,z},z>.3f?.032f:.062f,iron,12);
        g.rod({5.925f,6.164f,z},{5.606f,6.164f,z},.032f,iron,12);
        for(int k=0;k<9;k++)g.block({5.849f,.225f+.733f*k,z},{.187f,.034f,.107f},tin,.003f);
    }
    for(float y:{1.409f,3.283f,4.421f}){
        T r=P(5.839f,y,1.061f)*RY(piF*.5f);
        panel(g,r,.714f,.647f,steelBlue,.042f);
        for(int i=0;i<11;i++)g.box(r*P(0,-.244f+.048f*i,.037f)*RX(.631f),{.696f,.039f,.058f},tin);
    }
    return g;
}
inline Geo lane(){
    Geo g;
    slab(g,-12.81f,7.352f,-5.218f,0,-.049f,.106f,mortar.shade(.461f));
    slab(g,5.811f,7.344f,0,5.496f,-.01f,.092f,mortar);
    slab(g,-10.23f,-5.805f,0,6.313f,-.02f,.091f,mortar);
    for(int row=0;row<6;row++)for(int col=0;col<55;col++){
        float x=-5.911f+.218f*col,z=-.109f-.218f*row;
        g.block({x,-.026f,z},{.215f,.053f,.215f},(row%3?tile:mortar).shade(.659f+.398f*rnd(row*60+col)),.003f);
    }
    for(int col=0;col<16;col++){
        float x=-5.725f+col*.758f;
        g.block({x,-.024f,-1.392f},{.743f,.061f,.149f},paint,.005f);
    }
    for(float z:{-1.507f,-4.741f})g.block({-.521f,-.045f,z},{13.51f,.013f,.119f},dark);
    for(float x:{-4.41f,-1.301f,1.811f,4.923f}){
        g.block({x,-.046f,-1.573f},{.417f,.023f,.252f},iron);
        for(int k=-5;k<=5;k++)g.block({x+.035f*k,-.032f,-1.573f},{.018f,.009f,.241f},gum);
    }
    g.disc(up(V{-2.335f,-.046f,-3.11f}),.319f,.024f,iron,36,.004f);
    for(int j=1;j<6;j++)g.torus(up(V{-2.335f,-.033f,-3.11f}),.052f*j,.0042f,tin,36,5);
    for(int j=0;j<14;j++){
        float a=tau*j/14;V pos={-2.335f,-.033f,-3.11f};
        g.rod(pos+spin(a)*.067f,pos+spin(a)*.242f,.0047f,tin,5);
    }
    // 支巷电杆与回路，在对街楼背靠墙，检修脚钉从二米开始。
    V pole={3.237f,-.043f,-4.589f};
    g.rod(pole,pole+Y*8.411f,.097f,mortar,18,.716f);
    for(int j=0;j<17;j++){
        V p=pole+Y*(2.103f+.31f*j);
        g.rod(p,p+X*(j%2?.212f:-.212f),.016f,iron);
    }
    for(int j=0;j<4;j++){
        V a=pole+Y*(5.94f+.469f*j);
        g.line(a-Z*.78f,a+Z*.78f,.051f,.072f,tin);
        for(float s:{-.614f,.614f}){
            V p=a+Z*s;
            for(int k=0;k<4;k++)g.disc(up(p+Y*(.078f+.02f*k)),.054f,.014f,white,12);
            g.rod(p,p+Y*.17f,.023f,tin);
            cable(g,p+Y*.166f,p+V{-13.71f,-.334f,.292f},.692f+.054f*j,j%2?.011f:.019f);
            cable(g,p+Y*.166f,p+V{4.34f,-.212f,.322f},.277f+.026f*j,.014f);
        }
        V stop={5.121f,5.298f+.088f*j,-.163f};
        cable(g,a,stop,.783f+.039f*j,.012f);
        g.rod(stop,stop+Z*.223f,.022f,tin);
    }
    g.disc(up(pole+Y*1.178f),.102f,.492f,lemon,18);
    for(int j=0;j<4;j++)g.disc(up(pole+Y*(1.011f+j*.113f)),.103f,.047f,gum,18);
    for(V end:{V{-13.71f,-.334f,.292f},V{4.34f,-.212f,.322f}}){
        V p=pole+end;
        g.rod({p.x,-.05f,p.z},{p.x,8.081f,p.z},.078f,mortar,15,.781f);
        for(int j=0;j<4;j++){
            V q=p+Y*(6.106f+.469f*j);
            g.rod(q-Z*.721f,q+Z*.721f,.026f,tin,8);
            for(float d:{-.614f,.614f})g.disc(up(q+Z*d),.044f,.065f,white,12);
        }
    }
    // 对面店铺的后门和卸货卷帘在开窗反打里重复出现。
    for(float x:{-3.221f,-.326f}){
        g.block({x,1.191f,-5.127f},{2.471f,2.474f,.123f},steelBlue);
        for(int j=0;j<34;j++)g.block({x,.027f+.068f*j,-5.053f},{2.293f,.055f,.034f},tin,.005f);
        g.block({x,2.387f,-5.031f},{2.619f,.183f,.266f},dark,.011f);
        g.block({x,2.323f,-4.891f},{1.492f,.031f,.024f},lamp,.007f);
    }
    for(float x:{1.049f,1.143f,2.276f}){
        g.rod({x,0,-5.038f},{x,6.81f,-5.038f},.032f,tin,12);
        for(int i=0;i<8;i++)g.block({x,.337f+.787f*i,-5.092f},{.087f,.032f,.201f},steelBlue);
    }
    g.block({1.716f,1.321f,-5.064f},{.926f,2.701f,.165f},jade);
    g.block({1.716f,1.66f,-4.973f},{.723f,.631f,.032f},blue);
    g.block({1.716f,2.416f,-4.923f},{.647f,.136f,.194f},lamp);
    g.disc(P(1.987f,.978f,-4.944f),.053f,.093f,tin,16);
    return g;
}
inline Geo shop(){
    Geo g;
    // 朝街玻璃柜。电视机由设备实例布置，背后留供维修的通道。
    g.block({-3.74f,.271f,.592f},{3.71f,.535f,.786f},wood,.013f);
    for(float h:{.544f,1.256f,1.961f}){
        g.block({-3.741f,h,.604f},{3.767f,.042f,.821f},tin,.004f);
        g.block({-3.741f,h-.024f,.187f},{3.769f,.049f,.018f},jade);
    }
    for(float x:{-5.585f,-4.34f,-3.114f,-1.884f})for(float z:{.191f,.997f})
        g.block({x,1.275f,z},{.035f,1.476f,.037f},tin);
    for(int k=0;k<3;k++){
        g.block({-3.79f,2.86f,1.251f+2.183f*k},{3.48f,.092f,.237f},dark,.009f);
        g.block({-3.79f,2.81f,1.251f+2.183f*k},{3.407f,.038f,.191f},lamp,.008f);
    }
    g.block({-2.786f,.841f,3.269f},{3.194f,.061f,.818f},wood,.009f);
    for(float x:{-4.259f,-1.312f})for(float z:{2.967f,3.573f})g.block({x,.414f,z},{.059f,.827f,.059f},dark);
    for(int j=0;j<6;j++){
        float x=-5.033f+.793f*j;
        g.block({x,1.123f,5.875f},{.764f,2.244f,.496f},steelBlue,.012f);
        for(int k=0;k<5;k++){
            g.block({x,.237f+.414f*k,5.62f},{.732f,.378f,.034f},tin,.006f);
            g.block({x,.276f+.414f*k,5.579f},{.167f,.024f,.042f},iron,.006f);
            g.block({x,.189f+.414f*k,5.595f},{.203f,.061f,.006f},paper);
        }
    }
    return g;
}
// 软垫用受压的超椭球剖面，沿缝线走一圈包边。单位仍为米。
inline float bias(float v,float power){return std::copysign(powf(fabsf(v),power),v);}
inline void pad(Geo& g,T base,V size,Paint cloth,float sag=.0f){
    auto surface=[&](float u,float v){
        float q=tau*u,a=piF*(v-.5f),co=bias(cosf(a),.42f);
        float x=co*bias(cosf(q),.39f),z=-co*bias(sinf(q),.39f);
        float y=bias(sinf(a),.46f)-sag*std::max(0.f,sinf(a))*expf(-3.f*(x*x+z*z));
        float d=.0051f*co*(.55f*sinf(17*q+4*v)+.37f*cosf(8*q-2*v));
        return base.pt((V{x,y,z}+V{d,0,d})*size*.5f);
    };
    g.patch(surface,48,20,cloth);
    for(float h:{.26f,.74f})g.curve([&](float u){return surface(u,h);},.00335f,cloth.shade(.613f),58,5);
}
inline Geo sofa(){
    Geo g;
    const Paint hide{rgb(0x536345),.516f,.046f,0,Fabric};
    for(float x:{-.871f,.871f})for(float z:{-.267f,.287f}){
        g.disc(up(V{x,.077f,z}),.037f,.153f,wood,12,.004f);
        g.disc(up(V{x,.018f,z}),.039f,.027f,brass,12);
    }
    g.block({0,.182f,0},{1.987f,.149f,.793f},wood,.033f);
    g.block({0,.192f,.391f},{1.892f,.095f,.028f},hide,.009f);
    g.block({0,.211f,.407f},{1.612f,.003f,.002f},brass);
    g.box(P(0,.494f,-.31f)*RX(-.131f),{1.837f,.611f,.134f},hide,.046f);
    for(float s:{-1.f,1.f}){
        pad(g,P(.912f*s,.449f,0),V{.177f,.481f,.833f},hide.shade(.82f));
        pad(g,P(.412f*s,.348f,.064f)*RZ(.009f*s),V{.817f,.193f,.738f},hide.shade(1.04f),.191f);
        pad(g,P(.412f*s,.626f,-.162f)*RX(1.396f),V{.817f,.238f,.557f},hide,.078f);
        for(int j=-1;j<=1;j++)g.ball(P(.412f*s+.248f*j,.644f,-.045f)*S(.013f,.013f,.006f),hide.shade(.4f),12,6);
    }
    // 一件从扶手滑落的旧毛毯，边缘须带随折线延伸。
    auto blanket=[](float u,float v){
        float y=.724f-.279f*sm(.278f,.751f,u)-.197f*sm(.776f,1.f,v);
        float x=-1.021f+.61f*u-.057f*sm(.789f,1.f,v);
        float z=-.01f+.614f*v-.176f*sm(.8f,1.f,v);
        return V{x+.019f*sinf(tau*v),y+.011f*cosf(u*22+v*3.9f),z+.019f*sinf(tau*u*3)};
    };
    g.patch(blanket,36,31,Paint(rgb(0xc8ae80),.801f,.024f,0,Fabric));
    for(int i=0;i<8;i++)g.curve([&](float u){return blanket(u,.74f+.031f*i);},.002f,i%2?wine:paper,30,5);
    for(int i=0;i<32;i++){
        V v=blanket(i/31.f,1.f);
        g.rod(v,v-Y*(.024f+.015f*rnd(i+28)),.002f,paper,5,.56f);
    }
    // 压凹的圆垫由两片布和一圈包边缝合，中央有同色包扣。
    T cushion=P(.484f,.623f,.105f)*RY(.196f)*RX(-.441f);
    Paint bluegray{rgb(0x6e9f9e),.798f,.019f,0,Fabric};
    for(float side:{-1.f,1.f}){
        auto cover=[&](float u,float v){
            float q=tau*u,r=.206f*v;
            float rise=.084f*sqrtf(std::max(0.f,1-v*v))-.043f*expf(-sq(v*6));
            return cushion.pt(polar(q)*r+Z*side*(rise+.0054f*sinf(13*q)*v*v));
        };
        g.patch(cover,54,16,bluegray.shade(side>0?1.f:.72f));
        for(int j=0;j<6;j++)g.curve([&](float v){return cover(j/6.f,v);},.0017f,bluegray.shade(.52f),22,4);
    }
    g.torus(cushion,.206f,.005f,teal,52,5);
    g.disc(cushion*P(0,0,.049f),.018f,.014f,bluegray.shade(.681f),24,.004f);
    return g;
}
inline Geo chair(){
    Geo g;
    for(int j=0;j<5;j++){
        V q=spin(tau*j/5);
        T a=P(q*.272f+Y*.036f)*RY(-tau*j/5);
        g.rod(Y*.125f,q*.277f+Y*.064f,.019f,tin,9);
        for(float z:{-.015f,.015f})g.disc(a*P(0,0,z),.036f,.024f,gum,16,.004f);
        g.disc(a,.012f,.061f,nickel,14);
    }
    g.disc(up(Y*.187f),.043f,.237f,steelBlue,20,.006f);
    g.disc(up(Y*.31f),.029f,.192f,nickel,20);
    g.block({0,.369f,.019f},{.268f,.047f,.331f},dark,.009f);
    g.block({0,.581f,.238f},{.066f,.439f,.033f},tin,.008f);
    g.block({.171f,.345f,.037f},{.249f,.014f,.018f},dark);
    g.block({.268f,.341f,.041f},{.077f,.021f,.054f},gum,.008f);
    pad(g,P(0,.429f,0),V{.481f,.109f,.438f},jade,.154f);
    pad(g,P(0,.751f,.209f)*RX(1.711f),V{.456f,.103f,.309f},jade);
    return g;
}
inline void magazine(Geo& g,T t,int id){
    Paint cover=book[(id*3)%10];
    g.box(t*P(0,.006f,0),{.192f,.012f,.264f},paper,.0013f);
    for(int j=0;j<5;j++)g.box(t*P(.0006f,.0016f+j*.0021f,.0004f),{.192f,.00062f,.264f},j%2?paper:paint);
    g.box(t*P(0,.0127f,0),{.195f,.0014f,.268f},cover);
    g.box(t*P(-.096f,.0068f,0),{.003f,.013f,.268f},cover);
    g.box(t*P(0,.0137f,-.096f),{.182f,.001f,.047f},white);
    for(int j=0;j<7;j++)g.box(t*P(.035f,.014f,.061f+.0068f*j),{.081f-.003f*j,.001f,.0026f},paper);
    T circle=t*P(-.021f,.014f,-.007f)*RX(-.5f*piF);
    for(int j=0;j<5;j++)g.ring(circle*P(0,0,.0003f*j),.023f+.006f*j,.026f+.006f*j,.0007f,j%2?white:teal,24);
    lab::work::label(g,t*P(0,.01453f,-.097f)*RX(-.5f*piF),"RADIO",.025f,blue,.154f);
}
inline void mug(Geo& g,T p,Paint enamel){
    T t=p*RX(-piF*.5f);
    g.lathe(t,{{.0f,0},{.031f,0},{.039f,.011f},{.043f,.092f},{.042f,.096f},{.039f,.096f},{.037f,.09f},{.032f,.013f},{.0f,.012f}},enamel,28);
    g.disc(t*P(0,0,.069f),.0362f,.002f,Paint(rgb(0x3c190b),.152f,.032f),32);
    g.curve([&](float u){return p.pt(V{.038f+.031f*sinf(piF*u),.053f+.027f*cosf(piF*u),0});},.0063f,enamel,19,8);
    g.ring(t*P(0,0,.082f),.042f,.0432f,.004f,copper,30);
}
inline Geo tea(){
    Geo g;
    g.block({0,.373f,0},{1.397f,.049f,.611f},wood,.013f);
    g.block({0,.193f,0},{1.272f,.022f,.524f},wood,.005f);
    for(float x:{-.58f,.58f})for(float z:{-.218f,.218f})g.block({x,.176f,z},{.053f,.352f,.051f},wood,.006f);
    for(int j=0;j<5;j++)magazine(g,P(-.428f,.398f+.0147f*j,.024f)*RY(.173f*sinf(j*2.07f)),j);
    for(int j=0;j<8;j++)magazine(g,P(.309f,.205f+.015f*j,-.04f)*RY(.141f*cosf(j*4.23f)),j);
    mug(g,P(.423f,.398f,.082f)*RY(-.291f),white);
    mug(g,P(.117f,.398f,-.102f)*RY(-2.719f),blue);
    T t=P(-.128f,.398f,.12f)*RY(.411f);
    g.box(t*P(0,.015f,0),{.073f,.03f,.194f},dark,.008f);
    for(int j=0;j<24;j++)g.box(t*P(.019f*(j%3-1),.032f,-.067f+.018f*(j/3)),{.012f,.005f,.009f},j==0?wine:j%5?tin:jade,.0015f);
    return g;
}
inline Geo whiteboard(){
    Geo g;
    g.block({0,0,0},{2.021f,1.134f,.046f},Paint(rgb(0x9eb7ad),.592f,.026f),.006f);
    for(float q:{-1.f,1.f}){
        g.block({1.012f*q,0,.004f},{.029f,1.171f,.054f},tin,.006f);
        g.block({0,.563f*q,.004f},{2.032f,.029f,.054f},tin,.005f);
        for(float d:{-1.f,1.f})bolt(g,P(1.013f*q,.558f*d,.032f),.0081f);
    }
    g.block({0,-.558f,.081f},{1.894f,.026f,.113f},tin,.005f);
    for(int i=0;i<3;i++){
        V origin={-.671f+.168f*i,-.529f,.082f};
        g.rod(origin,origin+X*.128f,.009f,paper,12);
        g.rod(origin,origin+X*.033f,.011f,i==0?wine:i==1?blue:gum,12);
    }
    g.block({.623f,-.519f,.081f},{.147f,.047f,.065f},jade,.011f);
    // 桌面仪器的接线草图及实验记录。每一条笔划与白板同平面。
    for(int j=0;j<4;j++){
        T t=P(-.833f+.292f*j,.362f+.023f*sinf(2.21f*j),.0238f)*RZ(.023f*cosf(j*5.32f));
        for(float s:{-1.f,1.f}){
            g.box(t*P(0,s*.068f,0),{.213f,.0063f,.001f},blue);
            g.box(t*P(s*.105f,0,0),{.0058f,.137f,.001f},blue);
        }
        if(j<3)g.box(t*P(.147f,0,0),{.078f,.0035f,.001f},dark);
        lab::work::label(g,t,j==0?"CRT":j==1?"IN":j==2?"OUT":"AUX",.048f,blue,.125f);
    }
    for(int j=0;j<5;j++)g.block({-.368f,-.348f+.109f*j,.0237f},{1.147f,.0013f,.0005f},tin);
    for(int j=0;j<12;j++)g.block({-.922f+.102f*j,-.128f,.0237f},{.0013f,.458f,.0005f},tin);
    for(int j=0;j<2;j++)g.curve([&](float u){
        return V{-.925f+1.127f*u,-.211f+.171f*j+.096f*sinf(31*u+j*4.33f)*expf(-u*.622f)+.015f*sinf(33*u*3),.0244f};
    },.0035f,j?wine:blue,147,5);
    for(int j=0;j<5;j++){
        T p=P(.469f+.263f*(j%2),.372f-.297f*(j/2),.026f+.002f*j)*RZ(.137f*sinf(j*1.526f));
        g.box(p,{.231f,.276f,.003f},j==2?lemon:paper);
        g.disc(p*P(0,.113f,.006f),.017f,.013f,j%2?wine:teal,14);
        for(int k=0;k<11;k++)g.box(p*P(-.011f,.074f-.016f*k,.002f),{.106f+.056f*rnd(j*43+k),.006f,.001f},steelBlue);
    }
    return g;
}
inline Geo microwave(){
    Geo g;
    // 金属外壳、电控面板、观察窗与通风孔。零点在脚垫底面。
    for(float x:{-.183f,.183f})for(float z:{-.124f,.124f})g.disc(up(V{x,.008f,z}),.016f,.016f,rubber,12);
    g.block({0,.153f,0},{.487f,.274f,.337f},white,.009f);
    g.block({0,.151f,.169f},{.465f,.243f,.011f},dark,.003f);
    g.block({-.054f,.154f,.184f},{.356f,.238f,.026f},paint,.005f);
    g.block({-.064f,.156f,.197f},{.294f,.179f,.003f},gum,.001f);
    g.block({-.065f,.156f,.199f},{.251f,.149f,.002f},Paint(rgb(0x37403c),.198f,.419f),.0007f);
    for(int j=0;j<59;j++)g.block({-.181f+j*.004f,.156f,.201f},{.0009f,.144f,.0008f},gum);
    for(int j=0;j<35;j++)g.block({-.065f,.088f+j*.004f,.201f},{.243f,.0009f,.0008f},gum);
    g.rod({.101f,.068f,.221f},{.101f,.239f,.221f},.009f,nickel,16);
    for(float y:{.069f,.238f})g.rod({.101f,y,.197f},{.101f,y,.221f},.008f,tin);
    g.block({.178f,.153f,.183f},{.104f,.239f,.024f},steelBlue,.004f);
    g.block({.177f,.234f,.196f},{.081f,.04f,.003f},rubber,.001f);
    lab::work::label(g,P(.177f,.234f,.198f),"0:00",.0158f,lit(rgb(0x5defb2),1.13f),.106f);
    for(int j=0;j<2;j++){
        float y=.177f-.073f*j;
        g.disc(P(.177f,y,.204f),.024f,.023f,nickel,24,.002f);
        g.disc(P(.177f,y,.216f),.021f,.004f,white,24);
        g.box(P(.177f,y,.219f)*RZ(.633f-1.521f*j)*P(0,.013f,0),{.002f,.011f,.001f},wine);
        for(int k=0;k<19;k++)g.box(P(.177f,y,.196f)*RZ((k-9)*.251f)*P(0,.03f,0),{.0013f,.005f,.001f},paper);
    }
    g.block({.177f,.054f,.202f},{.078f,.023f,.012f},white,.003f);
    for(int k=0;k<18;k++)for(float x:{-.244f,.244f})g.block({x,.227f,-.124f+k*.008f},{.001f,.066f,.003f},gum);
    for(int i=0;i<13;i++)g.block({-.123f,.291f,-.131f+i*.007f},{.142f,.002f,.0024f},dark);
    cable(g,V{.196f,.131f,-.154f},V{.172f,.243f,-.298f},.146f,.004f);
    return g;
}
inline Geo kitchen(){
    Geo g;
    g.block({0,.424f,0},{1.986f,.848f,.552f},paint,.012f);
    g.block({0,.066f,.276f},{1.979f,.098f,.012f},dark);
    for(int j=0;j<4;j++){
        float x=-.742f+.495f*j;
        g.block({x,.472f,.291f},{.483f,.704f,.029f},j%2?white:paint,.006f);
        g.rod({x-.09f,.733f,.334f},{x+.09f,.733f,.334f},.009f,nickel,10);
        for(float s:{-.09f,.09f})g.rod({x+s,.733f,.298f},{x+s,.733f,.334f},.009f,nickel,10);
    }
    g.block({0,.858f,0},{2.037f,.032f,.613f},tin,.008f);
    g.block({0,1.261f,-.271f},{1.991f,.785f,.036f},white);
    for(int i=0;i<20;i++)g.block({-.971f+.103f*i,1.26f,-.251f},{.0027f,.761f,.002f},paint);
    for(int i=0;i<8;i++)g.block({0,.902f+.103f*i,-.251f},{1.986f,.0027f,.002f},paint);
    // 压出不锈钢水槽和双旋钮水龙头。
    for(int j=0;j<5;j++){
        float u=j*.012f;
        g.block({.069f,.875f+.001f*j,.05f},{.534f-u,.002f,.386f-u},tin.shade(.86f-.143f*j),.0007f);
    }
    g.disc(up(V{.203f,.882f,.035f}),.033f,.003f,iron,18);
    for(int j=-2;j<=2;j++)g.block({.203f,.884f,.035f+.009f*j},{.048f,.001f,.003f},rubber);
    g.rod({.057f,.874f,-.187f},{.057f,1.076f,-.187f},.013f,nickel,13);
    g.curve([](float u){return V{.057f,1.076f+.083f*sinf(u*piF),-.098f-.089f*cosf(u*piF)};},.013f,nickel,24,12);
    g.disc(up(V{.057f,1.061f,-.009f}),.016f,.037f,tin,12);
    for(float side:{-1.f,1.f}){
        V v={.057f+side*.097f,.902f,-.178f};
        g.disc(up(v),.024f,.068f,tin,12);
        g.disc(up(v+Y*.035f),.016f,.004f,side>0?blue:wine,14);
    }
    T hob=up(V{.68f,.883f,.015f});
    g.disc(hob,.146f,.021f,dark,32);
    for(int i=0;i<4;i++)g.ring(hob*P(0,0,.012f),.073f+i*.014f,.078f+i*.014f,.003f,iron,28);
    g.lathe(hob*P(0,0,.014f),{{.03f,0},{.082f,.0f},{.101f,.02f},{.107f,.097f},{.081f,.131f},{.051f,.14f},{.049f,.153f},{.0f,.153f}},jade,36);
    g.disc(hob*P(0,0,.176f),.023f,.045f,wood,16,.003f);
    g.rod({.761f,.951f,.018f},{.857f,1.039f,.018f},.031f,jade,17,.46f);
    g.curve([](float u){return V{.679f+.092f*cosf(piF*u),1.014f+.194f*sinf(piF*u),.015f};},.009f,dark,27,9);
    g.block({0,1.934f,-.111f},{1.985f,.568f,.314f},wood,.009f);
    for(int j=0;j<5;j++){
        float x=-.788f+.393f*j;
        g.block({x,1.934f,.054f},{.385f,.55f,.029f},paint,.008f);
        g.disc(P(x-.124f,1.773f,.082f),.019f,.031f,brass,16);
    }
    g.block({0,1.641f,-.083f},{1.821f,.03f,.101f},cool,.006f);
    return g;
}
inline Geo storage(){
    Geo g;
    for(float x:{-.981f,.981f})for(float z:{-.171f,.169f}){
        g.block({x,1.022f,z},{.049f,2.044f,.05f},dark,.003f);
        for(int i=0;i<43;i++)g.block({x,.072f+.045f*i,z+.026f},{.013f,.017f,.002f},tin);
    }
    for(int j=0;j<6;j++){
        float y=.104f+.376f*j;
        g.block({0,y,0},{2.011f,.026f,.408f},steelBlue,.005f);
        g.block({0,y-.018f,.201f},{2.018f,.049f,.016f},tin);
        if(j%2==0){
            for(int k=0;k<4;k++){
                T b=P(-.703f+k*.47f,y+.014f,.014f);
                g.box(b*P(0,.139f,0),{.431f,.278f,.323f},tile,.005f);
                g.box(b*P(0,.267f,0),{.443f,.044f,.339f},wood,.004f);
                g.box(b*P(0,.154f,.163f),{.276f,.083f,.005f},paper);
                lab::work::label(g,b*P(0,.154f,.166f),"MEM "+std::to_string(100+j*4+k),.023f,blue);
                g.box(b*P(.193f,.127f,.163f),{.021f,.195f,.003f},wine);
            }
        }else if(j==1||j==3){
            for(int k=0;k<39;k++){
                float h=.199f+.118f*rnd(41*j+k),x=-.892f+k*.047f;
                T spine=P(x,y+.013f,.041f+.052f*rnd(57*j+k));
                g.box(spine*P(0,.5f*h,0),{.044f,h,.251f},book[(7*j+k*3)%10],.002f);
                g.box(spine*P(0,.79f*h,.127f),{.033f,.048f,.003f},paper);
                g.box(spine*P(0,.141f*h,.127f),{.044f,.015f,.004f},dark);
            }
        }else for(int k=0;k<5;k++){
            T spool=P(-.731f+k*.372f,y+.134f,.012f);
            for(float a:{-.094f,.094f})g.disc(spool*P(0,0,a),.121f,.013f,steelBlue,19);
            for(int v=0;v<11;v++)g.torus(spool*P(0,0,-.077f+.015f*v),.082f,.008f,k%2?copper:gum,22,5);
            g.disc(spool*P(0,0,.106f),.033f,.018f,tin,14);
        }
    }
    return g;
}
inline Geo interior(){
    Geo g;
    // 地板分缝严格止于走廊隔墙。沿墙走一圈有盖线槽。
    for(float x:{-5.647f,1.69f}){
        g.block({x,.062f,3.857f},{.071f,.101f,4.489f},steelBlue);
        g.block({x,.109f,3.857f},{.081f,.013f,4.479f},tin);
    }
    for(float z:{1.36f,4.443f}){
        g.block({-2.052f,2.517f,z},{2.712f,.143f,.357f},tin,.019f);
        for(float o:{-.086f,.086f})g.rod({-3.366f,2.451f,z+o},{-.744f,2.451f,z+o},.026f,cool,12);
        for(int i=-4;i<=4;i++)g.block({-2.052f+.294f*i,2.424f,z},{.016f,.067f,.342f},white);
    }
    // 配电槽从工作台背面引到墙边。插头朝线槽，剩余长度自然垂落到地面。
    for(int j=0;j<4;j++){
        V exit={deskX-.618f+.031f*j,.132f,.215f};
        cable(g,exit-Y*.051f,V{-4.831f,.088f,.21f+j*.043f},.066f,.0045f,j%2?gum:steelBlue);
        g.rod(exit,exit-Y*.057f,.005f,iron);
        g.block(exit,{.021f,.037f,.029f},tin,.003f);
    }
    // 门旁的旧直排风扇，有四片叠扇叶和防护网。
    T vent=P(-.633f,2.021f,.142f);
    g.box(vent,{.523f,.439f,.117f},paint,.009f);
    g.disc(vent*P(0,0,.062f),.193f,.011f,steelBlue,28);
    for(int i=0;i<4;i++)g.box(vent*P(0,0,.079f)*RZ(i*.5f*piF)*P(.082f,0,0)*RZ(.461f),{.17f,.076f,.012f},jade,.005f);
    for(int i=0;i<7;i++)g.torus(vent*P(0,0,.1f),.031f+.025f*i,.0027f,tin,27,5);
    for(int j=0;j<3;j++)g.box(vent*P(0,0,.102f)*RZ(j*piF/3),{.378f,.006f,.009f},dark);
    g.disc(vent*P(0,0,.11f),.041f,.023f,white,12);
    g.block({-3.092f,.136f,.214f},{.227f,.057f,.051f},steelBlue,.008f);
    g.block({-5.242f,.131f,.301f},{.813f,.251f,.308f},wood,.011f);
    for(int i=0;i<4;i++){
        V exit={-4.831f,.088f,.21f+i*.043f};
        g.rod(exit,exit-X*.029f,.008f,tin);
    }
    // 靠墙冰箱和带磁铁的手写备忘，门缝用实物留空。
    g.block({1.336f,.797f,5.772f},{.587f,1.594f,.663f},tin,.027f);
    for(auto h:{V{.502f,.95f,0},V{1.282f,.576f,0}}){
        g.block({1.336f,h.x,5.426f},{.575f,h.y,.057f},white,.015f);
        g.block({1.098f,h.x,5.368f},{.026f,h.y*.50f,.064f},steelBlue,.007f);
    }
    for(int j=0;j<3;j++){
        T p=P(1.262f+.112f*j,1.287f+.081f*sinf(j*3.6f),5.391f-.001f*j)*RY(piF)*RZ(j*.21f-.24f);
        g.box(p,{.134f,.163f,.002f},j%2?paper:lemon);
        g.disc(p*P(0,.059f,.007f),.012f,.011f,j%2?wine:jade,16);
        for(int k=0;k<6;k++)g.box(p*P(0,.029f-.015f*k,.0018f),{.068f+.036f*rnd(k+7*j),.003f,.001f},tin);
    }
    return g;
}
inline Geo television(bool portable){
    Geo g;
    Paint bakelite=portable?Paint(rgb(0x983a29),.3f,.216f):Paint(rgb(0x724026),.43f,.13f,0,Rock);
    Paint phosphor{rgb(portable?0x2a3d3a:0x232a31),.171f,.358f,.088f};
    g.block({0,.282f,0},{.697f,.479f,.461f},bakelite,.029f);
    g.block({0,.285f,.229f},{.667f,.447f,.034f},portable?white:iron,.013f);
    for(float s:{-.26f,.26f})for(float z:{-.167f,.167f})g.block({s,.025f,z},{.076f,.05f,.059f},rubber,.009f);
    g.block({-.061f,.285f,.244f},{.509f,.402f,.041f},dark,.016f);
    g.patch([&](float u,float v){
        float x=u*2-1,y=v*2-1;
        return V{-.061f+.233f*x*(1.f-.071f*powf(y,6.f)),.285f+.18f*y*(1.f-.073f*powf(x,6.f)),.302f-.021f*x*x-.014f*y*y};
    },26,19,phosphor);
    for(int i=0;i<2;i++){
        T d=P(.261f,.424f-i*.116f,.256f);
        g.disc(d,.045f,.026f,dark,28,.003f);
        g.disc(d*P(0,0,.019f),.039f,.027f,tin,22,.003f);
        g.box(d*P(0,0,.035f)*RZ(i*.981f-.714f),{.058f,.013f,.011f},dark,.002f);
        for(int k=0;k<12;k++)g.box(d*RZ(k*tau/12)*P(0,.049f,0),{.0021f,.006f,.001f},white);
    }
    for(int i=0;i<12;i++)g.block({.261f,.115f+i*.0107f,.247f},{.119f,.006f,.004f},gum);
    for(float s:{-1.f,1.f})for(int i=0;i<12;i++)g.block({s*.349f,.314f,-.162f+i*.014f},{.002f,.13f,.006f},dark);
    if(portable){
        for(float s:{-1.f,1.f}){
            V a={s*.148f,.52f,-.036f};
            g.block(a+Y*.031f,{.024f,.082f,.029f},tin,.005f);
            g.rod(a-Z*.13f,a-Z*.16f+Y*.268f+X*s*.204f,.0037f,nickel,8,.47f);
        }
        g.rod({-.148f,.585f,-.036f},{.148f,.585f,-.036f},.019f,dark,11);
    }else{
        for(int i=0;i<12;i++)g.block({0,.522f,-.164f+.012f*i},{.546f,.001f,.004f},gum);
    }
    return g;
}
inline Geo counter(){
    Geo g;
    for(int j=0;j<6;j++){
        float x=-4.963f+1.247f*(j%3),y=.564f+.712f*(j/3);
        T t=outward(x+.361f,y,.263f)*RX(-.218f);
        g.box(t*P(0,.046f,0),{.168f,.092f,.011f},j%3?paper:lemon,.002f);
        g.box(t*P(0,.082f,.0061f),{.151f,.009f,.001f},wine);
        lab::work::label(g,t*P(0,.044f,.0066f),std::to_string(3800+700*j),.031f,dark,.161f);
        cable(g,V{x,y+.094f,.873f},V{x+.339f,y+.021f,.849f},.043f,.0041f);
    }
    for(int k=0;k<4;k++){
        float x=-3.416f-k*.121f;
        g.disc(up(V{x,.963f,3.135f}),.047f,.179f,steelBlue,20,.003f);
        for(int j=0;j<6;j++){
            V a={x+.022f*cosf(j*1.35f),1.018f,3.139f+.018f*sinf(j*1.35f)};
            V b=a+V{.042f*cosf(j*1.35f),.119f+.079f*rnd(31*k+j),.038f*sinf(j*1.35f)};
            g.rod(a,b,.006f,tin,8);
            g.rod(mix(a,b,.64f),b,.012f,j%2?wine:jade,8);
        }
    }
    return g;
}
// 左下半窗打开。滑动玻璃在右边重叠，穿窗机位不经过任何玻璃平面。
inline Geo glazing(){
    Geo g;
    Paint window{rgb(0x7e9f9d),.463f,.112f,0,24};
    auto glass=[&](float x0,float x1,float y0,float y1,float depth){
        g.plane({x0,y0,depth},{x1,y0,depth},{x1,y1,depth},{x0,y1,depth},-Z,window);
    };
    glass(-.252f,1.011f,.048f,2.263f,-.005f);
    glass(-1.673f,-.571f,.034f,2.215f,-.059f);
    glass(-2.865f,-1.809f,.034f,2.215f,-.114f);
    glass(-5.557f,-1.819f,.505f,2.263f,.031f);
    glass(-5.334f,-3.804f,4.046f,4.986f,.031f);
    glass(-2.944f,-2.412f,4.025f,5.013f,.031f);
    glass(-3.479f,-2.944f,4.516f,5.013f,.031f);
    glass(1.938f,4.908f,4.038f,5.047f,.036f);
    for(auto& v:g.v)v.m.w=.183f;
    return g;
}
inline Geo floorwear(){
    Geo g;
    // 椅子推轮磨开的亚麻地板与沙发区的旧短绒毯。
    // 把阴影和磨损留在承重地面，不随镜头移动。各行板缝交错，柜脚下的色调更沉。
    auto shade=[](float x,float z){
        auto pool=[=](float a,float b,float w,float h){
            return expf(-sq((x-a)/w)-sq((z-b)/h));
        };
        float v=.838f+.167f*pool(-3.13f,1.135f,1.61f,1.107f)
                         -.417f*pool(-5.219f,3.106f,.516f,1.08f)
                         -.296f*pool(-2.61f,.846f,.974f,.618f)
                         -.291f*pool(-2.402f,1.668f,.401f,.409f)
                         -.389f*pool(-1.651f,4.224f,.465f,.364f)
                         -.341f*pool(-3.927f,5.415f,.943f,.587f)
                         -.209f*pool(.718f,4.595f,.739f,.531f)
                         -.251f*pool(-2.233f,5.653f,1.196f,.417f);
        float border=std::min({x+5.69f,1.674f-x,z-.093f,6.136f-z});
        return std::max(.136f,v*(.51f+.49f*sm(0,.633f,border)));
    };
    Paint oak{rgb(0x87715a),.543f,.043f,0,Stone};
    for(int i=0;i<36;i++)for(int j=-1;j<5;j++){
        float x=-5.69f+i*.205f,baseZ=j*1.516f+.182f+(i%3)*.493f;
        float brightness=.883f+.157f*rnd(107*i+11*j);
        for(int k=0;k<18;k++){
            float z=baseZ+.0842f*k;
            float a=std::max(.121f,z),b=std::min(6.101f,z+.0842f-(k==17?.0021f:0.f));
            if(a>=b)continue;
            for(int m=0;m<3;m++){
                float x0=x+m*.0677f,x1=x0+.0677f;
                float illum=shade(x0+.034f,.5f*(a+b));
                g.plane({x0,.0003f,a},{x0,.0003f,b},{x1,.0003f,b},{x1,.0003f,a},Y,oak.shade(illum*brightness));
            }
        }
    }
    Random r{81027};
    for(int j=0;j<3144;j++){
        float x=r.f(-5.63f,1.607f),z=r.f(.181f,5.914f);
        V p={x,.00043f,z};
        float len=r.f(.041f,.31f);
        g.facet(p,p+Z*len,p+X*r.f(.0012f,.0037f)+Z*len*.412f,oak.shade(shade(x,z)*r.f(.59f,1.22f)),Y);
    }
    for(int k=0;k<22;k++){
        V center={-2.49f+.139f*rnd(k*5),.00048f,1.659f+.174f*rnd(k*5+1)};
        float a=rnd(k*5+2)*tau,arc=.2f+.521f*rnd(k*5+3),r=.171f+.213f*rnd(k*5+4);
        g.curve([&](float u){return center+spin(a+arc*u)*r;},.00062f,tin,19,4);
    }
    const Paint wool{rgb(0x375b62),.811f,.023f,0,Fabric};
    g.block({-4.161f,.003f,3.321f},{1.236f,.0054f,1.957f},wool,.001f);
    for(float s:{-1.f,1.f}){
        for(int k=0;k<5;k++){
            g.block({-4.161f+s*(.597f-.007f*k),.0061f,3.321f},{.004f,.0007f,1.902f},k==2?copper:paint);
            g.block({-4.161f,.0061f,3.321f+s*(.953f-.007f*k)},{1.147f,.0007f,.004f},k==2?copper:paint);
        }
        for(int k=0;k<77;k++){
            V p={-4.746f+.015f*k,.0041f,3.321f+s*.976f};
            g.rod(p,p+V{.008f*rnd(749+k),-.002f,s*(.014f+.022f*rnd(k+225))},.0019f,paint,5);
        }
    }
    return g;
}
// 桌下。一个滑到椅子旁的拖鞋，另一边是盘错的信号线、接线排和剩下的鞋盒。
inline Geo underDesk(){
    Geo g;
    T p=P(-1.986f,.003f,1.55f)*RY(.386f);
    auto sole=[](float u,float w){
        float v=-.131f+.261f*w;
        float x=.054f*(1+.097f*cosf(w*5.7f))*sqrtf(std::max(.0f,1-powf(2*w-1,4.f)));
        return V{x*(2*u-1),.014f+.005f*cosf(w*5),v};
    };
    g.patch([&](float u,float v){return p.pt(sole(u,v));},12,34,Paint(rgb(0x485454),.73f,.021f,0,Fabric));
    for(float i:{0.f,1.f})g.patch([&](float u,float v){
        V a=sole(i,u);a.y*=v;return p.pt(a);
    },31,3,rubber);
    auto toe=[&](float u,float v){
        V a=sole(.5f+.5f*cosf(piF*u),v*.516f);
        a.y+=.061f*sinf(piF*u)*sqrtf(v);
        return p.pt(a);
    };
    g.patch(toe,24,16,Paint(rgb(0x435a72),.66f,.038f,0,Fabric));
    for(float v:{.896f,.94f,.986f})g.curve([&](float u){return toe(u,v);},.00151f,paper,27,5);
    T b=P(-2.961f,0,.817f)*RY(.031f);
    g.box(b*P(0,.251f,0),{.361f,.503f,.414f},steelBlue,.009f);
    for(int k=0;k<4;k++){
        T d=b*P(0,.094f+.117f*k,.213f+.063f*(k==2));
        g.box(d*P(0,0,-.053f),{.341f,.108f,.122f},tin,.005f);
        g.box(d*P(0,.002f,.011f),{.106f,.041f,.013f},dark,.003f);
        g.box(d*P(0,.013f,.022f),{.116f,.013f,.018f},nickel);
        g.box(d*P(-.119f,.019f,.009f),{.066f,.024f,.002f},paper);
    }
    V hub={-1.991f,.014f,.69f};
    g.block(hub,{.103f,.026f,.443f},white,.005f);
    for(int j=0;j<5;j++){
        V tap=hub+Z*(-.167f+.079f*j);
        for(float s:{-.008f,.008f})g.block(tap+V{s,.014f,0},{.004f,.003f,.019f},gum);
        if(j<3){
            g.block(tap+Y*.026f,{.033f,.032f,.051f},j>0?dark:white,.004f);
            V target={-1.744f+.064f*j,.681f,.497f+.103f*j};
            g.curve([&](float u){return mix(tap+Y*.038f,target,u)+V{.087f*sinf(u*5),-.079f*sinf(u*piF),.107f*sinf(u*8)};},.004f,rubber,33,6);
        }
    }
    for(int i=0;i<4;i++){
        constexpr V coils[]={{-1.342f,.006f,.665f},{-1.21f,.006f,.942f},
                             {-1.387f,.006f,1.247f},{-1.186f,.006f,1.594f}};
        T coil=P(coils[i])*RY(.37f*cosf(2.994f*i+.261f));
        Paint cableColor=i==3?copper:gum;
        float turns=1.781f+.621f*i;
        g.curve([&](float u){
            float q=tau*turns*u;
            return coil.pt(V{(.15f+.021f*u)*cosf(q),.011f*turns*u,(.082f+.037f*u)*sinf(q)});
        },.0051f,cableColor,128,6);
        float z=.078f-.159f*sinf(1.99f*i);
        g.curve([&](float u){return coil.pt(V{.15f+.139f*u,.007f*u,z*u+.027f*sinf(piF*u)});},.0049f,cableColor,17,6);
        g.box(coil*P(.312f,.007f,z),{.052f,.022f,.031f},dark,.003f);
        g.box(coil*P(.341f,.007f,z),{.02f,.018f,.024f},nickel,.002f);
    }
    return g;
}
inline void box(Geo& g,T t,V dims,Paint mat,float fold){
    float w=dims.x,h=dims.y,d=dims.z;
    g.box(t*P(0,.002f,0),{w,.004f,d},mat);
    for(float s:{-1.f,1.f}){
        g.box(t*P(s*w*.5f,h*.5f,0),{.005f,h,d},mat);
        g.box(t*P(0,h*.5f,s*d*.5f),{w,h,.005f},mat);
        g.box(t*P(0,h,s*d*.5f)*RX(s*fold)*P(0,d*.229f,0),{w,d*.456f,.005f},mat);
        g.box(t*P(s*w*.5f,h,0)*RZ(-s*(fold-.078f))*P(0,d*.176f,0),{.005f,d*.35f,d},mat.shade(.843f));
    }
    g.box(t*P(.066f,h*.56f,d*.5f+.0041f),{.187f,.077f,.002f},paper);
    lab::work::label(g,t*P(.066f,h*.56f,d*.5f+.0056f),"FRAGILE",.021f,wine,.123f);
    for(int k=-2;k<3;k++)g.box(t*P(-.116f+k*.016f,h*.19f,d*.5f+.003f),{.006f,.041f,.002f},dark);
}
inline Geo leftovers(){
    Geo g;
    // 装散件的旧纸箱，收据从冰箱门板翘起，吃完的面杯搁在废纸上。
    box(g,P(-4.886f,0,5.313f)*RY(2.97f),V{.516f,.297f,.379f},tile,.917f);
    box(g,P(-4.129f,0,5.647f)*RY(-2.83f),V{.624f,.421f,.528f},tile,.604f);
    for(int j=0;j<5;j++){
        V pos={-4.336f+.099f*j,.011f,5.622f+.097f*rnd(661+j)};
        T spool=up(pos)*RY(.081f*rnd(j+62));
        g.ring(spool*P(0,0,.253f),.027f,.043f,.492f,paper,18);
        g.ring(spool*P(0,0,.467f),.043f,.044f,.021f,j%2?copper:blue,18);
    }
    g.curve([](float u){return V{-4.902f+.213f*u+.091f*cosf(8*tau*u),.245f+.191f*sinf(u*piF),5.294f+.103f*sinf(8*tau*u)};},.0071f,gum,149,6);
    T basket=P(.85f,0,5.19f);
    g.lathe(basket*RX(-piF*.5f),{{.0f,0},{.106f,0},{.134f,.304f},{.137f,.318f},{.129f,.318f},{.099f,.012f},{0,.012f}},steelBlue,28);
    for(int j=0;j<10;j++){
        int seed=j*337+113;
        float angle=2.433f*j;
        V center={.078f*sinf(angle),.232f+.011f*j,.078f*cosf(angle)};
        T frame=basket*P(center)*RY(angle)*RZ(.11f*j);
        auto crumple=[&](int v,int k){
            V p=spherePoint(tau*(v%12)*.08333333f+.237f*(k%2),2.f*k/7.f-1.f);
            float r=.025f+.022f*rnd(seed+(v%12)*17+k);
            return frame.pt(p*r*V{1.04f,.887f,.936f});
        };
        for(int k=0;k<7;k++)for(int v=0;v<12;v++){
            V a=crumple(v,k),b=crumple(v+1,k),d=crumple(v,k+1),e=crumple(v+1,k+1);
            Paint m=paper.shade(.762f+.205f*rnd(seed+k*33+v));
            if(k)g.facet(a,b,d,m,a-frame.p);
            if(k!=6)g.facet(b,e,d,m.shade(.921f),e-frame.p);
        }
    }
    T cup=basket*P(.024f,.318f,.022f)*RZ(-.752f);
    auto squeeze=[&](float u,float v){
        float a=tau*u,r=.041f+.017f*v;
        float fold=sm(.55f,.94f,v)*(.021f*cosf(a*2+.18f)+.0063f*sinf(a*8.0f));
        return cup.pt(V{(r+fold)*cosf(a),v*.113f+.0043f*v*sinf(5*a),(r+fold)*sinf(a)});
    };
    g.patch(squeeze,56,12,paper);
    for(int k=0;k<5;k++)g.curve([&](float u){return squeeze(u,.194f+.106f*k);},.0022f,k==2?lemon:wine,44,5);
    g.curve([&](float u){return squeeze(u,1);},.0018f,paper,52,6);
    for(int j=0;j<2;j++)g.rod({.818f,.251f,5.156f},{.801f-.033f*j,.483f,5.213f},.0025f,tile);
    T fridge=outward(1.368f,.723f,5.388f)*RZ(-.056f);
    g.box(fridge,{.191f,.089f,.002f},teal);
    g.box(fridge*P(0,-.013f,.002f),{.184f,.055f,.002f},paper);
    lab::work::label(g,fridge*P(0,.029f,.0017f),"SERVICE",.016f,paper,.14f);
    lab::work::label(g,fridge*P(0,-.012f,.0034f),"08-21",.019f,blue,.109f);
    auto receipt=[&](float x,float v){return fridge.pt(V{.139f+.079f*x,.049f-v*.226f,.015f+.048f*powf(v,5)+.007f*v*cosf(9*v)});};
    g.patch(receipt,6,24,paper);
    for(int i=0;i<14;i++){
        float f=.172f+.0471f*i;
        for(int j=0;j<3;j++){
            float x=.085f+.191f*j,wd=.069f+.051f*rnd(i*17+337+j);
            g.curve([&](float u){return receipt(x+u*wd,f);},.00053f,dark,3,4);
        }
        for(int j=0;j<4;j++){
            float x=.696f+.053f*j;
            g.curve([&](float u){return receipt(x+u*.037f,f);},.00067f,dark,3,4);
        }
    }
    for(int i=0;i<29;i++){
        float x=.131f+i*.026f;
        g.curve([&](float u){return receipt(x,.873f+.052f*u);},.00031f+.00028f*rnd(i*7+128),gum,4,4);
    }
    g.disc(fridge*P(.178f,.031f,.019f),.011f,.009f,wine,14);
    return g;
}
inline Geo plotted(){
    Geo g;
    // 斜贴纸样与透明胶带，纸上手绘电路没有充满整面墙。
    T root=P(-5.691f,1.606f,3.241f)*RY(.5f*piF);
    g.box(root,{1.788f,.82f,.024f},wood,.006f);
    g.box(root*P(0,0,.016f),{1.732f,.782f,.012f},tile);
    for(int i=0;i<8;i++){
        float x=-.62f+.388f*(i%4),y=.153f-.294f*(i/4)+.061f*cosf(i*4.718f);
        T sheet=root*P(x,y,.024f+i*.0027f)*RZ(.157f*sinf(i*2.197f+.672f));
        g.box(sheet,{.379f,.257f,.0017f},i==6?lemon:paper);
        for(float s:{-1.f,1.f})g.box(sheet*P(s*.131f,.116f,.002f)*RZ(-s*.23f),{.064f,.022f,.001f},paint);
        g.disc(sheet*P(-.134f,.118f,.006f),.009f,.008f,i%3?wine:blue,11);
        for(int j=0;j<5;j++)g.box(sheet*P(.112f,.056f-.019f*j,.002f),{.057f+.055f*rnd(i*61+j),.002f,.001f},steelBlue);
        if(i==1||i==7){
            for(int j=0;j<3;j++)g.ring(sheet*P(-.047f,.012f,.002f),.024f+.021f*j,.026f+.021f*j,.001f,blue,32);
            g.box(sheet*P(-.047f,.012f,.0024f),{.181f,.0018f,.001f},dark);
            g.box(sheet*P(-.047f,.012f,.0024f),{.0018f,.147f,.001f},dark);
            g.box(sheet*P(-.047f,.012f,.0027f)*RZ(i==1?.484f:1.503f),{.157f,.0027f,.001f},wine);
        }else if(i==3||i==4){
            for(int k=0;k<4;k++){
                float x=-.145f+.059f*k,y=.048f-.061f*(k%2);
                g.ring(sheet*P(x,y,.0021f),.009f,.011f,.001f,blue,13);
                g.box(sheet*P(x,.002f,.0021f),{.0017f,.086f,.001f},blue);
                g.box(sheet*P(x+.018f,-.041f,.0021f),{.039f,.0017f,.001f},blue);
                for(float d:{-.005f,.005f})g.box(sheet*P(x+.022f+d,-.041f,.0021f),{.0017f,.031f,.001f},wine);
            }
        }else{
            for(int j=0;j<3;j++)g.curve([&](float u){return sheet.pt(V{-.157f+.211f*u,.029f-.033f*j+.023f*sinf(u*(18.31f+i*2.8f)+j+i)*expf(-u*i*.231f),.002f});},.00113f,j==1?wine:blue,37,4);
        }
        lab::work::label(g,sheet*P(-.09f,-.093f,.0027f),"N-"+std::to_string(19+i),.0141f,dark,.136f);
        g.box(sheet*P(.096f,-.087f,.002f),{.123f,.002f,.001f},blue);
    }
    // 斑驳的挂钟，线槽和墙上的老空调。
    T clock=outward(-2.918f,2.118f,6.09f);
    g.disc(clock,.201f,.048f,dark,54,.009f);
    g.disc(clock*P(0,0,.024f),.177f,.008f,paper,51);
    for(int j=0;j<60;j++)g.box(clock*RZ(j*tau/60)*P(0,.154f,.03f),{j%5?.002f:.004f,j%5?.011f:.019f,.001f},dark);
    for(int k=0;k<3;k++)g.box(clock*RZ(k==0?-1.696f:k==1?-2.217f:.982f)*P(0,.045f+.01f*k,.032f+.002f*k),{k==2?.003f:.007f,.089f+.026f*k,.002f},k==2?wine:dark);
    g.disc(clock*P(0,0,.041f),.009f,.011f,brass,12);
    T ac=P(-5.578f,2.216f,1.513f)*RY(.5f*piF);
    g.box(ac,{.968f,.304f,.251f},white,.029f);
    g.box(ac*P(0,-.086f,.126f),{.871f,.083f,.012f},dark,.002f);
    for(int j=0;j<4;j++)g.box(ac*P(0,-.118f+.019f*j,.141f)*RX(-.66f),{.828f,.006f,.027f},paint);
    for(int j=0;j<12;j++)g.box(ac*P(-.332f+j*.058f,.153f,0),{.024f,.002f,.198f},steelBlue);
    g.block(ac.pt(V{.372f,-.023f,.126f}),{.005f,.007f,.024f},lamp);
    g.rod({-5.602f,2.193f,1.114f},{-5.602f,2.193f,.169f},.019f,white);
    g.rod({-5.602f,2.193f,.169f},{-5.602f,1.063f,.169f},.017f,white);
    return g;
}
inline Geo annotations(){
    Geo g;
    for(int j=0;j<6;j++){
        T magnet=P(.246f+.121f*j,-.429f+.041f*sinf(j*3.718f),.032f);
        g.disc(magnet,.02f,.013f,j%2?blue:wine,21,.002f);
        g.disc(magnet*P(0,0,.007f),.014f,.004f,j%2?teal:lemon,16);
    }
    // 几笔擦去又重画的弧线和圈注；保留原波形图的阅读空间。
    for(int i=0;i<4;i++){
        float a=.421f+.892f*i;
        T t=P(-.881f+.28f*i,-.418f,.025f);
        lab::work::label(g,t*RZ(-.037f*cosf(a)),"CH "+std::to_string(i+1),.026f,blue,.127f);
        for(int j=0;j<4;j++){
            g.curve([&](float u){return t.pt(V{.058f+.121f*u,-.002f*j+.005f*cosf(3.21f*u+a),.0003f});},.0007f,j==0?blue:paint,14,4);
        }
    }
    for(int k=0;k<2;k++)g.curve([&](float u){
        float a=u*tau*1.094f+.068f*k;
        return V{-.481f+(.141f+.004f*k)*cosf(a),.019f+.101f*sinf(a)+.014f*sinf(a*2.11f),.026f};
    },.0016f,k==0?wine:tile,48,6);
    g.curve([](float u){return V{-.56f+.182f*u,.091f+.159f*u-.046f*sinf(u*6.93f),.026f};},.0019f,wine,42,5);
    for(float dx:{.004f,-.029f})g.rod({-.378f,.251f,.026f},{-.378f+dx,.226f,.026f},.0017f,wine,6);
    return g;
}

// 砖粘贴在外表面：按窗洞裁断整皮砖，不在百叶后补假背景。
inline Geo masonry(){
    Geo g;
    auto course=[&](float x0,float x1,float y0,float y1,float z,float base){
        int row=std::max(0,int(y0/.097f));
        for(;row*.097f<y1;row++){
            float l=std::max(y0,.097f*row+.0027f),h=std::min(y1,.097f*(row+1)-.003f);
            if(h-l<.006f)continue;
            for(int col=-25;col<=25;col++){
                float x=(col+.5f*(row%2))*.246f;
                float a=std::max(x0,x+.0035f),b=std::min(x1,x+.2425f);
                if(b-a<.009f)continue;
                int n=184+row*83+col;
                float stain=(1.f-.314f*expf(-sq((a+.962f)*4))-.257f*expf(-sq((a-1.12f)*5)));
                float warm=.738f+.316f*rnd(n);
                Paint p{mix(rgb(0x94715d),rgb(0xc2a884),rnd(n+337))*warm*base*stain,.697f,.034f,0,Stone};
                float q=z-.0015f*rnd(n+161);
                g.plane({a,l,q},{a,h,q},{b,h,q},{b,l,q},-Z,p);
                g.plane({a,h,q},{a,h+.0021f,z+.004f},{b,h+.0021f,z+.004f},{b,h,q},unit(Y-Z),p.shade(1.07f));
                g.plane({a,l,q},{a,l-.002f,z+.003f},{b,l-.002f,z+.003f},{b,l,q},unit(-Y-Z),p.shade(.73f));
                if(n%23==0){
                    float d=.21f*(b-a);
                    g.facet({a+d,l+.003f,q-.0004f},{a+.042f,l+.011f,q-.0004f},{a+d*.53f,l+.006f,q-.0004f},p.shade(1.46f),-Z);
                }
            }
        }
    };
    course(-5.792f,5.793f,3.018f,3.982f,-.021f,.864f);
    course(-5.792f,5.793f,5.129f,5.818f,-.021f,.876f);
    for(V p:{V{-5.792f,-5.357f,0},V{-2.382f,1.913f,0},V{4.929f,5.793f,0}})
        course(p.x,p.y,3.982f,5.129f,-.021f,1.f);
    course(-3.751f,-3.508f,3.982f,5.129f,-.021f,1.f);
    course(-5.779f,1.053f,2.327f,3.018f,-.071f,.93f);
    course(1.053f,5.796f,2.408f,3.018f,-.194f,.91f);
    for(V p:{V{1.053f,entryX-.653f,0},V{entryX+.653f,5.792f,0}})
        course(p.x,p.y,.25f,2.408f,-.196f,.928f);
    for(float h:{.089f,3.031f,5.821f}){
        if(h>.1f)g.block({0,h,-.062f},{11.619f,.039f,.161f},tin,.005f);
    }
    // 蓝凳靠橱窗摆放，木条局部露底，脚板落在门前砖上。
    Paint blueSeat{rgb(0x2f597c),.431f,.223f,0,Alloy};
    for(float x:{-5.289f,-4.018f}){
        for(float z:{-.841f,-.522f}){
            g.block({x,.213f,z},{.039f,.414f,.044f},steelBlue,.004f);
            g.block({x,.009f,z},{.126f,.017f,.111f},tin,.004f);
            for(float s:{-.042f,.042f})bolt(g,up(V{x+s,.019f,z}),.007f);
        }
        g.line({x,.398f,-.514f},{x,.829f,-.421f},.037f,.03f,tin);
        g.block({x,.392f,-.689f},{.052f,.044f,.459f},iron,.006f);
    }
    for(int k=0;k<8;k++){
        bool backrest=k>4;
        T board=P(-4.669f,backrest?.523f+.111f*(k-5):.432f,
                       backrest?-.509f+.024f*(k-5):-.879f+.094f*k)*RX(backrest?.208f:-piF*.5f);
        g.box(board,{1.739f,.086f,.031f},blueSeat.shade(.81f+.224f*rnd(675+k)),.006f);
        float side=backrest?-1.f:1.f;
        for(int j=0;j<17;j++){
            float x=1.59f*(rnd(k*51+j+93)-.5f),y=.074f*(rnd(k*61+j+176)-.5f);
            V a={x,y,.016f*side};
            g.facet(board.pt(a),board.pt(a+X*(.081f*rnd(335+k*38+j))),board.pt(a+Y*.0027f),tile,board.z*side);
        }
        for(float x:{-.62f,.651f})bolt(g,board*P(x,0,side*.017f)*RY(side<0?piF:0),.007f);
    }
    return g;
}
// 挡住开场镜头的是工作台左侧设备的空白后盖。替换为低矮的冲孔铁盒，
// 数据端子仍在原走线末端，面向窗的一侧设置散热片和电源保险座。
inline Geo benchSupply(){
    Geo g;
    for(float x:{-1.81f,1.81f})for(float z:{-1.32f,1.32f})g.block({x,.064f,z},{.396f,.128f,.382f},gum,.033f);
    g.block({0,.926f,0},{4.617f,1.677f,3.521f},steelBlue,.083f);
    for(float s:{-1.f,1.f}){
        g.block({0,.968f,s*1.761f},{4.43f,1.392f,.087f},tin,.024f);
        g.block({0,.956f,s*1.804f},{4.296f,1.283f,.022f},dark);
        for(int i=0;i<23;i++)g.block({-1.947f+i*.172f,1.769f,-.81f},{.067f,.026f,.91f},gum,.009f);
        for(float x:{-2.103f,2.103f})for(float y:{.418f,1.401f})bolt(g,P(x,y,s*1.837f),.062f);
    }
    for(int k=0;k<8;k++)g.box(P(-.838f,.489f+.136f*k,-1.836f)*RX(.391f),{1.999f,.048f,.103f},tin,.017f);
    g.disc(P(1.126f,.944f,-1.883f),.414f,.141f,gum,31);
    for(int k=0;k<5;k++)g.torus(P(1.126f,.944f,-1.963f),.074f*(k+1),.017f,tin,23,5);
    for(int k=0;k<4;k++)g.box(P(1.126f,.944f,-1.973f)*RZ(piF*.25f*k),{.843f,.031f,.031f},iron);
    g.disc(P(1.126f,.944f,-1.984f),.131f,.089f,brass,13);
    room::work::cord(g,{V{-3.447f,1.481f,2.032f},V{-3.058f,1.297f,2.25f},V{-2.643f,.394f,2.618f},
        V{-2.101f,.093f,2.746f},V{-.763f,.094f,2.791f},V{.382f,.463f,2.76f},
        V{.778f,1.337f,2.569f},V{.778f,1.35f,2.032f}},.064f,tin);
    g.block({.778f,1.35f,1.843f},{.927f,.364f,.117f},tin,.03f);
    g.block({.778f,1.35f,1.907f},{.768f,.257f,.062f},blue,.019f);
    for(int i=0;i<6;i++)g.block({-1.343f+i*.188f,.71f,1.829f},{.089f,.063f,.029f},i<2?teal:tin);
    return g;
}
inline Geo partitions(){
    Geo g;
    const Paint pale{rgb(0x7c8c82),.78f,.049f,0,Stone};
    const Paint grey{rgb(0x53685e),.624f,.057f,0,Stone};
    // 露出的梁底、踢脚和泛灰的下半截墙不遮蔽窗槽。
    for(float x:{-5.633f,1.658f}){
        g.block({x,2.489f,3.123f},{.209f,.276f,6.041f},pale,.006f);
        g.block({x,2.346f,3.123f},{.229f,.017f,6.041f},grey);
        for(float z:{.274f,6.003f})g.block({x,1.227f,z},{.182f,2.447f,.186f},grey);
        for(int k=0;k<2;k++){
            float y=2.28f-.047f*k;
            g.rod({x+.073f,y,.178f},{x+.073f,y,6.094f},.014f,tin,9);
            for(int j=0;j<9;j++)g.block({x+.073f,y,.417f+j*.661f},{.052f,.047f,.017f},iron);
        }
    }
    for(float z:{.189f,6.049f}){
        g.block({-1.987f,2.485f,z},{7.264f,.282f,.197f},pale,.009f);
        g.block({-1.987f,2.345f,z},{7.268f,.031f,.216f},grey);
        g.block({-1.987f,.072f,z},{7.267f,.144f,.159f},grey);
        g.block({-1.987f,.143f,z},{7.267f,.018f,.176f},tin);
    }
    for(float x:{-3.892f,-.681f,.862f}){
        g.rod({x,2.576f,.19f},{x,2.576f,6.064f},.019f,grey,9);
        for(int j=0;j<7;j++)g.block({x,2.597f,.651f+j*.829f},{.089f,.064f,.024f},tin);
    }
    for(float z:{1.259f,1.487f,4.351f,4.566f}){
        g.line({-3.351f,2.588f,z},{-3.351f,2.621f,z},.093f,.027f,dark);
        g.rod({-3.421f,2.566f,z},{-5.589f,2.566f,z},.011f,tin,8);
    }
    // 后墙的褶帘，右边已经被纸箱顶出一块。
    auto curtain=[&](T f,float w,float h,int folds,Paint m,float tie){
        g.rod(f.pt(V{-w*.5f-.069f,h,0}),f.pt(V{w*.5f+.069f,h,0}),.013f,tin,13);
        for(int i=0;i<folds;i++){
            float phase=2.89f*i;
            auto drape=[=](float u,float v){
                float x=w*((i+u)/folds-.5f);
                float q=tau*u+.182f*sinf(.43f+x*8)*v;
                float tuck=tie*expf(-sq((v-.661f)*5.f));
                float lift=.028f*sinf(4.378f*i+u*4.378f)+.009f*cosf(26.f*x);
                float z=(.031f+.021f*v)*cosf(q)+.006f*cosf(2*q)+.017f*sinf(x*5.36f+v*3.715f);
                return f.pt(V{x*(1-tuck),h-.029f-v*(h-.108f)+lift*v*v,z+.061f*v});
            };
            g.patch(drape,12,17,m.shade(.883f+.094f*cosf(phase)));
            g.curve([&](float u){return drape(u,.986f);},.0018f,m.shade(.47f),14,5);
            g.curve([&](float v){return drape(.001f,v);},.0019f,m.shade(.466f),21,4);
            g.torus(f*P(w*((i+.5f)/folds-.5f),h,0)*RY(.5f*piF),.021f,.0029f,brass,14,6);
        }
    };
    curtain(outward(-4.398f,0,6.014f),2.017f,2.281f,15,Paint(rgb(0x92a19a),.72f,.041f,0,Fabric),0);
    curtain(P(-5.167f,0,.206f),.411f,2.311f,5,Paint(rgb(0x8f5b66),.701f,.022f,0,Fabric),.387f);
    curtain(P(-3.886f,0,.181f),.246f,2.311f,4,Paint(rgb(0xa06d76),.716f,.028f,0,Fabric),.294f);
    // 门边分线盒与残余胶带痕。开门走廊的墙裙和踢脚线从门槛延伸过去。
    for(int k=0;k<3;k++){
        float x=.321f+.143f*k;
        g.rod({x,.156f,.169f},{x,1.449f,.169f},.012f,tin);
        g.block({x,1.179f,.181f},{.131f,.199f,.071f},pale,.009f);
        g.block({x,1.19f,.218f},{.092f,.117f,.011f},white,.004f);
        for(int i=0;i<2;i++)g.block({x,1.17f+.034f*i,.226f},{.063f,.021f,.006f},jade);
        for(float y:{.396f,.92f,1.394f})g.block({x,y,.166f},{.047f,.021f,.051f},steelBlue);
    }
    for(float x:{-1.284f,.876f,1.236f}){
        g.rod({x,.163f,.143f},{x,2.391f,.143f},.012f,tin);
        for(int j=0;j<4;j++)g.block({x,.471f+.552f*j,.138f},{.064f,.024f,.044f},dark);
    }
    // 两张薄记录纸用一只回形针压在旧月份页上。日期没有依赖额外的字体。
    T calendar=P(-.346f,1.329f,.139f)*RZ(-.017f);
    g.box(calendar,{.428f,.629f,.014f},wood,.002f);
    g.box(calendar*P(0,0,.009f),{.402f,.594f,.006f},paper);
    g.box(calendar*P(0,.169f,.014f),{.38f,.238f,.002f},blue);
    g.ring(calendar*P(0,.174f,.016f),.063f,.068f,.001f,lemon,29);
    g.disc(calendar*P(0,.174f,.017f),.041f,.002f,teal,27);
    for(int j=0;j<6;j++)for(int k=0;k<7;k++){
        T day=calendar*P((k-3)*.052f,.019f-.049f*j,.016f);
        for(float x:{-.007f,.007f})g.box(day*P(x,0,0),{.006f,.015f,.001f},k==0?wine:steelBlue);
    }
    g.torus(calendar*P(-.053f,-.134f,.017f),.026f,.0027f,wine,21,5);
    g.box(calendar*P(.071f,.313f,.024f),{.041f,.044f,.027f},tin,.004f);
    g.block({3.741f,.102f,.142f},{3.635f,.204f,.021f},grey);
    for(int i=0;i<8;i++)g.block({1.891f+.454f*i,.0007f,.806f},{.431f,.002f,1.321f},pale.shade(.781f+.14f*rnd(911+i)));
    return g;
}
inline Geo toolbox(){
    Geo g;
    // 三层检修推车，上层临时固定一台开盖的小型示波器。后背是有弧度的把手。
    for(float x:{-.356f,.356f})for(float z:{-.214f,.214f}){
        T b=P(x,.048f,z)*RY(.981f*x+1.698f*z);
        for(float d:{-.016f,.016f})g.disc(b*P(0,0,d),.047f,.021f,gum,16,.003f);
        g.disc(b,.014f,.069f,nickel,14);
        g.rod({x,.067f,z},{x,.879f,z},.016f,tin,12);
        g.disc(up(V{x,.133f,z}),.023f,.047f,brass,14);
    }
    for(float h:{.159f,.481f,.781f}){
        g.block({0,h,0},{.763f,.024f,.481f},steelBlue,.006f);
        for(float z:{-.231f,.231f}){
            g.block({0,h+.018f,z},{.767f,.071f,.022f},jade,.004f);
            g.block({0,h+.049f,z},{.779f,.011f,.033f},tin);
        }
        for(float x:{-.369f,.369f})g.block({x,h+.023f,0},{.022f,.063f,.461f},jade,.004f);
    }
    g.curve([](float u){return V{.362f,.832f+.147f*sinf(piF*u),.214f*cosf(piF*u)};},.016f,tin,28,10);
    for(int i=0;i<7;i++){
        float x=-.268f+.086f*i;
        g.block({x,.286f,0},{.072f,.212f,.302f},book[(i+2)%10],.005f);
        g.block({x,.317f,.154f},{.043f,.061f,.004f},paper);
    }
    for(int j=0;j<3;j++){
        float x=-.232f+.226f*j;
        g.disc(P(x,.612f,0),.108f,.106f,dark,19);
        for(int k=0;k<10;k++)g.torus(P(x,.612f,-.051f+.011f*k),.094f,.006f,j==1?copper:gum,25,5);
        for(float z:{-.071f,.071f})g.ring(P(x,.612f,z),.021f,.109f,.011f,tin,21);
        g.ring(P(x,.612f,.084f),.022f,.031f,.024f,brass,15);
    }
    // 挂在车侧的监听耳机，左右单元之间有真正的软垫。
    T h=P(-.392f,.604f,.119f)*RY(-1.326f);
    for(float s:{-.084f,.084f}){
        g.disc(h*P(s,0,0)*RY(piF*.5f),.075f,.043f,dark,24,.008f);
        g.torus(h*P(s*.72f,0,0)*RY(piF*.5f),.053f,.014f,gum,26,6);
    }
    for(float z:{-.011f,.011f})g.curve([&](float u){return h.pt(V{.088f*cosf(piF*u),.194f*sinf(piF*u),z});},.0061f,steelBlue,22,8);
    g.curve([&](float u){return h.pt(V{-.079f+.009f*sinf(26*piF*u),-.422f*u,.009f*cosf(26*piF*u)});},.0027f,gum,137,5);
    // 临时线缆在车上的两台电器之间松弛悬垂。
    for(int j=0;j<3;j++){
        V a={-.195f+.049f*j,.912f,.169f},b={.111f+.034f*j,.832f,.187f};
        cable(g,a,b,.141f+.051f*j,.0038f,j==2?copper:gum);
    }
    g.block({.203f,.81f,.086f},{.262f,.029f,.264f},jade,.006f);
    for(int i=0;i<12;i++){
        float x=.106f+.041f*(i%5),z=.007f+.061f*(i/5);
        g.block({x,.835f,z},{.031f,.017f,.041f},gum);
        for(float d:{-.017f,.017f})g.block({x+d,.828f,z},{.004f,.006f,.039f},nickel);
    }
    return g;
}
// 楼里各处沿用同一规格的纸箱。叠放时上层略微错开，封箱带越过折边。
inline void carton(Geo& g,T f,V d,int id){
    Paint kraft{rgb(0xae8860),.779f,.018f,0,Stone};
    kraft=kraft.shade(.696f+.391f*rnd(91+id));
    float h=d.y,w=d.x,l=d.z;
    g.box(f*P(0,.5f*h,0),d,kraft,.005f);
    for(float s:{-1.f,1.f}){
        g.box(f*P(0,h-.022f,s*.501f*l),{w-.013f,.035f,.002f},kraft.shade(.86f));
        g.box(f*P(0,h+.001f,.25f*l*s),{w-.003f,.002f,.489f*l},kraft.shade(1.066f));
        g.box(f*P(s*w*.5f,h-.054f,0),{.002f,.107f,.053f},tile);
    }
    g.box(f*P(0,h+.0026f,0),{w,.002f,.056f},tile);
    g.box(f*P(0,h+.0039f,0),{w-.008f,.0007f,.003f},wood);
    T label=f*P(w*.193f,h*.533f,l*.5f+.0026f)*RZ(.062f*sinf(4.2f*id));
    g.box(label,{.181f,.094f,.0021f},paper);
    for(int k=0;k<16;k++)g.box(label*P(-.079f+.0051f*k,-.022f,.0016f),{.0018f+.0011f*rnd(k+id),.031f,.001f},dark);
    lab::work::label(g,label*P(-.007f,.019f,.0018f),id%2?"R-"+std::to_string(113+id):"AUDIO",.018f,blue);
    for(float x:{-.214f,-.116f}){
        T q=f*P(w*x,.434f*h,.5f*l+.002f);
        g.box(q,{.005f,.051f,.001f},dark);
        for(float s:{-1.f,1.f})g.box(q*P(.006f*s,.019f,0)*RZ(s*.693f),{.004f,.018f,.001f},dark);
    }
}
inline Geo stacks(){
    Geo g;
    auto stack=[&](T base,V d,int count,int start){
        float y=0;
        for(int i=0;i<count;i++){
            float a=1-.029f*i;
            V size=d*V{a,i==count-1?.821f:1.f,a};
            carton(g,base*P(.032f*sinf(2.31f*i),y,.034f*cosf(i*1.32f))*RY(.078f*sinf(i*3.97f)),size,start+i);
            y+=size.y+.004f;
        }
        return y;
    };
    T far=P(-3.527f,0,5.386f)*RY(3.011f);
    float top=stack(far,V{.561f,.33f,.471f},4,17);
    T near=P(-3.962f,0,4.899f)*RY(-2.953f);
    float top2=stack(near,V{.392f,.26f,.428f},3,36);
    for(int i=0;i<4;i++)magazine(g,near*P(.021f,top2+.015f*i,.017f)*RY(.149f*cosf(7.21f*i)),i+3);
    // 收音机的伸缩拉杆跨过上一层纸箱，旋钮和音孔朝室内。
    T radio=far*P(.034f,top,0)*RY(.162f);
    g.box(radio*P(0,.112f,0),{.402f,.221f,.162f},steelBlue,.019f);
    g.box(radio*P(0,.131f,.082f),{.373f,.126f,.009f},gum,.003f);
    for(float s:{-.116f,.116f}){
        T cone=radio*P(s,.127f,.091f);
        g.disc(cone,.057f,.009f,iron,22);
        g.ring(cone*P(0,0,.006f),.047f,.055f,.007f,tin,23);
        g.disc(cone*P(0,0,.012f),.021f,.007f,dark,18);
        for(int k=-4;k<=4;k++)g.box(cone*P(k*.01f,0,.017f),{.003f,.073f,.002f},gum);
    }
    g.box(radio*P(0,.143f,.089f),{.101f,.047f,.006f},lemon);
    for(int k=0;k<4;k++)g.box(radio*P(-.039f+k*.024f,.044f,.085f),{.017f,.021f,.011f},white);
    g.rod(radio.pt(V{.134f,.221f,-.041f}),radio.pt(V{.279f,.671f,-.091f}),.004f,nickel,9,.37f);
    g.box(radio*P(0,.303f,.001f),{.269f,.019f,.018f},gum,.005f);
    for(float x:{-.127f,.127f})g.box(radio*P(x,.256f,0),{.016f,.087f,.017f},gum,.004f);
    // 靠近进门过道的仪器附件与待修小盒。留空门扇转过的区域。
    stack(P(-.672f,0,.497f)*RY(.094f),V{.593f,.273f,.447f},3,66);
    stack(P(.757f,0,4.599f)*RY(-1.732f),V{.446f,.293f,.419f},2,42);
    stack(P(-4.962f,0,1.492f)*RY(.617f),V{.483f,.296f,.421f},2,59);
    for(int i=0;i<5;i++){
        T page=P(-3.166f+.443f*rnd(i+151),.003f+i*.0008f,4.618f+.216f*rnd(i+271))*RY(3.23f*rnd(i+76));
        g.box(page,{.179f,.00054f,.241f},i%2?paint:paper);
        for(int k=0;k<7;k++)g.box(page*P(-.014f,.00038f,-.083f+.011f*k),{.104f+.019f*rnd(i+k),.00012f,.0026f},tin);
    }
    return g;
}
inline Geo heater(){
    Geo g;
    // 台式暖风机，内部的波浪电热丝与安全网分层。
    Paint casing{rgb(0xbcb392),.383f,.07f};
    g.block({0,.179f,0},{.396f,.334f,.174f},casing,.032f);
    g.block({0,.158f,.083f},{.347f,.257f,.016f},gum,.006f);
    for(float x:{-.154f,.154f}){
        g.block({x,.011f,0},{.059f,.022f,.133f},dark,.004f);
        g.block({x,.161f,.093f},{.026f,.217f,.014f},tin,.005f);
    }
    for(int i=0;i<3;i++){
        float h=.103f+.061f*i;
        g.rod({-.137f,h,.094f},{.137f,h,.094f},.009f,copper,10);
        g.curve([&](float u){return V{-.137f+.275f*u,h+.011f*sinf(tau*29*u),.094f+.011f*cosf(tau*29*u)};},.0017f,lit(rgb(0xff732a),.927f),165,4);
    }
    for(int k=-12;k<=12;k++)g.rod({.012f*k,.051f,.113f},{.012f*k,.269f,.113f},.0017f,tin,6);
    for(float h:{.051f,.269f})g.rod({-.156f,h,.113f},{.156f,h,.113f},.004f,tin,8);
    for(int k=0;k<2;k++)g.disc(up(V{.069f+.057f*k,.353f,.027f}),.023f,.021f,tin,17,.002f);
    g.block({-.114f,.309f,.085f},{.034f,.009f,.007f},wine);
    g.curve([](float u){return V{.176f+.324f*u+.179f*sinf(tau*u),.053f-.048f*sm(.0f,.121f,u),-.152f-.071f*sinf(u*7)-.095f*u};},.0047f,gum,32,6);
    return g;
}
inline Geo till(){
    Geo g;
    // 窗边待修电器推车与一段落至地面的电源线。
    for(float x:{-4.914f,-4.337f})for(float z:{.526f,.936f}){
        g.disc(P(x,.041f,z),.041f,.04f,gum,18,.004f);
        g.block({x,.399f,z},{.054f,.673f,.049f},wood,.006f);
    }
    for(float h:{.116f,.418f,.728f})g.block({-4.625f,h,.731f},{.721f,.033f,.533f},wood,.006f);
    for(int k=0;k<6;k++){
        float x=-4.856f+.099f*k;
        g.block({x,.263f,.772f},{.081f,.261f,.341f},book[k],.003f);
        g.block({x,.269f,.945f},{.071f,.062f,.003f},white);
    }
    g.block({-4.671f,.501f,.737f},{.471f,.116f,.392f},dark,.011f);
    g.block({-4.671f,.509f,.936f},{.431f,.074f,.017f},tin,.006f);
    for(int j=0;j<6;j++)g.block({-4.632f+.021f*j,.496f,.946f},{.01f,.021f,.003f},j==3?jade:blue);
    for(int j=0;j<4;j++){
        g.curve([&](float u){return V{-4.415f+.293f*sinf(4.361f*u)+.28f*u,.949f*(1-sm(.074f,.783f,u))+.008f,.47f+.014f*j+.644f*u};},.0038f,j?gum:tin,31,5);
    }
    return g;
}
inline Geo kerbWet(){
    Geo g;
    Paint wet{rgb(0x476579),.119f,.492f,0,Water};
    Paint darkWet{rgb(0x36484d),.216f,.211f,0,Stone};
    // 路沿上雨后残水分布在排水槽和路灯一侧，水膜的法线受细小风纹扰动。
    auto pool=[&](V origin,float w,float h,float k){
        auto point=[&](float t,float r){
            float q=tau*t;
            float d=r*(1+.131f*cosf(q*5+k)+.056f*sinf(q*9+k)+.021f*sinf(q*17-k));
            return origin+V{w*d*cosf(q),r*.00021f*cosf(q*7+k)+.0003f*sinf(r*11+q*3),h*d*sinf(q)};
        };
        g.patch([&](float u,float v){return point(u,v)+Y*.0011f;},55,8,wet.shade(.611f+.154f*sinf(k)));
        g.patch([&](float u,float v){return point(u,1+v*.137f);},55,2,darkWet);
    };
    for(int i=0;i<9;i++){
        float x=-5.658f+1.438f*i;
        pool(V{x,-.047f,-1.819f-.362f*rnd(91+i)},.42f+.58f*rnd(179+i),.176f+.216f*rnd(127+i),i*1.56f);
    }
    for(int i=0;i<6;i++){
        float x=-4.586f+.224f*i;
        pool(V{x,.0013f,-1.166f+.063f*rnd(155+i)},.138f,.049f,2.698f*i);
    }
    // 错落的檐滴残圈，溢到第一块石板的窄边止住。
    for(int i=0;i<14;i++){
        T p=up(V{-4.296f+1.37f*rnd(487+i),-.0449f,-1.844f-.253f*rnd(930+i)});
        g.ring(p,.021f,.022f,.0003f,wet,23);
    }
    for(int i=0;i<69;i++){
        V p={-5.716f+11.158f*rnd(714+i),.0011f,-1.197f+.199f*rnd(443+i)};
        g.ball(P(p)*S(.008f+.021f*rnd(91+i),.0011f,.009f),wet,7,4);
    }
    return g;
}
// 旧抹灰只在接头、管壁和常被碰到的边角发生剥落，单独保留粉刷补丁。
inline Geo age(){
    Geo g;
    auto chips=[&](T wall,float w,float h,Paint mat,int n,int seed){
        Random r{unsigned(seed)};
        for(int i=0;i<n;i++){
            T f=wall*P(r.f(-w*.5f,w*.5f),r.f(-h*.5f,h*.5f),.0009f)*RZ(r.f(-.831f,.44f));
            float width=r.f(.004f,.043f),height=width*r.f(.12f,.51f);
            Paint c=mat.shade(r.f(.78f,1.13f));
            V a=f.pt(V{width,0,0}),b=f.pt(V{-.4f*width,height,0}),d=f.pt(V{-width,0,0});
            g.facet(a,b,d,c,f.z);
            g.facet(a,d,f.pt(V{.14f*width,-.6f*height,0}),c.shade(.962f),f.z);
        }
    };
    for(float x:{-3.994f,-1.02f,.462f})chips(P(x,.38f,.119f),.35f,.406f,paint,65,954+int(x*13));
    chips(outward(-2.053f,.584f,6.139f),2.28f,.77f,paint,307,27);
    chips(outward(-2.265f,2.082f,6.139f),2.083f,.521f,paint,104,613);
    chips(P(-5.697f,1.179f,3.193f)*RY(.5f*piF),4.082f,1.951f,mortar,381,417);
    chips(P(1.732f,1.426f,3.555f)*RY(-.5f*piF),3.516f,1.783f,paint,251,443);
    for(int j=0;j<13;j++){
        float z=.237f+.46f*j;
        g.block({-5.692f,1.018f,z},{.009f,.006f,.454f},mortar.shade(.703f));
    }
    for(float x:{-4.863f,-3.303f,-1.413f,.286f,1.021f}){
        for(int j=0;j<3;j++){
            float z=6.139f-.0001f*j,l=.113f+.086f*rnd(int(51*x)+11*j);
            T f=outward(x+.017f*j,2.322f,z);
            g.facet(f.pt(-X*.009f),f.pt(X*.011f),f.pt(-Y*l),paint.shade(.707f),-Z);
        }
    }
    // 红绳绕在一枚铁钉上，斜跨两张不齐的便签，给修理台留出标记。
    for(int i=0;i<3;i++){
        T q=P(-.768f+.162f*i,1.28f+.068f*sinf(i*3.914f),.146f+.003f*i)*RZ(.091f*cosf(i*6.872f));
        g.box(q,{.151f,.207f,.0017f},i%2?lemon:paper);
        for(int n=0;n<7;n++){
            g.box(q*P(.004f,.057f-.018f*n,.0017f),{.081f+.054f*rnd(n+i),.003f,.001f},steelBlue);
        }
        g.disc(q*P(0,.089f,.005f),.009f,.009f,wine,13);
    }
    cable(g,V{-.769f,1.371f,.155f},V{-.607f,1.326f,.159f},.031f,.0015f,wine);
    return g;
}
inline bool occupied(V p){
    return p.x> -24.f&&p.x<7.f&&p.z>16.1f&&p.z<29.7f;
}
inline T vendor(){return P(1.679f,0,-4.563f)*RY(-.156f);}
inline Geo abovePavement(const Geo& src){
    Geo g;
    vector<int> remap(src.v.size(),-1);
    for(size_t k=0;k<src.idx.size();k+=3){
        float ymax=-100.f;
        for(int j=0;j<3;j++)ymax=std::max(ymax,src.v[src.idx[k+j]].p.y);
        if(ymax<.026f)continue;
        for(int j=0;j<3;j++){
            auto id=src.idx[k+j];
            if(remap[id]<0){remap[id]=int(g.v.size());g.v.push_back(src.v[id]);}
            g.idx.push_back(remap[id]);
        }
    }
    return g;
}
inline void city(Cast& c,float t,float power){
    // 旧城市的远景按 16 米网格随机生成。z=23 这排近处地块改由新楼占用，
    // 同一地块上的屋顶设备一起退出，保留调用者此前放入场景的实例。
    vector<size_t> previous;
    previous.reserve(c.all.size());
    for(auto &o:c.all)previous.push_back(o.inst.size());
    art::city(c,{},t,power);
    for(size_t i=0;i<c.all.size();i++){
        Object& o=c.all[i];
        if(!o.name.starts_with("sk09_"))continue;
        auto& a=o.inst;
        a.erase(std::remove_if(a.begin()+previous[i],a.end(),[](const Item& b){
            return occupied(b.p.xyz);
        }),a.end());
    }
}
inline void equipment(Cast& c,float time,float power){
    T room=roomRoot();
    auto show=[&](const string& name,T local=T{}){
        c.show("rm13_"+name,room*local,W,power);
    };
    for(auto n:{"table","small","cord"})show(n);
    c.show("bl36_window",room);
    c.show("bl36_supply",room*P(-7.374f,0,-3.523f));
    T rack=P(11.014f,0,-10.771f);
    show("rack",rack);show("loom",rack);
    for(int k=0;k<5;k++)for(int sign:{-1,1}){
        show("panel"+std::to_string((k+sign+1)%3),rack*P(2.66f*sign,.668f+5.21f*(k-1),0));
    }
    c.show("lab8_disk",room*room::diskRig());
    T crt=room*room::terminalRig();
    terminal::computer(c,crt,0,power);terminal::text(c,crt,1,power);
    lab::scope(c,room*room::scopeRig(),time,.82f*power,.284f*power,.345f);
    T phone=room*room::phoneRig();
    c.show("m3_enclosure",phone);c.show("m3_rear",phone);
    c.show("m3_lcd",phone,V{.39f,.58f,.619f},.11f*power);
    c.show("m3_indicator",phone*P(.917f,2.479f,.194f),W*.62f,power*.68f);
}
} // namespace detail

#include "staircase.inc"
inline void build(Cast& c){
    if(!c.names.contains("city9_row_0"))art::cityBuild(c);
    if(!c.names.contains("rm13_table"))room::build(c);
    if(!c.names.contains("crt13_monitor"))terminal::build(c);
    if(!c.names.contains("lab5_scope"))lab::build(c);
    if(!c.names.contains("m3_enclosure"))mobile::build(c);
    if(!c.names.contains("rn26_hall"))rain::build(c);
    if(!c.names.contains("~jp_type"))letter::build(c);
    c.make("bl36_window",detail::windowBay(c.all.at(c.names.at("rm13_walls")).geo));
    landing::build(c);
    c.make("bl36_shell",detail::shell());
    c.make("bl36_lane",detail::lane());c.make("bl36_signs",detail::signs());
    c.make("bl36_shop",detail::shop());c.make("bl36_sofa",detail::sofa());
    c.make("bl36_chair",detail::chair());c.make("bl36_tea",detail::tea());
    c.make("bl36_board",detail::whiteboard());c.make("bl36_storage",detail::storage());
    c.make("bl36_kitchen",detail::kitchen());c.make("bl36_microwave",detail::microwave());
    c.make("bl36_interior",detail::interior());
    c.make("bl36_portable",detail::television(true));c.make("bl36_console",detail::television(false));
    c.make("bl36_counter",detail::counter());
    c.make("~bl36_glass",detail::glazing());
    c.make("bl36_floor",detail::floorwear());c.make("bl36_under",detail::underDesk());
    c.make("bl36_leftovers",detail::leftovers());c.make("bl36_papers",detail::plotted());
    c.make("bl36_notes",detail::annotations());
    c.make("bl36_masonry",detail::masonry());
    c.make("bl36_supply",detail::benchSupply());
    c.make("bl36_damp",detail::kerbWet());c.make("bl36_age",detail::age());
    c.make("bl36_stack",detail::stacks());c.make("bl36_heater",detail::heater());
    c.make("bl36_radioCart",detail::till());
    c.make("bl36_curtains",detail::partitions());c.make("bl36_gear",detail::toolbox());
    c.make("bl36_wetLane",detail::abovePavement(c.all.at(c.names.at("bl36_lane")).geo));
    c.make("bl36_wetShell",detail::abovePavement(c.all.at(c.names.at("bl36_shell")).geo));
}
inline void draw(Cast& c,float time,float power){
    power=sat(power);
    detail::city(c,time,power);
    T root=site(),top=root*P(0,floor2,0);
    auto show=[&](const string& n,T pos){c.show("bl36_"+n,pos,W,power);};
    for(auto n:{"shell","shop","lane","signs","masonry","damp"})show(n,root);
    landing::show(c,entranceRoot(),power);
    for(auto n:{"interior","floor","under","leftovers","papers","curtains","age"})show(n,top);
    show("counter",root);
    T cart=top*P(-1.652f,0,4.236f)*RY(2.676f);
    show("gear",cart);show("stack",top);show("radioCart",top);
    show("heater",top*P(-2.712f,0,5.312f)*RY(2.821f));
    show("portable",top*P(-4.625f,.746f,.716f)*RY(.118f)*S(.741f));
    c.show("lab5_scope",cart*P(-.139f,.793f+.11588f,-.005f)*S(.053f));
    c.show("~bl36_glass",root);
    T tip=entranceRoot()*rain::umbrella(time);
    c.show("rn26_umbrella",tip);
    c.show("rn26_red",P(tip.pt(V{.006f,.794f,.014f}))*RZ(.179f)*RX(-.246f));
    for(float x:{-4.948f,-3.716f,-2.494f})for(int row=0;row<2;row++){
        if(x< -4.f||(!row&&x> -3.f)){
            bool portable=x< -4.f&&row;
            show(portable?"portable":"console",root*P(x,.565f+.712f*row,.566f)*RY(piF+.069f*sinf(x))*S(portable?.703f:1.029f));
            continue;
        }
        T crt=root*P(x,.565f+.712f*row,.398f)*RY(piF)*S(row?.081f:.092f)*room::terminalRig();
        c.show("crt13_monitor",crt);c.show("crt13_drive",crt);
        c.show("crt13_power",crt*P(1.786f,-2.119f,.169f),W*.53f,power*.74f);
    }
    terminal::computer(c,root*P(-1.889f,.8715f,3.095f)*RY(piF)*S(.082f)*room::terminalRig(),0,.42f*power);
    detail::equipment(c,time,power);
    show("sofa",top*P(-5.192f,0,3.172f)*RY(.5f*piF));
    show("tea",top*P(-4.043f,.006f,3.317f)*RY(.48f*piF));
    show("chair",top*P(-2.398f,0,1.695f)*RY(.241f));
    show("board",top*P(-2.188f,1.313f,6.074f)*RY(piF));
    show("notes",top*P(-2.188f,1.313f,6.074f)*RY(piF));
    show("storage",top*P(1.431f,0,3.253f)*RY(-.5f*piF));
    T sink=top*P(-.087f,0,5.812f)*RY(piF);
    show("kitchen",sink);show("microwave",sink*P(-.597f,.874f,.0f));
    for(V p:{V{6.198f,.351f,1.951f},V{6.198f,3.751f,2.788f}}){
        T ac=root*P(p)*RY(piF*.5f)*S(.512f);
        c.show("city9_hvac",ac);c.show("city9_bracket",ac);
    }
    c.show("city9_tank",root*P(2.937f,ceiling+.184f,3.441f)*S(.571f));
    c.show("city9_yagi",root*P(-3.479f,ceiling+.184f,1.327f)*RY(.9f)*S(.661f));
    c.show("city9_chiller",root*P(-1.667f,ceiling+.184f,3.728f)*S(.79f));
    c.show("city9_duct",root*P(-.482f,ceiling+.184f,3.741f)*S(.613f));
    T kerb=entranceRoot()*P(0,-.049f,0);
    c.show("st09_cycle",kerb*P(-2.594f,0,-3.211f)*RY(-.61f));
    c.show("st09_walk",kerb*P(-1.674f,0,-3.741f)*RY(-.06f));
    c.show("st09_walk",kerb*P(1.947f,0,-3.856f)*RY(-.06f));
    c.show("st09_post",kerb*P(1.386f,0,-3.747f)*RY(-.52f));
    c.show("st09_vending",kerb*detail::vendor(),W,power);
    c.show("rn27_lamps",kerb,W,power);c.show("rn27_trees",kerb);
}

// 在 rain::play 或 shelter::longTake 已经完成的楼梯口局部场景上调用。
// 旧城市的根姿态取自地面实例，同一时刻的车、列车和灯光只换坐标，不重新计时。
inline void replaceStreet(Cast& c){
    auto& anchor=c.all.at(c.names.at("city9_ground")).inst;
    if(anchor.size()!=1)throw std::runtime_error("雨街需要一组已布置的城市实例");
    if(!c.all.at(c.names.at("bl36_wetLane")).inst.empty())return;
    const Item a=anchor.front();
    T axes{V{a.x.x,a.y.x,a.z.x},V{a.x.y,a.y.y,a.z.y},V{a.x.z,a.y.z,a.z.z}};
    T oldToWorld=axes*P(-a.p.xyz);
    T local=P(-entranceRoot().p),city=local*oldToWorld;
    auto set=[](Item& b,T t){
        b.x=to4(t.x);b.y=to4(t.y);b.z=to4(t.z);b.p=to4(t.p,1);
    };
    for(Object& obj:c.all){
        bool st=obj.name.starts_with("st09_"),sky=obj.name.starts_with("sk09_");
        if(!st&&!sky&&!obj.name.starts_with("city9_"))continue;
        auto& items=obj.inst;size_t w=0;
        for(size_t i=0;i<items.size();i++){
            Item b=items[i];
            // 旧雨景在每个实物后紧跟一个倒立实例。仅去掉两侧临时店招及柜面。
            bool paired=st&&i+1<items.size()&&items[i+1].extra.w>.5f;
            if(paired){
                Item reflected=items[++i];
                if(obj.name.starts_with("st09_shop")||obj.name.starts_with("st09_name"))continue;
                if(obj.name=="st09_vending"){
                    set(b,detail::vendor());set(reflected,S(1,-1,1)*detail::vendor());
                }
                items[w++]=b;items[w++]=reflected;
                continue;
            }
            if(sky&&detail::occupied(oldToWorld.pt(b.p.xyz)))continue;
            set(b,city*T{b.x.xyz,b.y.xyz,b.z.xyz,b.p.xyz});
            items[w++]=b;
        }
        items.resize(w);
    }
    // 进楼、回身和走到街上用同一套墙面、梯级、工房橱窗及反射。
    T floor=local*site(),mirror=S(1,-1,1);
    c.show("bl36_wetLane",floor);
    c.show("bl36_wetLane",mirror*floor,W*.82f,.92f,0,0,0,1);
    c.show("bl36_wetShell",floor);c.show("bl36_window",local*roomRoot());
    landing::show(c,T{});c.show("bl36_shop",floor);c.show("bl36_counter",floor);
    c.show("bl36_masonry",floor);c.show("bl36_signs",floor);c.show("~bl36_glass",floor);
    // 左侧楼梯的实物与右侧 CRT 一起反射在湿路上。只把不透明物件倒置到路面下方。
    for(auto n:{"stg_stone","stg_well","bl36_stair","stg_rail","stg_display","stg_crt",
                "bl36_console","bl36_portable","bl36_signs","bl36_masonry","bl36_shop"}){
        auto& v=c.all.at(c.names.at(n)).inst;
        const size_t size=v.size();
        for(size_t j=0;j<size;j++){
            Item item=v[j];T xf{item.x.xyz,item.y.xyz,item.z.xyz,item.p.xyz};
            c.show(n,mirror*xf,W*.83f,.91f,0,0,0,1);
        }
    }
    T opposite=local*roof::block::facade(roof::block::streets[0]);
    c.show("city9_row_0",mirror*opposite,W*.75f,.66f,0,0,0,1);
    for(float x:{-4.948f,-3.716f,-2.494f}){
        T r=floor*P(x,.565f,.566f)*RY(piF+.069f*sinf(x))*S(1.029f);
        c.show("bl36_console",r);
        if(x> -4)c.show("stg_crt",r,W,.693f);
    }
}
inline void lighting(Stage& s,float power=1){
    s=art::winter(.318f,.156f);s.env=.521f;s.other.z=0;s.other.y=1;
    s.sun=unit(V{.602f,.398f,-.712f});s.key=rgb(0xffd09b);s.keyPower=3.12f;
    s.horizon=rgb(0xadcad7);s.fog=rgb(0x728497);s.depth=.029f;s.halo=.497f;
    s.shafts=.167f;s.exposed=.966f;s.bloom=.109f;s.streak=.038f;s.vignette=.497f;s.contrast=1.039f;
    s.aimShadow=site().pt(V{-.44f,2.981f,.372f});s.span=8.96f;
    s.point(0,site().pt(V{-2.77f,5.411f,2.364f}),rgb(0xffd294)*(4.59f*power),2.31f);
    s.point(1,site().pt(V{-3.561f,4.626f,-1.372f}),rgb(0x92d9ff)*4.717f,2.216f);
    s.point(2,site().pt(V{entryX+.116f,2.253f,1.514f}),rgb(0xffbf79)*(6.03f*power),2.51f);
}
inline void camera(Stage& s,V eye,V target,float fov,float tilt=0,float aperture=.004f){
    s.cam(site().pt(eye),site().pt(target),fov,tilt,aperture);
}
inline void camStreet(Stage& s,float u=.5f){
    u=sm(u);
    camera(s,mix(V{11.505f,1.499f,-2.056f},V{3.994f,1.951f,-3.571f},u),
          mix(V{4.51f,2.941f,-.583f},V{-1.694f,3.502f,-.037f},u),54.8f-8.f*u,-2.1f+3.24f*u);
}
inline void camDesk(Stage& s,float u=.5f){
    s.aimShadow=roomRoot().p;s.span=2.384f;
    camera(s,mix(V{-1.535f,4.542f,2.278f},V{-2.792f,4.324f,1.761f},sm(u)),
             V{-2.47f,4.04f,.721f},39.7f-8.78f*u,-2.417f+3.13f*u,.008f);
}
inline void camWindow(Stage& s,float u=.5f){
    camera(s,mix(V{-3.366f,4.207f,.183f},V{-3.298f,4.178f,.139f},u),
           mix(V{3.741f,1.417f,-4.61f},V{1.761f,1.722f,-4.291f},u),54.17f,1.4f,.001f);
}
inline void camLab(Stage& s,float u=.5f){
    camera(s,mix(V{.763f,4.811f,4.917f},V{-.427f,4.533f,4.267f},sm(u)),
             V{-2.746f,4.15f,1.89f},54.4f,-1.61f+2.8f*u);
}
// 从工房门前升到二楼开启的左下扇，窗内沿工作台左侧右转，最后停在 CRT。
// 正序传入 0→1，反序 1→0 即可得到完全相同的逆向轨迹。
inline void camThrough(Stage& s,float u){
    constexpr V eye[]={
        {.317f,1.436f,-4.483f},{-1.791f,2.627f,-3.667f},{-2.82f,3.756f,-2.419f},
        {-3.159f,4.181f,-1.276f},{-3.199f,4.166f,-.433f},{-3.247f,4.182f,.127f},
        {-3.351f,4.337f,.68f},{-3.342f,4.428f,1.212f},{-3.146f,4.457f,1.646f},
        {-2.73f,4.336f,1.634f},{-2.405f,4.214f,1.316f}
    };
    constexpr V aim[]={
        {-1.051f,2.546f,.083f},{-2.914f,3.732f,.183f},{-3.154f,4.203f,.337f},
        {-3.195f,4.163f,.624f},{-3.254f,4.221f,1.411f},{-3.594f,4.422f,2.618f},
        {-2.879f,4.218f,2.612f},{-2.126f,4.065f,1.173f},{-2.374f,4.027f,.891f},
        {-2.476f,4.082f,.742f},{-2.463f,4.119f,.732f}
    };
    u=sat(u);
    float span=10.f*(.717f*u+.283f*sm(u));
    auto spline=[&](const V* path){
        int j=std::min(9,int(span));
        float a=span-j;
        V p=path[j],q=path[j+1],m=(q-path[std::max(0,j-1)])*.5f,n=(path[std::min(10,j+2)]-p)*.5f;
        return mix(p,q,sm(a))+a*(1-a)*(m*(1-a)-n*a);
    };
    float out=sm(.69f,.993f,u),in=sm(.12f,.372f,u);
    V e=spline(eye),target=spline(aim);
    // 进入工作台转角后，用连续的方位角插值，避免瞄点靠近机身时突然甩过书架。
    if(u>.397f){
        V angles[std::size(eye)];
        for(int k=0;k<int(std::size(eye));k++){
            V d=aim[k]-eye[k];float n=len(d);
            float yaw=atan2f(d.x,d.z);
            if(k&&yaw-angles[k-1].x< -piF)yaw+=tau;
            angles[k]=V{yaw,asinf(d.y/n),n};
        }
        angles[6].x=23.6f*deg;angles[7].x=84.6f*deg;
        V a=spline(angles);
        V look=V{sinf(a.x)*cosf(a.y),sinf(a.y),cosf(a.x)*cosf(a.y)};
        target=mix(target,e+look*a.z,sm(.397f,.493f,u));
    }
    s.aimShadow=mix(site().pt(V{-2.f,3.441f,-.39f}),roomRoot().p,sm(.168f,.621f,u));
    s.span=mix(6.43f,2.584f,in);s.other.y=1;
    s.exposed*=1.f+.095f*sm(.464f,.711f,u);
    camera(s,e,target,63.27f-15.94f*in+6.372f*sm(.42f,.63f,u)-21.83f*out,
           -1.73f+3.41f*in-4.87f*sm(.54f,.734f,u)+3.19f*out,.0031f+.0064f*out);
}
} // namespace blocklab
