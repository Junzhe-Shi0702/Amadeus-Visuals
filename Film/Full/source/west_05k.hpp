#pragma once
#include "kaikan_05k.hpp"

// 中央通り西侧。以路面为 0，正面朝东 (+Z)，右转进入高架下的侧街。
// 所有门楣、拱口、窗洞和屋顶都在同一坐标系，摄影机无需参与建模。
namespace west05k {
constexpr float front=-26.7f,back=-42.f;
constexpr auto artName="~cel#resg_bg047a1!west";
constexpr float paperExposure=.93f;
const Paint stone{rgb(0xc2c9c4),.59f,.04f,.029f,Stone},warm{rgb(0xe0ded2),.47f,.08f,.06f};
const Paint metal{rgb(0x697477),.42f,.52f,.019f,Alloy},seal{rgb(0x283337),.57f,.12f};
const Paint smoke{rgb(0x34545a),.19f,.34f,.021f},green{rgb(0x5b786d),.56f,.17f,.046f};
const Paint red{rgb(0xb51f35),.43f,.105f,.087f},wine{rgb(0x681523),.51f,.127f,.035f};
const Paint lamp{rgb(0xe6f4de),.38f,.106f,.811f},blue{rgb(0x1260b0),.346f,.16f,.224f};
const Paint sign{rgb(0xe1e5d9),.39f,.08f,.227f},amber{rgb(0xe38428),.39f,.134f,.159f};

struct Cut{float l,t,r,b;};
// 原画为 3072 × 1728，以下局部采用 864 × 486 量测坐标。
// 只从橱窗、柜内货架、海报或小型招牌内取样，不把街景带到立面上。
inline void print(Geo& g,T at,float w,float h,Cut clip){
    const Paint stock{W,.37f,0,1,45};
    V n=unit(at.z);
    unsigned a=g.vert(at.pt({-w*.5f,-h*.5f,0}),n,stock,clip.l/864,1-clip.b/486);
    g.vert(at.pt({w*.5f,-h*.5f,0}),n,stock,clip.r/864,1-clip.b/486);
    g.vert(at.pt({w*.5f,h*.5f,0}),n,stock,clip.r/864,1-clip.t/486);
    g.vert(at.pt({-w*.5f,h*.5f,0}),n,stock,clip.l/864,1-clip.t/486);
    g.quad(a,a+1,a+2,a+3);
}
constexpr Cut goods[]={{241,217,289,254},{295,216,334,254},{380,217,432,254},
                       {2,222,30,253},{46,222,80,253},{719,221,754,245},{811,221,845,248}};
constexpr Cut ad[]={{235,152,255,181},{256,153,277,182},{380,149,402,181},
                    {404,150,424,180},{625,226,637,246},{127,221,141,251},{142,221,155,251}};
// 商铺入口的玻璃门在柱线之后。窄边、灯带、隔框、把手向街上递进。
inline void shop(Geo& g,Geo& art,T f,float w,int sample,Paint post){
    g.box(f*P(0,1.06f,-.535f),{w,2.12f,.14f},seal);
    print(art,f*P(0,1.067f,-.453f),w-.087f,2.025f,goods[sample]);
    for(float d:{-1.f,1.f}){
        g.box(f*P(d*(w*.5f-.058f),1.107f,-.229f),{.116f,2.214f,.574f},post);
        g.box(f*P(d*.086f,1.057f,-.378f),{.024f,.45f,.059f},metal);
    }
    g.box(f*P(0,1.04f,-.411f),{.051f,2.071f,.07f},metal);
    g.box(f*P(0,1.828f,-.402f),{w-.071f,.045f,.082f},metal);
    g.box(f*P(0,.107f,-.433f),{w,.214f,.124f},seal);
    g.box(f*P(0,2.178f,-.096f),{w,.194f,.916f},post);
    g.box(f*P(0,2.069f,.129f),{w-.222f,.042f,.117f},lamp);
}
inline void vent(Geo& g,T f){
    g.box(f*P(0,.113f,0),{1.87f,.226f,1.663f},metal);
    g.box(f*P(0,.677f,0),{1.717f,.941f,1.516f},stone,.047f);
    g.box(f*P(0,.673f,.754f),{1.41f,.693f,.072f},seal);
    for(int i=0;i<6;i++)g.box(f*P(0,.378f+.116f*i,.802f),{1.465f,.031f,.065f},metal);
    T fan=f*P(0,1.158f,0)*RX(-piF*.5f);
    g.disc(fan,.625f,.054f,seal,20);
    g.ring(fan*P(0,0,.05f),.593f,.662f,.063f,metal,20);
    for(int j=-3;j<=3;j++){
        float a=.16f*j,r=sqrtf(.357f-a*a);
        g.rod(fan.pt({a,-r,.073f}),fan.pt({a,r,.073f}),.018f,metal,5);
    }
}
inline void parapet(Geo& g,float x,float w,float h,Paint p){
    float d=front-back,z=.5f*(front+back);
    g.block({x,h-.11f,z},{w,.22f,d},metal);
    for(float s:{-1.f,1.f}){
        g.block({x+s*(w-.171f)*.5f,h+.202f,z},{.169f,.422f,d},p);
        g.block({x,h+.202f,z+s*(d-.173f)*.5f},{w-.339f,.422f,.171f},p);
    }
    for(int j=0;j<3;j++)vent(g,P(x-.22f*w+2.19f*j,h,back+4.03f));
    g.block({x+.23f*w,h+1.123f,front-5.84f},{w*.343f,2.246f,3.6f},p);
    g.block({x+.23f*w,h+2.272f,front-5.84f},{w*.354f,.114f,3.85f},metal);
    for(int j=0;j<3;j++)g.block({x-.32f*w+.366f*j,h+.102f,z},{.129f,.191f,d*.71f},stone);
}
inline void arcade(Geo& g,Geo& art){
    // 每个拱洞的弧形拱腹均有厚度。拱内的小楼退入桥下，拱顶止于主线上层梁底以下。
    constexpr float pitch=3.825f,r=1.68f,spring=6.59f;
    for(int i=0;i<4;i++){
        T bay=P(.35f,0,front-pitch*(i+.5f))*RY(.5f*piF);
        Paint trim=i==0?green:i==1?amber:i==2?wine:blue;
        shop(g,art,bay*P(0,0,.086f)*S(1,1,.226f),pitch,i,trim);
        g.box(bay*P(0,4.114f,-.497f),{pitch,3.9f,.562f},stone.shade(.73f));
        g.box(bay*P(0,2.794f,-.149f),{pitch-.33f,.976f,.318f},trim);
        for(int k=-1;k<=1;k++){
            T window=bay*P(1.027f*k,4.582f,-.134f);
            g.box(window,{.996f,1.847f,.212f},metal);
            g.box(window*P(0,0,.121f),{.866f,1.696f,.055f},smoke.shade(1.f+.142f*k));
            g.box(window*P(0,.331f,.15f),{.917f,.053f,.078f},seal);
        }
        g.box(bay*P(0,6.959f,-.529f),{pitch,3.916f,.126f},seal);
        g.box(bay*P(0,6.126f,-.283f),{pitch,.177f,.723f},metal);
        for(float s:{-1.f,1.f})g.box(bay*P(s*(pitch*.5f-.119f),spring*.5f,-.106f),{.238f,spring,.52f},green);
        for(int step=0;step<18;step++){
            auto arch=[&](int n){return bay.pt({r*cosf(piF*n/18),spring+r*sinf(piF*n/18),.161f});};
            V a=arch(step),b=arch(step+1),u=a+Y*(8.996f-a.y),v=b+Y*(8.996f-b.y);
            g.plane(a,b,v,u,bay.z,green);
            g.plane(a,b,b-.682f*X,a-.682f*X,unit(cross(b-a,X)),seal);
            g.rod(a,b,.076f,metal,6);
        }
        for(float s:{-1.f,1.f})g.box(bay*P(s*(pitch*.5f-.119f),7.794f,-.094f),{.238f,2.405f,.512f},green);
        T box=bay*P(-1.441f,3.924f,.452f)*RY(-.5f*piF);
        g.box(box,{.876f,2.479f,.213f},trim,.035f);
        print(art,box*P(0,0,.113f),.769f,2.302f,ad[i+1]);
    }
}
inline void dutyFree(Geo& g,Geo& art){
    T f=P(-4.55f,0,front);
    g.box(f*P(-.353f,4.475f,-7.972f),{9.094f,8.95f,14.656f},green);
    g.box(f*P(0,8.908f,-7.65f),{9.796f,.18f,15.297f},metal);
    arcade(g,art);
    for(int j=0;j<3;j++)shop(g,art,f*P((j-1)*3.262f,0,0),3.262f,j,metal);
    g.box(f*P(0,2.374f,.021f),{9.797f,.277f,1.517f},metal,.033f);
    g.box(f*P(0,2.315f,.793f),{9.712f,.113f,.052f},lamp);
    g.box(f*P(0,2.466f,.783f),{9.764f,.098f,.041f},red);
    for(float d:{-1.f,1.f}){
        g.box(f*P(d*3.447f,3.798f,-.316f),{2.895f,2.685f,.762f},stone);
        for(int j=0;j<2;j++)print(art,f*P(d*3.465f+(j-.5f)*1.009f,4.146f,.074f),.956f,1.344f,ad[int(d+1)+j]);
    }
    g.box(f*P(0,3.867f,-.553f),{4.199f,2.784f,.213f},seal);
    for(int j=-1;j<=1;j++)g.box(f*P(j*1.254f,3.918f,-.431f),{1.204f,2.103f,.09f},smoke);
    g.box(f*P(0,5.785f,-.174f),{9.795f,1.388f,.774f},seal);
    g.box(f*P(0,7.721f,-.251f),{9.795f,2.522f,.913f},sign);
    print(art,f*P(-3.35f,5.785f,.222f),2.372f,1.104f,{231,125,277,147});
    // 右边首行在原画上被信号机遮住，复用左边同一字标。箭头和余下两行仍取右边。
    print(art,f*P(3.221f,6.157f,.222f),1.746f,.358f,{242.9f,125.3f,277.3f,133.5f});
    print(art,f*P(3.31f,5.615f,.222f),1.569f,.721f,{388.5f,128.6f,419,142.9f});
    print(art,f*P(4.373f,5.796f,.222f),.463f,.752f,{423,123.2f,431.7f,139.9f});
    // LaOX 的两层 L、扁 a 和切角橙 O 依原画分开挤出。桥影随真实日照变化。
    using Glyph=kaikan05k::Letter;
    T mark=f*P(-3.375f,8.29f,.402f)*S(.0239f,-.0229f,1);
    auto logo=[&](Paint p,std::initializer_list<Glyph::Contour> contours){
        Glyph{contours}.mount(g,mark,p,p.shade(.46f),p.shade(1.115f));
    };
    logo(blue,{{{0,7},{17,7},{17,49},{60,49},{60,66},{0,66}}});
    logo(blue,{{{22,7},{39,7},{39,32},{60,32},{60,44},{22,44}}});
    logo(blue,{{{68,5},{111,5},{119,7},{124,13},{126,22},{126,63},{80,63},{70,60},{65,54},
                {64,46},{64,36},{67,30},{72,26},{81,25},{109,25},{109,20},{106,17},{68,17}},
               {{82,40},{85,38},{109,38},{109,49},{85,49},{82,47}}});
    logo(amber,{{{144,4},{184,4},{194,8},{199,16},{199,48},{195,56},{186,62},{145,62},{136,57},
                 {132,49},{132,17},{136,9}},{{154,18},{177,18},{181,22},{181,44},{177,48},{154,48},{150,44},{150,22}}});
    logo(amber,{{{202,3},{224,3},{238,23},{252,3},{274,3},{251,32},{275,62},{252,62},{238,41},
                 {224,62},{202,62},{226,32}}});
    // 上行小字穿过原画的投影边界，用本机日文字形落在灯箱上。
    for(int i=0;i<8;i++){
        UniChar ch=u"東京最大級免税店"[i];CGGlyph id=0;
        auto font=CTFontCreateWithName(CFSTR("HiraginoSans-W6"),100,nullptr);
        bool ok=CTFontGetGlyphsForCharacters(font,&ch,&id,1);
        auto path=ok?CTFontCreatePathForGlyph(font,id,nullptr):nullptr;CFRelease(font);
        if(!path)throw std::runtime_error("LaOX 顶部字形缺失");
        auto box=CGPathGetPathBoundingBox(path);
        Glyph glyph;CGPathApply(path,&glyph,Glyph::read);CGPathRelease(path);
        T at=f*P(-2.84f+.786f*i,8.601f,.235f)*S(.00486f,.00454f,1);
        glyph.mount(g,at*P(-CGRectGetMidX(box),-CGRectGetMidY(box),0),seal,seal,seal);
    }
    g.box(f*P(-1.085f,2.796f,.234f),{3.676f,.547f,.181f},stone);
    print(art,f*P(-1.085f,2.796f,.331f),3.57f,.448f,{268,194,339,202.5f});
    for(int i=-2;i<=2;i++){
        T a=f*P(1.601f*i,8.972f,.151f);
        g.rod(a.p,a.pt({0,.079f,.604f}),.029f,metal);
        g.rod(a.pt({0,.079f,.604f}),a.pt({0,-.149f,.637f}),.034f,seal);
        T hood=a*P(0,-.181f,.632f)*RX(2.31f);
        g.disc(hood,.146f,.127f,metal,12);
        g.disc(hood*P(0,0,.071f),.119f,.026f,lamp,12);
    }
}
inline void department(Geo& g,Geo& art){
    constexpr float w=16.55f;
    T f=P(-17.725f,0,front);
    g.box(f*P(-.087f,9.867f,-8.003f),{w-.174f,19.734f,14.594f},stone);
    T flank=P(-9.627f,0,-34.674f)*RY(.5f*piF);
    for(int floor=0;floor<5;floor++){
        float y=4.971f+3.104f*floor;
        for(int i=-3;i<=3;i++){
            T win=flank*P(1.846f*i,y,0);
            g.box(win*P(0,0,.044f),{1.796f,1.353f,.097f},metal);
            g.box(win*P(0,0,.099f),{1.726f,1.26f,.057f},smoke.shade(i%3?.814f:.57f));
            g.box(win*P(-.21f,0,.134f),{.039f,1.322f,.051f},metal);
        }
        g.box(flank*P(0,y-.755f,.077f),{14.557f,.14f,.179f},warm);
    }
    for(int i=0;i<5;i++)shop(g,art,f*P((i-2)*3.31f,0,0),3.31f,(i+3)%7,stone);
    g.box(f*P(0,10.956f,-.413f),{w,17.484f,.638f},stone);
    // 浅色小方砖、角部深玻璃竖带、横排带窗和底层红色折篷。
    for(int j=0;j<19;j++)g.box(f*P(0,3.73f+.864f*j,-.091f),{w,.016f,.018f},metal);
    for(int i=-9;i<=9;i++)g.box(f*P(.866f*i,11.435f,-.09f),{.017f,16.392f,.018f},metal);
    for(int floor=0;floor<5;floor++){
        float y=4.971f+3.104f*floor;
        for(int i=-4;i<=4;i++){
            if(i==1||i==2)continue;
            T bay=f*P(i*1.71f,y,-.051f);
            g.box(bay,{1.701f,1.415f,.151f},metal);
            g.box(bay*P(0,0,.095f),{1.601f,1.302f,.065f},smoke.shade(.81f+.211f*rnd(floor*9+4+i)));
            g.box(bay*P(0,-.694f,.132f),{1.719f,.084f,.221f},warm);
            if((i+floor)%3==0)g.box(bay*P(.368f,0,.138f),{.059f,1.371f,.083f},metal);
        }
        for(int k=0;k<4;k++){
            auto bay=f*P(1.351f+.821f*k,y+.323f,.045f);
            g.box(bay,{.822f,3.116f,.276f},metal);
            g.box(bay*P(0,0,.146f),{.761f,2.997f,.073f},smoke.shade(k==2?.64f:1.51f));
        }
    }
    g.box(f*P(0,2.901f,-.117f),{w,1.353f,1.186f},wine);
    for(int j=-2;j<=2;j++){
        T tent=f*P(3.302f*j,2.026f,.618f);
        g.box(tent*RX(.353f),{3.267f,.103f,1.297f},red);
        g.box(tent*P(0,-.249f,.572f),{3.273f,.167f,.083f},wine);
        g.box(tent*P(0,.564f,.021f),{3.267f,.083f,.16f},metal);
    }
    g.box(f*P(2.588f,4.644f,.324f),{3.759f,2.121f,.405f},wine,.032f);
    print(art,f*P(2.588f,4.644f,.537f),3.533f,1.876f,{5,139,79,175});
    print(art,f*P(2.588f,3.008f,.489f),3.273f,.759f,{15,185,66,201});
    T vertical=f*P(5.801f,10.37f,.591f);
    g.box(vertical,{.944f,9.882f,1.399f},metal);
    print(art,vertical*P(0,0,.708f),.817f,9.692f,{105,6,117,160});
    for(int i=0;i<3;i++){
        T drinks=f*P(5.313f+1.014f*i,.83f,-.015f);
        g.box(drinks,{.978f,1.66f,.591f},metal,.023f);
        print(art,drinks*P(0,0,.302f),.879f,1.501f,ad[5+i%2]);
    }
    parapet(g,-17.725f,w,19.72f,stone);
}
// 正面细长的 CLUB SEGA 灯管按各字单独弯折。灯芯前置，背面留一层金属槽。
inline void tubes(Geo& g,T f){
    const Paint rail{rgb(0x845e42),.39f,.51f,.083f},neon{rgb(0xffdfbc),.38f,.126f,.653f};
    auto tube=[&](int i,std::initializer_list<V2> path){
        vector<V> pts;
        for(auto q:path)pts.push_back(f.pt({-5.f+1.193f*i+(i>=4?.51f:0.f)+q.x*1.068f,4.204f+3.384f*q.y,.344f}));
        g.wire(pts,.087f,rail,7);
        for(auto& p:pts)p+=Z*.071f;
        g.wire(pts,.047f,neon,7);
        for(auto i:{0ul,pts.size()-1})g.rod(pts[i]-Z*.312f,pts[i],.062f,metal,7);
    };
    tube(0,{{1,1},{.65f,.968f},{.36f,.891f},{.12f,.743f},{.035f,.567f},{.061f,.346f},{.19f,.194f},{.41f,.081f},{.68f,.02f},{1,0}});
    tube(1,{{0,1},{0,.006f},{.979f,.006f}});
    tube(2,{{0,1},{0,.17f},{.075f,.052f},{.221f,.006f},{.42f,0},{.601f,.032f},{.829f,.144f},{.941f,.31f},{.941f,1}});
    tube(3,{{0,0},{0,1},{.318f,.994f},{.621f,.937f},{.797f,.843f},{.797f,.721f},{.637f,.627f},
            {.316f,.568f},{.118f,.563f},{.473f,.547f},{.838f,.46f},{.984f,.332f},{.963f,.206f},{.791f,.114f},{.431f,.045f},{0,0}});
    tube(4,{{1,1},{.534f,.985f},{.176f,.898f},{.045f,.817f},{.11f,.704f},{.738f,.439f},
            {.954f,.324f},{.939f,.213f},{.785f,.117f},{.38f,.035f},{0,0}});
    tube(5,{{.992f,1},{.04f,1},{.04f,.006f},{.994f,.006f}});
    tube(5,{{0,.508f},{.84f,.508f}});
    tube(6,{{.981f,.9f},{.804f,.984f},{.611f,1},{.312f,.942f},{.102f,.785f},{.025f,.562f},
            {.063f,.329f},{.21f,.143f},{.421f,.042f},{.672f,0},{.972f,.012f},{.972f,.401f},{.478f,.401f}});
    tube(7,{{0,0},{.502f,1},{1,0}});
    tube(7,{{.174f,.337f},{.834f,.337f}});
}
inline void emblem(Geo& g,T f){
    // 高处白底蓝字的完整标志由三维弧槽拼合，避免把原画上缘的半截字放大。
    auto stroke=[&](int i,std::initializer_list<V2> path){
        vector<V> p;
        for(auto a:path)p.push_back(f.pt({-3.783f+i*1.918f+a.x*1.55f,a.y*2.216f-1.11f,.2f}));
        g.wire(p,.246f,blue,9);
        for(auto& a:p)a+=f.z*.243f;
        g.wire(p,.026f,sign,6);
    };
    stroke(0,{{1,1},{.328f,1},{.107f,.954f},{0,.836f},{0,.666f},{.111f,.554f},{.331f,.5f},
              {.693f,.5f},{.882f,.453f},{1,.326f},{1,.183f},{.872f,.053f},{.673f,0},{0,0}});
    stroke(1,{{1,1},{.24f,1},{.069f,.936f},{0,.804f},{0,.21f},{.07f,.073f},{.268f,0},{1,0}});
    stroke(1,{{0,.5f},{.96f,.5f}});
    stroke(2,{{1,1},{.344f,1},{.111f,.933f},{0,.766f},{0,.233f},{.095f,.074f},{.317f,0},
              {.992f,0},{.992f,.506f},{.503f,.506f}});
    stroke(3,{{-.017f,-.042f},{.455f,.972f},{.571f,.972f},{1.058f,.012f},{.445f,.012f}});
}
inline void club(Geo& g,Geo& art){
    T f=P(14.6f,0,front);
    g.box(f*P(.347f,11.432f,-8.011f),{11.905f,22.864f,14.578f},wine);
    for(int i=0;i<4;i++)shop(g,art,f*P((i-1.5f)*3.15f,0,0),3.15f,5+i%2,red);
    for(int i=0;i<5;i++)shop(g,art,P(8.3f,0,back+3.06f*(i+.5f))*RY(-piF*.5f)*S(1,1,.21f),3.06f,5+i%2,red);
    g.box(f*P(0,5.62f,-.35f),{12.6f,6.744f,.69f},red);
    for(int j=-4;j<=4;j++){
        T tile=f*P(1.392f*j,5.69f,.036f);
        g.box(tile,{1.357f,5.884f,.154f},red.shade(.747f+.22f*rnd(j+9)));
        g.box(tile*P(0,.006f,.098f),{1.378f,.247f,.124f},wine);
        for(float d:{-1.f,1.f})g.box(tile*P(d*.663f,0,.076f),{.044f,5.847f,.081f},wine);
    }
    for(float y:{2.621f,8.742f})g.box(f*P(0,y,.093f),{12.604f,.183f,.492f},wine);
    for(float x:{-5.844f,1.121f,5.837f}){
        g.box(f*P(x,1.278f,.02f),{.766f,2.556f,.744f},wine);
        g.box(f*P(x,1.247f,.397f),{.634f,1.319f,.114f},seal);
        print(art,f*P(x,1.247f,.461f),.517f,1.111f,ad[4]);
    }
    tubes(g,f);
    g.box(f*P(.025f,3.532f,.224f),{2.53f,.816f,.126f},wine);
    print(art,f*P(.025f,3.532f,.301f),2.28f,.707f,{712,172,756,186});
    // 上部后退的钢窗幕墙、广告架和维护栈道。
    g.box(f*P(0,15.906f,-.413f),{12.597f,13.842f,.599f},seal);
    for(int row=0;row<5;row++)for(int i=0;i<9;i++){
        T bay=f*P((i-4)*1.40f,10.34f+2.75f*row,-.05f);
        g.box(bay,{1.307f,2.635f,.147f},smoke.shade(.695f+.384f*rnd(9*row+i)));
        g.box(bay*P(.683f,0,.069f),{.064f,2.746f,.123f},metal);
        g.box(bay*P(0,.961f,.065f),{1.379f,.064f,.113f},metal);
    }
    for(float x:{-3.36f,-.54f,2.31f,5.195f})
        g.box(f*P(x,12.09f,.324f),{.172f,6.218f,.569f},metal);
    g.box(f*P(.963f,12.071f,.607f),{9.189f,5.481f,.321f},metal,.026f);
    g.box(f*P(.963f,12.071f,.783f),{9.016f,5.317f,.099f},sign);
    emblem(g,f*P(.963f,12.082f,.825f));
    g.box(f*P(.963f,9.27f,.646f),{9.482f,.121f,1.469f},metal);
    for(int i=0;i<12;i++){
        float x=-3.655f+.836f*i;
        g.line(f.pt({x,9.284f,1.303f}),f.pt({x+.417f,9.643f,1.303f}),.027f,.027f,metal);
        g.line(f.pt({x+.417f,9.643f,1.303f}),f.pt({x+.832f,9.284f,1.303f}),.027f,.027f,metal);
    }
    T side=P(8.3f,0,(front+back)*.5f)*RY(-.5f*piF);
    g.box(side*P(0,12.506f,-.339f),{15.296f,20.572f,.785f},wine);
    for(int j=-2;j<=2;j++){
        T bay=side*P(j*3.06f,0,0);
        g.box(bay*P(0,10.127f,.052f),{2.982f,15.647f,.137f},red.shade(.769f+.23f*rnd(8+j)));
        for(int i=0;i<6;i++){
            auto glass=bay*P(0,3.907f+3.169f*i,.112f);
            g.box(glass,{2.691f,1.521f,.202f},wine);
            g.box(glass*P(0,0,.103f),{2.511f,1.354f,.072f},smoke);
            g.box(glass*P(0,0,.151f),{.062f,1.357f,.078f},metal);
        }
    }
    // 沿南侧拐角伸出的双面袖牌，底层店门保持通行。
    T upright=P(7.644f,8.27f,-28.276f);
    for(float y:{-4.86f,-1.62f,1.62f,4.86f})g.box(upright*P(.338f,y,0),{1.027f,.161f,.273f},metal);
    g.box(upright,{1.143f,10.647f,.483f},wine,.044f);
    for(int i=0;i<4;i++){
        T panel=upright*P(0,3.804f-2.519f*i,.251f);
        g.box(panel,{1.037f,2.383f,.071f},red);
        print(art,panel*P(0,0,.044f),.895f,1.913f,ad[i==0?4:i]);
    }
    parapet(g,14.6f,12.6f,22.86f,wine);
}
inline void build(Cast& c){
    Geo g,art;
    dutyFree(g,art);department(g,art);club(g,art);
    c.make("west05k_blocks",std::move(g));
    c.make(artName,std::move(art));
}
inline void place(Cast& c,T root){
    c.show("west05k_blocks",root);
    c.show(artName,root,V{paperExposure,3,1},1,0,0,1,1);
}
}
