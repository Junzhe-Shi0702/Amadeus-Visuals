#pragma once
#include "../../source/geometry.hpp"
#include <CoreText/CoreText.h>

// 旧秋葉原ラジオ会館。米制坐标，原点在正面中线的地面，店门朝 +Z。
// 柱面宽 25.2，进深 15.4，压顶 27.8。招牌及雨棚的出挑单独计算。
namespace kaikan05k {
constexpr float exposure=.90f;
constexpr auto original="~cel#resg_bg008a1!kaikan";
const Paint tile{rgb(0xbac5bc),.68f,.04f,.026f,Stone},rim{rgb(0xcbd3c4),.48f,.24f,.043f};
const Paint ironwork{rgb(0x586a70),.45f,.48f,.028f,Alloy},seal{rgb(0x26373e),.57f,.12f};
const Paint enamel{rgb(0x8c9e9c),.42f,.26f,.026f},tint{rgb(0x38606c),.235f,.3f,.028f};
const Paint ochre{rgb(0xe6b717),.46f,.08f,.205f},bronze{rgb(0x856217),.51f,.18f,.043f};

// 底图在 1152 × 1530 的量测坐标下标定。每道窗单独按两条横梁解梯形，
// 沿高度细分，保证斜掠时原图里的窗梃不会在四边形对角线上折断。
inline void panel(Geo& g,T at,float w,float h,V2 tl,V2 tr,V2 bl,V2 br,int strips=6){
    const Paint ink{W,.38f,0,1,45};
    for(int j=0;j<=strips;j++){
        float v=float(j)/strips;
        for(int i=0;i<2;i++){
            V2 a=i?br:bl,b=i?tr:tl;
            auto n=g.vert(at.pt({w*(i-.5f),h*(v-.5f),0}),at.z,ink,
                          mix(a.x,b.x,v)/1152.f,1-mix(a.y,b.y,v)/1530.f);
            if(i&&j)g.quad(n-3,n-2,n,n-1);
        }
    }
}
inline void curtain(Geo& wall,Geo& art){
    // 首层向内退，橱窗上方整道大梁托住二楼。
    wall.block({0,13.65f,-8.59f},{25.2f,27.3f,13.62f},tile);
    wall.block({0,15.7f,-1.01f},{25.2f,23.2f,1.56f},tile);
    wall.block({0,17.36f,-.195f},{24.64f,18.64f,.16f},seal);
    struct Band{float y,l,r,v;};
    constexpr Band levels[]={{8.10f,74,1021,975},{10.33f,84,1006,884},
        {11.37f,90,998,830},{13.42f,100,989,748},{14.46f,111,980,697},
        {16.48f,120,971,625},{17.52f,130,963,581},{19.61f,139,955,510},
        {20.65f,148,946,471},{23.52f,158,941,379},{26.31f,171,928,288}};
    constexpr float left=-11.42f,right=9.66f,span=right-left;
    // 竖线的上下端分别量取。出版原画里的边跨稍窄，不能拿立面的两端等分。
    constexpr float bay[]={0,.058f,.132f,.206f,.280f,.342f,.417f,.494f,.571f,.647f,.709f,.785f,.862f,.936f,1};
    auto cut=[](Band row,int k){
        constexpr float top[]={171,208,264,322,381,429,487,547,606,665,712,771,829,885,928};
        constexpr float foot[]={74,130,200,272,344,405,476,549,622,696,755,827,900,970,1021};
        return k==0?row.l:k==14?row.r:mix(top[k],foot[k],(row.v-288)/687);
    };
    for(int i=0;i<10;i++){
        auto a=levels[i],b=levels[i+1];
        float mid=(a.y+b.y)*.5f,h=b.y-a.y;
        if(i<8&&(i&1)){
            wall.block({-.88f,mid,.013f},{21.32f,h,.39f},tile,.019f);
            for(float y:{a.y+.071f,b.y-.071f})
                wall.block({-.88f,y,.19f},{21.34f,.063f,.133f},rim);
            for(float x:{-4.58f,3.17f})if(i<=3){
                wall.block({x,mid,.223f},{.74f,.74f,.115f},ironwork);
                wall.block({x,mid,.282f},{.47f,.59f,.074f},enamel);
            }
        }else{
            for(int j=0;j<14;j++){
                float center=left+span*(bay[j]+bay[j+1])*.5f,w=span*(bay[j+1]-bay[j]);
                panel(art,P(center,mid,-.068f),w+.002f,h+.009f,
                      {cut(b,j)+1.62f,b.v},{cut(b,j+1)-1.62f,b.v},
                      {cut(a,j)+1.62f,a.v},{cut(a,j+1)-1.62f,a.v},3);
            }
        }
    }
    // 窗梃依次对齐原画 K-BOOKS 两端和上方太阳图案。顶层通窗没有横梁。
    for(float x:bay){
        float p=left+x*span;
        wall.block({p,17.23f,-.007f},{.061f,18.25f,.155f},ironwork);
        wall.block({p,17.23f,.073f},{.038f,18.25f,.038f},enamel);
        for(int i=1;i<8;i+=2)wall.block({p,(levels[i].y+levels[i+1].y)*.5f,.23f},{.108f,1.16f,.12f},rim);
    }
    for(float s:{-1.f,1.f}){
        wall.block({s*12.22f,17.3f,.064f},{.76f,18.59f,.73f},tile,.075f);
        for(int i=0;i<8;i++)wall.block({s*12.22f,8.53f+2.46f*i,.426f},{.701f,.032f,.015f},enamel);
    }
    wall.block({-11.61f,17.3f,.006f},{.452f,18.59f,.51f},rim);
    wall.block({0,26.78f,.016f},{25.29f,.9f,1.19f},rim,.044f);
    wall.block({0,26.327f,.013f},{25.24f,.104f,1.14f},ironwork);
    // 内侧是面向街道的卡牌店窄灯箱，外侧为垂直门面的双面出挑牌。
    wall.block({10.751f,17.03f,.137f},{2.18f,17.87f,.629f},seal,.042f);
    panel(art,P(10.75f,17.03f,.46f),2.10f,17.72f,{934,311},{976,311},{1025,965},{1117,965},24);
    wall.block({12.40f,19.44f,1.23f},{.465f,18.86f,2.24f},rim,.029f);
    for(int i=0;i<7;i++){
        float y=10.12f+3.099f*i;
        wall.block({12.4f,y,2.35f},{.46f,.041f,.027f},ironwork);
        wall.block({12.415f,y,.008f},{.446f,.197f,.736f},ironwork);
    }
    V2 a{962,223},b{981,192},c{1107,889},d{1151,849};
    panel(art,P(12.154f,19.44f,1.23f)*RY(-piF*.5f),2.18f,18.78f,a,b,c,d,32);
    panel(art,P(12.646f,19.44f,1.23f)*RY(piF*.5f),2.18f,18.78f,a,b,c,d,32);
    for(float x:{12.08f,12.72f})wall.rod({x,28.978f,.04f},{x,28.978f,2.4f},.032f,ironwork);
    for(float z:{.04f,.83f,1.62f,2.4f})wall.rod({12.08f,28.978f,z},{12.72f,28.978f,z},.029f,ironwork);
}
inline void roof(Geo& g){
    const Paint tar{rgb(0x657477),.76f,.035f},silver{rgb(0xbac3bc),.45f,.28f};
    g.block({0,27.282f,-7.70f},{25.2f,.17f,15.4f},tar);
    for(float z:{-.11f,-15.28f}){
        g.block({0,27.54f,z},{25.20f,.437f,.225f},tile);
        g.block({0,27.77f,z},{25.29f,.063f,.289f},rim);
    }
    for(float x:{-12.486f,12.486f}){
        g.block({x,27.54f,-7.7f},{.22f,.438f,15.01f},tile);
        g.block({x,27.77f,-7.7f},{.294f,.062f,14.96f},rim);
    }
    // 屋面防水搭缝、两组检修栏和退到后排的楼梯间。
    for(int i=-7;i<=7;i++)g.block({1.6f*i,27.368f,-7.7f},{.021f,.016f,14.91f},ironwork);
    for(float x:{-4.03f,3.15f}){
        for(float d:{-.785f,.785f})g.rod({x+d,27.36f,-.31f},{x+d,28.032f,-.31f},.034f,ironwork);
        g.rod({x-.81f,28.028f,-.31f},{x+.81f,28.028f,-.31f},.035f,ironwork);
    }
    g.block({6.48f,28.64f,-11.02f},{5.33f,2.65f,4.47f},tile,.049f);
    g.block({6.48f,29.988f,-11.02f},{5.64f,.17f,4.79f},rim,.028f);
    g.block({6.48f,30.089f,-11.02f},{5.33f,.044f,4.46f},enamel);
    g.block({7.48f,28.478f,-8.779f},{1.19f,2.172f,.096f},ironwork);
    g.block({7.48f,28.445f,-8.713f},{1.064f,2.077f,.08f},enamel);
    g.block({7.48f,29.027f,-8.657f},{.568f,.39f,.041f},tint);
    g.block({7.9f,28.411f,-8.64f},{.057f,.27f,.092f},silver);
    g.block({5.31f,28.78f,-8.75f},{1.91f,.79f,.14f},seal);
    for(int i=0;i<7;i++)g.block({5.31f,28.43f+i*.114f,-8.649f},{1.93f,.049f,.134f},enamel);
    for(float z:{-11.66f,-7.16f}){
        for(int i=0;i<4;i++){
            float x=-9.64f+2.26f*i;
            g.block({x,27.459f,z},{1.95f,.191f,2.44f},ironwork);
            g.block({x,28.127f,z},{1.76f,1.177f,2.198f},silver,.042f);
            g.block({x,28.104f,z+1.094f},{1.526f,.845f,.049f},seal);
            for(int n=0;n<6;n++)g.block({x,27.751f+.144f*n,z+1.127f},{1.55f,.054f,.067f},enamel);
            T fan=P(x,28.737f,z)*RX(-piF*.5f);
            g.disc(fan,.738f,.068f,seal,22);
            g.ring(fan*P(0,0,.034f),.678f,.759f,.094f,rim,22);
            for(int n=0;n<6;n++)g.box(fan*RZ(tau*n/6)*P(.39f,0,.054f)*RZ(.43f),{.518f,.163f,.04f},ironwork);
            g.disc(fan*P(0,0,.087f),.133f,.097f,silver,10);
            for(int n=-4;n<=4;n++){
                float f=.148f*n,r=sqrtf(.47f-f*f);
                g.rod(fan.pt({f,-r,.112f}),fan.pt({f,r,.112f}),.012f,enamel,5);
            }
        }
        g.block({-5.62f,27.642f,z-1.491f},{10.546f,.376f,.495f},enamel,.026f);
        for(int i=0;i<4;i++)g.block({-9.64f+2.26f*i,27.638f,z-1.17f},{.493f,.357f,.401f},silver);
    }
    for(float x:{-.41f,.097f,.604f})g.wire({V{x,27.53f,-13.53f},V{x,27.53f,-3.95f-x},V{x+.16f,27.53f,-3.79f-x},
        V{5.08f-x,27.53f,-3.79f-x},V{5.23f-x,27.53f,-3.98f-x},V{5.23f-x,27.53f,-8.86f}},.09f,silver);
}
// 店招字壳。用同一套截面在轮廓内填面、保留字腔，字身向灯箱背板挤出。
struct Letter {
    using Contour=vector<V2>;
    vector<Contour> rings;
    static void read(void* ctx,const CGPathElement* e){
        auto& paths=static_cast<Letter*>(ctx)->rings;
        auto p=[&](int i){return V2{float(e->points[i].x),float(e->points[i].y)};};
        if(e->type==kCGPathElementMoveToPoint)paths.push_back({p(0)});
        else if(e->type==kCGPathElementAddLineToPoint)paths.back().push_back(p(0));
        else if(e->type!=kCGPathElementCloseSubpath){
            bool cubic=e->type==kCGPathElementAddCurveToPoint;
            V2 a=paths.back().back(),b=p(0),c=p(1),d=cubic?p(2):c;
            auto eval=[&](float a,float b,float c,float d,float u){
                float bc=mix(b,c,u),q=mix(mix(a,b,u),bc,u);
                return cubic?mix(q,mix(bc,mix(c,d,u),u),u):q;
            };
            for(int i=1;i<=5;i++)paths.back().push_back({eval(a.x,b.x,c.x,d.x,i*.2f),eval(a.y,b.y,c.y,d.y,i*.2f)});
        }
    }
    void mount(Geo& g,T frame,Paint face,Paint edge,Paint lip)const{
        struct Edge {V a,b;float x(float y)const{return mix(a.x,b.x,ramp(a.y,b.y,y));}};
        vector<Edge> lines;vector<float> heights;
        auto point=[&](V2 p){return frame.pt({p.x,p.y,0});};
        for(auto& loop:rings){
            V a=point(loop.back());
            for(auto p:loop){
                V b=point(p);
                if(len(b-a)>.00001f){
                    g.plane(a,b,b-Z*.212f,a-Z*.212f,unit(cross(b-a,Z)),edge);
                    g.line(a+.006f*Z,b+.006f*Z,.023f,.023f,lip);
                    if(a.y!=b.y){lines.push_back({a,b});heights.push_back(a.y);heights.push_back(b.y);}
                }
                a=b;
            }
        }
        std::sort(heights.begin(),heights.end());
        for(size_t i=1;i<heights.size();i++){
            float a=heights[i-1],b=heights[i];
            if(b-a<.000005f)continue;
            float h=.5f*(a+b);
            vector<Edge> active;
            for(auto e:lines)if((e.a.y>h)!=(e.b.y>h))active.push_back(e);
            std::sort(active.begin(),active.end(),[&](auto l,auto r){return l.x(h)<r.x(h);});
            if(active.size()%2)throw std::runtime_error("会馆字壳的闭合轮廓缺边");
            for(size_t k=1;k<active.size();k+=2){
                auto l=active[k-1],r=active[k];
                V p={l.x(a),a,frame.p.z},q={r.x(a),a,frame.p.z},s={l.x(b),b,frame.p.z},t={r.x(b),b,frame.p.z};
                if(q.x-p.x>.000001f)g.facet(p,q,t,face,Z);
                if(t.x-s.x>.000001f)g.facet(p,t,s,face,Z);
            }
        }
    }
};
inline void marquee(Geo& g){
    g.block({0,6.471f,.612f},{25.33f,3.258f,1.676f},ochre,.027f);
    g.block({0,4.455f,.472f},{25.29f,.832f,1.676f},ochre.shade(.84f),.022f);
    g.block({0,4.043f,.459f},{25.26f,.087f,1.655f},bronze);
    for(int i=-112;i<=112;i++)
        g.block({.112f*i,6.48f,1.466f},{.033f,2.991f,.052f},ochre.shade(1.115f));
    for(float y:{4.94f,6.52f,8.003f})g.block({0,y,1.481f},{25.26f,.042f,.054f},ochre);
    // resg_bg008a1 中央字标，取自原图 (375,2600) 起的 2290 × 542 像素区域。
    // 保留原来的方头、弯钩、折角和绿色浊点，复原成厚字壳。
    T base=P(-8.244f,8.043f,1.678f)*S(.0072f,-.00592f,1);
    const Paint face{rgb(0xa11432),.38f,.12f,.151f},edge{rgb(0x490d24),.48f,.23f,.043f};
    const Paint lip{rgb(0xee3050),.33f,.18f,.249f};
    auto red=[&](std::initializer_list<Letter::Contour> parts){Letter{parts}.mount(g,base,face,edge,lip);};
    red({{{129,110},{448,110},{448,177},{129,177}}});
    red({{{99,195},{472,195},{472,310},{416,341},{366,380},{306,446},{145,454},{145,436},
          {205,386},{267,344},{331,308},{380,282},{380,256},{99,256}}});
    for(float y:{110.f,190.f})red({{{516,y},{714,y},{714,y+65},{516,y+65}}});
    red({{{804,151},{889,151},{889,293},{846,306},{789,331},{742,363},{680,433},{520,439},
          {562,390},{622,346},{685,311},{750,282},{804,263}}});
    for(V2 q:{V2{795,95},V2{870,59}}){
        T p=P(base.pt({q.x,q.y,0}));
        g.disc(p*P(0,0,-.104f),.267f,.222f,Paint{rgb(0x133430),.34f,.24f,.093f},24);
        g.ring(p*P(0,0,.011f),.199f,.23f,.027f,Paint{rgb(0x20964b),.33f,.16f,.17f},24);
    }
    red({{{927,139},{1152,139},{1152,99},{1240,99},{1240,139},{1285,139},{1285,199},{1240,199},
          {1240,432},{1152,432},{1152,291},{1118,310},{1078,343},{1044,383},{1014,433},{914,433},
          {941,378},{976,337},{1015,303},{1057,274},{1112,244},{1152,227},{1152,199},{927,199}}});
    red({{{1318,169},{1494,82},{1556,82},{1720,167},{1720,231},{1647,199},{1647,261},{1396,261},
          {1396,201},{1318,237}},{{1411,204},{1499,150},{1557,150},{1631,204}}});
    red({{{1335,276},{1694,276},{1694,341},{1499,341},{1454,391},{1625,391},{1622,368},{1692,368},
          {1714,437},{1332,437},{1332,390},{1361,390},{1404,341},{1335,341}}});
    red({{{1769,126},{1862,86},{1906,86},{1978,118},{1978,180},{1908,153},{1863,153},{1769,194}}});
    red({{{1987,114},{2057,89},{2057,74},{2125,74},{2125,89},{2199,114},{2199,175},{2161,175},
          {2111,155},{2072,155},{2016,179},{1987,179}}});
    red({{{1789,195},{1857,195},{1857,171},{1918,171},{1918,195},{1979,195},{1979,355},{1848,355},
          {1848,392},{1923,392},{1919,368},{1967,368},{1985,443},{1777,443},{1777,388},{1789,388}},
         {{1848,229},{1929,229},{1929,270},{1848,270}},{{1848,285},{1929,285},{1929,321},{1848,321}}});
    red({{{2007,183},{2174,183},{2174,302},{2060,302},{2060,324},{2194,324},{2194,452},{2007,446}},
         {{2060,224},{2128,224},{2128,267},{2060,267}},{{2060,362},{2149,362},{2149,393},{2060,393}}});
    // 原画左右各有缺字。沿用系统日文字体，只生成这里需要的六个独立字壳。
    const Paint blue{rgb(0x106ac7),.37f,.17f,.221f},navy{rgb(0x122d51),.4f,.22f,.028f};
    const Paint line{rgb(0x1b83da),.35f,.21f,.21f};
    for(int i=0;i<6;i++){
        UniChar ch=u"世界の秋葉原"[i];CGGlyph glyph=0;
        auto font=CTFontCreateWithName(CFSTR("HiraginoSans-W8"),100,nullptr);
        bool found=CTFontGetGlyphsForCharacters(font,&ch,&glyph,1);
        auto path=found?CTFontCreatePathForGlyph(font,glyph,nullptr):nullptr;
        CFRelease(font);
        if(!path)throw std::runtime_error("会馆蓝字轮廓缺失");
        auto r=CGPathGetPathBoundingBox(path);
        Letter kana;CGPathApply(path,&kana,Letter::read);CGPathRelease(path);
        T frame=P((i<3?-10.22f:10.22f)+(i%3-1)*1.369f,6.735f,1.671f)*S(.01347f,.01518f,1);
        kana.mount(g,frame*P(-CGRectGetMidX(r),-CGRectGetMidY(r),0),blue,navy,line);
    }
}
inline void shops(Geo& g,Geo& art){
    // 入口退到柱廊后面。分三段取无人店面，避开路面的车、路桩和车轮。
    g.block({0,.064f,-.294f},{25.2f,.128f,3.357f},ironwork);
    g.block({0,3.943f,-.311f},{25.2f,.244f,3.209f},seal);
    auto shop=[&](float a,float b,float l,float r,float bottom){
        float m=(a+b)*.5f;
        g.block({m,2.021f,-1.738f},{b-a,3.793f,.147f},seal);
        panel(art,P(m,1.978f,-1.646f),b-a-.027f,3.68f,{l,1234},{r,1234},{l,bottom},{r,bottom},2);
        g.block({m,3.733f,.06f},{b-a-.284f,.188f,.418f},enamel);
        g.block({m,3.635f,.133f},{b-a-.441f,.064f,.268f},Paint{rgb(0xc1ebe0),.36f,.07f,.55f});
    };
    shop(-12.34f,-7.80f,4,222,1369);
    shop(-7.8f,-3.72f,265,415,1383);
    shop(-3.72f,2.22f,419,648,1382);
    shop(2.22f,4.03f,652,744,1384);
    shop(4.03f,10.86f,787,1115,1387);
    shop(10.86f,12.34f,1114,1151,1391);
    for(float x:{-12.4f,-7.8f,-3.72f,2.22f,4.03f,10.86f,12.4f})
        g.block({x,1.991f,-1.546f},{.157f,3.752f,.236f},ironwork);
    for(float x:{-12.22f,-7.03f,4.143f,12.22f}){
        g.block({x,2.062f,.98f},{.531f,4.107f,.55f},ironwork,.027f);
        g.block({x,.331f,.978f},{.574f,.54f,.601f},seal,.023f);
        g.block({x,3.847f,.981f},{.641f,.259f,.641f},enamel,.021f);
    }
}
inline void flanks(Geo& g){
    // 侧面保留混凝土端墙、水平腰线、铝合金窗和落水管。后部两开间为设备层百叶。
    for(float sign:{-1.f,1.f}){
        T face=P(sign*12.6f,0,-7.7f)*RY(sign*piF*.5f);
        for(int i=0;i<7;i++){
            float y=5.64f+3.16f*i;
            g.box(face*P(0,y-1.256f,.023f),{15.34f,.183f,.135f},enamel);
            for(int j=-2;j<=2;j++){
                T f=face*P(j*2.423f,y,0);
                g.box(f*P(0,0,.036f),{2.16f,1.721f,.102f},ironwork);
                g.box(f*P(0,0,.089f),{2.027f,1.591f,.03f},tint.shade(.69f+.35f*rnd(i*5+j+14)));
                g.box(f*P(0,.414f,.122f),{2.069f,.061f,.073f},enamel);
                g.box(f*P(0,0,.128f),{.066f,1.622f,.076f},enamel);
                g.box(f*P(0,-.861f,.121f),{2.212f,.101f,.34f},rim);
                if(j*sign==2&&i>3)for(int k=-4;k<=4;k++)
                    g.box(f*P(0,.162f*k,.165f)*RX(.19f),{2.103f,.094f,.091f},enamel);
            }
        }
        for(float z:{-1.204f,-14.413f}){
            V p={sign*12.756f,.027f,z};
            g.rod(p,p+Y*27.486f,.081f,enamel,8);
            for(int i=0;i<8;i++)g.block(p+Y*(1.832f+3.16f*i),{.265f,.109f,.25f},ironwork);
        }
    }
}
inline void build(Cast& c){
    Geo wall,art;
    curtain(wall,art);
    roof(wall);
    marquee(wall);
    shops(wall,art);
    flanks(wall);
    c.make("kaikan05k_building",std::move(wall));
    c.make(original,std::move(art));
}
inline void place(Cast& c,T root){
    c.show("kaikan05k_building",root);
    c.show(original,root,V{exposure,3,1},1,0,0,1,1);
}
}
