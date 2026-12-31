#pragma once
#include "../../source/receiver.hpp"
#include "cels.hpp"

// 两条实景空间都从 +Z 向 -Z 拍摄。各构件的姿态只取决于深度、装配架和机械传动。
// 机位在世界坐标中前行。眼睛与通道分机拍摄，原画上不作径向拉伸或扭转。
namespace vault05n {
const V iris=rgb(0x9a98ff),aqua=rgb(0x69bfff),peach=rgb(0xffb166),
        copper=rgb(0xff6e20),pulse=rgb(0xe4f8ff),cyan=rgb(0x71dbec);
const Paint ink{rgb(0x17213a),.32f,.48f,.017f,Alloy},
 dark{rgb(0x191420),.44f,.39f,.014f,Alloy},tin{rgb(0xa1b6df),.26f,.72f,.012f,Alloy},
 wafer{rgb(0x242e52),.317f,.47f,.022f,Shell},metal{rgb(0xbb7544),.34f,.69f,.031f,Alloy},
 brass05{rgb(0xe2b368),.294f,.77f,.072f,Alloy},carbon{rgb(0x302c32),.513f,.43f,.011f,Shell};
inline void bar(Geo& g,V a,V b,float w,float depth,Paint col){
    V t=unit(b-a),n=unit(cross(Z,t));T base{t,n,Z,.5f*(a+b)};
    g.box(base,{len(b-a),w,depth},col,.12f*std::min(w,depth));
}
// Amadeus 的三角形支架来自用户原标记的两条斜边。三根陶瓷导轨各带独立的存储片和通孔。
inline void computeFrame(Cast& c){
    Geo arch,light,cell,bridge,hero;
    for(int k=0;k<3;k++){
       T rot=RZ(k*tau/3.f);
       auto p=[&](float x,float y,float z){return rot.pt({x,-2.191f+y,z});};
       bar(arch,p(-3.919f,-.145f,0),p(3.919f,-.145f,0),.331f,.23f,ink);
       bar(arch,p(-3.896f,-.106f,.128f),p(3.896f,-.106f,.128f),.118f,.067f,tin);
       bar(arch,p(-3.736f,.028f,-.032f),p(3.736f,.028f,-.032f),.047f,.098f,metal);
       bar(light,p(-3.7f,.006f,.14f),p(3.7f,.006f,.14f),.016f,.023f,lit(aqua,1.21f));
       for(float sign:{-1.f,1.f}){
          V a=p(sign*1.81f,.024f,.094f),b=p(sign*2.01f,.227f,.094f),d=p(sign*2.97f,.227f,.094f);
          bar(light,a,b,.026f,.019f,lit(peach,1.34f));bar(light,b,d,.026f,.019f,lit(peach,1.34f));
          arch.disc(P(d),.093f,.088f,ink,16);
          light.ring(P(d+Z*.052f),.047f,.065f,.009f,lit(peach,1.63f),16);
       }
       for(int i=0;i<21;i++){
          T o=rot*P(.3f*(i-10),-2.432f,.107f);
          arch.box(o,{.242f,.115f,.046f},wafer,.007f);
          for(int j=0;j<3;j++)light.box(o*P(.048f*(j-1),0,.031f),{.019f,.074f,.009f},
             lit(i%7?iris:peach,.195f+.774f*rnd(39*i+j+4)));
       }
    }
    c.make("av05n_tri",std::move(arch));c.make("av05n_traces",std::move(light));
    // 一对多的神经树。有体积的胞体、细胞核、轴突分枝和末梢，细枝在深度方向错开。
    cell.ball(S(.222f,.202f,.184f),gem(rgb(0x588fd4),.312f),32,16);
    cell.ball(P(0,0,.114f)*S(.102f,.093f,.093f),lit(pulse,2.18f),20,10);
    cell.torus(P(0,0,.106f)*RX(.458f),.186f,.008f,lit(iris,2.62f),48,6);
    for(int k=0;k<14;++k){
       float a=k*tau/14+.121f*rnd(k*7+2);
       V dir=polar(a),n=cross(Z,dir);
       float r=.522f+.395f*rnd(19+k*77);
       V end=dir*r+Z*(rnd(107+k)-.5f)*.615f;
       auto line=[=](float u){return mix(.105f*dir,end,u)+n*(.044f*sinf(u*7.96f+.73f*k))*sm(0,.29f,u);};
       cell.curve(line,.037f,lit(mix(iris,aqua,rnd(k+725)),.64f+.51f*rnd(123+k)),17,6,.189f);
       for(int j=0;j<5;j++){
          float u=.235f+j*.158f;
          float side=(k+j)%2?1.f:-1.f;
          V p=line(u),d=polar(a+side*(.464f+.619f*rnd(k*51+j)))*(.128f+.219f*rnd(352+j*54+k))+Z*(.21f*side);
          cell.curve([=](float v){return p+d*v+.026f*dir*sinf(v*piF);},.0119f,lit(j%2?iris:pulse,.87f),9,5,.188f);
          cell.bead(p+d,.014f+.007f*rnd(17*j+k),lit(j%3?pulse:peach,1.52f),8,5);
          if(j%2==0){
             V tip=p+.87f*d+.086f*dir;
             cell.rod(p+.6f*d,tip,.004f,lit(iris,1.123f),5,.31f);
             cell.bead(tip,.009f,lit(pulse,1.47f),6,4);
          }
       }
    }
    c.make("av05n_cell",std::move(cell));
    // 电路沿机位方向延伸，近处可看到存储芯片的引脚，触点避开数据总线。
    bridge.box(P(0,0,-1.71f),{1.195f,.092f,3.37f},wafer,.022f);
    for(int i=0;i<4;i++){
       float z=-.447f-i*.841f;
       bridge.box(P(-.072f,.072f,z),{.615f,.104f,.51f},ink,.018f);
       bridge.box(P(-.072f,.131f,z),{.554f,.017f,.457f},carbon,.006f);
       bridge.disc(P(.139f,.144f,z+.172f)*RX(-1.57f),.026f,.008f,metal,12);
       for(float side:{-1.f,1.f})for(int j=0;j<8;j++){
          T pin=P(-.072f+side*.334f,.072f,z+.058f*(j-3.5f));
          bridge.box(pin,{.094f,.05f,.026f},tin,.005f);
          bridge.box(pin*P(side*.081f,-.02f,0),{.082f,.009f,.012f},brass05);
       }
    }
    for(int j=0;j<4;j++){
       float x=.382f+.053f*j;
       bridge.rod({x,.051f,0},{x,.051f,-3.38f},.0061f,j==2?lit(iris,.905f):metal,5);
    }
    c.make("av05n_ram",std::move(bridge));
    hero.box({}, {1.781f,1.224f,.112f},tin,.048f);
    for(float y:{-.38f,.38f}){
       hero.box(P(-1.01f,y,-.074f),{.71f,.106f,.107f},tin,.019f);
       hero.disc(P(-.759f,y,.087f),.037f,.028f,brass05,11);
       hero.rod({-.872f,y,.055f},{-1.484f,y+.041f,-.76f},.014f,lit(aqua,1.27f),7);
    }
    hero.box(P(0,0,.057f),{1.656f,1.127f,.029f},dark,.012f);
    for(float i:{-1.f,1.f})for(float j:{-1.f,1.f})
       hero.disc(P(i*.819f,j*.562f,.064f),.033f,.022f,tin,14);
    for(float k:{-1.f,1.f})
       hero.box(P(0,.57f*k,.071f),{1.419f,.02f,.014f},lit(peach,1.36f));
    c.make("av05n_plaque",std::move(hero));
}
// 冈部的内壁由铜齿、轮辐、机械刻度和接线柱装配，辉光管沿用仪表的阴极、金属网和玻璃壳。
inline void timingFrame(Cast& c){
    Geo wheel,inner,track,rack;
    wheel.ring({},2.238f,2.652f,.187f,metal,150,.024f);
    wheel.ring(P(0,0,.098f),2.345f,2.586f,.034f,carbon,150,.006f);
    wheel.ring(P(0,0,.119f),2.598f,2.628f,.042f,brass05,140,.008f);
    wheel.ring(P(0,0,.092f),2.247f,2.286f,.031f,brass05,140,.006f);
    for(int i=0;i<66;i++){
        T tooth=RZ(i*tau/66.f);
        wheel.box(tooth*P(0,2.182f,0),{.136f,.207f,.168f},metal,.019f);
        wheel.box(tooth*P(0,2.152f,.082f),{.11f,.127f,.012f},brass05,.004f);
        if(i%3==0){
           wheel.disc(tooth*P(0,2.469f,.119f),.081f,.041f,dark,14,.006f);
           wheel.disc(tooth*P(0,2.469f,.146f),.048f,.038f,brass05,6,.004f);
           wheel.box(tooth*P(0,2.469f,.166f)*RZ(.472f),{.063f,.011f,.003f},carbon);
        }
        for(int k=0;k<3;k++){
           T mark=tooth*RZ(k*tau/198.f)*P(0,2.396f,.127f);
           wheel.box(mark,{.011f,k?.064f:.136f,.009f},lit(peach,k?.277f:1.27f));
        }
    }
    for(int k=0;k<11;k++){
       T w=RZ(k*tau/11.f);
       wheel.ring(w*P(0,0,.131f),2.306f,2.324f,.031f,lit(copper,1.647f),11,.001f,.022f,.459f);
       wheel.box(w*P(0,2.971f,-.034f)*RZ(.231f),{.113f,.782f,.132f},brass05,.015f);
    }
    c.make("ov05n_wheel",std::move(wheel));
    inner.ring({},2.008f,2.042f,.074f,brass05,128,.007f);
    inner.ring(P(0,0,-.022f),2.65f,2.77f,.122f,metal,144,.018f);
    for(int i=0;i<12;i++){
       T arm=RZ(i*piF/6);
       inner.box(arm*P(0,2.339f,0),{.482f,.463f,.061f},carbon,.019f);
       inner.box(arm*P(0,2.337f,.041f),{.329f,.372f,.037f},ink,.011f);
       inner.box(arm*P(0,2.334f,.068f),{.068f,.257f,.024f},lit(copper,2.67f),.005f);
       for(float q:{-.157f,.157f})inner.rod(arm.pt({q,2.037f,.012f}),arm.pt({q,2.674f,.012f}),.014f,brass05,6);
       inner.ring(arm,2.051f,2.068f,.031f,lit(ice,.59f),13,.004f,.019f,.384f);
    }
    c.make("ov05n_escapement",std::move(inner));
    for(int j=0;j<4;j++){
       float x=(j-1.5f)*.098f;
       track.rod({x,0,0},{x,0,-4.44f},j==0?.053f:.031f,j==2?brass05:metal,8);
       track.rod({x,-.034f,0},{x,-.034f,-4.44f},.0083f,lit(j?copper:cyan,j?1.61f:.838f),5);
    }
    for(int k=0;k<6;k++){
       T o=P(0,0,-.321f-k*.746f);
       track.box(o,{.478f,.161f,.094f},carbon,.011f);
       for(float j:{-1.f,1.f})track.disc(o*P(.18f*j,0,.064f),.04f,.046f,metal,7);
    }
    c.make("ov05n_post",std::move(track));
    rack.box(P(0,.031f,-.305f),{4.023f,1.111f,.131f},carbon,.054f);
    for(float j:{-1.f,1.f}){
       rack.box(P(0,.567f*j,-.145f),{4.166f,.084f,.537f},metal,.027f);
       rack.box(P(0,.567f*j,.123f),{4.091f,.025f,.017f},brass05,.003f);
       rack.rod({j*1.91f,-.549f,.087f},{j*1.91f,.576f,.087f},.058f,brass05,12);
       rack.rod({j*1.966f,.295f,-.264f},{j*2.129f,.431f,-1.391f},.064f,brass05,10);
       rack.rod({j*1.81f,-.498f,-.242f},{j*2.596f,-.427f,-1.391f},.042f,metal,10);
       for(float y:{-.444f,.449f})rack.disc(P(1.899f*j,y,.139f),.054f,.079f,tin,6,.007f);
    }
    rack.bead({-1.269f,-.223f,.205f},.037f,lit(copper,3.65f),12,7);
    c.make("ov05n_bridge",std::move(rack));
}
inline void conductors(Cast& c,bool last);
inline void build(Cast& c){
    computeFrame(c);timingFrame(c);conductors(c,false);conductors(c,true);
    Geo strut,point,liner,exit;
    // 摄像头的消光筒、锁圈与出瞳。中央完全留空，远处的墙面和人物可被真实射线击中。
    exit.ring({},2.043f,4.384f,.239f,ink,100,.036f);
    exit.ring(P(0,0,.137f),2.066f,2.324f,.079f,tin,120,.018f);
    exit.ring(P(0,0,.186f),2.079f,2.119f,.044f,lit(aqua,.79f),120,.006f);
    exit.ring(P(0,0,.183f),2.354f,2.491f,.087f,metal,120,.018f);
    for(int j=0;j<18;j++){
       T o=RZ(j*tau/18.f);
       exit.box(o*P(0,2.723f,.147f)*RZ(.214f),{.346f,.339f,.096f},wafer,.021f);
       exit.disc(o*P(0,2.723f,.21f),.077f,.072f,tin,12);
       exit.box(o*P(0,2.723f,.247f)*RZ(.67f),{.105f,.016f,.005f},dark);
       exit.ring(o*P(0,0,.181f),3.02f,3.091f,.046f,lit(j%3?iris:peach,.988f),12,.006f,.053f,.246f);
    }
    c.make("av05n_exit",std::move(exit));
    // 九片消光金属叶，受同一槽环导向。开口只由几何内缘围出，中心没有覆盖画面的纹理。
    Geo blade;
    blade.box(P(1.266f,0,0),{2.374f,2.241f,.016f},wafer,.005f);
    blade.box(P(.099f,0,.008f),{.018f,2.166f,.004f},tin,.001f);
    blade.box(P(.163f,0,.008f),{.013f,2.166f,.004f},metal,.001f);
    for(int r=0;r<5;r++)blade.box(P(.343f+.083f*r,0,.008f),{.0061f,2.166f,.004f},ink);
    c.make("av05n_blade",std::move(blade));
    strut.disc({},1,1,lit(W,1.f),6);
    point.ball({},lit(W,1.f),10,6);
    liner.ring({},4.24f,4.32f,4.04f,ink,64);
    c.make("v05n_track",std::move(strut));c.make("v05n_soma",std::move(point));c.make("v05n_liner",std::move(liner));
}

inline constexpr float gateZ=-20.76f;
inline V axon(float i,float u,bool last){
    float a=tau*(i+.21f)/float(last?19:15);
    float depth=u*(last?39.f:3.f-gateZ);
    float local=a+(last?.112f:.271f)*sinf(.51f*depth+i*2.721f);
    float r=(last?1.914f:2.136f)+.153f*sinf(.924f*depth+i*1.19f);
    // 上方的轨迹先贴着齿轮外沿爬升，绕过灯丝，再汇入远端。不会刮过读数。
    if(last&&sinf(a)>.192f){
        float over=sm(1.f,6.3f,depth)*(1-sm(10.7f,16.57f,depth));
        float x=cosf(local);
        V q=polar(local)*r;
        q.y+=over*std::max(0.f,2.066f+.18f*x*x-q.y);
        q.x+=over*.463f*x;
        return q+Z*(3.f-depth);
    }
    if(last){
        r-=.638f*sm(11.f,19.f,depth)*sm(.15f,.99f,rnd(int(i)*3+7));
        local+=.317f*sm(12.f,22.f,depth)*sinf(i*2.7f);
    }
    return polar(local)*r+Z*(3.f-depth);
}
inline void conductors(Cast& c,bool last){
    Geo nerve;
    for(int i=0;i<(last?19:15);i++){
       V tint=last?(i%7?copper:cyan):(i%4?iris:peach);
       for(int j=0;j<3;j++){
           float width=(j?.0045f:.011f)*(.6f+.667f*rnd(i*16+j+22));
           nerve.curve([=](float u){
              V p=axon(i,u,last);
              return p+.054f*j*polar(i*.783f+u*21.f);
           },width,lit(tint,(j?.37f:1.16f)*(.68f+.71f*rnd(i*9+j+1))),165,5);
       }
    }
    c.make(last?"ov05n_worldlines":"av05n_axons",std::move(nerve));
}
inline void display(Cast& c,T t,float f){
    // 七只分立辉光管。沿用 #11308 最后一次已稳定的读数，小数点有自己的放电位置。
    c.show("ov05n_bridge",t);
    for(int i=0;i<7;i++){
       int digit=discharge::code[i];
       float x=.503f*(i-3)+(i? .039f:-.039f);
       T tube=t*P(x,-.019f,0)*S(.495f);
       c.show("m25_socket",tube);
       c.show("m25_cathode",tube*RX(-piF*.5f));
       c.show("~m25_shell",tube*RX(-piF*.5f));
       c.show("m25_mesh",tube,W*.668f);
       for(int k=0;k<10;k++){
          T q=tube*P(0,0,discharge::planeOf(k));
          c.show("m25_spare"+std::to_string(k),q,W*.721f);
          if(k==digit){
              float fire=.156f+.844f*sm(13648.f+1.04f*i,13661.f+1.04f*i,f);
              c.show("m25_live"+std::to_string(k),q,rgb(0xff5a1c),3.48f*fire);
          }
       }
    }
}
inline void play(Cast& c,Stage& s,float t,Music m,bool last){
    float f=t*60.f,age=f-(last?13634.f:5564.f);
    float run=std::max(0.f,age);
    float rail=last?.092f*run+.00055f*sq(run)+3.77f*sm(53,88,run):
            .108f*run+.694f*sm(8,77,run)+2.134f*sm(149,224,run);
    float beat=.371f*m.lead+.282f*m.attack+.347f*m.kick;
    if(!last&&f>5695.f){
       // 先留出识别面孔的时间，接近出瞳时加速，跨过镜片后与原机位相切。
       float x=sat((f-5695.f)/89.f);
       float d=std::max(0.f,f-5784.f);
       rail=14.842f+9.612f*x-6.386f*x*x+7.082f*x*x*x+.204f*d/(1.f+.117f*d);
    }
    float sway=sm(0,38,run)*(last?1.f:1.f-sm(5714,5766,f));
    float depth=4.39f-rail;
    if(last)depth-=6.527f*sq(sm(13696.f,13727.f,f));
    V eye={sway*(last?-.13f:.167f)*sinf(.267f*rail),.134f*sway*sinf(.368f*rail+.66f),depth};
    V aim={.017f,-.041f,depth-7.36f};
    s=art::bench();
    s.cam(eye,aim,(last?61.83f:65.42f)+.783f*sm(12,74,run),sway*(last?.36f:1.12f)*sinf(rail*.297f),0);
    s.other={0,1,0,0};s.ages={0,0,f,5326};
    s.aimShadow=aim;s.span=11.7f;s.env=.214f;s.exposed=1.058f;s.fringe=0;s.grain=.352f;
    s.bloom=.108f+.017f*beat;s.halo=.02f;s.streak=0;s.shafts=0;s.depth=.052f;s.vignette=.232f;
    s.contrast=1.013f;s.brilliance=1.029f;
    s.sun=unit(V{.51f,.831f,.648f});s.key=last?rgb(0xffc596):rgb(0xc3dcff);s.keyPower=.612f;
    s.sky=last?rgb(0x261b2d):rgb(0x101a42);s.horizon=last?rgb(0x392124):rgb(0x312651);
    s.fog=last?rgb(0x170c14):rgb(0x091338);s.accent=last?copper:iris;
    s.point(0,V{1.883f,.641f,depth-3.482f},(last?copper:iris)*3.974f,2.857f);
    s.point(1,V{-1.42f,-.726f,depth-4.524f},(last?rgb(0x5b99b4):aqua)*3.16f,2.631f);
    s.point(2,V{.061f,1.26f,depth-7.619f},(last?peach:rgb(0xff9263))*(1.871f+.583f*beat),3.094f);
    int sets=last?10:6;
    for(int i=0;i<sets;i++){
        float z=-(last?4.41f:3.391f)*i;
        float hush=1.f-.827f*sm(10.5f,26.f,depth-z);
        T dock=P(0,0,z);
        c.show("v05n_liner",dock*P(0,0,-1.73f)*S(1,1,last?1.11f:.973f),last?rgb(0xa67356):rgb(0x846692));
        if(last){
           float phase=.0141f*run;
           c.show("ov05n_wheel",dock*RZ(.41f*i+(i%2?-.59f:.76f)*phase),W*hush,hush);
           c.show("ov05n_escapement",dock*P(0,0,-1.974f)*RZ(-.178f*i+(i%2?.21f:-.33f)*phase)*S(i==1?1.169f:1.f),W*hush,hush);
           for(int j=0;j<9;j++){
              c.show("ov05n_post",dock*RZ(tau*j/9.f)*P(0,2.83f,0));
           }
        }else{
           float phase=.137f*sinf(.71f*i)+.109f;
           T key=dock*RZ(phase);
           c.show("av05n_tri",key,W*hush,hush);
           c.show("av05n_traces",key,W*hush,hush*(.72f+.27f*beat+.18f*sinf(.147f*run-1.67f*i)));
           for(int j=0;j<9;j++){
              c.show("av05n_ram",dock*RZ(tau*j/9.f)*P(0,-3.018f,0));
           }
           for(int j=0;j<3;j++){
              float a=.683f*i+j*tau/3+.279f;
              V pos=polar(a)*2.02f+Z*(-.781f-.857f*j);
              float k=.552f+.407f*rnd(774+i*11+j);
              if(i==2&&j==0)continue;
              c.show("av05n_cell",dock*P(pos)*RZ(a)*RY(.371f*sinf(i*29+j))*S(k),W*hush,hush*(.671f+.242f*beat));
           }
        }
    }
    if(last){
       display(c,P(0,1.322f,-7.43f),f);
       // 延长远端，避免冲刺中露出末端断口。由同一组齿轮和导轨逐级变暗。
       for(int i=10;i<27;i++){
           T o=P(0,0,-4.41f*i);
           float attenuation=.84f-.47f*sm(10,27,i);
           c.show("ov05n_wheel",o*RZ(i*.227f),W*attenuation,attenuation);
           for(int k=0;k<13;k++){
              T frame=o*RZ(tau*k/13.f);
              V a=frame.pt({0,1.96f,0}),b=a-4.428f*Z;
              c.show("v05n_track",between(a,b,.013f+.023f*sm(10,27,i)),k%4?copper:cyan,1.97f*attenuation);
           }
       }
    }else{
       c.show("av05n_exit",P(0,0,gateZ));
       float irisOpen=sm(5730,5759,f);
       for(int i=0;i<9;i++){
           T blade=P(0,0,gateZ-.171f-.019f*i)*RZ(tau*i/9+.523f*irisOpen)*P(2.042f*irisOpen,0,0);
           c.show("av05n_blade",blade,W*(.624f+.181f*rnd(i+89)));
       }
       T label=P(-1.661f,-.474f,-6.267f)*RY(.274f)*RZ(.072f)*S(.812f);
       c.show("av05n_plaque",label);
       cel::put(c,label*P(0,0,.076f),1.431f,.99225f,"Amadeus_原标记",1.57f);
    }
    c.show(last?"ov05n_worldlines":"av05n_axons");
    for(int i=0;i<(last?19:15);i++){
       for(int l=0;l<4;l++){
          float v=frac(.25f*l+.25f*rnd(19+7*i)+run*(last?.00123f:.00357f));
          V pos=axon(i,v,last),d=unit(axon(i,v+.00021f,last)-pos);
          V color=last?(i%4?peach:cyan):(i%3?aqua:peach);
          float size=.014f+.012f*rnd(l*8+93*i);
          c.show("v05n_soma",P(pos)*S(size),pulse,2.714f+.71f*beat);
          c.show("v05n_track",between(pos-d*(.064f+.195f*rnd(79*i+l)),pos,.0093f),color,1.861f+.67f*beat);
       }
    }
}
}
