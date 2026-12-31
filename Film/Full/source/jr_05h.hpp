#pragma once
#include "letterpress.hpp"

// 2010 年 8 月，秋葉原 3 番線。X 朝御徒町，列车沿 -X 驶向神田。
// 一单位一米，以轨面为零。车门、站台净空与车内机位共用同一套坐标。
namespace jr05h {
constexpr float first=2.99f,pitch=4.70f,halfDoor=.650f,wall=1.475f;
constexpr float arrival=149.26f,unlock=149.784f,aboard=152.824f;
constexpr V dial={-1.24f,3.70f,2.39f};
const Paint carbon{rgb(0x101923),.50f,.05f},gum{rgb(0x273338),.45f,.16f};
const Paint skin{rgb(0xc7cecd),.39f,.63f,.044f,Alloy},edge{rgb(0xd2d8ce),.245f,.78f,.031f,Alloy};
const Paint frame{rgb(0x65747a),.34f,.68f,0,Alloy},beam{rgb(0x35444e),.49f,.38f,0,Alloy};
const Paint ivory{rgb(0xf9f5e8),.34f,.18f,.105f,Shell},panel{rgb(0xe0ded0),.51f,.16f,.094f};
const Paint grass{rgb(0x86c442),.38f,.13f,.36f,Shell},pine{rgb(0x36694c),.44f,.12f,.18f};
const Paint tile{rgb(0x7f7870),.63f,.06f,0,Stone},yellow{rgb(0xffbb38),.49f,.08f,.169f};
const Paint redLamp{rgb(0x9a2821),.25f,.39f,.12f,Shell};
const Paint smoked{rgb(0x223848),.19f,.56f,.21f,Shell};
const Paint pane{rgb(0x698882),.2f,.22f,0,24};
const Paint cushion{rgb(0x358469),.7f,.07f,.12f,Fabric};
const Paint tube=lit(rgb(0xfff5d9),1.36f);

// 密封圈沿圆角窗的实际开孔布置。窗面独立参加折射，开门后门页没入两端墙袋。
inline vector<V2> contour(float w,float h,float r){
    vector<V2> p;
    for(int i=0;i<4;i++)for(int k=0;k<=5;k++){
        float a=(i+k*.2f)*piF*.5f;
        p.push_back({(i==0||i==3?1.f:-1.f)*(.5f*w-r)+r*cosf(a),
                     (i<2?1.f:-1.f)*(.5f*h-r)+r*sinf(a)});
    }
    return p;
}
inline void sheet(Geo& g,T f,float w,float h,float r,Paint m){
    auto p=contour(w,h,r);
    auto v=g.vert(f.p,f.z,m,.5f,.5f);
    for(auto a:p)g.vert(f.pt({a.x,a.y,0}),f.z,m,.5f+a.x/w,.5f+a.y/h);
    for(int i=0;i<int(p.size());i++)g.tri(v,v+1+i,v+1+(i+1)%p.size());
}
inline void rim(Geo& g,T f,float w,float h,float r,float thick,Paint m){
    auto a=contour(w,h,r),b=contour(w-2*thick,h-2*thick,std::max(.001f,r-thick));
    auto pos=[&](V2 p){return f.pt({p.x,p.y,0});};
    for(int i=0;i<a.size();i++){
        int j=(i+1)%a.size();g.plane(pos(a[i]),pos(a[j]),pos(b[j]),pos(b[i]),f.z,m);
    }
}
inline void label(Cast& c,T f,const letter::U& x,float size,int mode=letter::Paper,float gain=1){
    letter::put(c,f*S(size*16),x,mode,1.f/16,1,gain);
}
inline T nose(){return RY(-piF*.5f);}
inline Geo cab(){
    Geo g;
    // 白色 FRP 面罩的两侧向后收弧，窗檐下沉。灯具内侧红尾灯熄灭，外侧点亮。
    auto shell=[&](float y,float top,Paint m){
        g.patch([&](float a,float b){
            float u=2*a-1,h=mix(y,top,b),c=sm(3.36f,3.71f,h);
            return V{u*(1.474f-.20f*c),h,-.122f*powf(fabsf(u),7)-.074f*c};
        },36,9,m);
    };
    shell(1.017f,1.585f,ivory);shell(1.585f,1.926f,grass);shell(1.926f,3.704f,ivory);
    g.block({0,2.29f,-.244f},{2.889f,2.541f,.246f},ivory,.079f);
    sheet(g,P(0,2.747f,.009f),2.645f,1.612f,.169f,carbon);
    sheet(g,P(0,2.596f,.013f),2.556f,1.163f,.106f,smoked);
    rim(g,P(0,2.6f,.016f),2.59f,1.205f,.121f,.031f,gum);
    g.block({0,3.331f,.019f},{2.37f,.268f,.014f},carbon);
    // 挡风玻璃后的遮阳帘、仪表台和乘务员室隔断。
    for(float a:{-1.f,1.f}){
        sheet(g,P(.646f*a,2.656f,.015f),1.134f,.868f,.043f,smoked.shade(.77f));
        sheet(g,P(.411f*a,2.691f,.017f),.319f,.643f,.031f,smoked.shade(1.42f));
        g.block({.765f*a,2.683f,.019f},{.032f,.877f,.004f},smoked.shade(.49f));
        g.block({.64f*a,3.043f,.022f},{1.147f,.159f,.009f},carbon);
        g.block({.64f*a,2.982f,.029f},{1.153f,.011f,.004f},frame);
    }
    g.block({0,2.191f,.024f},{2.41f,.196f,.011f},smoked.shade(.46f),.004f);
    sheet(g,P(.661f,2.326f,.032f),.717f,.143f,.031f,gum);
    sheet(g,P(.661f,2.321f,.034f),.659f,.113f,.018f,carbon);
    // 行先中的「川」未收进本片歌词字库，由同色的三道 LED 构成。
    Paint amber=lit(rgb(0xffac54),2.476f);
    for(float x:{.451f,.509f})g.block({x,3.347f,.041f},{.012f,.126f,.004f},amber);
    g.wire({V{.391f,3.413f,.041f},V{.391f,3.329f,.041f},V{.374f,3.284f,.041f}},.007f,amber,5);
    g.block({-.029f,2.590f,.025f},{.048f,1.17f,.026f},carbon);
    g.block({0,2.068f,.025f},{2.338f,.079f,.036f},gum);
    for(float sign:{-1.f,1.f}){
        float x=sign*1.081f;
        sheet(g,P(x,1.366f,.021f),.537f,.255f,.064f,carbon);
        rim(g,P(x,1.366f,.026f),.523f,.241f,.058f,.014f,frame);
        for(int j=0;j<2;j++){
            T h=P(x+(j?-.118f:.097f)*sign,1.366f,.034f);
            g.disc(h,j?.078f:.097f,.017f,edge,24);
            g.disc(h*P(0,0,.015f),j?.065f:.082f,.011f,j?redLamp:lit(rgb(0xffe4b0),5.4f),24);
        }
        // 前窗雨刷和检修扶手
        float bx=.69f*sign;
        V a={bx,2.014f,.063f},b={bx-.206f,2.43f,.072f};
        g.disc(P(a),.032f,.03f,frame,14);
        g.rod(a,b,.011f,carbon);g.rod(a+.039f*X,b+.026f*X,.006f,gum);
        g.rod(b-Y*.265f-X*.066f,b+Y*.35f+X*.087f,.015f,carbon);
        g.wire({V{bx-.163f,1.97f,.016f},V{bx-.163f,1.97f,.058f},V{bx+.166f,1.97f,.058f},V{bx+.166f,1.97f,.016f}},.011f,edge);
        g.block({sign*1.106f,1.084f,.008f},{.323f,.068f,.06f},gum,.013f);
        // 后掠排障器、软管和密接式车钩
        T skirt=P(.817f*sign,.632f,-.011f)*RY(.132f*sign);
        g.box(skirt,{1.104f,.624f,.155f},frame,.044f);
        g.box(skirt*P(0,-.245f,.083f),{1.05f,.055f,.027f},skin);
        g.box(skirt*P(.313f*sign,.095f,.076f),{.184f,.128f,.052f},carbon,.013f);
        g.curve([&](float u){return V{sign*(.37f+.206f*u),.805f-.369f*sinf(piF*u),.111f};},.029f,gum,10);
        for(float yy:{.397f,.846f})g.disc(skirt*P(-.419f*sign,yy-.632f,.086f),.025f,.017f,edge,8);
    }
    g.block({0,.78f,-.156f},{.88f,.545f,.205f},carbon);
    g.block({0,.828f,.014f},{.37f,.183f,.39f},beam,.024f);
    g.block({0,.828f,.212f},{.442f,.227f,.112f},frame,.026f);
    g.block({-.067f,.828f,.274f},{.175f,.132f,.044f},gum);
    g.block({.122f,.828f,.299f},{.098f,.09f,.106f},steel);
    return g;
}
inline Geo bogie(){
    Geo g;
    for(float x:{-1.05f,1.05f}){
        g.rod({x,.43f,-.99f},{x,.43f,.99f},.104f,carbon,10);
        for(float a:{-1.f,1.f}){
            T p=P(x,.43f,a*.567f);
            g.disc(p,.43f,.125f,beam,25);
            g.ring(p,.382f,.43f,.138f,frame,25);
            g.disc(p,.192f,.145f,gum,18);
            g.block({x,.43f,a*.994f},{.34f,.337f,.229f},frame,.04f);
        }
    }
    for(float a:{-1.f,1.f}){
        g.block({0,.691f,a*.955f},{2.794f,.274f,.215f},beam,.029f);
        g.disc(P(0,.87f,a*.955f)*RX(.5f*piF),.363f,.235f,carbon,16);
        for(float x:{-.664f,.664f})g.line({x,.77f,.971f*a},{x*1.47f,.432f,.971f*a},.14f,.14f,gum);
    }
    return g;
}
// 标准扇宽 650 mm；门袋与窗间墙各自有内外两层，玻璃随门一起横移。
inline void door(Cast& c){
    Geo g,v;
    auto plate=[&](float x,float y,float w,float h){
        g.block({x,y,0},{w,h,.04f},skin);
    };
    plate(0,1.449f,.65f,.634f);plate(0,2.987f,.65f,.25f);
    for(float q:{-1.f,1.f})plate(q*.268f,2.314f,.114f,1.096f);
    for(float q:{-1.f,1.f}){
        T f=P(0,2.314f,q*.022f);
        rim(g,f,.477f,1.148f,.069f,.017f,edge);
        rim(g,f*P(0,0,q*.003f),.448f,1.12f,.067f,.042f,gum);
        rim(g,f*P(0,0,q*.005f),.389f,1.056f,.042f,.012f,carbon);
        g.block({0,1.192f,q*.023f},{.608f,.041f,.007f},frame);
    }
    for(float q:{-1.f,1.f})g.block({q*.3175f,2.122f,0},{.015f,1.98f,.052f},carbon);
    sheet(v,P(0,2.314f,0),.41f,1.085f,.056f,pane);
    // 随门玻璃移动的防夹警示贴
    for(float a:{-1.f,1.f}){
        g.block({0,1.905f,a*.012f},{.263f,.101f,.003f},ivory);
        g.block({0,1.931f,a*.015f},{.255f,.038f,.003f},redLamp.light(.58f));
        g.facet({-.12f,1.904f,a*.019f},{-.079f,1.904f,a*.019f},{-.099f,1.948f,a*.019f},yellow.light(.94f),Z*a);
        g.block({-.099f,1.925f,a*.021f},{.004f,.015f,.002f},gum);
        g.block({-.099f,1.913f,a*.021f},{.004f,.004f,.002f},gum);
    }
    c.make("j5_leaf",std::move(g));c.make("~j5_leafglass",std::move(v));
}
inline Geo portal(){
    Geo g;
    g.block({0,3.294f,1.424f},{1.3f,.354f,.093f},skin);
    g.block({0,3.301f,1.473f},{1.301f,.13f,.007f},grass);
    g.block({0,3.127f,1.447f},{1.31f,.039f,.077f},gum);
    g.block({0,3.186f,1.481f},{.245f,.058f,.026f},gum,.009f);
    g.block({0,3.186f,1.497f},{.188f,.028f,.006f},yellow.light(.521f));
    sheet(g,P(-.85f,2.89f,1.488f),.163f,.171f,.013f,carbon);
    g.block({0,3.131f,1.489f},{1.391f,.019f,.025f},edge);
    g.block({0,1.118f,1.409f},{1.37f,.043f,.188f},edge);
    for(int i=0;i<3;i++)g.block({0,1.141f,1.394f+i*.029f},{1.3f,.006f,.016f},gum);
    for(float a:{-1.f,1.f}){
        g.block({a*.662f,2.114f,1.474f},{.039f,1.999f,.037f},edge);
        g.block({a*.655f,2.12f,1.336f},{.039f,1.99f,.052f},ivory);
        g.rod({.714f*a,1.577f,1.286f},{.714f*a,2.464f,1.286f},.017f,edge);
        for(float y:{1.578f,2.464f})g.rod({.714f*a,y,1.287f},{.714f*a,y,1.341f},.018f,edge);
    }
    // 门楣内侧两台 15 寸 LCD，右侧为绿色线路及车站指示。
    g.block({0,3.269f,1.344f},{1.31f,.298f,.158f},panel);
    for(float a:{-1.f,1.f}){
        g.block({a*.197f,3.256f,1.252f},{.362f,.269f,.034f},gum,.007f);
        g.block({a*.197f,3.256f,1.233f},{.312f,.228f,.008f},lit(rgb(a<0?0x7595ac:0xfff9d8),.94f));
    }
    g.block({.196f,3.233f,1.227f},{.303f,.033f,.004f},pine);
    for(int i=0;i<5;i++)g.disc(P(.078f+.058f*i,3.233f,1.222f),.015f,.007f,i==2?redLamp:ivory,9);
    for(int i=0;i<4;i++)g.block({-.21f,3.228f+.023f*i,1.223f},{.121f+i*.026f,.009f,.006f},ivory);
    g.block({0,3.047f,1.321f},{.589f,.052f,.064f},ivory);
    for(int i=0;i<3;i++)g.block({0,3.04f+.009f*i,1.283f},{.412f-.042f*i,.003f,.005f},gum);
    return g;
}
// 两道门之间的一组长椅、对开大窗、行李架与扶杆。重复拼接四门车体。
inline void bay(Cast& c){
    Geo g,v;
    constexpr float w=pitch-2*halfDoor,win=2.015f;
    auto wallPanel=[&](float x,float y,float width,float h){
        g.block({x,y,1.459f},{width,h,.032f},skin);
        g.block({x,y,1.354f},{width,h,.046f},panel);
    };
    wallPanel(0,1.487f,w,.943f);wallPanel(0,3.207f,w,.527f);
    for(float sign:{-1.f,1.f})wallPanel(sign*(w+win)*.25f,2.451f,(w-win)*.5f,.985f);
    g.block({0,1.734f,1.477f},{w,.318f,.007f},grass);
    g.block({0,3.301f,1.477f},{w,.13f,.007f},grass);
    for(float y:{1.203f,1.935f,3.453f})g.block({0,y,1.474f},{w,.022f,.017f},edge);
    for(int i=0;i<2;i++){
        T f=P(0,2.45f,i?1.327f:1.483f);
        rim(g,f,2.103f,1.066f,.068f,.029f,i?ivory:edge);
        rim(g,f*P(0,0,i?-.004f:.004f),2.05f,1.018f,.063f,.042f,gum);
    }
    for(float sign:{-1.f,1.f}){
        g.block({sign*.996f,2.451f,1.398f},{.036f,.98f,.132f},frame);
        g.block({0,2.451f+.477f*sign,1.398f},{1.999f,.039f,.132f},edge);
        g.block({sign*.033f,2.45f,1.396f},{.017f,.954f,.108f},edge);
    }
    g.block({0,2.45f,1.402f},{.065f,.951f,.126f},gum);
    sheet(v,P(0,2.45f,1.426f),2.008f,.983f,.044f,pane);
    g.block({0,1.39f,1.113f},{3.154f,.252f,.47f},panel,.028f);
    for(int i=0;i<7;i++){
        float x=(i-3)*.451f;
        g.block({x,1.539f,1.084f},{.449f,.13f,.515f},cushion,.043f);
        g.box(P(x,1.769f,1.264f)*RX(.093f),{.449f,.44f,.114f},cushion,.041f);
    }
    for(float a:{-1.f,1.f}){
        float x=a*1.595f;
        g.block({x,1.751f,1.088f},{.043f,.86f,.492f},panel,.019f);
        g.wire({V{x,1.335f,.878f},V{x,2.122f,.878f},V{x,2.224f,.946f},V{x,2.249f,1.319f}},.02f,edge,9);
        for(float b:{1.575f,.676f}){
            g.wire({V{b*a,1.468f,.843f},V{b*a,2.194f,.817f},V{b*a,2.511f,.771f},
                    V{b*a,2.863f,.771f},V{b*a,3.087f,.914f}},.014f,edge,9);
        }
    }
    for(int i=0;i<6;i++)g.rod({-1.609f,3.087f,.868f+.083f*i},{1.609f,3.087f,.868f+.083f*i},i?.007f:.019f,edge);
    for(float x:{-1.556f,-.676f,.676f,1.556f})g.rod({x,3.069f,.87f},{x,3.069f,1.338f},.014f,edge);
    c.make("j5_bay",std::move(g));c.make("~j5_glass",std::move(v));
}
inline Geo grip(){
    Geo g;
    g.disc({},.026f,.048f,gum,14);
    g.block({0,-.127f,0},{.033f,.241f,.011f},panel);
    for(float y:{-.061f,-.206f})g.disc(P(0,y,.006f),.006f,.004f,frame,9);
    g.block({0,-.242f,0},{.052f,.033f,.027f},ivory,.007f);
    g.wire({V{0,-.231f,0},V{-.021f,-.249f,0},V{-.083f,-.343f,0},V{-.084f,-.363f,0},V{-.073f,-.377f,0},
            V{.073f,-.377f,0},V{.084f,-.363f,0},V{.083f,-.343f,0},V{.021f,-.249f,0},V{0,-.231f,0}},.012f,ivory,9);
    return g;
}
inline Geo body(){
    Geo g;
    // 厢体顶部的弧顶卷边、空调双风扇及底架，四个门洞保持贯通。
    g.block({9.79f,1.028f,0},{19.49f,.206f,2.846f},beam,.029f);
    g.block({9.79f,1.13f,0},{19.469f,.016f,2.742f},Paint{rgb(0x968678),.54f,.14f});
    g.block({9.79f,3.412f,0},{19.38f,.115f,2.774f},panel);
    g.patch([](float a,float b){
        float h=2.f*b-1;
        return V{.108f+a*19.44f,3.459f+.247f*sqrtf(std::max(0.f,1-h*h)),h*wall};
    },1,28,frame);
    g.block({9.76f,3.801f,0},{4.77f,.29f,1.802f},skin,.081f);
    for(float a:{-1.f,1.f}){
        T r=P(9.76f+1.114f*a,3.95f,0)*RX(-.5f*piF);
        g.disc(r,.667f,.025f,carbon,24);
        for(int j=1;j<=5;j++)g.ring(r*P(0,0,.015f),.12f*j,.12f*j+.016f,.009f,frame,22);
        for(int j=0;j<17;j++)g.block({7.66f+.264f*j,3.82f,.902f*a},{.164f,.123f,.013f},gum);
        g.block({9.82f,3.458f,a*1.462f},{19.412f,.046f,.049f},edge);
        g.block({9.8f,3.304f,.528f*a},{18.619f,.073f,.146f},panel);
        g.rod({.518f,3.115f,.766f*a},{19.222f,3.115f,.766f*a},.019f,edge,10);
        for(int i=0;i<9;i++){
            float x=1.8f+2.f*i;
            g.block({x,3.265f,.528f*a},{1.821f,.028f,.133f},tube);
            g.rod({x,3.114f,.766f*a},{x,3.37f,.766f*a},.017f,edge);
        }
        for(float x:{first,first+pitch,first+2*pitch,first+3*pitch})
            g.block({x,1.141f,a*1.244f},{1.30f,.008f,.15f},yellow);
        for(int j=0;j<5;j++){
            float x=5.2f+2.12f*j;
            g.block({x,.675f,.794f*a},{1.965f,.524f,.794f},frame,.04f);
            for(int k=0;k<7;k++)g.block({x,.512f+.053f*k,a*1.193f},{1.744f,.021f,.021f},gum);
        }
        g.rod({1.52f,3.591f,.42f*a},{1.52f,3.921f,.42f*a},.024f,gum,10);
    }
    g.block({19.416f,2.208f,0},{.156f,2.593f,2.876f},frame);
    g.block({19.75f,2.067f,0},{.566f,2.333f,1.684f},gum);
    for(int i=0;i<5;i++)g.block({19.548f+.091f*i,2.062f,0},{.046f,2.39f,1.806f},beam);
    return g;
}
inline Geo ends(bool driver){
    Geo g;
    // 先头车乘务员门、后端窄窗和贯通部。中间车两端为客室。
    for(int j=0;j<2;j++){
        float l=j?first+3*pitch+halfDoor:.185f,h=j?19.49f:first-halfDoor;
        float x=(l+h)*.5f,w=h-l;
        g.block({x,2.243f,1.405f},{w,2.455f,.135f},skin);
        g.block({x,1.734f,1.477f},{w,.318f,.007f},grass);
        g.block({x,3.301f,1.477f},{w,.13f,.007f},grass);
        if(!j&&driver){
            g.block({.188f,2.246f,1.425f},{.279f,2.473f,.086f},ivory);
            g.block({.175f,1.756f,1.471f},{.317f,.341f,.01f},grass);
            g.block({1.192f,2.145f,1.486f},{.768f,2.069f,.016f},gum,.005f);
            g.block({1.192f,2.145f,1.498f},{.723f,2.031f,.013f},grass);
            sheet(g,P(1.19f,2.654f,1.509f),.505f,.85f,.048f,smoked);
            rim(g,P(1.19f,2.654f,1.511f),.505f,.85f,.048f,.026f,carbon);
            sheet(g,P(.538f,2.66f,1.482f),.329f,.791f,.04f,smoked);
            g.block({1.455f,1.996f,1.52f},{.057f,.219f,.035f},edge,.009f);
            for(float a:{.754f,1.628f})g.rod({a,1.323f,1.506f},{a,2.085f,1.506f},.018f,edge);
        }else{
            float u=j?19.f:.819f;
            sheet(g,P(u,2.44f,1.482f),.838f,.984f,.051f,smoked);
            rim(g,P(u,2.44f,1.486f),.838f,.984f,.051f,.032f,gum);
        }
    }
    return g;
}
inline Geo bow(){
    Geo g;
    for(float z:{-.365f,.365f}){
        g.block({0,3.741f,z},{2.052f,.067f,.129f},beam);
        for(float x:{-.758f,.758f})g.rod({x,3.75f,z},{x,3.889f,z},.067f,ivory,9);
        g.rod({-.823f,3.898f,z},{.64f,4.461f,z*.34f},.039f,beam,8);
        g.rod({-.49f,3.898f,z},{.741f,4.376f,z*.34f},.023f,frame,8);
    }
    g.rod({.64f,4.461f,0},{-.576f,5.042f,0},.043f,beam,8);
    for(float x:{-.624f,-.44f})g.wire({V{x,4.949f,-.93f},V{x,5.076f,-.703f},V{x,5.076f,.703f},V{x,4.949f,.93f}},.024f,carbon);
    return g;
}
inline Geo tracks(){
    Geo g;
    g.block({0,-.457f,0},{5.f,.37f,3.82f},basalt);
    for(float a:{-1.f,1.f}){
        float z=a*.567f; // 钢轨内侧净距 1067 mm
        g.block({0,-.016f,z},{5.f,.032f,.067f},edge);
        g.block({0,-.089f,z},{5.f,.117f,.027f},beam);
        g.block({0,-.147f,z},{5.f,.024f,.144f},frame);
        for(int i=0;i<8;i++){
            float x=-2.1875f+i*.625f;
            if(a>0)g.block({x,-.226f,0},{.194f,.141f,2.168f},tile);
            for(float d:{-.118f,.118f})g.block({x,-.131f,z+d},{.139f,.046f,.061f},beam);
        }
    }
    return g;
}
inline Geo platform(){
    Geo g;
    g.block({0,.406f,4.56f},{5.f,1.32f,6.02f},tile);
    g.block({0,1.072f,1.773f},{5.f,.042f,.446f},panel);
    g.block({0,1.037f,1.544f},{5.f,.108f,.025f},ivory);
    g.block({0,1.07f,4.785f},{5.f,.031f,5.554f},Paint{rgb(0x817c78),.58f,.079f,0,Stone});
    for(int j=0;j<16;j++){
        float x=-2.34375f+.3125f*j;
        g.block({x,1.087f,2.196f},{.307f,.026f,.312f},yellow);
        g.block({x,1.095f,1.785f},{.007f,.004f,.416f},frame);
        for(int k=0;k<3;k++)g.block({x,1.10f,2.107f+.083f*k},{.24f,.007f,.026f},yellow.shade(1.21f));
        if(j%2==0)g.block({x,1.086f,4.523f},{.006f,.004f,4.34f},tile.shade(.61f));
    }
    for(int k=0;k<8;k++)g.block({0,1.086f,2.47f+.625f*k},{5,.004f,.006f},tile.shade(.61f));
    // 屋架与端部荧光灯
    g.block({0,4.958f,4.563f},{5,.092f,6.484f},frame);
    for(int i=0;i<21;i++)g.block({0,4.893f,1.44f+.312f*i},{5.f,.075f,.125f},beam);
    for(float z:{1.41f,3.974f,7.585f})g.block({0,4.8f,z},{5.f,.325f,.142f},frame);
    for(float x:{-1.246f,1.246f}){
        g.block({x,4.597f,2.103f},{2.41f,.093f,.253f},beam);
        for(float z:{2.035f,2.165f})g.block({x,4.544f,z},{2.291f,.027f,.061f},tube);
        for(float a:{-.827f,.827f})g.block({x+a,4.731f,2.108f},{.039f,.276f,.121f},beam);
    }
    const Paint old{rgb(0x7b9690),.445f,.247f};
    g.block({0,2.9f,4.529f},{.154f,3.61f,.205f},old);
    for(float a:{-1.f,1.f}){
        g.block({0,2.9f,4.529f+.111f*a},{.257f,3.61f,.027f},old);
        g.line({0,3.567f,4.529f+.123f*a},{0,4.666f,4.529f+1.901f*a},.099f,.095f,old);
        g.line({.079f*a,3.989f,4.529f},{1.223f*a,4.644f,4.529f},.074f,.068f,beam);
    }
    g.block({0,4.695f,4.57f},{.133f,.232f,6.281f},old);
    g.block({0,1.253f,4.529f},{.356f,.313f,.392f},beam);
    for(int i=0;i<5;i++)g.block({0,1.469f+.086f*i,4.529f},{.282f,.084f,.288f},i%2?yellow:gum);
    g.block({0,2.569f,4.679f},{.223f,1.15f,.06f},panel);
    for(float y:{2.03f,3.051f})g.block({0,y,4.713f},{.223f,.098f,.012f},grass);
    return g;
}
inline Geo gantry(){
    Geo g;
    for(float z:{-7.47f,5.83f})g.block({0,3.384f,z},{.189f,6.486f,.188f},frame);
    for(float h:{6.397f,6.887f})g.block({0,h,-.826f},{.166f,.094f,13.644f},beam);
    for(int k=0;k<21;k++)g.line({0,6.397f+.491f*(k%2),-7.461f+.634f*k},
                                  {0,6.886f-.491f*(k%2),-7.461f+.634f*(k+1)},.06f,.037f,frame);
    for(float z:{0.f,-3.82f}){
        g.rod({0,6.411f,z},{0,5.923f,z},.031f,beam);
        for(int j=0;j<4;j++)g.disc(P(0,6.059f+.068f*j,z)*RX(.5f*piF),.085f,.032f,panel,11);
        g.rod({0,5.105f,z},{20,5.105f,z},.012f,gum);
        auto line=[&](float u){return V{20*u,5.973f-1.448f*u*(1-u),z};};
        g.curve(line,.016f,beam,18,5);
        for(int i=0;i<5;i++)g.rod(line(i*.2f),{4.f*i,5.105f,z},.007f,beam,5);
    }
    return g;
}
inline Geo board(){
    Geo g;
    g.block({0,0,0},{2.429f,.698f,.148f},gum,.021f);
    g.block({0,0,.079f},{2.361f,.641f,.022f},ivory.light(.744f));
    g.block({.049f,-.108f,.094f},{2.26f,.133f,.006f},pine.light(.611f));
    g.facet({-1.177f,-.108f,.099f},{-1.072f,-.043f,.099f},{-1.072f,-.173f,.099f},pine.light(.611f),Z);
    g.block({0,-.108f,.099f},{.338f,.133f,.004f},grass);
    for(float x:{-.835f,.835f}){
        g.block({x,.684f,0},{.05f,.709f,.061f},beam);
        g.block({x,.387f,0},{.139f,.09f,.102f},frame);
        g.block({x,1.002f,0},{.211f,.088f,.213f},beam);
    }
    return g;
}
inline Geo clockFace(){
    Geo g;
    g.block({0,0,0},{.837f,.837f,.169f},pine,.05f);
    sheet(g,P(0,0,.089f),.78f,.78f,.054f,carbon);
    sheet(g,P(0,0,.092f),.749f,.749f,.039f,ivory.light(.655f));
    for(int i=0;i<60;i++){
        bool hh=i%5==0;
        g.box(RZ(i*tau/60.f)*P(0,hh?.327f:.339f,.095f),{hh?.014f:.005f,hh?.047f:.023f,.004f},carbon);
    }
    g.block({0,.787f,0},{.093f,.785f,.108f},beam);
    g.block({0,.446f,0},{.251f,.074f,.142f},frame,.014f);
    g.disc(P(0,0,.134f),.024f,.064f,gum,24);
    g.disc(P(0,0,.169f),.012f,.009f,redLamp,20);
    return g;
}
inline void build(Cast& c){
    Geo wind;
    sheet(wind,P(0,2.596f,.052f),2.535f,1.125f,.104f,Paint{rgb(0x617e96),.119f,.41f,0,24});
    for(auto& v:wind.v)v.m.w=.217f;
    c.make("~j5_wind",std::move(wind));
    c.make("j5_head",cab());c.make("j5_bogie",bogie());c.make("j5_roof",body());c.make("j5_pan",bow());
    c.make("j5_driver",ends(true));c.make("j5_back",ends(false));
    c.make("j5_lintel",portal());c.make("j5_grip",grip());door(c);bay(c);
    c.make("j5_rail",tracks());c.make("j5_plat",platform());c.make("j5_wire",gantry());
    c.make("j5_sign",board());c.make("j5_clock",clockFace());
    for(int i=0;i<3;i++){
        Geo g;
        float length=i==0?.195f:i==1?.287f:.337f,tail=i==2?.084f:.032f;
        g.block({0,(length-tail)*.5f,0},{i==2?.006f:i?.016f:.024f,length+tail,.007f},i==2?redLamp:carbon);
        if(i==2)g.ring(P(0,-.074f,0),.012f,.019f,.009f,redLamp,20);
        c.make("j5_hand"+std::to_string(i),std::move(g));
    }
}
inline void service(Cast& c,float t,float head,float slide,int count=4){
    T train=P(head,0,0);
    T f=train*nose();
    c.show("j5_head",f);c.show("~j5_wind",f);
    label(c,f*P(-.807f,3.326f,.036f),U"1771G",.162f,letter::Amber,1.47f);
    label(c,f*P(-.104f,3.35f,.038f),U"東京・品",.183f,letter::Dotboard,1.27f);
    label(c,f*P(.72f,3.35f,.038f),U"方面",.183f,letter::Dotboard,1.27f);
    label(c,f*P(.262f,3.224f,.038f),U"山 手 線",.063f,letter::Tube,.71f);
    label(c,f*P(.817f,1.761f,.028f),U"JR",.263f,letter::Frost,1.18f);
    label(c,f*P(-1.102f,2.193f,.041f),U"522",.078f,letter::Milk,.89f);
    for(int n=0;n<count;n++){
        T car=train*P(n*20.f,0,0);
        c.show("j5_roof",car);
        for(float x:{3.28f,16.28f})c.show("j5_bogie",car*P(x,0,0));
        if(n==2)c.show("j5_pan",car*P(3.2f,0,0));
        for(float a:{-1.f,1.f}){
            T side=car*S(1,1,a);
            c.show(n?"j5_back":"j5_driver",side);
            for(int k=0;k<4;k++){
                float x=first+pitch*k;
                c.show("j5_lintel",side*P(x,0,0));
                label(c,side*P(x-.85f,2.883f,1.493f)*S(a,1,1),
                      letter::U(1,char32_t(U'1'+n)),.133f,letter::Frost);
                for(float b:{-1.f,1.f}){
                    T door=side*P(x+(halfDoor*.5f+(a>0?slide:0.f))*b,0,1.417f);
                    c.show("j5_leaf",door);c.show("~j5_leafglass",door);
                    if(n==0)for(float q:{-1.f,1.f}){
                        T sticker=door*P(.017f,1.931f,q*.021f)*S(a*q,1,1);
                        label(c,sticker,U"あぶない！",.033f,letter::Frost);
                        label(c,sticker*P(0,-.047f,0),U"ドアが開きます",.029f);
                    }
                }
                if(k==3)continue;
                T seating=side*P(x+pitch*.5f,0,0);
                c.show("j5_bay",seating);c.show("~j5_glass",seating);
                if(n==0)for(int i=-3;i<=3;i++){
                    float swing=.043f*sinf((t-arrival)*4.92f+.057f*i)*expf(-std::max(0.f,t-arrival)*.56f);
                    c.show("j5_grip",seating*P(i*.45f,3.113f,.766f)*RZ(swing)*RY(.16f*i));
                }
            }
        }
    }
    label(c,train*P(first+pitch*.5f-.98f,1.345f,1.49f),U"JR",.153f,letter::Paper);
    label(c,train*P(first+pitch*.5f,1.337f,1.488f),U"E230-522",.058f,letter::Paper);
}
// 模型册只实例化一节完整先头车，保留车内、门页及车上铭牌。
inline void coach(Cast& c,float open=0.f){
    service(c,arrival,-9.785f,halfDoor*sat(open),1);
}
inline void stationClock(Cast& c,T d,float t){
    c.show("j5_clock",d);
    for(int i=1;i<=12;i++){
        letter::U text=i<10?U"":U"1";text+=char32_t(U'0'+i%10);
        label(c,d*P(.252f*polar(piF*.5f-i*tau/12.f)+Z*.099f),text,.084f);
    }
    float second=t-147.378f,tick=floorf(second)+sm(0,.073f,frac(second));
    float time=17*3600+49*60+second;
    c.show("j5_hand0",d*P(0,0,.113f)*RZ(-time*tau/43200.f));
    c.show("j5_hand1",d*P(0,0,.127f)*RZ(-time*tau/3600.f));
    c.show("j5_hand2",d*P(0,0,.141f)*RZ(-tick*tau/60));
}
inline void stop(Cast& c,float t){
    for(int k=-3;k<18;k++){
        T p=P(k*5.f,0,0);
        c.show("j5_rail",p);c.show("j5_rail",p*P(0,0,-3.82f));
        if(k>=-1){
            c.show("j5_plat",p);
            c.show("j5_plat",p*P(0,0,-3.82f)*S(1,1,-1));
        }
    }
    for(int k=-1;k<=4;k++)c.show("j5_wire",P(-2.336f+k*20.f,0,0));
    for(int j=-3;j<8;j++){
        int n=int(noiseInt(j+47)%6);
        c.show("sk09_mid"+std::to_string(n),P(15.f*j-5.f,-11.6f,-25.88f)*S(.91f,j==1?.51f:.83f,.88f),W*.79f,.46f);
        c.show("sk09_mid"+std::to_string((n+2)%6),P(15.f*j+1.f,-11.6f,24.7f)*S(.95f,1.12f,.99f),W*.74f,.32f);
    }
    for(int i=-7;i<9;i++){
        float h=8.f+18.f*rnd(i+193);
        c.show("sk09_fringe"+std::to_string(abs(i)%5),P(9.17f*i,-10,-59.f-17.f*rnd(i+11))*S(9,h,10),W*.762f,.22f);
    }
    c.show("sk09_mid1",P(-17.69f,-9.f,12.55f),W*.79f,.42f);
    c.show("sk09_mid4",P(-28.65f,-10.f,-9.73f),W*.65f,.38f);
    c.show("sk09_mall",P(-53.78f,-11.f,.21f)*RY(piF*.5f),W*.63f,.42f);
    c.show("sk09_office",P(121,-12,-18)*S(.82f),W*.7f,.42f);
    c.show("sk09_mall",P(144,-10,11),W*.66f,.47f);
    T sign=P(12.63f,3.812f,3.461f)*nose();
    c.show("j5_sign",sign);
    label(c,sign*P(0,.181f,.105f),U"秋 葉 原",.218f);
    label(c,sign*P(0,.013f,.105f),U"あきはばら",.088f);
    label(c,sign*P(0,-.239f,.105f),U"Akihabara",.099f);
    label(c,sign*P(-.814f,-.108f,.105f),U"かんだ",.088f,letter::Frost,.8f);
    label(c,sign*P(.769f,-.108f,.105f),U"おかちまち",.088f,letter::Frost,.8f);
    label(c,sign*P(-.814f,-.237f,.105f),U"Kanda",.071f);
    label(c,sign*P(.769f,-.237f,.105f),U"Okachimachi",.071f);
    for(float q:{-1.f,1.f})stationClock(c,P(dial)*RY(q*piF*.5f),t);
}
inline void play(Cast& c,Stage& s,float t,Music m,float beat){
    float head=.658f*sq(std::max(0.f,arrival-t));
    float slide=halfDoor*sm(unlock,151.215f,t);
    float warm=sm(149.48f,155.24f,t),last=sm(155.098f,156.86f,t);last=last*last;
    s=art::winter(.77f);s.other={0,1,0,0};
    s.sun=unit(V{.166f,.117f,-1.f});
    s.key=rgb(0xffc079);s.sky=rgb(0x345782);
    s.fog=mix(rgb(0x66647c),rgb(0xf7a264),warm);
    s.horizon=mix(rgb(0xadc9e5),rgb(0xff9e5d),warm);
    s.accent=rgb(0x93a8c2);s.clouds=.693f;
    s.keyPower=3.18f;s.env=.879f;s.depth=.017f+.008f*warm;
    s.shafts=.148f+.5f*warm;s.halo=.78f+.245f*warm+1.84f*last;
    s.exposed=.955f+.026f*m.lead+.12f*warm+2.21f*last;
    s.bloom=.078f+.076f*warm+.294f*last+.014f*beat;s.streak=.036f+.098f*warm;
    s.vignette=.337f*(1-last);s.grain=.722f;s.fringe=.00037f;
    s.brilliance=1.114f-.089f*last;s.contrast=1.064f-.082f*last;
    s.point(0,{head-3.32f,3.94f,2.341f},rgb(0xffe6cd)*1.21f,3.17f);
    s.point(1,{first+pitch+head,3.21f,.17f},rgb(0xffedcc)*1.28f,1.79f);
    s.point(2,{first+pitch+head+.36f,3.431f,3.893f},rgb(0xa3c8ff)*1.48f,2.51f);
    // 机位按帧中心确定，同一帧的所有快门采样只推进物理动作，不能跨剪接点。
    const int frame=lroundf(t*60.f);
    auto before=[frame](float cut){return frame<lroundf(cut*60.f);};
    if(before(144.466f)){
        // 车票日期切到站名。镜头沿站牌向左偏移，让远处进入的车头露出来。
        float u=art::easeMix(ramp(143.21f,144.466f,t));
        s.cam({9.133f+.159f*u,3.19f,2.785f-.137f*u},{12.63f,3.772f-.108f*u,3.34f-.497f*u},28.5f,-1.41f,.0063f);
    }else if(before(146.358f)){
        float u=ramp(144.466f,146.358f,t);
        s.cam({-3.428f,1.785f+.24f*u,2.33f+.356f*u},{head+.22f,2.128f,.351f},25.3f,-.67f,.0028f);
        s.point(1,{head-.54f,1.373f,1.179f},rgb(0xffdeb1)*2.3f,1.15f);
    }else if(before(147.795f)){
        float u=ramp(146.358f,147.795f,t);
        s.cam({-3.228f,3.357f+.033f*u,1.876f+.321f*u},dial-V{0,.056f,.316f+.126f*u},
              30.75f,.48f,.0087f,len(dial-V{-3.228f,3.36f,1.917f}));
    }else if(before(unlock)){
        s.cam({10.383f+.461f*head,2.447f,3.935f},{first+pitch+.41f*head-.248f,2.218f,1.49f},43.9f,.64f,.0031f);
    }else if(before(aboard)){
        float u=art::easeMix(ramp(unlock,aboard,t),.23f),x=first+pitch;
        s.cam({x+.316f-.485f*u,2.154f+.154f*u,3.739f-.391f*u},{x-.174f*u,2.239f+.161f*u,1.294f},
              47.571f,.217f,.0024f);
    }else{
        // 入车后继续朝神田方向移动。从西侧客窗经过扶杆，到上一对车门时逆光包围画面。
        float u=art::easeMix(ramp(aboard,156.86f,t),.293f),x=first+.5f*pitch;
        float drift=sm(153.684f,156.742f,t);
        V eye={x+.813f-1.237f*u-2.273f*drift,2.31f+.114f*u,.614f};
        V aim={x+.169f-.521f*u-1.954f*drift,2.44f+.164f*u-.148f*drift,-1.406f};
        s.cam(eye,aim,38.12f,-1.545f+1.064f*u,.0028f+.006f*last);
        s.other.w=.604f;
        s.point(1,{x-.2f-2.19f*drift,2.569f,-2.022f},rgb(0xffc576)*(1.93f+3.f*last),1.293f);
    }
    s.aimShadow=s.look;s.span=before(146.358f)?18.2f:7.3f;
    stop(c,t);service(c,t,head,slide);
}
} // namespace jr05h
