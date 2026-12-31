#pragma once
#include "../../source/geometry.hpp"

// 電気街口北広場。+X 为北，+Z 为东。地面与场景共用 root，楼间的广场和步桥留给街区。
// 31 层和 22 层按两楼的公开资料排布。ダイビル的裙房、塔身退距与屋顶设备按远景近似。
namespace north05k {
const Paint steel{rgb(0x78878c),.422f,.46f},cap{rgb(0xa5b2af),.485f,.27f};
const Paint frame{rgb(0x32434c),.445f,.32f},base{rgb(0x3e494f),.576f,.14f,0,Stone};
const Paint blue{rgb(0x416779),.229f,.32f},grey{rgb(0x63797e),.236f,.275f};
const Paint white{rgb(0xcad8cf),.41f,.13f,.595f},bulb{rgb(0xe29465),.42f,.08f,.843f};

// 以四片玻璃幕墙包住结构芯。办公窗用单面四边形；只在分层和转角处给构件厚度。
inline void panel(Geo& g,T f,float w,float h,Paint p){
    V a=f.x*(.5f*w),b=f.y*(.5f*h);
    g.plane(f.p-a-b,f.p+a-b,f.p+a+b,f.p-a+b,f.z,p);
}
inline void floors(Geo& g,V mid,V size,int rows,int nx,int nz,Paint glass,int seed,bool fins=false){
    g.block(mid,size,frame);
    const float pitch=size.y/rows;
    for(int k=0;k<4;k++){
        float width=k%2?size.z:size.x,depth=k%2?size.x:size.z;
        int count=k%2?nz:nx;
        T wall=P(mid)*RY(k*piF*.5f)*P(0,-size.y*.5f,depth*.5f);
        float span=width/count;
        for(int r=0;r<rows;r++){
            float y=(r+.526f)*pitch;
            // 连续两三个开间属于同一间办公室。灯的选择与时间和摄影机位置无关。
            for(int j=0;j<count;j++){
                int id=seed+1391*k+73*r+(j+r%3)/3;
                float daylight=.823f+.34f*rnd(id+4526)+.078f*rnd(seed+j+50*k);
                Paint pane=glass.shade(daylight);
                if(rnd(id)<.319f){
                    bool warm=rnd(id+52)<.52f;
                    pane.c=mix(pane.c,warm?rgb(0xb0956d):rgb(0x8cabb9),.486f);
                    pane.lit=(warm?1.24f:.843f)*(.52f+.48f*rnd(id+316));
                }
                panel(g,wall*P(-width*.5f+(j+.5f)*span,y,.044f),span-.131f,pitch*.757f,pane);
            }
            panel(g,wall*P(0,(r+.069f)*pitch,.06f),width,.164f,steel);
        }
        for(int j=1;j<count;j++){
            float x=span*(j-.5f*count);
            if(fins&&k%2==0){
                // UDX 东西长立面遮阳翼片，向街侧折出。单片覆盖全高。
                V a=wall.pt({x,0,.071f}),b=wall.pt({x+.148f,0,.452f});
                g.plane(a,b,b+size.y*Y,a+size.y*Y,unit(cross(b-a,Y)),steel);
            }else if(j%3==0)g.box(wall*P(x,.5f*size.y,.092f),{.155f,size.y,.187f},steel);
        }
    }
}
inline void roof(Geo& g,V mid,float w,float d,float h){
    g.block(mid+Y*((h-.21f)*.5f),{w,h-.21f,d},steel);
    g.block(mid+Y*(h-.106f),{w+.417f,.212f,d+.417f},cap);
    for(float s:{-1.f,1.f}){
        T screen=P(mid)*RY(s*.5f*piF)*P(0,h*.5f,w*.5f+.028f);
        panel(g,screen,d*.894f,h*.748f,frame);
        for(int j=-2;j<=2;j++)panel(g,screen*P(0,h*.131f*j,.027f),d*.9f,.116f,steel);
    }
}
inline void beacon(Geo& g,V p){
    g.block(p+Y*.313f,{.232f,.626f,.232f},frame);
    g.block(p+Y*.718f,{.296f,.208f,.296f},Paint{rgb(0xf34933),.35f,.07f,2.3f});
}
inline Geo daibiru(){
    Geo g;
    // 会展裙房向东的门廊和南侧入口。三道楼板决定低层外轮廓。
    floors(g,V{61,5.227f,47},V{35.8f,10.454f,39.8f},2,10,11,grey,12065);
    g.block({61,5.272f,48},{42,.475f,48},steel);
    g.block({61,10.396f,48},{42,.698f,48},base);
    for(int i=0;i<6;i++){
        float t=i*.2f;
        g.block({42.17f+37.66f*t,5.113f,69.46f},{.674f,10.226f,.774f},cap);
        if(i)g.block({42.17f,5.113f,69.46f-42.68f*t},{.674f,10.226f,.774f},cap);
    }
    g.block({61,9.846f,70.24f},{38.72f,.19f,.393f},white);
    g.block({41.456f,9.846f,48.24f},{.393f,.19f,42.32f},white);
    floors(g,V{61,16.315f,48},V{41.14f,11.16f,46.85f},2,11,12,blue.shade(.762f),30824);
    g.block({61,22.015f,48},{41.97f,.618f,47.795f},base);
    // 低层 4 层，上部沿窄长的玻璃塔身分 27 层。转角用银灰色封边。
    constexpr float foot=22.26f,top=140.94f;
    floors(g,V{61,(foot+top)*.5f,48},V{34.28f,top-foot,40.16f},27,11,13,blue,14305);
    for(float x:{43.91f,78.09f})for(float z:{27.966f,68.034f}){
        g.block({x,(foot+top)*.5f,z},{.371f,top-foot,.371f},steel);
        beacon(g,V{x,141.81f,z});
    }
    for(int floor:{0,7,18,27})
        g.block({61,foot+(top-foot)*floor/27,48},{34.71f,.361f,40.59f},steel);
    g.block({61,141.367f,48},{34.85f,.894f,40.73f},cap);
    roof(g,V{61,141.81f,46.62f},29.79f,30.72f,5.69f);
    return g;
}
// 广场侧的大屏在架空层内。照明笔画和暗色箱体分开，避免远景中出现整块白斑。
inline void vision(Geo& g,T f){
    g.box(f,{12.55f,7.086f,.763f},frame);
    panel(g,f*P(0,0,.402f),11.90f,6.52f,Paint{rgb(0x1b455e),.41f,.074f,.21f});
    auto bar=[&](float x,float y,float u,float v){
        g.line(f.pt({x,y,.467f}),f.pt({u,v,.467f}),.438f,.437f,white);
    };
    bar(-4.33f,1.36f,-4.33f,-.944f);bar(-4.33f,-.944f,-3.91f,-1.36f);
    bar(-3.91f,-1.36f,-2.49f,-1.36f);bar(-2.49f,-1.36f,-2.07f,-.944f);bar(-2.07f,-.944f,-2.07f,1.36f);
    bar(-1.054f,-1.36f,-1.054f,1.36f);
    for(float s:{-1.f,1.f}){
        bar(-1.05f,s*1.36f,.652f,s*1.36f);bar(.652f,s*1.36f,1.28f,s*.824f);
        bar(2.11f,s*1.489f,4.379f,-s*1.489f);
    }
    bar(1.28f,-.824f,1.28f,.824f);
}
inline Geo udx(){
    Geo g;
    constexpr float x=162.55f,z=77.05f;
    // 20 米通高的柱廊内，商铺和大厅退到成对的外柱之后。
    floors(g,V{x+1.691f,9.615f,z},V{126.4f,19.23f,34.22f},4,28,8,grey.shade(.694f),62397);
    for(float y:{5.12f,10.048f,14.947f}){
        g.block({x+1.97f,y,z},{130.71f,.349f,38.66f},steel);
        g.block({x+1.97f,y-.193f,z+19.13f},{128.37f,.113f,.16f},bulb);
    }
    for(int i=0;i<9;i++)for(float side:{-1.f,1.f})for(float d:{-1.f,1.f}){
        g.block({x+(i-4)*16.451f+d*.801f,9.785f,z+19.926f*side},{.733f,19.57f,.839f},cap);
    }
    g.block({x,19.619f,z},{137.1f,.762f,44.9f},base);
    T south=P(95.224f,0,z)*RY(-piF*.5f);
    g.box(south*P(0,5.416f,-2.533f),{39.54f,.416f,7.126f},steel);
    g.box(south*P(0,5.148f,.953f),{38.739f,.142f,.128f},white);
    for(float side:{-1.f,1.f})for(float a:{8.65f,15.91f})
        g.box(south*P(side*a,10.045f,-.322f),{.461f,18.841f,.666f},steel);
    vision(g,south*P(1.268f,13.274f,0));
    // 第五层入口大厅与 6 至 22 层整层办公空间分开处理。
    floors(g,V{x,22.413f,z},V{133.86f,4.882f,41.96f},1,30,10,blue.shade(.707f),3559);
    constexpr float bottom=24.82f,top=99.46f;
    floors(g,V{x,.5f*(bottom+top),z},V{136.54f,top-bottom,43.8f},17,36,12,grey,8837,true);
    for(float y:{24.87f,99.546f})g.block({x,y,z},{137.1f,.344f,44.9f},cap);
    for(float a:{-1.f,1.f}){
        g.block({x+68.26f*a,62.12f,z},{.346f,74.38f,5.14f},steel);
        for(float d:{-1.f,1.f})beacon(g,V{x+67.805f*a,99.71f,z+21.311f*d});
        roof(g,V{x+37.51f*a,99.71f,z},40.1f,26.61f,7.29f);
    }
    roof(g,V{x,99.71f,z},24.38f,20.78f,4.17f);
    return g;
}
inline void build(Cast& c){
    c.make("north05k_daibiru",daibiru());
    c.make("north05k_udx",udx());
}
inline void place(Cast& c,T root,float night){
    float evening=sm(night);
    V tint=mix(W,V{.911f,.931f,.997f},evening);
    float lights=mix(.018f,1.06f,evening);
    c.show("north05k_daibiru",root,tint,lights);
    c.show("north05k_udx",root,tint,lights);
}
}
