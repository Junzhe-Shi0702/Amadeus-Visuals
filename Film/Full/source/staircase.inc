// 05g　BG05A1／BG05E1／BG05N1。原点在一楼楼梯口，街在 −Z，面向楼内时左手边为 +X。
// 净宽、级数和各段高度按原画比例与已有二楼楼板配合。原画未拍到二楼转角。
namespace landing {
using namespace detail;
constexpr float half=.585f, first=.428f, tread=.231f, sill=.041f;
constexpr int steps=17;
constexpr float rise=(floor2-sill)/steps, last=first+(steps-1)*tread;
constexpr float gripX=half-.081f;
inline V handrail(float z){return V{gripX,.753f+(z-first)*(rise/tread),z};}
inline Geo flight(){
    Geo g;
    Paint cement{rgb(0x928e80),.79f,.028f,0,Stone};
    Paint nosing{rgb(0xbbb5a2),.50f,.26f,0,Alloy};
    slab(g,-half,half,-.19f,first,sill,sill,cement);
    g.block({0,sill-.009f,-.185f},{2*half,.018f,.031f},tin,.002f);
    for(int i=0;i<steps;i++){
        float z=first+tread*i,y=sill+(1+i)*rise;
        float tint=.91f+.13f*rnd(301+i);
        // 立板后缩，踏步前缘略微悬出。横向止滑条在两端收边。
        g.block({0,y-rise*.5f,z+tread*.5f},{2*half,rise,tread},cement.shade(.737f*tint));
        g.block({0,y-.012f,z+tread*.463f},{2*half,.024f,tread+.0168f},cement.shade(tint),.002f);
        g.block({0,y-.0028f,z-.008f},{2*half-.026f,.009f,.024f},nosing.shade(tint),.0017f);
        for(int k=0;k<3;k++)g.block({0,y+.00072f,z+.006f+k*.0068f},{1.119f,.0013f,.0037f},dark);
        for(float side:{-1.f,1.f}){
            float x=side*(half-.009f);
            g.block({x,y+.045f,z+tread*.5f},{.017f,.09f,tread},mortar.shade(.61f));
            g.block({x,y-.037f,z+.032f},{.017f,rise+.08f,.066f},mortar.shade(.61f));
        }
        for(int k=0;k<17;k++){
            int j=3100+97*i+4*k;
            V a={1.067f*(rnd(j)-.5f),y+.00045f,z+.033f+.164f*rnd(j+1)};
            g.facet(a,a+Z*(.001f+.004f*rnd(j+2)),a+X*(.002f+.026f*rnd(j+3)),cement.shade(k%3?.71f:1.16f),Y);
        }
    }
    return g;
}
inline Geo rail(){
    Geo g;
    auto oxide=Paint(rgb(0x3b2921),.31f,.48f,0,Alloy);
    float start=.324f;
    V a=handrail(start),b=handrail(last+.164f),d=unit(b-a);
    g.rod(a,b,.0191f,oxide,24);
    for(V p:{a,b}){
        g.rod(p-d*.009f,p+d*.009f,.0206f,tin,24);
        g.ball(P(p)*S(.0198f),oxide,16,10);
    }
    for(int j=0;j<=5;j++){
        V p=mix(a,b,.032f+.189f*j);
        V q=p-Y*.051f;
        T base=P(half-.002f,q.y,q.z)*RY(-piF*.5f);
        g.disc(base,.038f,.009f,dark,24,.003f);
        g.disc(base*P(0,0,.005f),.032f,.006f,tin,21);
        for(float h:{-.021f,.021f})bolt(g,base*P(0,h,.011f),.004f);
        g.rod(q,q+X*(half-gripX),.0076f,iron,12);
        g.rod(q-Y*.006f,p,.0081f,iron,12);
        g.rod(p-d*.026f,p+d*.026f,.0205f,iron,20);
    }
    return g;
}
inline Geo well(){
    Geo g;
    Paint lime{rgb(0xb0a897),.768f,.039f,0,Stone};
    Paint skirt{rgb(0x675c53),.653f,.041f,0,Stone};
    for(float side:{-1.f,1.f}){
        float x=side*(half+.059f);
        g.block({x,ceiling*.5f,2.209f},{.118f,ceiling,4.468f},lime.shade(side>0?.85f:.63f));
        // 抹灰墙随着梯段上升留一道护墙漆，深处压暗，不虚构支路。
        V p={side*(half-.002f),.082f,-.009f},q={p.x,1.27f,p.z};
        V a={p.x,.071f,first},b={p.x,1.271f,first};
        V c={p.x,floor2+.018f,last+.2f},d={p.x,floor2+1.279f,last+.2f};
        g.plane(p,a,b,q,-X*side,skirt);
        g.plane(a,c,d,b,-X*side,skirt);
        g.rod(b,d,.0076f,mortar,8);
        g.block({side*(half-.012f),.066f,.202f},{.021f,.128f,.451f},mortar.shade(.51f));
        for(int j=0;j<163;j++){
            float z=.047f+3.5f*rnd(4000+j);
            V v={side*(half-.004f),.079f+std::max(0.f,z-first)*rise/tread+1.46f*rnd(7000+j),z};
            g.facet(v,v+Y*.003f,v+Z*(.001f+.023f*rnd(112+j)),mortar.shade(j%2?.91f:.53f),-X*side);
        }
    }
    g.block({0,4.057f,.145f},{1.171f,3.528f,.052f},lime.shade(.68f));
    return g;
}
inline Geo surround(){
    Geo g;
    const Paint lintel{rgb(0xc5c3ae),.51f,.156f,0,Stone};
    for(float side:{-1.f,1.f}){
        float a=side>0?half:1.05f-entryX,b=side>0?width-entryX:-half;
        g.block({.5f*(a+b),1.229f,-.052f},{b-a,2.458f,.274f},mortar);
        g.block({.5f*(a+b),.132f,-.154f},{b-a,.264f,.122f},mortar.shade(.76f));
        g.block({side*(half+.036f),1.1475f,-.135f},{.094f,2.295f,.219f},lintel,.004f);
        g.block({side*(half-.009f),1.1475f,-.114f},{.014f,2.295f,.185f},tin,.002f);
        g.block({side*(half-.012f),1.1475f,-.038f},{.017f,2.295f,.014f},dark);
    }
    g.block({0,2.344f,-.138f},{1.336f,.108f,.219f},lintel,.004f);
    g.block({0,2.471f,-.064f},{1.171f,.159f,.249f},mortar);
    // 门洞右边四片窄金属名牌。原画读不出文字，保留空白和紧固件。
    for(int j=0;j<4;j++){
        T r=outward(-.915f,1.866f-j*.121f,-.237f);
        g.box(r*P(0,0,-.015f),{.401f,.119f,.037f},dark,.0025f);
        g.box(r*P(0,0,.005f),{.386f,.109f,.011f},tin,.002f);
        g.box(r*P(0,0,.012f),{.352f,.082f,.003f},paint.shade(.796f+.083f*j));
        for(float x:{-.181f,.181f})bolt(g,r*P(x,0,.013f),.0051f);
    }
    // 入口上方的老式分体机室外机、托架、排水与回气管。
    T air=outward(-.026f,3.655f,-.428f);
    g.box(air*P(0,0,-.157f),{.91f,.667f,.324f},white,.014f);
    g.box(air*P(.321f,0,.01f),{.232f,.634f,.018f},paint,.003f);
    g.box(air*P(.317f,.164f,.024f),{.15f,.056f,.011f},wine);
    g.box(air*P(.32f,-.161f,.025f),{.084f,.14f,.009f},dark);
    T vent=air*P(-.109f,0,.017f);
    g.disc(vent,.284f,.016f,dark,48);
    for(int j=0;j<4;j++)g.box(vent*RZ(j*piF*.5f+.36f)*P(.134f,.04f,.015f)*RX(.23f),{.243f,.109f,.006f},steelBlue,.003f);
    g.disc(vent*P(0,0,.038f),.063f,.025f,tin,24);
    for(int k=-12;k<=12;k++){
        float x=.021f*k,r=sqrtf(sq(.279f)-sq(x));
        g.box(vent*P(x,0,.058f),{.0038f,2*r,.005f},tin);
        g.box(vent*P(0,x,.053f),{2*r,.0038f,.005f},tin);
    }
    for(float x:{-.367f,.367f}){
        g.box(air*P(x,-.365f,-.14f),{.041f,.046f,.511f},steelBlue);
        g.rod(air.pt({x,-.381f,.055f}),air.pt({x,-.702f,-.369f}),.012f,iron,10);
    }
    g.rod({-.52f,3.303f,-.122f},{1.12f,3.303f,-.122f},.019f,tin,12);
    g.rod({1.12f,3.303f,-.122f},{1.12f,5.802f,-.122f},.018f,tin,12);
    return g;
}
inline Geo display(){
    // 工房靠楼梯一侧的橱窗补齐至砖柱；最靠前的两台显像管在檐下漏出暖光。
    Geo g;
    framedWindow(g,outward(.377f,1.152f,.019f),1.325f,2.261f,1);
    g.block({.388f,2.655f,.021f},{1.35f,.735f,.165f},paint);
    g.block({.444f,.26f,.59f},{1.171f,.513f,1.04f},dark);
    g.block({.444f,.523f,.581f},{1.19f,.024f,1.036f},wood);
    g.block({.416f,1.268f,.623f},{1.201f,.031f,1.078f},wood);
    g.block({1.051f,1.175f,.667f},{.069f,2.347f,1.451f},iron);
    g.block({.382f,1.138f,1.435f},{1.349f,2.303f,.071f},jade.shade(.34f));
    return g;
}
inline Geo crtGlow(){
    Geo g;
    Paint glow{rgb(0xffdfa5),.265f,.094f,1.74f};
    g.patch([](float u,float v){
        float x=u*2-1,y=v*2-1;
        return V{-.061f+.232f*x*(1.f-.071f*powf(y,6.f)),.285f+.179f*y*(1.f-.073f*powf(x,6.f)),.3034f-.021f*x*x-.014f*y*y};
    },24,19,glow);
    return g;
}
inline void build(Cast& c){
    c.make("bl36_stair",flight());c.make("stg_rail",rail());c.make("stg_well",well());
    c.make("stg_stone",surround());c.make("stg_display",display());c.make("stg_crt",crtGlow());
}
inline void show(Cast& c,T entry,float power=1){
    for(auto n:{"bl36_stair","stg_rail","stg_well","stg_stone"})c.show(n,entry,W,power);
    T root=entry*P(-entryX,0,0);
    c.show("stg_display",root,W,power);
    for(int j=0;j<3;j++){
        T r=root*P(j==0?.463f:j==1?.592f:.058f,j==0?.535f:1.284f,j==0?.584f:.432f)
              *RY(piF+(j==0?.116f:j==1?-.104f:.061f))*S(j==0?1.248f:j==1?.811f:.64f);
        c.show(j==1?"bl36_portable":"bl36_console",r,W,power);
        if(j<2)c.show("stg_crt",r,W,power*(j?.31f:.62f));
    }
}
inline void light(Stage& s,float t){
    if(t>=32.73f)return;
    float near=sm(27.51f,30.35f,t),out=sm(31.69f,32.73f,t);
    auto source=[&](int i,V p,V col,float r){
        s.point(i,mix(p,s.lamp[i],out),mix(col,s.radiance[i],out),mix(r,s.lr[i],out));
    };
    source(0,V{.163f,2.53f,1.982f},rgb(0xffbc77)*5.38f,1.85f);
    source(1,mix(V{-.97f,1.496f,-.956f},V{-.061f,1.129f,-.32f},near),
           rgb(0xa1dcfa)*2.27f,mix(1.526f,.723f,near));
    source(2,mix(V{-1.939f,1.312f,-.127f},V{-.347f,1.297f,.721f},near),
           rgb(0xffc48b)*3.38f,mix(1.24f,.549f,near));
    s.aimShadow=mix(V{-.263f,1.09f,.882f},s.aimShadow,out);
    s.span=mix(4.815f,s.span,out);s.shafts=mix(.065f,s.shafts,out);
}
} // namespace landing
