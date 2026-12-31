#pragma once
#include "neighborhood.hpp"

// 中央通り横断部。局所 +X 朝北，+Z 朝车站。西侧店铺地面在 z=-26.70。
// 地面、标线、道路设施没有图片材质。元件以米为单位，所有面在同一个深度缓冲里。
namespace roads05k {
using skyline::steel;
using skyline::zinc;
using skyline::grout;
using skyline::black;
const Paint paving{rgb(0x464e51),.86f,.024f,0,86};
const Paint stripe{rgb(0xd9dacf),.818f,.017f,.019f,87};
const Paint kerb{rgb(0xa4a5a1),.813f,.022f,0,Stone};
const Paint granite{rgb(0x848582),.751f,.028f,0,88};
const Paint tactile{rgb(0xebbd4c),.692f,.013f,.017f};
const Paint green{rgb(0x35605c),.507f,.252f,.01f};
const Paint girder{rgb(0x25534d),.633f,.321f,.013f};
const Paint ivory{rgb(0xdddfdb),.412f,.293f,.036f};
const Paint rubber{rgb(0x242829),.83f,.025f};
const Paint amber{rgb(0xd78c31),.771f,.016f,.029f,87};
inline void stripes(Geo& g){
    // 一整块连续细粒沥青，Z 为东西向，X 为道路纵向。路口两端不放虚线和车辆。
    g.block({0,-.261f,0},{520,.522f,520},paving);
    auto line=[&](float x,float z,float w,float h,Paint m=stripe){
        g.block({x,.0022f,z},{w,.0044f,h},m);
    };
    // 贴近高架北侧的宽横道，另一组在桥南。均避开路沿，不画穿过楼体的条纹。
    for(auto [x,w]:std::array<std::pair<float,float>,2>{{{4.17f,5.27f},{-13.83f,4.46f}}}){
        for(int i=0;i<17;i++)line(x,-20.637f+i*1.013f,w,.479f);
        for(int s:{-1,1})for(int j=-3;j<=3;j++){
            auto p=P(x+j*.329f,.042f,s<0?-21.893f:-3.308f);
            g.box(p,{.327f,.021f,.311f},tactile);
            for(int k=-2;k<=2;k++)for(int t=-2;t<=2;t++)
                g.disc(p*P(.059f*k,.015f,.058f*t)*RX(-.5f*piF),.0128f,.0061f,tactile,6);
        }
    }
    // 进路口的停止线、转向箭头、左侧通行分隔线和两侧路缘线。
    for(int s:{-1,1}){
        float x=s<0?-17.669f:8.48f;
        line(x,-12.571f+4.172f*s,.381f,8.29f);
        for(int j=0;j<25;j++){
            float q=x+s*(2.66f+4.976f*j);
            for(int k:{-1,1})line(q,-12.57f+k*4.093f,2.41f,.13f);
        }
        line(x+s*58.f,-12.57f,116.f,.117f,amber);
        for(float l:{-20.95f,-4.19f})line(x+s*58.f,l,116.f,.121f);
        for(int k=0;k<2;k++){
           T a=P(x+s*(5.34f+11.4f*k),.003f,-12.57f+s*1.984f)*RY(s>0?0:piF);
           g.box(a,{2.21f,.005f,.167f},stripe);
           for(float dr:{-1.f,1.f})g.box(a*P(-.794f,0,dr*.278f)*RY(-.584f*dr),{1.07f,.005f,.153f},stripe);
        }
    }
    for(float z:{-20.95f,-4.19f,-12.57f})line(181.241f,z,113.509f,.111f,z==-12.57f?amber:stripe);
    for(int j=0;j<21;j++)for(float d:{-1.f,1.f})line(135.541f+4.976f*j,-12.57f+d*4.093f,2.41f,.124f);
    // 路口两侧的导流带，前景的几道白线真正落在路面。
    for(int s:{-1,1}){
        float z=s<0?-20.964f:-4.182f;
        for(int i=-11;i<=0;i++)line(float(i),z,.457f,1.887f);
        for(int i=-1;i<=1;i+=2)line(-5.5f,z+i*1.078f,11.43f,.109f);
    }
    auto strip=[&](float begin,float end,bool west){
        float edge=west?-21.86f:-3.28f,side=west?-1.f:1.f;
        float k=(begin+end)*.5f,len=end-begin;
        float wide=west?4.824f:5.87f;
        g.block({k,.055f,edge+side*wide*.5f},{len,.11f,wide},granite);
        for(int i=0;i<int(len);i++){
            float x=begin+i+.5f;
            g.block({x,.078f,edge},{.987f,.158f,.169f},kerb);
            g.block({x,.122f,edge+side*1.038f},{.995f,.031f,.285f},tactile);
            for(float t:{-.091f,-.031f,.031f,.091f})
                g.block({x,.144f,edge+side*(1.04f+t)},{.97f,.014f,.022f},tactile);
            if(i%6==2){
                T p=P(x,.01f,edge-side*.238f);
                g.box(p,{.613f,.019f,.355f},steel);
                for(int j=0;j<9;j++)g.box(p*P(.062f*(j-4),.023f,0),{.037f,.012f,.288f},black);
            }
        }
    };
    for(bool w:{true,false}){
        strip(-90.f,-16.25f,w);
        strip(-11.14f,1.264f,w);
        strip(7.52f,95.6f,w);
    }
    for(bool west:{false,true}){
        float z=west?-24.269f:-.351f;
        g.block({163.663f,.054f,z},{136.12f,.108f,west?4.823f:5.861f},granite);
        for(int i=0;i<9;i++){
            float x=102.184f+i*15.316f;
            T post=P(x,.104f,west?-22.403f:-2.826f)*RY(west?0:piF);
            g.rod(post.p,post.pt({0,6.707f,0}),.084f,steel,8,.76f);
            g.rod(post.pt({0,6.661f,0}),post.pt({0,6.932f,1.771f}),.051f,steel,7);
            g.box(post*P(0,6.897f,1.862f),{.436f,.144f,1.098f},steel);
            g.box(post*P(0,6.824f,1.911f),{.321f,.084f,.848f},skyline::sodium);
        }
    }
    // 步道与店门之间的坡面。盲道后留出无障碍斜坡。
    for(bool west:{false,true})for(float x:{4.392f,-13.695f}){
        float side=west?-1.f:1.f,z=west?-21.859f:-3.276f;
        float len=x>0?3.128f:2.555f;
        g.box(P(x,.041f,z+.662f*side)*RX(-side*.066f),{2*len,.039f,1.335f},granite);
        float reach=west?4.824f:5.87f;
        g.box(P(x,.055f,z+(reach+1.32f)*.5f*side),{2*len-.008f,.11f,reach-1.32f},granite);
        for(int k=-3;k<=3;k++){
            T tile=P(x+.323f*k,.117f,z+1.491f*side);
            g.box(tile,{.32f,.018f,.309f},tactile);
            for(int j=-2;j<=2;++j)for(int l=-2;l<=2;++l)
                g.disc(tile*P(.057f*j,.0115f,.058f*l)*RX(-piF*.5f),.012f,.006f,tactile,6);
        }
    }
    for(V p:{V{-6.87f,.006f,-19.329f},V{-.379f,.006f,-8.028f},V{10.6f,.006f,-9.724f}}){
        T a=P(p)*RX(-.5f*piF);
        g.disc(a,.337f,.011f,skyline::steel,44);g.ring(a*P(0,0,.008f),.301f,.327f,.013f,black,48);
        g.ring(a*P(0,0,.015f),.145f,.151f,.004f,skyline::zinc,32);
        for(int i=0;i<28;i++)g.box(a*RZ(i*tau/28.f)*P(.224f,0,.013f),{.114f,.017f,.011f},grout);
    }
}
inline void pedestrian(Geo& g,T t){
    // 行人绿灯与交叉车道红灯分开，灯箱设两层防雨帽。
    g.box(t,{.335f,.687f,.144f},black,.021f);
    for(int j=0;j<2;j++){
        T a=t*P(0,j==0?.165f:-.165f,.079f);
        g.box(a,{.279f,.274f,.021f},j?green.shade(.233f):rubber,.011f);
        g.box(a*P(0,.148f,.068f)*RX(.027f),{.299f,.016f,.19f},steel);
        for(int d:{-1,1})g.box(a*P(.144f*d,.053f,.045f),{.013f,.183f,.112f},steel);
    }
    T b=t*P(0,-.164f,.101f);
    auto l=[&](V a,V v,float r){g.rod(b.pt(a),b.pt(v),r,lit(rgb(0x59ffca),2.18f),7);};
    g.disc(b*P(.019f,.092f,0),.023f,.013f,lit(rgb(0x59ffca),2.4f),12);
    l(V{.014f,.061f,0},V{-.012f,-.016f,0},.02f);
    l(V{.01f,.046f,0},V{-.047f,.031f,0},.012f);
    l(V{-.047f,.031f,0},V{-.081f,-.011f,0},.011f);
    l(V{.015f,.046f,0},V{.051f,.008f,0},.012f);
    l(V{.051f,.008f,0},V{.094f,.018f,0},.011f);
    l(V{-.011f,-.014f,0},V{-.072f,-.11f,0},.014f);
    l(V{-.011f,-.014f,0},V{.045f,-.051f,0},.014f);
    l(V{.045f,-.051f,0},V{.071f,-.111f,0},.014f);
}
inline void fittings(Geo& g){
    // 日本横型三灯，朝向车行方向。行人另看与抵达方向相对的竖式灯箱。
    for(float side:{-1.f,1.f}){
        T pole=P(side<0?.886f:7.835f,.116f,side<0?-22.2f:-2.774f);
        g.rod(pole.p,pole.pt({0,6.27f,0}),.099f,steel,14,.773f);
        g.disc(pole*P(0,.169f,0)*RX(-.5f*piF),.183f,.341f,grout,12);
        auto face=pole*RY(side>0?piF:0.f);
        pedestrian(g,face*P(.27f,2.656f,0));
        g.box(face*P(.147f,2.656f,-.08f),{.256f,.092f,.15f},zinc);
        g.rod(face.pt({0,5.586f,0}),face.pt({0,5.587f,2.94f}),.071f,steel,10);
        g.rod(face.pt({0,6.18f,0}),face.pt({0,5.608f,2.31f}),.028f,zinc,8);
        T t=face*P(0,5.3f,2.441f)*RY(.5f*piF);
        g.box(t,{1.344f,.495f,.218f},steel,.082f);
        for(int j=-1;j<=1;j++){
            T b=t*P(j*.418f,0,.129f);
            g.disc(b,.152f,.041f,j==1?lit(rgb(0xff3926),2.04f):rubber,22);
            g.ring(b*P(0,0,.129f),.165f,.182f,.221f,black,17,0,.04f,piF-.08f);
        }
    }
    // 柱脚与圆管护栏，空出两侧横道。
    for(float z:{-22.319f,-2.913f})for(auto [start,n]:std::array<std::pair<float,int>,3>{{{-32.25f,9},{-10.72f,6},{9.475f,12}}}){
        for(int i=0;i<=n;i++){
            float x=start+i*1.8f;
            g.rod({x,.106f,z},{x,.906f,z},.04f,steel,10);
            g.disc(P(x,.923f,z)*RX(-piF*.5f),.056f,.043f,grout,9);
        }
        for(float h:{.381f,.813f})g.rod({start,h,z},{start+n*1.8f,h,z},.031f,steel,9);
    }
    // 斜跨车道的钢索，两端各接一座带套管的横担，弧垂后仍在行车净空以上。
    for(float side:{-1.f,1.f}){
        V stem=side<0?V{.886f,6.225f,-22.2f}:V{7.835f,6.225f,-2.774f};
        g.rod(stem,stem+Y*.87f,.067f,steel,10);
        g.rod(stem+Y*.585f-X*.125f,stem+Y*.585f+X*.958f,.042f,steel,9);
        g.rod(stem,stem+Y*.585f+X*.77f,.027f,steel,9);
        for(int j=0;j<4;j++){
            V a=stem+X*(.26f*j)+Y*.578f;
            g.rod(a,a+Y*.209f,.034f,ivory,8);
            for(int i=0;i<3;i++)g.rod(a+Y*(.048f*i+.067f),a+Y*(.048f*i+.085f),.057f,ivory,9);
        }
    }
    for(int j=0;j<4;j++){
        V a={.886f+j*.26f,7.01f,-22.2f},b={7.835f+j*.26f,7.01f,-2.774f};
        g.curve([=](float t){return mix(a,b,t)-Y*((.68f+.043f*j)*4*t*(1-t));},j==0?.018f:.012f,rubber,35,5);
    }
}
inline void viaduct(Geo& g){
    // 総武線高架。面向西，左负 X，右正 X。桥下净空 9.3 m；双线窄轨中心距 3.84 m。
    constexpr float xc=-4.55f,rail=10.743f;
    g.block({xc,9.871f,8.f},{9.76f,1.041f,188.f},girder);
    // 道碴分别承托两股轨枕。轨底与枕木用垫板衔接，桥面留排水带。
    for(float side:{-1.f,1.f}){
        float x=xc+side*1.921f;
        g.block({x,10.428f,8},{3.576f,.104f,188},Paint{rgb(0x646569),.87f,.02f,0,89});
        for(int i=0;i<269;i++)for(float dx:{-.5335f,.5335f})
            g.block({x+dx,10.598f,101.44f-.696f*i},{.262f,.128f,.192f},black);
    }
    for(int sign:{-1,1}){
        float x=xc+sign*4.873f;
        g.block({x,10.31f,8.f},{.136f,1.894f,188.f},green);
        for(float h:{9.383f,11.227f})g.block({x,h,8.f},{.416f,.121f,188.f},green.shade(1.28f));
        for(int i=0;i<=110;i++){
            T b=P(x,10.303f,-85.64f+i*1.7f);
            g.box(b,{.282f,1.801f,.141f},green);
            if(i%4==0)for(int side:{-1,1})for(int k=0;k<5;k++)
                g.disc(b*P(sign*.166f,.377f*k-.768f,.125f*side)*RY(sign*.5f*piF),.026f,.019f,green.shade(.68f),7);
        }
        float tx=xc+sign*1.921f;
        for(int dir:{-1,1}){
            float at=tx+.5335f*dir;
            g.block({at,rail-.048f,8},{.061f,.109f,188},steel);
            g.block({at,rail+.013f,8},{.081f,.033f,188},zinc);
        }
        for(int j=0;j<269;j++)g.block({tx,10.476f,101.44f-.696f*j},{2.143f,.133f,.222f},grout);
        for(float h:{15.571f,16.293f})g.rod({tx,h,-86},{tx,h,102},.016f,black,5);
    }
    for(int j=0;j<7;j++){
        float z=14.2f+26.76f*(j-3);
        for(float x:{-9.196f,.152f}){
            g.rod({x,11.23f,z},{x,16.82f,z},.093f,steel,10,.85f);
            g.rod({x,15.42f,z},{x>0?x-1.562f:x+1.562f,16.6f,z},.054f,steel,7);
        }
        g.block({xc,16.667f,z},{9.499f,.164f,.172f},steel);
        for(float x:{xc-1.921f,xc+1.921f})g.rod({x,16.667f,z},{x,15.58f,z},.039f,black,7);
    }
    // 梁底横撑从一侧桥座到另一侧。中央通り范围内没有桥墩。
    for(int i=0;i<16;i++){
        T p=P(xc,9.358f,1.59f-i*1.731f);
        g.box(p,{9.74f,.145f,.203f},green);
        for(int k=-1;k<=1;k++)g.line(p.pt({k*3.172f-1.48f,0,-1.65f}),p.pt({k*3.172f+1.48f,0,0}),.097f,.082f,green);
    }
    for(float z:{-25.64f,-1.05f,12.38f,30.4f,49.3f,67.6f,86.31f,-48.51f,-68.1f}){
        // 过街跨做一根完整的钢横梁，桥柱位于门脸两侧，避开中央字牌。
        g.block({xc,9.093f,z},{9.714f,.549f,1.311f},girder);
        for(float xi:{-8.12f,-.996f}){
            float x=z==-25.64f?(xi<xc?-9.171f:.065f):xi;
            g.block({x,4.72f,z},{1.02f,9.44f,1.29f},skyline::cement);
            g.block({x,8.96f,z},{1.39f,.831f,1.664f},kerb);
            g.block({x,.61f,z},{1.28f,1.22f,1.53f},skyline::grout);
            for(int i=0;i<4;i++)g.block({x,1.35f+1.81f*i,z},{1.036f,.064f,1.299f},skyline::grout);
        }
    }
    // 车站侧的桥下店铺，门面朝向沿高架走的行人。
    g.block({xc,4.615f,51.36f},{8.91f,9.23f,98.77f},skyline::cement);
    for(int sign:{-1,1}){
        for(int j=0;j<22;j++){
            T t=P(xc+sign*4.461f,0,4.254f+4.432f*j)*RY(sign*.5f*piF);
            g.box(t*P(0,1.57f,.023f),{4.242f,3.12f,.109f},skyline::glass);
            for(int k=-2;k<3;k++)g.box(t*P(.957f*k,1.57f,.112f),{.049f,3.061f,.073f},steel);
            g.box(t*P(0,3.45f,.118f),{4.32f,.714f,.267f},j%3==0?ivory:j%3==1?amber:skyline::scarlet);
            g.box(t*P(0,3.173f,.555f),{4.421f,.102f,1.16f},green);
            for(int k=0;k<4;k++)g.box(t*P(k*.93f-1.42f,6.54f,.041f),{.829f,1.67f,.146f},skyline::smoke);
        }
    }
}
inline void build(Cast& c){
    Geo paint,signal,bridge;
    stripes(paint);fittings(signal);viaduct(bridge);
    c.make("ak5_road",std::move(paint));
    c.make("ak5_lights",std::move(signal));
    c.make("ak5_sobu",std::move(bridge));
}
}
