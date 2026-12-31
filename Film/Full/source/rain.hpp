#pragma once
#include "../../source/look.hpp"

// 26–27　楼梯向 +Z 上行，雨街位于 −Z，单位为米。
namespace rain {
constexpr float cut=33.51f, drip=35.805f, lintel=-1.26f;
constexpr V socket={-.3961f,.04175f,.154f};
constexpr float lean=.181f;
const Paint lacquer{rgb(0x1f3440),.32f,.44f,0,Alloy}, ash{rgb(0x605249),.51f,.09f,0,Rock};
const Paint aluminium{rgb(0x838884),.37f,.79f,0,Alloy}, seal{rgb(0x1d1e23),.68f,.02f};
const Paint enamel{rgb(0x4f746e),.36f,.08f,0,Porcelain}, plaster{rgb(0xc4b8a4),.76f,.05f,0,Rock};
const Paint amber{rgb(0xff9c46),.29f,.32f,1.8f}, tube=lit(rgb(0xffdea9),2.5f);
const Paint silk{rgb(0xb32920),.45f,.12f,.08f,Fabric};
const Paint pane{rgb(0xbdd3cd),.21f,.07f,0,31}, rainwater{rgb(0x839aa8),.14f,.05f,0,30};
const Paint droplet{rgb(0xb6e1ed),.09f,.31f,0,31};
inline T up(V p){return P(p)*RX(-piF*.5f);}
inline float hinge(float t){
    // 试一下门，停住；决定离开时才真正推开。液压闭门器带一点过冲。
    float x=std::max(0.f,t-33.50f);
    return deg*(3.8f*sm(29.79f,30.30f,t)+13.2f*sm(30.78f,31.38f,t)
              +72.f*inout((t-32.68f)/.82f)+2.8f*expf(-x*6)*sinf(x*14)-39*sm(37.38f,39.42f,t));
}
inline T leaf(float t){return P(.523f,0,-.032f)*RY(-hinge(t))*P(-.523f,0,.032f);}
inline T forecast(){return P(-1.037f,1.243f,.116f)*S(.722f);}
inline T pushPlate(){return P(-.451f,1.171f,.036f);}
inline T label(float){return forecast()*P(0,0,.004f);}
inline float recoil(float t){
    float a=std::max(0.f,t-31.61f);
    // 伞缘先离开墙，回摆到墙的接触面便停止。
    return -.064f*sm(30.99f,31.38f,t)*(1-sm(31.61f,31.772f,t))
          -.022f*expf(-4.6f*a)*fabsf(sinf(a*21.3f));
}
inline T umbrella(float t){
    float d=recoil(t);
    return P(socket)*RZ(lean+d)*RX(.043f+d*.63f)*RY(-.182f+2.3f*d);
}
inline V stepPos(int i){
    float f=float(i);return V{.049f+.034f*f+(i%2?.083f:-.083f),0,.376f-.529f*f};
}
inline T foot(int i){return P(stepPos(i))*RY(-.124f+(i%2?-.084f:.09f))*S(i%2?1.f:-1.f,1,1);}

namespace form {
inline void screw(Geo& g,T frame,float size,int phase=0){
    T t=frame*RZ(4.33f*rnd(phase+223))*S(size);
    g.disc(t,1,.39f,aluminium,16,.105f);
    for(int i=0;i<2;i++)g.box(t*RZ(i*1.571f)*P(0,0,.203f),{1.28f,.258f,.052f},seal);
}
inline void pivots(Geo& g,bool moving){
    for(float y:{.192f,.985f,1.882f}){
        T axis=P(.523f,y,-.032f);
        // 轴销固定在右门框上。两片合页交错包住同一根轴。
        float side=moving?-1.f:1.f;
        if(!moving){
            g.disc(axis*RX(-piF*.5f),.0052f,.138f,brass,20);
            for(float end:{-1.f,1.f}){
                g.disc(axis*P(0,.067f*end,0)*RX(-piF*.5f),.0109f,.0056f,brass,20,.0011f);
                g.ball(axis*P(0,.069f*end,0)*S(.0084f,.0034f,.0084f),aluminium,16,6);
            }
        }
        for(int i=0;i<5;i++){
            if(bool(i%2)!=moving)continue;
            T h=axis*P(0,.0256f*(i-2),0);
            g.ring(h*RX(-piF*.5f),.0053f,.0107f,.0244f,iron,24,.00065f);
            g.box(h*P(side*.0139f,0,.0072f),{.023f,.024f,.0058f},iron,.0006f);
            if(i!=4)g.ring(h*P(0,.0128f,0)*RX(-piF*.5f),.0052f,.0106f,.0011f,pale,21);
        }
        T plate=axis*P(side*.0334f,0,.0321f);
        g.box(plate,{.032f,.125f,.062f},iron,.0021f);
        for(int j=-1;j<=1;j++)screw(g,plate*P(.0032f*side,.043f*j,.0316f),.0044f,j);
    }
}
inline Geo umbrellaBody(bool packed=true){
    Geo g;
    Paint navy{rgb(0x182f49),.36f,.123f,0,Fabric}, piping{rgb(0x8ba5ac),.31f,.42f};
    Paint bamboo{rgb(packed?0x77402a:0x9c602f),.235f,.22f,0,Rock}, knot{rgb(0x170e0e),.25f,.18f};
    g.disc(up(V{0,.395f,0}),.0067f,.774f,aluminium,22);
    const float seat=packed?.112f:.071f;
    g.lathe(up(O),{{.004f,0},{.006f,.003f},{.007f,seat-.030f},{.018f,seat},{.019f,seat+.012f}},lacquer,16);
    if(packed){
    for(int i=0;i<10;i++){
        float q=tau*i/10;
        auto cloth=[&](float u,float v){
            float a=q+.628319f*u-.93f*v+.062f*sinf(19*v+i);
            float r=.019f+.018f*sm(.0f,.33f,v)+.013f*sm(.78f,.992f,v)-.008f*expf(-sq((v-.708f)*18.f));
            float b=sm(.02f,.18f,v)*(.95f-.78f*expf(-sq((v-.71f)*16.f)));
            r+=b*(.0073f*sinf(tau*u+.4f)+.002f*sinf(tau*u*2)+.002f*cosf(v*18+q));
            return spin(a)*r+Y*(.099f+.578f*v+v*v*(.018f*sinf(piF*u)+.013f*sinf(q*.83f+1.6f)));
        };
        g.patch(cloth,10,29,navy.shade(.71f+.62f*rnd(i+35)));
        for(float k:{.965f,.984f})g.curve([&](float u){return cloth(u,k);},.00084f,piping,11,4);
        g.curve([&](float v){return cloth(.21f,v);},.00081f,lacquer,23,4);
        V tip=cloth(.03f,1);
        g.rod(tip-Y*.015f,tip+Y*.014f,.00165f,aluminium);
        g.bead(tip+Y*.014f,.0024f,pale);
    }
    g.disc(up(Y*.501f),.0348f,.033f,lacquer,42,.002f);
    g.disc(P(0,.501f,.035f),.0061f,.003f,pale,18,.001f);
    }
    g.disc(up(Y*.703f),.012f,.028f,iron,24,.001f);
    g.block({0,.738f,.0069f},{.007f,.026f,.004f},aluminium,.002f);
    // 寒竹弯柄，竹节间隔不齐；最上沿加上柄身半径后距伞尖约 93 cm。
    auto hook=[packed](float u){
        float a=u*piF*1.077f;
        return V{.066f*(1-cosf(a)),(.857f+(packed?.068f:.0588f)*sinf(a)),-.001f*sinf(a)};
    };
    g.disc(up(Y*.803f),.0135f,.109f,bamboo,30);
    g.curve(hook,.0135f,bamboo,68,28,1.11f);
    g.ball(P(hook(1))*S(.0149f),bamboo,24,14);
    for(float y:{.755f,.761f,.781f})g.disc(up(Y*y),.0143f,.0028f,pale,36,.0006f);
    g.disc(up(Y*.771f),.0141f,.014f,knot,36);
    for(float u:{.942f,.971f})g.disc(P(hook(u))*face(hook(u+.01f)-hook(u)),.0154f,.0024f,gold,32,.00045f);
    for(int j=0;j<54;j++){
        float phase=tau*j/54;
        float s=.85f*rnd(j*3+31),span=.054f+.146f*rnd(j*3+32);
        g.curve([=](float v){
            float u=std::min(.9999f,s+v*span);
            V f=hook(u+.001f)-hook(u-.001f);
            float a=phase+.149f*sinf(u*22+phase);
            return hook(u)+(.0135f+.00149f*u)*(Z*cosf(a)+unit(cross(f,Z))*sinf(a));
        },.00021f,j%4?bamboo.shade(1.48f):knot,21,4,.12f);
    }
    if(!packed){
        for(float u:{.078f,.312f,.545f,.804f}){
            T node=P(hook(u))*face(hook(u+.001f)-hook(u-.001f));
            float radius=.0135f+.00149f*u;
            g.torus(node,radius,.00112f,bamboo.shade(.53f),34,8);
            g.torus(node*P(0,0,.0018f),radius,.00123f,bamboo.shade(1.31f),34,8);
            g.ball(node*P(.001f,-radius+.0006f,-.0042f)*S(.0026f,.0021f,.0035f),bamboo.shade(.67f),12,9);
        }
        for(float h:{.7665f,.770f})g.disc(up(Y*h),.0175f,.0027f,brass,36,.0005f);
    }
    for(int i=0;i<31;i++){
        float k=.794f+i*.00048f;
        g.torus(up(Y*k),.01368f,.000241f,i%5?brass:pale,31,4);
    }
    for(float h:{.789f,.812f})g.disc(up(Y*h),.0144f,.0028f,gold,36,.0006f);
    T end=P(hook(1))*face(hook(1)-hook(.99f));
    g.disc(end*P(0,0,.0131f),.0082f,.0035f,brass,32,.0005f);
    g.ring(end*P(0,0,.0149f),.0046f,.0067f,.0007f,pale,32,.0002f);
    screw(g,end*P(0,0,.0152f),.0026f);
    g.torus(P(0,.794f,0)*RX(-piF*.5f),.014f,.00186f,silk,31,6);
    g.bead({.006f,.794f,.014f},.00475f,silk);
    return g;
}
inline Geo strap(){
    Geo g;
    // 细红绳与伞骨分开悬挂，放手后滞后摆动。
    g.curve([](float u){
        return V{.023f*sinf(u*tau),-.146f*sinf(u*piF),.027f*sinf(u*piF)};
    },.00253f,silk,48,7);
    for(float y:{-.084f,-.092f})g.disc(up(V{.022f,y,-.19f*y}),.0037f,.006f,pale,12);
    return g;
}
inline Geo stand(){
    Geo g;
    g.lathe(up(O),{{0,0},{.124f,0},{.127f,.012f},{.13f,.092f},{.135f,.099f},{.135f,.121f},{.121f,.121f},{.114f,.045f},{0,.044f}},enamel,48);
    for(float y:{.021f,.118f,.302f,.418f}){
        float r=.13f+y*.078f;
        g.ring(up(Y*y),r-.006f,r,.013f,y>.40f?brass:lacquer,48,.0019f);
    }
    g.torus(up(Y*.426f),.159f,.004f,pale,44,6);
    for(int k=0;k<24;k++){
        float a=tau*k/24;
        V a0=spin(a)*.13f+.116f*Y,a1=spin(a)*.159f+.421f*Y;
        g.rod(a0,a1,.00365f,lacquer);
        if(k%3==0)g.rod(a0,spin(a+.785f)*.159f+.421f*Y,.0022f,brass);
        g.bead(a1,.0044f,gold,8,5);
    }
    return g;
}
inline Geo board(){
    Geo g;
    Paint faceInk{rgb(0x102126),.45f,.17f,.044f};
    g.block({0,0,-.027f},{1.112f,.29f,.045f},ash,.009f);
    g.block({0,0,-.015f},{1.058f,.241f,.029f},faceInk,.005f);
    for(float y:{-.132f,.132f}){
        g.block({0,y,-.001f},{1.108f,.014f,.016f},lacquer,.002f);
        g.block({0,y*.882f,-.002f},{1.042f,.0036f,.0045f},brass);
        for(float x:{-.54f,.54f}){
            g.ring(P(x,y*.713f,.001f),.006f,.0108f,.004f,iron,20,.0006f);
            screw(g,P(x,y*.713f,.0034f),.0073f,x>0?2:7);
        }
        for(float side:{-.524f,.524f})g.block({side,0,-.002f},{.007f,.221f,.007f},seal,.001f);
        g.block({0,y*.84f,-.001f},{1.036f,.003f,.005f},seal);
    }
    {
        // 左侧天气图记，小雨与温度管。读数旁保留完整的歌词像素区。
        g.block({-.671f,0,-.029f},{.239f,.289f,.045f},ash,.007f);
        g.block({-.671f,0,-.014f},{.206f,.251f,.027f},faceInk,.005f);
        Paint phosphor=lit(rgb(0x91eaf3),1.85f);
        for(float x:{-.72f,-.686f,-.649f,-.617f}){
            float r=fabsf(x+.67f)<.024f?.036f:.028f;
            g.disc(P(x,.044f+.35f*r,.001f),r,.004f,phosphor,16);
            g.rod({x,.007f,.004f},{x-.013f,-.044f,.004f},.0041f,phosphor);
        }
        for(int i=0;i<12;i++)g.block({-.736f+.012f*i,-.082f,0},{.006f,.013f,.003f},i<5?amber:aluminium);
        for(int i=0;i<8;i++)g.block({.541f,-.07f+.014f*i,-.0045f},{.013f,.006f,.008f},seal);
        g.bead({.541f,.06f,.0006f},.0056f,amber);
        g.block({-.102f,0,-.098f},{1.319f,.282f,.111f},lacquer,.012f);
        g.curve([](float u){return V{-.7f+.029f*sinf(u*4.3f),-.133f-.462f*u,-.078f-.028f*u};},.0066f,seal,24,8);
        g.block({-.722f,-.596f,-.105f},{.096f,.067f,.056f},iron,.009f);
        for(float x:{-.753f,-.691f})screw(g,P(x,-.596f,-.076f),.006f,2);
    }
    return g;
}
inline Geo push(){
    Geo g;
    g.block({0,0,-.004f},{.064f,.082f,.009f},brass,.002f);
    g.block({0,0,.001f},{.059f,.076f,.002f},Paint(rgb(0x593817),.49f,.36f),.0007f);
    for(float y:{-.032f,.032f})screw(g,P(0,y,.0027f),.0028f,y<0?3:1);
    // 压印的「押」。铜片与把手同轴，短折笔按实际毫米刻进牌面。
    Paint ivory{rgb(0xffe5a9),.357f,.26f,.24f};
    auto stroke=[&](float x,float y,float x2,float y2){
        V a={.001f*x,.001f*y,.0024f},b={.001f*x2,.001f*y2,.0024f};
        g.box(P((a+b)*.5f)*RZ(atan2f(y2-y,x2-x)),{len(b-a)+.002f,.0037f,.00073f},ivory);
    };
    stroke(-23,11,-9,11);stroke(-16,21,-16,-19);stroke(-16,-19,-21,-18);
    stroke(-23,-5,-9,1);
    for(float x:{-5.f,8.f,21.f})stroke(x,18,x,x==8.f?-21.f:-8.f);
    for(float y:{18.f,6.f,-6.f})stroke(-5,y,21,y);
    return g;
}
inline Geo hall(){
    Geo g;
    pivots(g,false);
    // 灰泥，旧绿墙裙，老楼换过一次的金属踢脚。
    for(float sign:{-1.f,1.f}){
        g.block({1.795f*sign,1.35f,-.105f},{2.5f,2.7f,.19f},plaster);
        g.block({1.795f*sign,.463f,.002f},{2.5f,.926f,.033f},enamel);
        for(float h:{.064f,.914f,.95f,2.116f})
            g.block({1.795f*sign,h,.021f},{2.5f,h<.4f?.113f:.025f,.048f},h<.4f?lacquer:ash,.004f);
        for(int j=0;j<24;j++)g.block({sign*(.566f+j*.105f),.482f,.019f},{.005f,.822f,.004f},enamel.shade(.51f));
        for(float x:{.519f,.546f,.559f}){
            if(sign>0&&x<.535f)continue;
            g.block({x*sign,1.047f,0},{.026f,2.09f,.086f},x==.546f?ash:lacquer,.004f);
            g.block({x*sign,1.04f,.044f},{.006f,2.08f,.003f},aluminium);
        }
        for(int j=0;j<6;j++)g.disc(P(.541f*sign,.21f+.334f*j,.044f),.0055f,.004f,steel,12);
    }
    g.block({0,2.315f,-.084f},{1.11f,.499f,.146f},plaster);
    g.block({0,2.074f,0},{1.08f,.062f,.106f},iron,.007f);
    g.block({0,.006f,.02f},{1.062f,.017f,.133f},aluminium,.004f);
    for(int k=0;k<6;k++)g.block({0,.015f,-.028f+.019f*k},{1.041f,.003f,.007f},iron);
    g.block({0,2.522f,1.637f},{5.95f,.17f,3.28f},plaster);
    for(int k=0;k<5;k++)g.block({0,2.412f,.365f+.65f*k},{6,.063f,.089f},ash);
    // 屋檐和镀锌排水槽。
    g.block({0,2.39f,-.732f},{4.24f,.083f,1.136f},lacquer,.009f);
    for(int k=0;k<14;k++)g.block({0,2.344f,-.195f-.082f*k},{4.214f,.013f,.068f},ash);
    g.rod({-2.14f,2.338f,lintel},{2.14f,2.338f,lintel},.056f,iron,24);
    g.rod({-1.498f,0,-1.236f},{-1.498f,2.349f,-1.236f},.055f,iron,16);
    for(float h:{.22f,1.114f,1.847f})g.disc(up(V{-1.498f,h,-1.236f}),.064f,.024f,aluminium,16);
    // 门边的暗装电表、开关和走线。
    for(float x:{-.637f,-.671f,-1.705f}){
        g.rod({x,.942f,.037f},{x,2.422f,.037f},.009f,aluminium,10);
        for(float y:{1.03f,1.476f,1.938f}){
            g.block({x,y,.035f},{.037f,.013f,.029f},iron,.002f);
            for(float side:{-1.f,1.f})screw(g,P(x+side*.013f,y,.051f),.0033f);
        }
    }
    g.block({-.662f,1.033f,.058f},{.129f,.141f,.04f},plaster,.005f);
    g.block({-.662f,1.033f,.079f},{.074f,.093f,.006f},iron,.003f);
    g.box(P(-.662f,1.033f,.083f)*RX(.096f),{.062f,.087f,.014f},milk,.003f);
    g.block({-.662f,1.052f,.094f},{.032f,.005f,.003f},amber);
    g.block({-1.135f,1.501f,.073f},{1.031f,.081f,.112f},lacquer,.008f);
    g.block({-1.135f,1.458f,.114f},{.938f,.019f,.068f},tube,.004f);
    for(int j=0;j<4;j++)for(int i=0;i<3;i++){
        float x=.764f+.368f*i,y=.729f+.246f*j;
        g.block({x,y,.091f},{.362f,.238f,.164f},aluminium,.006f);
        g.block({x,y+.066f,.174f},{.297f,.041f,.01f},seal);
        g.box(P(x,y+.079f,.183f)*RX(-.27f),{.302f,.045f,.013f},iron);
        g.block({x-.058f,y-.045f,.177f},{.124f,.041f,.013f},plaster);
        g.disc(P(x+.111f,y-.034f,.18f),.021f,.016f,brass,18,.002f);
        g.block({x+.111f,y-.034f,.19f},{.004f,.017f,.003f},seal);
    }
    return g;
}
inline Geo door(){
    Geo g;
    pivots(g,true);
    Paint green=Paint(rgb(0x30534d),.42f,.43f,0,Alloy);
    for(float x:{-.455f,.455f}){
        g.block({x,1.036f,0},{.101f,2.022f,.056f},green,.0035f);
        for(float z:{-.029f,.029f}){
            g.block({x*.91f,1.031f,z},{.007f,2.009f,.004f},aluminium);
            g.block({x*1.093f,1.031f,z},{.007f,2.009f,.004f},seal);
        }
    }
    for(float y:{.386f,1.971f}){
        g.block({0,y,0},{.814f,.121f,.058f},green,.004f);
        g.block({0,y+.037f,.031f},{.806f,.007f,.004f},aluminium);
    }
    g.block({0,.182f,0},{.813f,.312f,.046f},green.shade(.72f),.006f);
    g.block({0,.138f,.025f},{.806f,.208f,.009f},aluminium,.002f);
    for(int i=0;i<6;i++)g.block({0,.129f+.02f*i,.03f},{.447f,.012f,.002f},iron.shade(.71f));
    // 密封条、内压边和固定螺钉。
    for(float x:{-.398f,.398f}){
        g.block({x,1.157f,0},{.018f,1.574f,.025f},seal,.003f);
        g.block({x*.975f,1.157f,.012f},{.009f,1.574f,.007f},aluminium);
        g.block({x*.957f,1.182f,.006f},{.005f,1.472f,.011f},seal,.0016f);
        for(int j=0;j<8;j++)screw(g,P(x, .49f+j*.194f,.014f),.0037f,j);
        for(float y:{.457f,1.906f}){
            g.disc(P(x*1.1f,y,.029f),.005f,.003f,iron,12);
            g.block({0,y,.006f},{.799f,.023f,.017f},seal);
        }
    }
    g.block({-.451f,.994f,.033f},{.077f,.211f,.012f},iron,.004f);
    for(float y:{.944f,1.025f}){
        g.disc(P(-.451f,y,.044f),.028f,.016f,aluminium,24,.002f);
        g.disc(P(-.451f,y,.053f),.016f,.004f,brass,24);
        g.ring(P(-.451f,y,.054f),.019f,.023f,.004f,lacquer,28,.001f);
        for(float side:{-1.f,1.f})screw(g,P(-.451f+side*.031f,y+.034f,.04f),.0037f,y>.96f?1:2);
    }
    g.block({-.451f,.944f,.056f},{.004f,.019f,.003f},seal);
    g.block({-.451f,1.075f,.04f},{.019f,.005f,.003f},amber);
    return g;
}
inline Geo latch(){
    Geo g;
    for(float z:{-1.f,1.f}){
        g.disc(P(0,0,z*.066f),.0136f,.043f,aluminium,24,.003f);
        g.rod({0,0,z*.086f},{.133f,0,z*.086f},.013f,brass,21);
        g.disc(P(.086f,0,z*.086f)*RY(1.571f),.0148f,.114f,ash,24,.002f);
        for(float x:{.029f,.139f})g.disc(P(x,0,z*.086f)*RY(1.571f),.0153f,.006f,gold,21,.001f);
        g.bead({0,0,z*.086f},.0134f,aluminium,15,9);
    }
    return g;
}
inline Geo ground(){
    Geo g;
    g.plane({-6,0,-32},{6,0,-32},{6,0,4},{-6,0,4},Y,rainwater);
    return g;
}
inline Geo glazing(){
    Geo g;
    g.plane({-.4f,.45f,0},{.4f,.45f,0},{.4f,1.919f,0},{-.4f,1.919f,0},Z,pane);
    return g;
}
inline Geo bareTrees(){
    Geo g;
    for(float x:{-2.1f,2.75f}){
        V a={x,0,-4.3f};
        g.rod(a,a+Y*3.14f,.072f,ash,8,.55f);
        for(int j=0;j<23;j++){
            V b=a+Y*(1.41f+1.679f*rnd(j+9));
            V d=spin(j*1.481f)*(.47f+.59f*rnd(j+7))+Y*(.52f+.97f*rnd(j+3));
            g.rod(b,b+d,.027f,ash,6,.23f);
            for(int i=0;i<4;i++){
                V p=b+d*(.422f+.175f*i);
                V q=p+Y*(.321f+rnd(j*5+i)*.32f)+spin(2.93f*i+j*5)*.344f;
                g.rod(p,q,.011f,ash,5,.33f);
                g.rod(q,q+Y*.181f+X*.19f,.004f,ash,4,.63f);
            }
        }
    }
    for(int i=0;i<4;i++){
        float h=2.953f+.146f*i;
        auto span=[&](float u){return V{-1.87f+4.11f*u,h-(.781f+.026f*i)*u*(1.f-u),-3.93f+.035f*sinf(piF*u)};};
        g.curve(span,i==1?.012f:.0067f,seal,41,8);
        for(float side:{-1.f,1.f}){
            V tip=span(side<0?0:1);
            g.disc(up(tip),.054f,.028f,aluminium,16,.003f);
            g.rod(tip,tip-side*X*.111f,.021f,iron,14);
            for(int j=0;j<4;j++)g.disc(P(tip-side*X*(.081f+.011f*j))*RY(piF*.5f),.028f,.007f,milk,14,.002f);
            for(int j=0;j<7;j++)g.torus(P(tip-side*X*(.126f+.0047f*j))*RY(piF*.5f),.012f,.0022f,brass,12,4);
        }
    }
    // 除积水外保留一段下水篦子，几片粘在石板上的银杏叶。
    g.block({-.823f,.001f,-1.599f},{.827f,.003f,.238f},seal);
    for(int i=0;i<22;i++)g.block({-1.219f+.0377f*i,.004f,-1.599f},{.013f,.005f,.218f},aluminium,.0015f);
    for(float z:{-1.708f,-1.598f,-1.49f})g.block({-.823f,.004f,z},{.824f,.006f,.013f},iron);
    for(int j=0;j<28;j++){
        T root=P(-.073f-1.39f*rnd(j+81),.0032f,-1.27f-2.23f*rnd(j+121))*RY(tau*rnd(j+169))*S(.58f+.53f*rnd(j+19));
        g.patch([&](float u,float v){
            float q=1.851f*(u-.5f);
            float l=v*(.058f-.012f*expf(-sq(41*(u-.57f)))+.003f*sinf(q*12));
            return root.pt(V{l*sinf(q),.0019f*sinf(q*13)*v+.006f*sq(v),l*cosf(q)});
        },16,4,Paint(rgb(0xbb7524),.29f,.074f,.09f).shade(.431f+.683f*rnd(j+634)));
        g.rod(root.pt(O),root.pt(-Z*.04f),.001f,brass,5);
    }
    return g;
}
inline Geo streetLights(){
    Geo g;
    for(float s:{-1.f,1.f}){
        float x=s*(s<0?1.87f:2.24f);
        g.rod({x,0,-3.93f},{x,3.72f,-3.93f},.047f,iron,10);
        for(float h:{.394f,.513f,1.18f,1.661f,2.68f})g.disc(up(V{x,h,-3.93f}),.057f,.041f,aluminium,12);
        g.block({x,2.416f,-3.894f},{.431f,1.262f,.216f},lacquer,.016f);
        g.block({x,2.416f,-3.774f},{.391f,1.21f,.037f},s>0?tube:lit(rgb(0xda4320),1.94f));
        for(int i=0;i<3;i++){
            g.block({x,2.788f-.355f*i,-3.752f},{.27f,.041f,.01f},s<0?milk:iron);
            g.block({x,2.703f-.355f*i,-3.752f},{.18f,.036f,.01f},s<0?milk:iron);
        }
    }
    return g;
}
inline Geo print(){
    Geo g;
    g.plane({-.067f,.0009f,-.151f},{.067f,.0009f,-.151f},{.067f,.0009f,.151f},{-.067f,.0009f,.151f},Y,rainwater);
    return g;
}
inline Geo streaks(){
    Geo g;
    Random r{2854};
    for(int j=0;j<272;j++){
        V p={r.f(-2.941f,2.941f),r.f(0,3.86f),r.f(-2.456f,.0f)};
        V d=V{.156f,-1,-.029f}*r.f(.063f,.167f);
        V w=X*r.f(.00052f,.00133f);
        g.plane(p-w,p+w,p+d+w*.32f,p+d-w*.32f,Z,droplet);
    }
    return g;
}
inline Geo crown(){
    Geo g;
    g.patch([](float u,float v){
        float q=tau*u,peak=.381f+.142f*cosf(q*9)+.114f*sinf(q*13)+.073f*sinf(16*q+1.731f);
        float lip=sm(.89f,1.f,v)*.047f;
        float r=.68f+.236f*v+.081f*sq(1-v)+.061f*v*v*sinf(q*6)+.013f*sinf(q*21+v*6)+lip;
        return spin(q)*r+Y*(powf(v,1.37f)*(.192f+.68f*peak)-.004f);
    },224,17,droplet);
    return g;
}
} // namespace form
#include "canopy.hpp"
// 鞋跟在视点前方约 10 cm 着地。按实际下楼路线反求时刻，独立于雨线的慢放。
inline float stepTime(int i){
    float a=parasol::approach,b=38.931f;
    float contact=stepPos(i).z+.102f;
    for(int j=0;j<16;j++){
        float t=.5f*(a+b);
        if(parasol::eye(t).z>contact)a=t;else b=t;
    }
    return .5f*(a+b);
}
inline void build(Cast& c){
    c.make("rn26_hall",form::hall());
    c.make("rn26_door",form::door());
    c.make("rn26_latch",form::latch());
    c.make("~rn26_glass",form::glazing());
    c.make("rn26_umbrella",form::umbrellaBody());
    c.make("rn26_cane",form::umbrellaBody(false));
    parasol::build(c);
    c.make("rn26_red",form::strap());
    c.make("rn26_basket",form::stand());
    c.make("rn26_sign0",form::board());
    c.make("rn26_push",form::push());
    c.make("rn27_trees",form::bareTrees());
    c.make("rn27_lamps",form::streetLights());
    c.make("~rn27_path",form::ground());
    c.make("~rn27_print",form::print());
    c.make("~rn27_streak",form::streaks());
    c.make("~rn27_crown",form::crown());
    Geo drop;drop.ball({},droplet,20,15);c.make("~rn27_drop",std::move(drop));
}
// y=0 下的反向实例只经由背景通道出现在路面；近处的电杆与自行车有独立的倒影。
inline void outside(Cast& c,float t){
    art::city(c,P(-.312f,11.78f,-10.39f)*RY(-.196f),t,.69f);
    const T mirror=S(1,-1,1);
    auto reflected=[&](const string& key,T root,float e=1.f){
        c.show(key,root,W,e);
        c.show(key,mirror*root,W*.82f,e*.92f,0,0,0,1);
    };
    c.show("rn27_trees");
    reflected("rn27_lamps",T{});
    reflected("st09_cycle",P(-2.594f,0,-3.211f)*RY(-.61f));
    reflected("st09_walk",P(-1.674f,0,-3.741f)*RY(-.06f));
    reflected("st09_walk",P(1.947f,0,-3.856f)*RY(-.06f));
    reflected("st09_post",P(1.386f,0,-3.747f)*RY(-.52f));
    reflected("st09_vending",P(2.696f,.006f,-5.367f)*RY(-.419f),.9f);
    reflected("st09_shop1",P(-3.14f,-.123f,-5.932f)*RY(.27f));
    reflected("st09_name1",P(-3.14f,-.123f,-5.932f)*RY(.27f));
    reflected("st09_shop0",P(4.126f,-.123f,-6.732f)*RY(-.317f));
    reflected("st09_name2",P(4.126f,-.123f,-6.732f)*RY(-.317f));
    c.show("~rn27_path");
}
inline void inside(Cast& c,float t){
    if(t<31.f)c.show("rn26_basket",P(parasol::basket));
    if(t<46.10f)parasol::play(c,t);
}
inline void weather(Cast& c,float t){
    float now=std::min(t,drip)+.31f*std::max(0.f,t-drip);
    for(int j=0;j<3;j++)for(int i=0;i<4;i++){
        float h=3.86f*frac(now*(1.56f+.047f*i+.01f*j)+rnd(i*7+j*13));
        float x=std::fmod(rnd(i+j*7)*4.4f+.151f*h,1.49f)-.783f;
        float d=lintel-j*2.46f;
        for(float y:{0.f,3.86f})c.show("~rn27_streak",P(x-.156f*y,y-h,d),W,1,1);
    }
    // 工房的篷布止于砖柱。门洞外多出的一小段雨线只落在露天一侧。
    for(int k=0;k<2;k++){
        float shift=3.86f*frac(now*1.594f+rnd(k+199));
        for(float y:{0.f,3.86f})
            c.show("~rn27_streak",P(.466f+.13f*shift-.16f*y,y-shift,-.249f-k*.51f)*S(.478f,1,.201f),W,1,1);
    }
    static const float contact[]={stepTime(0),stepTime(1),stepTime(2),stepTime(3)};
    for(int i=0;i<4;i++){
        float f=t-contact[i];
        if(f<0)continue;
        c.show("~rn27_print",foot(i),W,1,1,f);
    }
}
inline void light(Stage& s,float t,Music m){
    float open=sm(29.76f,33.72f,t);
    s=art::winter(.072f,.281f);s.other.z=0;s.other.y=1;
    s.ages={hinge(t),recoil(t),open,2617};
    if(t>34.954f&&t<46.10f){
        auto dome=parasol::load(t);
        V crown=parasol::pose(t).pt(Y*(parasol::hub+dome.height*.72f));
        s.glow=to4(crown,dome.radius);
    }
    s.sky=rgb(0x355778);s.horizon=rgb(0xaac7db);s.fog=rgb(0x547389);
    s.sun=unit(V{.211f,.306f,-.927f});s.key=rgb(0xc5e7fa);s.keyPower=3.08f;
    s.span=3.31f;s.aimShadow={-.173f,.68f,-1.151f};
    s.accent=rgb(0x76d6de);s.halo=.32f;s.env=.713f;
    s.depth=.064f;s.shafts=.146f;s.contrast=1.064f;s.exposed=.951f;
    s.vignette=.437f;s.streak=.046f;s.bloom=.111f+.006f*m.air;s.grain=.91f;
    s.point(0,{-1.07f,1.46f,.246f},rgb(0xffaf65)*4.581f,.586f);
    s.point(1,{-.217f,1.12f,-.241f},rgb(0xade7ff)*(3.57f+1.47f*open),.712f);
    s.point(2,{-.214f,1.387f,.672f},rgb(0xfdb06d)*2.05f,.354f);
    if(t>=cut){
        s.point(1,{-1.67f,1.082f,-3.04f},rgb(0xffb66c)*4.14f,1.116f);
        s.point(2,{1.33f,1.29f,-3.173f},rgb(0x8adfff)*3.56f,1.98f);
    }
}
inline void vestibule(Cast& c,Stage& s,float t,Music m){
    light(s,t,m);
    if(t<30.76f){
        float u=ramp(25.4f,30.76f,t),a=inout(u),r=sm(27.04f,30.678f,t);
        V eye=mix(V{-.652f,1.348f,1.184f},V{-.149f,.923f,2.091f},a)+V{-.193f,.103f,.087f}*sinf(piF*u);
        V aim=mix(V{-1.069f,1.21f,.111f},V{-.495f,.873f,.131f},r);
        s.cam(eye,aim,31.4f+6.43f*a,1.04f-3.37f*r,.012f,len(eye-mix(forecast().p,umbrella(t).pt({.066f,.925f,0}),r)));
    }else{
        float a=sm(30.76f,33.51f,t),r=sm(32.701f,33.51f,t);
        V eye=mix(V{-.533f,.949f,1.293f},V{-.496f,.779f,1.071f},a);
        V aim=mix(V{-.268f,.914f,.118f},V{-.215f,.856f,.155f},a)-Y*(.093f*r);
        float target=sm(31.169f,31.711f,t)-sm(32.154f,32.589f,t);
        V focalP=mix((leaf(t)*pushPlate()).p,umbrella(t).pt({.066f,.925f,0}),target);
        s.cam(eye,aim,29.4f+10.3f*r,-2.413f+3.128f*a,.0073f,dot(unit(aim-eye),focalP-eye));
    }
    outside(c,t);inside(c,t);weather(c,t);
}
inline void street(Cast& c,Stage& s,float t,Music m){
    light(s,t,m);
    if(t<drip){
        float q=ramp(cut,drip,t),u=.31f*q+.69f*sm(q),v=sm(33.675f,34.84f,t);
        V eye=mix(V{-.093f,.982f,1.269f},V{-.048f,.401f,-.704f},u);
        V aim=mix(V{-.084f,.259f,-1.18f},V{.086f,.013f,-2.189f},v);
        float focus=len(eye-aim);
        s.cam(eye,aim,35.8f-2.41f*u,-1.42f+2.731f*v,.004f,focus);
    }else{
        float u=ramp(drip,36.275f,t);
        V eye=mix(V{.318f,.081f,-1.096f},V{.193f,.041f,-1.196f},sm(u));
        V aim={.193f,.024f+.009f*(1-u),-1.362f};
        s.cam(eye,aim,22.1f-1.92f*u,1.78f*(1-u),.022f);
        s.point(2,{.183f,.138f,-1.516f},rgb(0xafebff)*3.62f,.149f);
    }
    outside(c,t);inside(c,t);weather(c,t);
}
inline void play(Cast& c,Stage& s,float t,Music m){
    if(t<cut)vestibule(c,s,t,m);else street(c,s,t,m);
}
} // namespace rain
