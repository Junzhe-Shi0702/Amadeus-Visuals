#pragma once
#include "../../source/lab.hpp"

// SG0_IBG046A（#665）和 leap.inc 共用机体坐标，正面为 +Z。
namespace period_lab {
namespace detail {
constexpr float midX=-.352f,midY=-.567f,halfX=1.183f,halfY=.769f;
constexpr float left=midX-halfX,right=midX+halfX,bottom=midY-halfY,top=midY+halfY;

// 05e 的机壳、封边、门板和玻璃均为闭合长方体。只在投影盖住整扇
// 观察窗的前后平面上开孔，保留原倒角、网丝、门轴及把手。
inline Geo reuseAssembly(const Geo& source){
    Geo g;
    g.v=source.v;
    // 05e 的网丝后方原是一块黑板。改用低反差的灰蓝金属，减少亮炉腔前的闪烁。
    for(auto& v:g.v){
        if(v.c.w!=Alloy || fabsf(v.p.z-1.5f)>.003f ||
           fabsf(v.p.x-midX)>1.22f || fabsf(v.p.y-midY)>.80f)continue;
        v.c.xyz=rgb(0x687984);
        v.m.x=.49f;v.m.y=.17f;
    }
    g.idx.reserve(source.idx.size());
    for(size_t k=0;k<source.idx.size();k+=3){
        auto i=source.idx[k],j=source.idx[k+1],l=source.idx[k+2];
        const Vertex& v=source.v[i];
        V a=v.p.xyz,b=source.v[j].p.xyz,d=source.v[l].p.xyz;
        V lo=simd_min(a,simd_min(b,d)),hi=simd_max(a,simd_max(b,d));
        if(lo.z>1.2f && hi.z-lo.z<1e-5f && lo.x<left && hi.x>right && lo.y<bottom && hi.y>top){
            // Geo::plane 的两个三角形共用对角线，沿水平边的首片重建整面。
            if(a.y==b.y){
                Paint m{v.c.xyz,v.m.x,v.m.y,v.m.z,int(v.c.w)};
                auto strip=[&](float x0,float y0,float x1,float y1){
                    g.plane({x0,y0,a.z},{x1,y0,a.z},{x1,y1,a.z},{x0,y1,a.z},v.n.xyz,m);
                };
                strip(lo.x,lo.y,hi.x,bottom);strip(lo.x,top,hi.x,hi.y);
                strip(lo.x,bottom,left,top);strip(right,bottom,hi.x,top);
            }
            continue;
        }
        // 两个悬置垫取代原本贯通头顶的软条，耳罩上的织物仍用原网格。
        if(v.c.w==Fabric && lo.y>-.8f)continue;
        // 只替换顶板中间那颗多脚黑块，去掉三层黑块上重复的 IC / 1R2。
        if(lo.y>1.949f && lo.x>.68f && hi.x<1.25f && lo.z>-.184f && hi.z<.12f)continue;
        if(lo.y>1.6f && lo.x>.72f && hi.x<1.19f && v.c.w==Plain && v.c.x>.55f && hi.y-lo.y<1e-5f)continue;
        g.tri(i,j,l);
    }
    return g;
}
inline void chamber(Geo& g){
    const Paint finish{rgb(0xaeb6b5),.43f,.19f,0,Porcelain};
    const Paint dish{rgb(0x829799),.219f,.276f,0,Shell};
    const Paint lip{rgb(0xd3ddda),.179f,.376f,0,Shell};
    // 玻璃圆盘边缘在口沿后方，保留从斜上方观察时的遮挡和视差。
    T wall=P(midX,midY,.055f);
    lab::work::housing(g,wall,{2.58f,1.812f,2.43f},.146f,.015f,finish,.079f);
    g.box(wall*P(0,0,-1.191f),{2.48f,1.719f,.061f},finish.shade(.68f),.016f);
    lab::work::housing(g,P(midX,midY,1.356f),{2*halfX+.142f,2*halfY+.142f,.281f},
                       .127f,.012f,lab::work::graphite,.074f);
    T tray=P(midX,-1.289f,.088f)*RX(-piF*.5f);
    g.disc(tray*P(0,0,-.066f),.113f,.079f,lab::work::caseGrey,20,.01f);
    g.torus(tray*P(0,0,-.062f),.639f,.027f,lab::work::absWhite,54,8);
    for(int i=0;i<3;i++)g.disc(tray*RZ(i*tau/3)*P(.639f,0,-.063f)*RY(piF*.5f),
                               .043f,.058f,lab::work::absWhite,16,.01f);
    g.lathe(tray,{{0,-.025f},{.953f,-.025f},{1.048f,.002f},{1.076f,.042f},
                  {1.059f,.059f},{1.024f,.041f},{.954f,.013f},{0,.013f}},dish,72);
    g.torus(tray*P(0,0,.048f),1.061f,.013f,lip,72,8);
}
inline void controls(Geo& g){
    using namespace lab::work;
    const Paint amberLens{rgb(0xcf8246),.25f,.16f,.12f,Shell};
    const Paint greenLens{rgb(0x64dc93),.22f,.15f,.55f,Shell};
    for(int i=0;i<3;i++){
        T light=P(-1.537f,1.25f-.138f*i,1.343f);
        g.ring(light,.025f,.038f,.024f,graphite,18,.004f);
        g.ball(light*P(0,0,.013f)*S(.026f,.026f,.021f),i?amberLens:greenLens,16,8);
    }
    // 读数管上侧的深色窗、水平方帽和机械拨轮中缝均见 #665。
    g.block({1.501f,.667f,1.499f},{.658f,.138f,.04f},graphite,.012f);
    g.block({1.501f,.667f,1.522f},{.624f,.109f,.011f},Paint{rgb(0x384942),.22f,.37f,0,Shell},.005f);
    g.block({1.592f,1.332f,1.359f},{.19f,.061f,.051f},alu,.009f);
    g.block({1.501f,-.296f,1.671f},{.638f,.01f,.005f},black);
    // 顶板上两枚相邻方块各有一对端子，沿用原图可辨认的顶面印字。
    const Paint core{rgb(0x959991),.61f,.18f};
    for(float x:{.84f,1.151f}){
        T body=P(x,2.017f,-.034f);
        for(float side:{-1.f,1.f})
            g.box(body*P(.111f*side,-.055f,0),{.067f,.029f,.195f},alu,.005f);
        g.box(body,{.265f,.126f,.265f},core,.015f);
        label(g,body*P(0,.064f,0)*RX(-piF*.5f),"1R2",.078f,rubber);
    }
}
inline void grille(Geo& g,T cup){
    using namespace lab::work;
    // 真正的六角冲孔边线。各孔仅绘三条共享边，中央原有的椭圆片在前。
    g.disc(cup*P(0,0,.118f),.354f,.004f,rubber,44);
    constexpr float r=.025f;
    for(int row=-9;row<=9;row++)for(int col=-8;col<=8;col++){
        V p={sqrtf(3.f)*r*(col+.5f*(row%2)),1.5f*r*row,.122f};
        if(simd_length(p.xy)>.328f)continue;
        for(int k=0;k<3;k++){
            V a=p+polar((k+.5f)*piF/3)*r,b=p+polar((k+1.5f)*piF/3)*r;
            V w=unit(cross(Z,b-a))*.0028f;
            g.plane(cup.pt(a-w),cup.pt(b-w),cup.pt(b+w),cup.pt(a+w),unit(cup.z),graphite);
        }
    }
}
inline void supports(Geo& g){
    using namespace lab::work;
    // 与 Story::leapBand / leapCup 的两个铰点同轴，脉冲仍走原有弧线。
    T band=P(3.029f,-1.424f,1.231f)*RY(-.42f);
    const Paint felt{rgb(0x212831),.79f,.04f,0,Fabric};
    const Paint strut{rgb(0x566772),.39f,.59f,0,Alloy};
    for(float s:{-1.f,1.f}){
        T cup=band*P(.751f*s,0,0)*RY(s*piF*.5f)*S(.93f,1,1);
        grille(g,cup);
        V base={.751f*s,.399f,.014f},elbow={.651f*s,.582f,-.03f};
        V pin={.591f*s,.748f,-.14f},cap={.383f*s,.863f,-.205f};
        for(auto [a,b]:{std::pair{base,elbow},std::pair{elbow,pin},std::pair{pin,cap}}){
            g.rod(band.pt(a),band.pt(b),.038f,strut,12);
            g.rod(band.pt(a+Z*.034f),band.pt(b+Z*.034f),.009f,alu,8);
        }
        for(V joint:{elbow,pin}){
            T t=band*P(joint);
            g.disc(t,.061f,.088f,strut,20,.008f);
            g.disc(t*P(0,0,.046f),.038f,.012f,alu,16,.004f);
            g.disc(t*P(0,0,.053f),.02f,.006f,graphite,16);
        }
        T pad=band*P(cap)*RZ(-s*.5f)*RX(-.28f);
        g.ball(pad*S(.17f,.038f,.12f),strut,22,10);
        g.ball(pad*P(0,-.046f,0)*S(.182f,.067f,.129f),felt,26,12);
    }
    // 排线落在左耳罩上方的斜面夹座，保留原来的进线位置和应力套。
    T clamp=band*P(-.61f,.373f,.086f)*RY(-.14f);
    g.box(clamp,{.457f,.086f,.297f},graphite,.027f);
    g.extrude({{-.225f,0},{.225f,0},{.145f,.102f},{-.148f,.102f}},
              clamp*P(0,.035f,0),.274f,alu);
    g.box(clamp*P(0,.139f,0),{.257f,.009f,.239f},strut,.003f);
}
} // namespace detail

inline void build(Cast& c){
    auto g=detail::reuseAssembly(c.all.at(c.names.at("leap8_oven")).geo);
    detail::chamber(g);
    detail::controls(g);
    detail::supports(g);
    c.make("period_lab_assembly",std::move(g));
}
inline void apply(Cast& c,float t){
    if(t<0 || lroundf(t*60.f)>1414)return;
    auto& base=c.all.at(c.names.at("leap8_oven")).inst;
    if(!base.empty())c.all.at(c.names.at("period_lab_assembly")).inst.swap(base);
}
} // namespace period_lab
