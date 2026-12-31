#pragma once
#include "crossroads_05k.hpp"

// 电气街口南侧。统一街面坐标，屋顶发射塔沿用片中原型，落位是本片调度选择。
namespace electric05k {
constexpr V origin={-25.54f,0,69.50f};
constexpr float landing=3.26f,deskY=-12.f+landing;
constexpr V curb={0,deskY,0};
const V offset=-origin;
inline void shopRow(Geo& g){
    using namespace roof::block;
    // 沿高架南缘窄店面。卷帘、凹进的展窗和空调格栅分层，转角让出引线出口。
    for(int j=0;j<17;++j){
        const float length=4.776f;
        float z=13.33f+j*length;
        T f=P(-19.82f,0,z)*RY(-.5f*piF);
        float h= j<4?7.65f:j>12?6.477f:4.274f;
        Paint coat=j%5==0?tile:j%2==1?ash:mortar;
        Paint trim=j%4==0?blue:(j%4==1?redOxide:(j%4==2?green:ash));
        g.box(f*P(0,h*.5f,-5.049f),{length-.018f,h,9.714f},coat);
        for(float side:{-1.f,1.f})g.box(f*P(side*2.295f,1.49f,-.082f),{.169f,2.973f,.578f},tile);
        for(int k=-2;k<=2;k++){
            T bay=f*P(.871f*k,1.462f,-.141f);
            g.box(bay,{.862f,2.743f,.109f},(j+7*k)%7==0?darkGlass:roof::block::glass);
            g.box(bay*P(0,1.081f,.107f),{.846f,.087f,.086f},tin);
            for(float a:{-.417f,.417f})g.box(bay*P(a,0,.091f),{.04f,2.71f,.081f},roof::block::pipe);
            if(k==0||k==1)g.box(bay*P(.341f,.09f,.177f),{.032f,.606f,.043f},zinc);
            else{
                for(int level=-2;level<=2;level++){
                    T shelf=bay*P(0,.327f*level-.246f,.093f);
                    g.box(shelf,{.802f,.038f,.179f},roof::block::pipe);
                    for(int a=-1;a<=1;a++)g.box(shelf*P(.239f*a,.153f,.007f),{.198f,.207f,.107f},
                          ((a+k+j+7*level+86)%3)==0?ceramic:trim);
                }
            }
        }
        g.box(f*P(0,2.951f,.391f),{4.754f,.116f,1.153f},trim);
        g.box(f*P(0,3.391f,.047f),{4.749f,.798f,.494f},trim);
        g.box(f*P(0,2.871f,.738f),{3.877f,.043f,.097f},j%2?lamp:warm);
        g.box(f*P(0,h,-5.062f),{length-.004f,.215f,9.967f},tin);
        for(int q=0;q<4;q++)g.box(f*P(0,h+.184f,-1.214f-2.184f*q),{4.728f,.164f,.06f},roof::block::pipe);
        if(h>6.f){
            for(int k=-2;k<=2;k++){
                g.box(f*P(k*.869f,5.12f,-.152f),{.789f,1.826f,.098f},roof::block::glass);
                g.box(f*P(k*.869f,5.44f,-.081f),{.794f,.05f,.044f},tin);
            }
            g.box(f*P(0,4.148f,-.052f),{4.767f,.154f,.39f},zinc);
        }
    }
    // 通到车站的路与两侧排水沟。两条车止短线不越过中央通り。
    for(float x:{-30.377f,-20.873f}){
        g.block({x,.014f,45.114f},{.223f,.025f,84.82f},roads05k::granite);
        g.block({x+(x<-25?.227f:-.227f),.005f,45.114f},{.082f,.009f,84.82f},roads05k::stripe);
        for(int j=0;j<19;j++){
           T drain=P(x,.032f,5.144f+j*4.44f);
           g.box(drain,{.219f,.046f,.726f},tin);
           for(int k=-5;k<=5;k++)g.box(drain*P(0,.026f,k*.061f),{.156f,.015f,.030f},black);
        }
    }
    // 声纹离开室内的低层外廊。木桌四脚落在实体屋面内。
    T porch=P(origin+Y*landing);
    g.box(porch*P(-9.572f,-1.647f,1.834f),{9.015f,3.259f,12.72f},ash);
    g.box(porch*P(-9.572f,-.099f,1.834f),{9.284f,.198f,12.982f},zinc);
    g.box(porch*P(-11.316f,3.532f,1.834f),{5.319f,7.064f,12.671f},tile);
    for(int j=-2;j<=2;j++)for(int floor=0;floor<2;floor++){
        T win=porch*P(-8.637f,1.758f+floor*3.32f,1.789f+2.469f*j);
        g.box(win,{.136f,2.821f,2.318f},roof::block::glass);
        g.box(win*P(.078f,.728f,0),{.089f,.051f,2.331f},tin);
        g.box(win*P(.078f,0,0),{.089f,2.819f,.047f},tin);
    }
    for(float z:{-4.543f,8.209f}){
        for(int i=0;i<=4;i++)g.box(porch*P(-5.05f-.894f*i,.531f,z),{.058f,1.062f,.066f},zinc);
        for(int j=0;j<3;j++)g.box(porch*P(-6.817f,.361f+j*.332f,z),{3.58f,.048f,.071f},zinc);
    }
    // 南侧另一段商业街沿会馆正面延伸到主路。
    for(float z:{9.103f,22.453f,85.46f}){
        T f=P(-33.16f,0,z)*RY(piF*.5f);
        g.box(f*P(0,4.278f,-1.921f),{12.803f,8.556f,3.859f},mortar);
        for(int j=-4;j<=4;j++){
            g.box(f*P(j*1.35f,1.556f,.028f),{1.274f,3.083f,.14f},roof::block::glass);
            g.box(f*P(j*1.35f,5.718f,.028f),{1.279f,2.428f,.133f},darkGlass);
            g.box(f*P(j*1.35f,6.052f,.098f),{1.279f,.062f,.083f},zinc);
        }
        g.box(f*P(0,3.706f,.079f),{12.781f,1.123f,.716f},redOxide);
        g.box(f*P(0,3.101f,.348f),{12.85f,.117f,1.404f},tin);
    }
}
// 北广场、站房与两条交叉高架。柱列躲开桥轴；站房后方的南北线处在总武线下层。
inline void station(Geo& g){
    using namespace roof::block;
    // 电气街口北侧广场连桥。进站方向是东，支柱避开沿高架的步行道。
    g.block({38.961f,.058f,83.137f},{31.839f,.116f,33.548f},roads05k::granite);
    for(int i=0;i<3;i++)for(int j=0;j<2;j++){
        V p={42.676f+4.03f*j,0,78.74f+13.22f*i};
        if(i<2)g.rod(p,p+Y*5.01f,.236f,zinc,10);
    }
    g.block({44.69f,5.064f,85.05f},{4.932f,.314f,24.871f},ash);
    for(float side:{-1.f,1.f}){
        g.block({44.69f+side*2.42f,6.28f,85.05f},{.079f,.072f,24.871f},zinc);
        for(int i=0;i<=23;i++)g.block({44.69f+side*2.42f,5.749f,73.021f+1.045f*i},{.068f,1.098f,.076f},tin);
    }
    for(int i=0;i<30;i++)g.block({32.652f+.316f*i,.193f+.17f*i,81.17f},{.323f,.168f+.337f*i,4.9f},mortar);
    for(float side:{-1.f,1.f})g.rod({32.501f,1.247f,81.17f+side*2.376f},{42.209f,6.417f,81.17f+side*2.376f},.051f,zinc,9);
    // 沿南北布置的隔墙、两座岛式站台和四条轨道，JR 总武线在高层横跨。
    g.block({0,4.582f,119.26f},{427.f,.581f,30.674f},ash);
    for(int k=-15;k<=16;k++)for(float z:{106.672f,118.381f,131.14f}){
        float x=13.234f*k+1.422f;
        g.block({x,2.206f,z},{1.086f,4.411f,1.491f},concrete);
        g.block({x,4.107f,z},{1.67f,.561f,4.006f},tile);
    }
    for(float z:{106.57f,117.184f,121.336f,131.95f}){
        for(float d:{-.534f,.534f})g.block({0,4.973f,z+d},{427.f,.231f,.076f},tin);
    }
    for(float z:{111.877f,126.643f}){
        g.block({-4.5f,5.513f,z},{218.78f,1.322f,7.283f},mortar);
        for(float d:{-3.412f,3.412f})g.block({-4.5f,6.189f,z+d},{218.78f,.031f,.284f},roads05k::tactile);
        for(int j=-9;j<=9;j++){
            if(j==0)continue;
            float x=-4.5f+j*11.474f;
            for(float d:{-2.451f,2.451f})g.block({x,7.91f,z+d},{.18f,3.583f,.188f},ash);
            g.block({x,9.592f,z},{11.468f,.241f,9.923f},tin);
            for(int i=-3;i<=3;i++)g.block({x,9.742f,z+i*1.394f},{11.475f,.093f,.111f},zinc);
        }
    }
    // 总武线桥身从引桥接进站厅。另一侧继续向东，避免画面中轨道在半空截断。
    g.block({-4.55f,9.871f,154.41f},{9.76f,1.041f,104.82f},roads05k::girder);
    for(float side:{-1.f,1.f}){
        g.block({-4.55f+side*4.811f,10.325f,154.41f},{.132f,1.897f,104.82f},roads05k::green);
        for(float d:{-.5335f,.5335f})
            g.block({-4.55f+1.921f*side+d,10.667f,154.41f},{.081f,.186f,104.82f},tin);
        for(float h:{15.571f,16.293f})g.rod({-4.55f+1.921f*side,h,102},{-4.55f+1.921f*side,h,206.82f},.016f,black,5);
    }
    for(int i=0;i<6;i++){
        float z=109.f+i*18.18f;
        for(float x:{-9.214f,.147f}){
           g.rod({x,11.19f,z},{x,16.941f,z},.091f,tin,10);
           if(z>135)g.block({x,4.76f,z},{1.164f,9.521f,1.326f},mortar);
        }
        g.block({-4.55f,16.789f,z},{9.442f,.181f,.163f},tin);
    }
    g.block({-4.55f,17.238f,133.77f},{20.41f,.472f,72.64f},ash);
    for(int k=-9;k<=9;k++)g.block({-4.55f+1.084f*k,17.492f,133.77f},{.084f,.113f,72.594f},zinc);
    for(int j=0;j<8;j++)for(float d:{-1.f,1.f}){
        V p={-4.55f+9.385f*d,9.52f,98.83f+j*9.967f};
        g.block(p+Y*3.795f,{.253f,7.668f,.247f},ash);
        g.block(p+Y*.411f,{3.174f,1.022f,9.964f},mortar);
    }
    // 西向站房正面。檐下玻璃、立柱和绿色腰线均有厚度。
    g.block({-4.55f,4.652f,100.14f},{46.1f,9.304f,6.586f},mortar);
    for(float x:{-18.71f,9.61f}){
        g.block({x,4.781f,96.554f},{17.34f,9.56f,1.153f},tile);
        g.block({x,4.367f,95.862f},{17.454f,.297f,.359f},green);
        for(int j=-3;j<=3;j++){
            g.block({x+2.421f*j,2.009f,95.94f},{2.297f,3.994f,.17f},darkGlass);
            g.block({x+2.421f*j,6.829f,95.94f},{2.339f,2.793f,.172f},roof::block::glass);
            g.block({x+2.421f*j,3.997f,95.691f},{2.387f,.078f,.282f},lamp);
        }
    }
}
inline void build(Cast& c){
    Geo blocks,wires,tracks;station(tracks);c.make("ak5_station",std::move(tracks));
    shopRow(blocks);c.make("ak5_shops",std::move(blocks));
    using namespace roof::block;
    for(int i:{0,1,3,4}){
        for(float y:{4.361f,5.523f})for(float x:{-1.387f,-.524f,1.342f}){
            V delta={x,y,0};
            cable(wires,poles[i]+delta,poles[i+1]+delta,.591f+.22f*x,.019f,wire);
        }
    }
    for(int j=0;j<3;j++){
        V a=poles[j]+Y*5.217f,b=poles[j+3]+Y*5.217f;
        cable(wires,a,b,.579f,.018f,wire);
    }
    c.make("ak5_feeder",std::move(wires));
}
inline void place(Cast& c,T street,float power){
    T voice=street*P(origin+Y*landing);
    c.show("ak5_shops",street);c.show("ak5_station",street);
    c.show("ak5_feeder",voice);
    for(V p:roof::block::poles)c.show("city9_pole",voice*P(p));
    T base=street*P(origin+roof::beacon+Y*.16f);
    c.show("city9_mast",base);c.show("city9_exchange",base,W,power);
    for(float z:{-.989f,1.125f})for(float x:{-2.59f,2.59f})
        c.show("city9_hvac",base*P(x,-2.915f,z)*RY((x>0?.5f:-.5f)*piF)*S(.767f));
    c.show("city9_yagi",base*P(3.44f,-2.892f,-1.95f)*RY(1.382f)*S(.672f));
}
}
