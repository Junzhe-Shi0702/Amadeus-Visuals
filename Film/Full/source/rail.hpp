#pragma once
#include "../../source/look.hpp"

// 37　站钟、接触网、车窗光钟和出口共用原高架桥的局部米制坐标。
// 车头交会时刻归零。光钟段用同一只慢放时钟驱动车厢、车灯、窗框和城市。
namespace railpass {
constexpr float begin=146.358f,headOn=148.795f,edge=149.784f,meet=152.885f,release=155.08f,end=156.86f;
constexpr float nose=9.622f,corner=-4.48f,windowY=2.365f,paneZ=1.466f;
constexpr V dialPos={-3.84f,2.774f,3.593f};
constexpr V exitPos={110.21f,2.362f,1.156f};
namespace lightclock {
// 两程车内固有时，三程站台时。每程车移 βγL，站台测得的路程为 γL。
constexpr float gap=.58f,halfGap=.5f*gap,step=causality::beta*causality::gammaV*gap;
constexpr float platformLap=(meet-edge)/(3.f+2.f/causality::gammaV);
constexpr float cabinLap=platformLap/causality::gammaV,lock=edge+2.f*cabinLap;
constexpr float socketX=.629f,depth=.158f,along=corner-nose+socketX;
constexpr float retard=.32f,restore=155.77f;
constexpr float startX=skyline::speed*(edge-headOn)-.5f*retard*(skyline::speed-step/cabinLap);
constexpr float fixedX=startX+along+3.5f*step;
inline float phase(float t){
    return t<lock?2.f*ramp(edge,lock,t):2.f+3.f*ramp(lock,meet,t);
}
inline float carriageX(float t){
    if(t<edge-retard||t>=restore)return skyline::speed*(t-headOn);
    if(t<edge){
        float a=t-(edge-retard);
        return skyline::speed*(t-headOn)-.5f*(skyline::speed-step/cabinLap)*a*a/retard;
    }
    if(t<=meet)return startX+phase(t)*step;
    // 从最后一次反射平滑加速，赶上旧门架镜头的位置和速度。
    float u=ramp(meet,restore,t),h=restore-meet;
    return mix(startX+5.f*step,skyline::speed*(restore-headOn),sm(u))+
           h*u*(1-u)*((1-u)*step/platformLap-u*skyline::speed);
}
}
inline float clockTime(float t){return skyline::arrival+lightclock::carriageX(t)/skyline::speed;}
inline float front(float t){return skyline::trainX(clockTime(t))+nose;}
inline T train(float t){return skyline::viaduct()*P(skyline::trainX(clockTime(t)),0,0);}
inline T bay(float t){return train(t)*P(corner,windowY,paneZ);}
inline float hit(float t,float at,float width){return expf(-sq((t-at)/width));}
inline V dawn(){return rgb(0xffae56);}
inline V dusk(){return rgb(0x57eafe);}
namespace kit {
const Paint soot{rgb(0x152432),.32f,.48f,0,Alloy},rim{rgb(0xa4afb3),.32f,.78f,0,Alloy};
const Paint old{rgb(0x3f716e),.448f,.341f,0,Alloy},ink{rgb(0x151a21),.521f,.037f};
const Paint white{rgb(0xf1e7c8),.479f,.087f,.33f},wine{rgb(0xaf2a20),.48f,.14f};
const Paint ceramic{rgb(0xefe8d6),.41f,.031f,0,Porcelain},wood{rgb(0x684330),.511f,.137f,0,Rock};
const Paint cold=lit(rgb(0x95edff),1.271f),hot=lit(rgb(0xffae55),1.43f);
inline T up(V p){return P(p)*RX(-piF*.5f);}
inline void rivet(Geo& g,T f,float r){
    g.disc(f,r,r*.42f,rim,11);
    g.box(f*P(0,0,r*.213f)*RZ(.547f),{r*1.432f,r*.237f,.001f},ink);
}
inline Geo stationClock(){
    Geo g;
    g.lathe({},{{0,-.127f},{.587f,-.127f},{.641f,-.11f},{.662f,-.077f},{.666f,.066f},{.643f,.113f},{.623f,.122f},{.592f,.113f},{.588f,.039f},{.567f,.028f}},old,96);
    g.disc(P(0,0,.031f),.596f,.027f,white,96);
    for(float r:{.553f,.599f,.648f})g.torus(P(0,0,r>.58f?.109f:.048f),r,.005f,r>.58f?rim:brass,96,8);
    for(int i=0;i<60;i++){
        T h=RZ(-i*tau/60);
        bool hour=i%5==0;
        g.box(h*P(0,hour?.481f:.507f,.048f),{hour?.027f:.007f,hour?.103f:.039f,.005f},ink,.001f);
        if(hour){
            g.box(h*P(0,.401f,.049f),{.031f,.014f,.006f},i%15?ink:wine,.002f);
            rivet(g,h*P(0,.625f,.123f),.008f);
        }
    }
    g.disc(P(0,0,.078f),.039f,.059f,brass,27,.004f);
    g.disc(P(0,0,.113f),.024f,.013f,ink,26,.003f);
    g.block({0,.698f,0},{.211f,.163f,.171f},soot,.017f);
    g.rod({0,.73f,0},{0,1.603f,0},.048f,old,20);
    for(float y:{.752f,.817f,1.488f,1.542f})g.disc(up(V{0,y,0}),.073f,.025f,rim,17,.002f);
    g.block({0,1.598f,0},{.521f,.093f,.491f},soot,.01f);
    for(float side:{-.164f,.164f})g.rod({side,1.572f,0},{0,.891f,0},.012f,rim,8);
    return g;
}
inline Geo hand(int n){
    Geo g;float r=n==0?.321f:n==1?.447f:.524f;
    if(n<2){
        g.extrude({{-.029f,-.074f},{.029f,-.074f},{.022f,.78f*r},{0,r},{-.022f,.78f*r}},T{},.009f,ink);
        g.block({0,.416f*r,.005f},{.013f,.637f*r,.002f},rim);
    }else{
        g.block({0,.179f,0},{.009f,.682f,.006f},wine,.001f);
        g.ring(P(0,-.128f,0),.018f,.036f,.008f,wine,24);
    }
    return g;
}
inline Geo canopy(){
    Geo g;
    // 小站的屋檐缩在走廊一侧。钟以下保留向来车方向的长视野。
    g.block({-10.12f,.352f,4.253f},{20.8f,.562f,3.534f},skyline::cement);
    g.block({-10.12f,.652f,2.662f},{20.8f,.041f,.312f},skyline::tile);
    for(int k=0;k<72;k++){
        float x=-20.391f+.289f*k;
        g.block({x,.676f,2.854f},{.282f,.041f,.272f},k%2?brass:skyline::sodium);
        for(int j=0;j<3;j++)g.block({x,.699f,2.78f+.072f*j},{.211f,.006f,.018f},brass,.001f);
        if(k%3==0)g.block({x,.635f,4.561f},{.008f,.003f,3.129f},soot);
    }
    for(float z:{3.245f,3.94f,4.691f,5.697f})g.block({-10.12f,.636f,z},{20.8f,.003f,.012f},skyline::grout);
    g.block({-10.12f,4.534f,4.323f},{20.79f,.143f,4.677f},soot);
    for(int j=0;j<18;j++)g.block({-10.12f,4.432f,2.139f+.249f*j},{20.79f,.063f,.206f},j%4?old:rim);
    g.block({-10.12f,4.463f,2.062f},{20.792f,.263f,.141f},old);
    for(int j=0;j<8;j++){
        float x=-19.817f+j*2.76f;
        g.block({x,2.521f,5.292f},{.191f,3.832f,.162f},old,.012f);
        g.block({x,.77f,5.292f},{.307f,.28f,.291f},soot,.012f);
        for(int q=0;q<4;q++)g.block({x,.987f+.092f*q,5.292f},{.194f,.043f,.165f},q%2?skyline::sodium:soot);
        g.block({x,4.327f,4.249f},{.118f,.161f,4.31f},soot);
        g.line({x,3.509f,5.292f},{x,4.307f,4.116f},.09f,.09f,old);
        g.block({x,4.198f,2.466f},{2.222f,.13f,.191f},rim,.014f);
        g.block({x,4.129f,2.466f},{2.172f,.032f,.132f},j%3?cold:hot,.006f);
        for(int q=0;q<5;q++)g.block({x-1.14f+.512f*q,3.821f,2.082f},{.039f,.766f,.053f},old);
        for(int q=0;q<3;q++)g.block({x,3.685f+.148f*q,2.071f},{2.74f,.036f,.034f},rim);
    }
    for(int j=0;j<4;j++){
        T seat=P(-7.046f-j*2.227f,1.041f,4.514f);
        for(float x:{-.681f,.681f}){
            g.box(seat*P(x,-.198f,0),{.079f,.416f,.306f},soot);
            g.box(seat*P(x,.21f,.316f),{.039f,.566f,.051f},old);
            g.box(seat*P(x,-.397f,0),{.161f,.022f,.372f},rim);
        }
        for(int i=0;i<6;i++)g.box(seat*P(0,0,-.207f+.081f*i),{1.872f,.044f,.074f},wood,.009f);
        for(int i=0;i<5;i++)g.box(seat*P(0,.147f+.076f*i,.26f),{1.872f,.064f,.048f},wood,.008f);
    }
    return g;
}
inline Geo bezel(){
    Geo g;
    // 信号灯的同心菲涅尔纹，暗色遮光罩，门框胶条和固定件。法线沿车头 +X。
    for(float side:{-1.f,1.f}){
        T light=P(9.663f,1.087f,1.043f*side)*RY(.5f*piF);
        g.box(light,{.393f,.289f,.033f},soot,.014f);
        for(float x:{-.084f,.084f}){
            T h=light*P(x,0,.019f);
            g.disc(h,.082f,.019f,rim,31,.002f);
            g.ring(h*P(0,0,.012f),.057f,.074f,.018f,ceramic,28,.003f);
            g.disc(h*P(0,0,.023f),.059f,.008f,lit(rgb(0xffebc4),5.32f),31);
            for(int k=0;k<5;k++)g.torus(h*P(0,0,.028f),.011f*(k+1),.0019f,white,24,5);
        }
        for(float x:{-.175f,.175f})for(float y:{-.111f,.111f})rivet(g,light*P(x,y,.021f),.009f);
        g.block({9.529f,2.279f,side*1.392f},{.054f,2.076f,.046f},soot,.005f);
        for(int i=0;i<8;i++)rivet(g,P(9.565f,1.543f+.223f*i,side*1.386f)*RY(.5f*piF),.0067f);
    }
    return g;
}
inline Geo trim(){
    Geo g;
    for(int w=-1;w<=1;w++)for(float k:{-1.f,1.f}){
        T t=P(4.48f*w+.629f*k,windowY,1.484f);
        for(float s:{-1.f,1.f}){
            g.box(t*P(0,.518f*s,0),{1.184f,.027f,.018f},rim,.003f);
            g.box(t*P(.586f*s,0,-.002f),{.014f,1.049f,.016f},old,.002f);
            for(int j=0;j<4;j++)rivet(g,t*P(.627f*s,-.432f+.277f*j,.003f),.0063f);
            g.box(t*P(.61f*s,0,.004f),{.007f,1.026f,.01f},soot);
        }
        // 框边反光在两层玻璃之间，细斑在远景保持暗。
        for(int i=0;i<5;i++){
            g.box(t*P(.472f+i*.021f,-.422f,-.005f),{.008f,.056f,.003f},i%2?rim:old);
        }
    }
    for(int j=0;j<4;j++){
        float x=(j-1.5f)*4.48f;
        for(float k:{-1.f,1.f}){
            T t=P(x+k*.396f,2.324f,1.546f);
            for(float s:{-1.f,1.f}){
                g.box(t*P(s*.197f,0,.001f),{.016f,.983f,.019f},soot,.004f);
                g.box(t*P(0,.494f*s,.001f),{.404f,.019f,.019f},soot,.003f);
            }
            g.box(t*P(.192f*k,-.501f,.002f),{.164f,.012f,.012f},rim);
        }
        g.block({x,2.989f,1.549f},{.571f,.041f,.009f},ink);
        g.block({x,2.989f,1.556f},{.199f,.021f,.008f},hot);
    }
    return g;
}
inline Geo panes(){
    Geo g;
    Paint material{rgb(0x608b9d),.313f,.224f,0,24};
    for(int w=-1;w<=1;w++)for(float k:{-1.f,1.f}){
        T t=P(4.48f*w+.629f*k,windowY,1.482f);
        skyline::faceplate(g,t,1.143f,.999f,material);
    }
    for(auto& v:g.v)v.m.w=.246f;
    return g;
}
inline Geo optics(){
    using namespace lightclock;
    Geo g;
    // 右窗上的实体光钟。抱箍扣住上下横框，镜座向外悬伸，镜面与光轴在窗棂之前。
    T panel=P(socketX,0,depth);
    g.box(panel*P(0,0,-.119f),{.347f,.82f,.039f},soot,.014f);
    g.box(panel*P(0,0,-.098f),{.314f,.716f,.008f},ink,.003f);
    for(float side:{-1.f,1.f}){
        g.box(panel*P(.162f*side,0,-.095f),{.007f,.706f,.008f},rim,.002f);
        for(int i=-10;i<=10;i++){
            float w=i%5?.012f:.026f;
            g.box(panel*P((.147f-.5f*w)*side,.026f*i,-.091f),{w,.003f,.003f},i%5?rim:white);
        }
        T seat=panel*P(0,side*halfGap,0)*RX(side>0?0:piF);
        // 局部 +Y 指向镜背。反射涂层的内表面恰好位于局部 y=0。
        T axle=seat*RX(-.5f*piF);
        g.disc(axle*P(0,0,.006f),.111f,.012f,causality::mirror,56,.002f);
        g.ring(axle*P(0,0,.009f),.111f,.119f,.011f,causality::frost,56,.002f);
        g.ring(axle*P(0,0,.017f),.109f,.123f,.008f,brass,52,.001f);
        g.disc(axle*P(0,0,.032f),.125f,.025f,soot,56,.005f);
        for(int i=0;i<3;i++)g.ring(axle*P(0,0,.025f+.007f*i),.123f,.129f,.003f,rim,48);
        g.disc(axle*P(0,0,.053f),.088f,.021f,brass,42,.003f);
        g.box(seat*P(0,.075f,-.041f),{.311f,.034f,.226f},old,.009f);
        g.box(seat*P(0,.122f,-.105f),{.391f,.139f,.072f},soot,.012f);
        g.box(seat*P(0,.191f,-.118f),{.431f,.053f,.099f},rim,.009f);
        g.box(seat*P(0,.191f,-.064f),{.403f,.031f,.012f},ink,.003f);
        for(float s:{-1.f,1.f}){
            rivet(g,seat*P(.178f*s,.191f,-.053f),.011f);
            g.box(seat*P(s*.139f,.054f,-.007f),{.022f,.067f,.111f},rim,.004f);
            rivet(g,seat*P(s*.139f,.049f,.05f),.008f);
            g.box(seat*P(s*.103f,.075f,.074f),{.038f,.01f,.007f},cold,.002f);
            g.rod(seat.pt({s*.129f,.08f,.042f}),seat.pt({s*.129f,.166f,-.091f}),.009f,brass,12);
        }
        for(int i=-4;i<=4;i++)g.box(seat*P(.019f*i,.131f,-.068f),{.009f,.044f,.009f},rim,.002f);
    }
    return g;
}
inline Geo platformRail(){
    // 与站台黄线平行的护栏。暖白搪瓷、警示灯与支柱在站台系始终静止。
    Geo g;
    constexpr float cx=lightclock::fixedX-.281f,z=2.916f;
    for(float y:{1.072f,1.724f}){
        g.rod({cx-.84f,y,z},{cx+.84f,y,z},.032f,rim,20);
        g.block({cx,y-.044f,z},{1.679f,.072f,.046f},old,.008f);
    }
    for(float dx:{-.84f,0.f,.84f}){
        float x=cx+dx;
        g.block({x,1.206f,z},{.092f,1.11f,.103f},old,.009f);
        g.block({x,.722f,z},{.164f,.112f,.153f},soot,.011f);
        g.block({x,1.698f,z},{.12f,.166f,.122f},soot,.009f);
        rivet(g,P(x,1.704f,z+.064f),.014f);
        if(dx<0.f){
            g.block({x,1.931f,z},{.128f,.377f,.134f},old,.012f);
            g.block({x,1.949f,z+.065f},{.105f,.269f,.024f},ink,.008f);
            for(int i=-2;i<=2;i++)g.block({x,1.948f+.042f*i,z+.082f},{.063f,.021f,.015f},i?white:hot,.003f);
            g.disc(up(V{x,2.13f,z}),.081f,.044f,brass,22,.007f);
            g.disc(up(V{x,2.176f,z}),.057f,.056f,hot,24,.008f);
            g.disc(up(V{x,2.214f,z}),.064f,.023f,soot,24,.004f);
        }
    }
    for(int k=-7;k<=7;k++)if(k!=0){
        T i=P(cx+k*.108f,1.683f,z+.028f)*RZ(-.369f);
        g.box(i,{.056f,.055f,.005f},k%2?brass:white,.001f);
    }
    return g;
}
inline Geo grips(){
    Geo g;
    for(float side:{-.631f,.631f}){
        g.rod({side-.573f,.318f,-.287f},{side+.573f,.318f,-.287f},.016f,rim,10);
        for(float d:{-.204f,.141f}){
            float x=side+d;
            g.disc(P(x,.318f,-.287f)*RY(.5f*piF),.027f,.034f,soot,15);
            g.block({x,.249f,-.287f},{.019f,.119f,.009f},wood,.002f);
            g.torus(P(x,.151f,-.287f),.046f,.0071f,ceramic,23,7);
            g.block({x,.197f,-.287f},{.025f,.021f,.013f},soot,.003f);
            rivet(g,P(x,.197f,-.277f),.0041f);
        }
        // 窗内顶灯与座背上的织物滚边。
        for(int k=0;k<7;k++){
            float x=side-.51f+k*.169f;
            g.block({x,-.386f,-.191f},{.007f,.219f,.005f},skyline::blue);
        }
        g.block({side,.274f,-.319f},{1.117f,.021f,.009f},white);
        g.block({side,-.269f,-.19f},{1.143f,.011f,.009f},old);
    }
    return g;
}
inline Geo portal(){
    Geo g;
    // 出口门架向镜头一面是黄铜齿，后面则是辐条与绝缘护圈。
    g.ring(T{},4.918f,5.384f,.491f,soot,116,.037f);
    g.ring(P(0,0,-.121f),5.281f,7.464f,.272f,old,116,.049f);
    for(float radius:{5.52f,6.143f,6.898f,7.337f})g.torus(P(0,0,.014f),radius,.046f,rim,116,7);
    for(float r:{4.926f,5.058f,5.288f,5.389f})g.torus(P(0,0,.249f),r,.032f,rim,116,7);
    for(int i=0;i<72;i++){
        T spoke=RZ(tau*i/72);
        bool longTick=i%6==0;
        g.box(spoke*P(0,5.077f,.236f),{longTick?.126f:.051f,longTick?.596f:.319f,.118f},longTick?brass:old,.013f);
        g.box(spoke*P(0,4.924f,.301f),{longTick?.068f:.024f,longTick?.276f:.117f,.025f},longTick?hot:cold);
        g.box(spoke*P(0,5.429f,-.017f),{.098f,.173f,.411f},rim,.004f);
        if(i%3==0){
            rivet(g,spoke*P(0,5.227f,.302f),.034f);
            g.box(spoke*P(0,6.368f,.053f),{.132f,1.974f,.082f},soot,.014f);
            g.box(spoke*P(0,6.221f,.099f),{.058f,1.027f,.051f},rim);
        }
    }
    for(float s:{-1.f,1.f}){
        g.block({s*5.331f,.129f,0},{.234f,10.48f,.512f},old);
        g.line({s*5.331f,-3.731f,0},{s*3.641f,-3.623f,0},.195f,.15f,rim);
        g.line({s*5.331f,3.731f,0},{s*3.641f,3.623f,0},.195f,.15f,rim);
    }
    return g;
}
inline Geo louvre(){
    Geo g;
    g.extrude({{.182f,-.988f},{.221f,.976f},{-.749f,1.031f},{-4.109f,.213f},
               {-5.117f,.043f},{-5.117f,-.067f},{-.461f,-1.064f}},T{},.012f,soot);
    g.rod({-.314f,-.967f,.014f},{-4.89f,-.103f,.014f},.033f,rim,8);
    g.rod({-.318f,-.871f,.026f},{-4.89f,-.012f,.026f},.016f,hot,8);
    g.disc(P(0,0,.017f),.162f,.046f,brass,19,.006f);
    g.disc(P(0,0,.047f),.094f,.032f,ink,16);
    for(int j=0;j<9;j++)g.block({-.519f-.3f*j,.12f,.014f},{.051f,.71f-.052f*j,.022f},old);
    return g;
}
inline Geo gantry(){
    Geo g;
    for(float z:{-3.17f,5.358f}){
        g.block({0,2.898f,z},{.193f,8.734f,.227f},old,.008f);
        for(float s:{-.091f,.091f})g.block({s,2.898f,z},{.037f,8.752f,.29f},rim);
        for(int j=0;j<7;j++)g.block({0,-.41f+j*1.201f,z},{.269f,.098f,.312f},soot);
        for(float y:{.403f,4.933f})g.block({-.137f,y,z},{.024f,.433f,.128f},y>1?cold:hot);
        float d=z>0?-1.f:1.f;
        g.line({0,5.637f,z},{0,6.983f,z+d*1.689f},.116f,.151f,old);
    }
    for(float y:{6.946f,7.34f})g.block({0,y,1.093f},{.266f,.119f,8.849f},old);
    for(int j=0;j<23;j++){
        float z=-3.209f+j*.371f;
        g.line({0,6.955f,z},{0,7.34f,z+.366f},.042f,.051f,rim);
    }
    return g;
}
inline Geo serviceWalk(){
    Geo g;
    // 检修步道和两侧横梁回接桥面，门架在桥墩上方落脚。
    for(float s:{-1.f,1.f}){
        float inner=s<0?-2.243f:2.243f,outer=s<0?-3.17f:5.358f;
        float mid=(inner+outer)*.5f,wide=fabsf(outer-inner);
        g.block({0,-.613f,mid},{4.204f,.147f,wide},skyline::grout);
        g.block({0,-.893f,outer},{4.204f,.708f,.142f},old);
        g.block({0,-1.173f,mid},{.256f,.284f,wide+.42f},soot);
        g.line({0,-1.073f,inner},{0,-.638f,outer},.091f,.085f,rim);
        for(int k=0;k<8;k++)g.block({-.49f*4.2f+.529f*k,-.526f,mid},{.032f,.021f,wide},rim);
        for(float y:{.117f,.543f})g.rod({-2.103f,y,outer},{2.103f,y,outer},.034f,rim,9);
        for(float x:{-1.067f,1.067f})g.block({x,.003f,outer},{.042f,1.126f,.05f},old);
    }
    return g;
}
inline Geo strips(){
    Geo g;
    for(float z:{-3.027f,5.21f})for(int i=0;i<5;i++){
        g.block({-.12f,.11f+1.194f*i,z},{.063f,.982f,.078f},lit(W,2.55f),.013f);
    }
    g.block({-.124f,6.86f,1.084f},{.071f,.043f,8.556f},lit(W,2.05f));
    return g;
}
inline Geo crossingRing(){
    Geo g;
    g.ring(T{},.957f,1,.017f,lit(W,2.91f),88,.002f);
    return g;
}
} // namespace kit
inline void build(Cast& c){
    if(!c.names.contains("city9_ground"))art::cityBuild(c);
    if(!c.names.contains("cs20_carriage"))causality::build(c);
    c.make("rp37_clock",kit::stationClock());c.make("rp37_roof",kit::canopy());
    c.make("rp37_barrier",kit::platformRail());
    for(int i=0;i<3;i++)c.make("rp37_hand"+std::to_string(i),kit::hand(i));
    c.make("rp37_bezel",kit::bezel());c.make("rp37_trim",kit::trim());
    c.make("~rp37_glass",kit::panes());c.make("rp37_optics",kit::optics());
    c.make("rp37_gate",kit::portal());c.make("rp37_shutter",kit::louvre());
    c.make("rp37_gantry",kit::gantry());c.make("rp37_stripe",kit::strips());
    c.make("rp37_walk",kit::serviceWalk());c.make("rp37_grips",kit::grips());
    Geo glass;glass.block(O,{1,1,.003f},Paint{W,.491f,.052f,.148f});
    c.make("rp37_view",std::move(glass));
    c.make("rp37_wake",kit::crossingRing());
    Geo surface;surface.disc(T{},1,.01f,lit(W,2.087f),104);
    c.make("rp37_sun",std::move(surface));
}
inline void station(Cast& c,float t,float music){
    T road=skyline::viaduct(),dial=road*P(dialPos)*RY(piF*.5f);
    c.show("rp37_clock",dial,W,.892f+.268f*music);
    c.show("rp37_roof",road);
    c.show("rp37_barrier",road);
    float second=t-147.285f;
    float tick=floorf(second)+sm(.0f,.087f,frac(second));
    float recoil=sinf(58.f*second)*expf(-14.f*std::max(0.f,second))*sm(0,.021f,second);
    c.show("rp37_hand0",dial*P(0,0,.057f)*RZ(1.019f));
    c.show("rp37_hand1",dial*P(0,0,.071f)*RZ(.117f-.117f*sm(147.251f,147.363f,t)));
    c.show("rp37_hand2",dial*P(0,0,.088f)*RZ(-.104719f*tick-.019f*recoil));
    T coach=train(t);
    c.show("rp37_bezel",coach);
    for(int i=0;i<5;i++){
        T carriage=coach*P(-skyline::spacing*i,0,0);
        c.show("rp37_trim",carriage);c.show("~rp37_glass",carriage);
    }
    float glare=hit(t,148.598f,.298f);
    for(float s:{-1.f,1.f}){
        V lamp={nose+.111f,1.087f,s*1.043f};
        for(float dx:{-.084f,.084f})c.show("cs20_head",coach*P(lamp+Z*dx)*S(.016f,.044f,.044f),rgb(0xffdeac),5.4f+7.41f*glare);
    }
}
// 同一个发光点，过去的顶点按拍摄当时的参照系保留，折点从不随现时镜座漂走。
inline V rayPosition(float phase){
    return {lightclock::socketX,lightclock::gap*(.5f-fabsf(2.f*frac(.5f*phase)-1.f)),lightclock::depth};
}
inline void pulseLine(Cast& c,T root,V a,V b,float r,V color,float emission){
    causality::segment(c,"cs20_tail",root,a,b,r,color,emission);
}
inline void clockReflections(Cast& c,float t,float music){
    using namespace lightclock;
    T root=bay(t);
    c.show("rp37_optics",root);
    c.show("rp37_grips",root);
    // 对街楼宇在每扇窗内独立滑过，底色在车厢内柱之后，穿过窗柱时精确裁断。
    for(int k=0;k<8;k++){
        float x=frac((k-.144f*(carriageX(t)-startX))*.125f)*4.482f-2.241f;
        for(float side:{-.63f,.63f}){
            float lo=std::max(x-.263f,side-.583f),hi=std::min(x+.263f,side+.583f);
            if(hi<lo+.004f)continue;
            float top=.061f+.186f*rnd(k+371);
            float h=.373f+top;
            c.show("rp37_view",root*P((lo+hi)*.5f,-.373f+.5f*h,-.381f)*S(hi-lo,h,1),
                   rgb(k%2?0x405c74:0x4f707a),.751f);
            for(int j=0;j<3;j++){
                float y=top-.057f-.113f*j;
                float rlo=std::max(x-.187f,lo),rhi=std::min(x+.187f,hi);
                if(rhi>rlo)c.show("rp37_view",root*P((rlo+rhi)*.5f,y,-.377f)*S(rhi-rlo,.039f,1),
                                rnd(k*5+j+75)>.633f?rgb(0xe2ae75):rgb(0x2e4859),.593f);
            }
        }
    }
    if(t<edge||t>meet+.54f)return;
    const bool stationary=t>=lock;
    const float q=phase(t),fade=1.f-sm(meet,meet+.54f,t);
    const V color=dusk();
    // 车内只留短尾，到下镜时收尽。站台机位从这次反射开始记录实际经过的位置。
    const float first=stationary?2.f:std::max(0.f,q-.72f*(1.f-sm(1.56f,2.f,q)));
    auto point=[&](float a){
        V v=rayPosition(a);
        if(stationary)v.x+=startX+a*step-front(t);
        return v;
    };
    for(int j=0;j<5;j++){
        float a=std::max(first,float(j)),b=std::min(float(j+1),q);
        if(a>=b)continue;
        // 先截在镜面，再画本程的长曝光和紧贴光子的短尾。绝不在拐角抄近道。
        pulseLine(c,root,point(a),point(b),.0058f,color,fade*(.87f+.19f*music));
        for(int k=0;k<16;k++){
            float hi=q-.022f*k,lo=std::max(a,hi-.022f);
            hi=std::min(hi,b);
            if(hi<=lo)continue;
            float part=1-k/16.f;
            pulseLine(c,root,point(lo),point(hi),.006f+.008f*part,color,fade*(.92f+part*2.81f));
        }
    }
    V p=rayPosition(q);
    float contact=expf(-sq((q-roundf(q))/.092f))*fade;
    if(t<meet)c.show("cs20_head",root*P(p)*S(.025f+.008f*contact),mix(color,W,.38f),6.82f+music*1.88f);
    if(contact>.001f){
        V h=rayPosition(roundf(q));
        h.y-=copysignf(.001f,h.y);
        c.show("cs20_flash",root*P(h)*S(.104f,1.f,.098f),color,contact*5.6f);
        // 镜边的感应灯装在夹头上，随镜座前进。
        c.show("cs20_head",root*P(h+Z*.116f)*S(.054f,.004f,.005f),color,contact*3.23f);
    }
    float age=t-meet;
    if(age>0&&age<.488f)c.show("rp37_wake",root*P(p+Z*.052f)*S(.016f+1.28f*age),
                               color,(1-sm(.02f,.488f,age))*1.39f);
}
inline void gate(Cast& c,float t,float music){
    T road=skyline::viaduct(),aperture=road*P(exitPos)*RY(-.5f*piF);
    float open=inout((t-154.617f)/1.394f);
    float light=sm(153.944f,156.774f,t);
    for(int i=0;i<9;i++){
        float x=74.71f+4.202f*i;
        T h=road*P(x,0,0);
        c.show("rp37_gantry",h);
        c.show("rp37_walk",h);
        float on=.087f+sm(154.392f+.101f*i,154.879f+.117f*i,t);
        float flare=hit(front(t),x,2.11f);
        c.show("rp37_stripe",h,mix(dusk(),rgb(0xffdaa1),.124f+.866f*light),on*(.9f+2.037f*flare+.18f*music));
    }
    c.show("rp37_gate",aperture,W,.64f+light*.91f);
    for(int j=0;j<18;j++){
        T pin=aperture*RZ(j*tau/18.f)*P(5.11f,0,-.363f-.019f*j);
        c.show("rp37_shutter",pin*RZ(1.424f*open),W,.78f+.62f*open);
    }
    c.show("rp37_sun",aperture*P(.05f,.671f,-11.268f)*S(2.811f),rgb(0xffa55b),.73f+1.79f*light*light);
    for(float sign:{-1.f,1.f}){
        float z=sign<0?-3.17f:5.358f;
        for(float y:{1.19f,4.748f}){
            pulseLine(c,road,V{74.638f,y,z},V{108.44f,y,z},.014f,sign<0?dawn():dusk(),.19f+.53f*light);
        }
    }
}
struct Key{float t;V eye,aim;float fov,bank,iris;};
// 位置随列车坐标变化；+Z 是无桁架的摄影机一侧。瞄点始终沿同一条车窗上沿交棒。
constexpr Key marks[]={
 {146.358f,{32.151f,2.423f,2.143f},{26.812f,2.627f,2.773f},34.4f,4.41f,.0067f},
 {146.945f,{24.077f,2.383f,2.169f},{18.648f,2.511f,2.674f},36.3f,2.8f,.008f},
 {147.285f,{18.768f,2.177f,2.204f},{12.426f,2.247f,1.99f},40.1f,1.13f,.004f},
 {147.97f,{9.342f,1.641f,2.09f},{-.145f,1.834f,.347f},37.6f,-2.74f,.002f},
 {148.475f,{3.492f,1.423f,2.074f},{-.39f,1.846f,.291f},46.3f,-5.64f,.003f},
 {148.795f,{.274f,1.694f,3.016f},{-1.122f,1.873f,.983f},63.7f,-7.92f,.002f},
 {149.18f,{-5.033f,2.12f,3.671f},{-5.737f,2.21f,1.299f},56.41f,-5.67f,.002f},
 {149.589f,{-11.83f,2.366f,3.457f},{-12.034f,2.381f,1.591f},44.8f,-2.1f,.003f},
 {149.784f,{-13.473f,2.386f,3.112f},{-13.473f,2.365f,1.624f},39.4f,0,.002f},
 {150.322f,{-13.473f,2.416f,3.034f},{-13.473f,2.365f,1.624f},40.6f,0,.002f},
 {150.865f,{-13.473f,2.465f,4.702f},{-13.473f,2.273f,1.624f},42.4f,0,.002f},
 {152.885f,{-14.1255f,2.465f,4.702f},{-14.1255f,2.273f,1.624f},42.4f,0,.002f},
 {153.23f,{-13.616f,2.443f,3.841f},{-12.691f,2.566f,1.697f},42.5f,-3.227f,.003f},
 {153.74f,{-13.619f,2.272f,3.385f},{-10.437f,2.563f,1.483f},52.3f,-7.16f,.002f},
 {154.425f,{-9.816f,2.83f,4.194f},{-1.775f,2.488f,1.212f},47.87f,-5.714f,.002f},
 {155.08f,{-6.285f,2.679f,4.208f},{7.149f,2.561f,.478f},42.3f,-1.273f,.001f},
 {155.77f,{-3.161f,2.381f,3.821f},{12.683f,2.277f,1.024f},46.31f,3.741f,.001f},
 {156.275f,{-.19f,1.819f,3.328f},{12.164f,2.341f,1.376f},44.27f,2.06f,.002f},
 {156.86f,{2.138f,2.309f,1.93f},{6.211f,2.378f,1.219f},43.f,0,.003f}
};
inline Key view(float t){
    int k=0,n=std::size(marks);
    while(k<n-2&&marks[k+1].t<t)++k;
    Key l=marks[std::max(0,k-1)],a=marks[k],b=marks[k+1],r=marks[std::min(n-1,k+2)];
    float h=b.t-a.t,u=ramp(a.t,b.t,t);
    auto curve=[&](auto first,auto here,auto next,auto last){
        auto v=(next-first)*(h/(b.t-l.t)),w=(last-here)*(h/(r.t-a.t));
        return mix(here,next,sm(u))+u*(1-u)*(v*(1-u)-w*u);
    };
    Key kf={t,curve(l.eye,a.eye,b.eye,r.eye),curve(l.aim,a.aim,b.aim,r.aim),curve(l.fov,a.fov,b.fov,r.fov),
            curve(l.bank,a.bank,b.bank,r.bank),curve(l.iris,a.iris,b.iris,r.iris)};
    if(t>149.562f&&t<153.23f){
        using namespace lightclock;
        // 先与镜座并行。拉远露出护栏，第二次落到下镜时，机身和瞄点同时相对站台静止。
        float pull=sm(edge+cabinLap,lock,t);
        float glide=t<=meet?front(t):startX+5.f*step+(t-meet)*step/platformLap;
        float x=mix(along,fixedX-glide,pull);
        float u=sm(149.562f,edge,t)*(1-sm(meet,153.23f,t));
        kf.eye=mix(kf.eye,V{x,mix(2.408f,2.465f,pull),mix(3.104f,4.702f,pull)},u);
        kf.aim=mix(kf.aim,V{x,mix(windowY,2.273f,pull),paneZ+depth},u);
        kf.fov=mix(kf.fov,mix(39.4f,42.4f,pull),u);
        kf.bank*=1.f-u;
    }
    return kf;
}
inline V flash(float t,bool arriving){
    using namespace lightclock;
    if(arriving){
        // 进光沿顶灯到侧窗，绕过上镜和支臂，从侧边送到下镜。
        float pickup=-nose-skyline::spacing+.526f;
        float fromLine=sm(147.274f,148.413f,t);
        float down=sm(148.211f,148.812f,t);
        float fly=sm(148.739f,edge,t);
        float x=mix(pickup-21.f,pickup,sm(146.442f,147.131f,t))+(fabsf(pickup)-.311f)*fromLine;
        x=mix(x,along,fly);
        float y=5.482f-1.463f*sm(147.136f,147.297f,t)-.732f*down;
        y=mix(y,windowY-halfGap,sm(149.283f,edge,t));
        float z=1.147f*sm(147.18f,147.684f,t)+.401f*down+.109f*sinf(fly*piF);
        return {x,y,mix(z,paneZ+depth,sm(149.541f,edge,t))};
    }
    float go=ramp(meet,155.77f,t),arc=sm(meet,154.96f,t);
    float x=along+2.621f*go+27.76f*go*go;
    float z=paneZ+depth+1.636f*arc-.539f*sinf(4.1f*piF*arc)*arc;
    float opening=.27f+.695f*sm(153.402f,154.033f,t);
    float y=windowY+halfGap-opening*sinf(piF*arc*2)+.164f*sinf(3.91f*piF*go)*arc;
    V target=exitPos-V{front(t),0,0};
    return mix(V{x,y,z},target,sm(155.26f,155.946f,t));
}
inline void signal(Cast& c,float t,float power){
    bool early=t<edge;
    if(t<146.44f||(!early&&t<meet)||t>156.051f)return;
    T base=skyline::viaduct()*P(front(t),0,0);
    V color=mix(dusk(),dawn(),sm(154.394f,155.925f,t));
    V p=flash(t,early);
    float dt=early?.0113f:.0194f;
    float low=early?146.44f:meet;
    float scale=early?sm(146.44f,146.692f,t):1-sm(155.77f,156.05f,t);
    float size=early?.049f-.016f*sm(149.441f,edge,t):.033f+.08f*sm(153.312f,154.557f,t);
    c.show("cs20_head",base*P(p)*S(size),mix(color,W,.38f),(4.7f+power)*scale);
    float strand=early?1-sm(149.544f,edge,t):1.f;
    for(int j=1;j<=36&&strand>.001f;j++){
        float q=t-dt*j*strand;if(q<low)break;
        float fraction=1.f-j/37.f;
        V prev=flash(q,early);
        float r=early?.019f:.009f+.033f*sm(153.36f,154.39f,t);
        pulseLine(c,base,prev,p,r*fraction,color,(1.6f+power)*fraction*scale);
        p=prev;
    }
}
inline void play(Cast& c,Stage& s,float t,Music m){
    float u=sm(meet,156.26f,t),power=.29f*m.attack+.52f*m.kick+.19f*m.lead;
    float sync=hit(t,meet,.079f),glare=hit(t,148.623f,.211f),out=sm(156.258f,156.835f,t);
    s=art::winter(.226f+.529f*u,.317f*(1-u));s.other.y=1;s.other.z=0;
    s.key=mix(rgb(0xffcc8e),rgb(0xffe5b9),u);
    s.sky=mix(rgb(0x17395c),rgb(0x7596a5),u);s.fog=mix(rgb(0x40576c),rgb(0xbc9b86),u);
    s.horizon=mix(rgb(0x88bac7),rgb(0xffdda6),u);
    T road=skyline::viaduct(),head=road*P(front(t),0,0);
    Key k=view(t);V eye=head.pt(k.eye),look=head.pt(k.aim);
    s.cam(eye,look,k.fov,k.bank,k.iris);
    if(t<147.77f)s.focus=mix(dot(road.pt(dialPos)-eye,unit(look-eye)),len(look-eye),sm(146.641f,147.728f,t));
    s.sun=unit(road.v(V{.814f,.247f,-.427f}));s.span=std::clamp(len(eye-look)*1.2f+3.11f,3.92f,29.f);
    s.aimShadow=look;s.halo=.526f+.19f*u;s.shafts=.178f+.28f*u;s.keyPower=2.451f;
    s.env=.614f;s.depth=.031f-.011f*u;s.exposed=.891f+.08f*power+.396f*out;
    s.impact=.048f*glare+.161f*sync+.311f*out;
    s.grain=.761f;s.fringe=.00069f;s.vignette=.412f*(1-out);s.bloom=(.151f+.044f*(glare+sync)+.056f*u)*(1-.79f*out);
    s.streak=.058f+.107f*glare+.091f*sync+.032f*u;
    s.brilliance=1.169f-.121f*out;s.contrast=1.063f+.133f*out;s.echo=.044f*glare+.041f*hit(t,155.77f,.181f);
    s.point(0,head.pt(V{.262f,1.087f,.951f}),rgb(0xffdca6)*(5.62f+3.71f*glare),2.56f);
    float q=lightclock::phase(t),on=sm(edge-.171f,edge,t)*(1-sm(meet,meet+.36f,t));
    float glint=on*expf(-sq((q-roundf(q))/.092f));
    s.point(1,bay(t).pt(rayPosition(q)+Z*.088f),dusk()*(.11f+.39f*on+1.53f*glint+1.72f*sync),.353f);
    s.point(2,road.pt(exitPos-X*4),rgb(0xffce87)*(4.41f+13.1f*u),9.81f);
    auto& coaches=c.all.at(c.names.at("sk09_coach")).inst;
    size_t start=coaches.size();
    art::city(c,{},clockTime(t),.79f);
    for(size_t i=start;i<coaches.size();i++)coaches[i].tint.w*=.534f;
    station(c,t,power);gate(c,t,power);clockReflections(c,t,power);signal(c,t,power);
}
} // namespace railpass
