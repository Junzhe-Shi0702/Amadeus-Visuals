#pragma once
#include "envelope.hpp"

// 34、41 号的摄录与转录设备。装配件沿用既有实例的局部坐标和时间。
namespace period_record {
inline Object& object(Cast& c,const char* name){return c.all.at(c.names.at(name));}
namespace sata {
// 以盘壳宽度为基准，插头、读头和背板共用一排有键位间隔的 15 + 7 触点。
constexpr float pitch=2.949f*1.27f/69.85f;
inline float pin(int i){return (i-12+(i>=15?3:0))*pitch;}
constexpr float contact=.209f;
inline void card(Cast& c){
    using namespace lab::work;
    Geo g;
    housing(g,P(0,0,-.054f),V{2.949f,3.998f,.308f},.185f,.028f,rubber);
    housing(g,P(0,0,.091f),V{2.947f,3.998f,.211f},.181f,.029f,caseGrey,.096f);
    housing(g,P(0,0,.133f),V{2.725f,3.726f,.099f},.123f,.019f,board);
    for(float s:{-1.f,1.f}){
        for(float y:{-1.695f,1.695f}){
            T f=P(s*1.188f,y,.19f);
            g.ring(f,.064f,.126f,.023f,copper,24);screw(g,f,.077f,s+y);
        }
        components(g,P(.548f*s,1.563f,.204f));
        components(g,P(s<0?-.837f:.548f,-1.469f,.203f)*S(s<0?.49f:.86f,.86f,.86f));
    }
    // 开盖可见的一排闪存，定位点标出第一脚。标签背面的元件不建模。
    for(int j=-2;j<=2;j++){
        T f=P(j*.443f,.94f,.183f);
        g.box(f*P(0,0,.052f),{.391f,.917f,.104f},black,.018f);
        g.disc(f*P(-.141f,.392f,.105f),.022f,.003f,caseGrey,12);
        label(g,f*P(0,.038f,.105f),"NAND",.079f,caseGrey);
        for(int k=-2;k<=2;k++){
            float x=k*.046f;
            g.wire({f.pt({x,-.455f,.003f}),f.pt({x,-.531f,.003f}),
                    f.pt({x-j*.072f,-.669f,.003f}),f.pt({x-j*.072f,-.791f,.003f})},
                    .006f,teal.shade(.73f),5);
        }
    }
    g.block({0,-.465f,.189f},{2.23f,1.161f,.012f},rubber);
    g.block({-.243f,-1.377f,.229f},{.593f,.489f,.092f},graphite,.012f);
    label(g,P(-.243f,-1.377f,.277f),"CTRL",.077f,caseGrey);
    // 电源片和数据片的 L 形挡键相对，端子靠根部齐平，接地触点先接触。
    g.block({0,-1.839f,.163f},{1.607f,.31f,.072f},black,.009f);
    for(int i:{0,15}){
        float end=pin(i?21:14),start=pin(i),key=i?start-.05f:end+.05f;
        g.block({.5f*(start+end),-1.842f,.199f},{end-start+.079f,.282f,.009f},graphite);
        g.block({key,-1.842f,.222f},{.026f,.278f,.056f},graphite,.004f);
    }
    for(int i=0;i<22;i++){
        int n=i<15?15-i:22-i;
        bool first=i<15&&(n==4||n==12);
        bool second=i<15?(n==3||n==5||n==6||n==7||n==10||n==13):(n==1||n==4||n==7);
        float length=first?.248f:second?.223f:.204f;
        g.block({pin(i),-1.713f-.5f*length,contact-.003f},{.033f,length,.006f},copper);
    }
    c.make("pr41_card",std::move(g));
}
inline void reader(Cast& c){
    using namespace lab::work;
    using duet::prop::col;
    // 旧弹片和引线与机架焊在同一网格中。仅移除原焊盘上方的引线，不动 PCB 和轨道。
    auto& base=object(c,"d41_bay").geo;
    auto inSocket=[&](uint32_t index){
        auto& v=base.v[index];V p=v.p.xyz;
        if(fabsf(p.x-col)>1.38f||p.y<=-4.37f||p.y>=-3.559f||p.z<=.10f||p.z>=.244f)return false;
        return len(v.c.xyz-duet::prop::gold.c)<.0001f||len(v.c.xyz-duet::prop::ferrite.c)<.0001f;
    };
    auto& idx=base.idx;
    size_t keep=0;
    for(size_t k=0;k<idx.size();k+=3){
        if(inSocket(idx[k])&&inSocket(idx[k+1])&&inSocket(idx[k+2]))continue;
        for(int j=0;j<3;j++)idx[keep++]=idx[k+j];
    }
    idx.resize(keep);
    Geo jaw;
    T rail=P(col,-3.562f,0);
    base.box(rail*P(0,-.193f,.199f),{2.182f,.359f,.148f},graphite,.021f);
    jaw.block({0,.031f,0},{2.433f,.231f,.179f},graphite,.029f);
    jaw.block({0,.055f,.092f},{2.208f,.104f,.036f},alu,.012f);
    for(float side:{-1.f,1.f}){
        jaw.box(P(1.237f*side,.019f,0),{.214f,.284f,.295f},duet::prop::cherry,.034f);
        jaw.rod({side*1.217f,0,0},{side*1.515f,0,0},.096f,alu,19);
    }
    // 合拢后滚弯末端刚好落在镀金面，横梁本身不碰两片挡键。
    constexpr float bottom=.136f+contact-.503f;
    for(int i=0;i<22;i++){
        float x=pin(i);
        base.box(rail*P(x,-.19f,.282f),{.033f,.322f,.022f},copper,.004f);
        base.wire({rail.pt({x,-.346f,.283f}),rail.pt({x,-.425f,.131f}),
                   rail.pt({x*1.3f,-.598f,.131f}),rail.pt({x*1.3f,-.762f,.131f})},.007f,copper,6);
        T f=P(x,0,0);
        jaw.box(f*P(0,.056f,-.111f),{.034f,.25f,.047f},copper,.004f);
        jaw.box(f*P(0,.183f,-.131f)*RX(-.45f),{.034f,.078f,.024f},copper,.004f);
        jaw.disc(f*P(0,.214f,bottom+.014f)*RY(.5f*piF),.014f,.031f,copper,16);
    }
    c.make("pr41_lock",std::move(jaw));
}
}
inline void camera(Cast& c){
    using namespace recorder;
    Geo g;
    // HVR-Z1J 的方形遮光罩，内收的两片盖板已经打开。右缘让开原录制灯。
    g.ring(P(0,0,1.191f),.501f,.537f,.118f,black,64,.007f);
    auto frame=[&](float z,float w,float h,float depth,float lip,Paint coat){
        lab::work::housing(g,P(0,0,z),V{w,h,depth},.127f,.009f,coat,lip,6);
    };
    frame(1.222f,1.191f,1.069f,.047f,.085f,charcoal);
    frame(1.418f,1.216f,1.073f,.379f,.042f,black);
    frame(1.605f,1.236f,1.089f,.042f,.068f,charcoal);
    // 方罩背面由圆口遮板接到镜筒，四角封闭，中央留出原镜片与刻度。
    auto rim=[](int j,bool inner){
        V p=polar(j*tau/96.f);
        float r=powf(powf(p.x,10.f)+powf(p.y,10.f),-.1f);
        return Z*1.26f+(inner?p*.494f:p*V{.59f,.52f,0}*r);
    };
    for(int j=0;j<96;j++)
        g.plane(rim(j,true),rim(j,false),rim(j+1,false),rim(j+1,true),Z,black);
    for(float y:{-1.f,1.f}){
        g.block({0,y*.477f,1.472f},{.952f,.039f,.133f},leather,.008f);
        g.block({0,y*.459f,1.541f},{.932f,.017f,.019f},cast,.004f);
    }
    T lever=P(-.609f,.071f,1.401f)*RY(-piF*.5f);
    g.box(lever,{.167f,.461f,.033f},charcoal,.011f);
    g.box(lever*P(0,.045f,.038f),{.126f,.152f,.052f},black,.009f);
    for(int j=-2;j<=2;j++)g.box(lever*P(0,.045f+j*.023f,.068f),{.103f,.011f,.012f},nickel);
    T side=P(1.055f,-.059f,-.161f)*RY(piF*.5f);
    lab::work::label(g,side*P(.011f,.246f,.0893f),"DV IN/OUT",.051f,black,.145f);
    c.make("pr34_hood",std::move(g));
}
inline void remote(Cast& c){
    using namespace recorder;
    // 录像键旁的 HOLD 滑锁停在解锁位置，不给原有两次按压另加动画。
    Geo g;T h=P(.532f,.173f,.114f);
    lab::work::housing(g,h,V{.192f,.448f,.039f},.048f,.007f,cast);
    lab::work::housing(g,h*P(0,0,.021f),V{.163f,.416f,.013f},.037f,.002f,black);
    lab::work::housing(g,h*P(0,0,.029f),V{.062f,.302f,.005f},.03f,.001f,leather);
    g.box(h*P(0,-.102f,.052f),{.144f,.153f,.057f},charcoal,.009f);
    for(int j=-2;j<=2;j++)g.box(h*P(0,-.102f+j*.024f,.083f),{.121f,.011f,.013f},nickel,.002f);
    g.box(h*P(0,-.039f,.079f),{.083f,.011f,.006f},cream);
    g.facet(h.pt({-.031f,.092f,.032f}),h.pt({.031f,.092f,.032f}),h.pt({0,.151f,.032f}),cream,Z);
    lab::work::label(g,P(.532f,.454f,.1024f),"HOLD",.055f,cream,.148f);
    c.make("pr34_hold",std::move(g));
}
inline void cassette(Cast& c){
    using namespace recorder;
    Geo g;
    // Digital8 沿用 Hi8 的盒体。工作台坐标里，100 mm 等于 unitRatio。
    constexpr float mm=envelope::unitRatio/100.f,w=95.f*mm,h=62.5f*mm,d=15.f*mm;
    constexpr float floor=.063f,top=floor+d;
    auto casing=[&](float z,float depth,Paint m){
        lab::work::housing(g,P(0,0,z),V{w,h,depth},.112f,.009f,m,.091f);
    };
    casing(floor+.073f,.146f,black);
    casing(floor+.153f,.014f,cast);
    casing(floor+.232f,.144f,charcoal);
    // 窗口只做带倒角的压边。透过开口能看到原有卷径变化和录制灯。
    g.block({0,.62f,top-.083f},{2.083f,.192f,.107f},charcoal,.012f);
    lab::work::housing(g,P(0,.084f,top-.039f),V{2.164f,1.063f,.067f},
                       .081f,.011f,black,.056f);
    lab::work::housing(g,P(0,.084f,top-.013f),V{2.112f,1.011f,.012f},
                       .052f,.003f,cast,.012f);
    // 盒带前盖挡住下沿导带口。靠后缘的防误抹滑块处在可录位置。
    g.block({0,-.555f,top-.104f},{2.202f,.339f,.188f},black,.019f);
    g.block({0,-.541f,top-.028f},{2.18f,.281f,.042f},charcoal,.009f);
    for(float x:{-1.f,1.f}){
        g.disc(P(x*1.1f,-.509f,.251f)*RY(.5f*piF),.082f,.042f,black,22,.006f);
        for(int i=0;i<5;i++)
            g.block({x*(.849f+.039f*i),-.548f,top-.008f},{.016f,.223f,.008f},black);
    }
    g.facet({-.094f,-.476f,top-.006f},{0,-.628f,top-.006f},{.094f,-.476f,top-.006f},nickel,Z);
    g.block({-.749f,.662f,top-.031f},{.367f,.095f,.026f},black,.008f);
    g.block({-.831f,.662f,top-.018f},{.168f,.079f,.031f},cream,.006f);
    for(int j=0;j<3;j++)g.block({-.869f+j*.039f,.662f,top-.004f},{.012f,.059f,.008f},cast);
    c.make("pr41_cassette",std::move(g));
}
inline void build(Cast& c){
    camera(c);remote(c);cassette(c);sata::card(c);sata::reader(c);
}
inline void attach(Cast& c,const char* source,const char* part,T local={}){
    for(auto& i:object(c,source).inst)c.show(part,T{i.x.xyz,i.y.xyz,i.z.xyz,i.p.xyz}*local);
}
inline void apply(Cast& c,float t){
    if(t<189.8f)return;
    attach(c,"v34_shape","pr34_hood");
    attach(c,"v34_desk","pr34_hold");
    if(t<200.955f)return;
    attach(c,"env41_dub","pr41_cassette",envelope::writer());
    if(object(c,"d41_bay").inst.empty())return;
    object(c,"lab8_card").inst.swap(object(c,"pr41_card").inst);
    object(c,"d41_latch").inst.swap(object(c,"pr41_lock").inst);
}
}
