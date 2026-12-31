#pragma once
#include "palette.hpp"

namespace causality {
const Paint night{rgb(0x142337),.35f,.47f,0,Alloy},nickel{rgb(0x759aaf),.23f,.77f,0,Alloy},
    frost{rgb(0xcbe3e2),.32f,.3f,0,Porcelain},mirror{rgb(0xbad6f3),.116f,.94f,0,Alloy},
    cyan{rgb(0x54e4ff),.22f,.38f,1.36f,Glow},ivory{rgb(0xffedc6),.24f,.27f,.98f,Glow},
    vermilion{rgb(0xff4722),.204f,.28f,1.83f,Glow},blue{rgb(0x306581),.28f,.67f,.16f,Alloy};
constexpr float beta=.6f,gammaV=1.25f,distance=2.f,duration=10.f,station=-3.95f,start=-2.1f;

// 无极点退化面的双尖光粒。所有动态光迹都由真实的路径点计算。
inline Geo kernel(Paint p,int n=12,int rows=8){
    Geo g;
    g.vert(-Z,-Z,p);
    for(int j=1;j<rows;j++)for(int i=0;i<n;i++){
        float z=-cosf(j*piF/rows);
        V v=spherePoint(i*tau/n,z);
        g.vert(v,v,p);
    }
    auto cap=g.vert(Z,Z,p);
    for(int i=0;i<n;i++){
        int k=(i+1)%n;
        g.tri(0,1+k,1+i);g.tri(cap,1+(rows-2)*n+i,1+(rows-2)*n+k);
        for(int j=0;j<rows-2;j++)g.quad(1+i+j*n,1+k+j*n,1+k+(j+1)*n,1+i+(j+1)*n);
    }
    return g;
}
inline void segment(Cast& c,const string& name,T t,V a,V b,float r,V color=W,float e=1){
    if(len(b-a)>.00001f)c.show(name,t*between(a,b,r),color,e);
}
inline void lightTools(Cast& c,const string& prefix){
    Geo bar;
    bar.lathe({},{{1,-.5f},{1,.5f}},ivory,8);
    c.make(prefix+"beam",std::move(bar));
    c.make(prefix+"point",kernel(Paint{W,.22f,.12f,1.62f,Glow}));
}
// 实验室系中光速为 1，两面镜子间距取 2。移动钟沿 x 方向等速运动。
inline V photon(bool moving,float t){
    float trip=distance*(moving?gammaV:1.f);
    return {moving?start+beta*t:station,1-2*fabsf(2*frac(.5f*t/trip)-1),0};
}
inline void makeClocks(Cast& c){
    Geo plate,runway,stud,tines,frame,dog,flash,tail;
    tail.lathe({},{{1,-.5f},{.928f,.5f}},lit(W,1.35f),20);
    // 光子抵达时，在固定反射面内生成衰减光斑，中心不依赖镜头角度。
    const Paint flare=lit(W,1.f);
    constexpr int count=64,rings=48;
    flash.vert(O,-Y,flare);
    for(int k=1;k<=rings;k++)for(int j=0;j<count;j++){
        float r=float(k)/rings;
        uint32_t i=flash.vert(spin(j*tau/count)*r,-Y,flare.shade(sq(1-r)));
        uint32_t next=j+1==count?i+1-count:i+1;
        if(k==1)flash.tri(0,i,next);
        else flash.quad(i-count,i,next,next-count);
    }
    // 镀膜镜面向内，热沉与支臂朝外。整个载台随钟移动。
    plate.block({0,.031f,0},{.957f,.062f,.723f},mirror,.014f);
    plate.block({0,.078f,0},{1.012f,.052f,.803f},frost,.013f);
    plate.block({0,.142f,0},{1.133f,.104f,.885f},night,.038f);
    for(int s:{-1,1}){
        plate.block({.481f*s,.189f,0},{.095f,.234f,.871f},nickel,.021f);
        plate.block({.484f*s,.152f,.439f},{.069f,.09f,.015f},cyan);
        plate.block({0,.248f,.397f*s},{1.138f,.105f,.126f},blue,.021f);
        plate.block({0,.324f,.386f*s},{.858f,.107f,.181f},mirror,.018f);
        for(int i=0;i<6;i++)plate.block({-.275f+.11f*i,.234f,s*.47f},{.043f,.043f,.023f},frost);
    }
    for(int i=-5;i<=5;i++)plate.block({i*.063f,.208f,0},{.031f,.075f,.643f},blue,.005f);
    plate.block({0,.139f,.444f},{.222f,.031f,.015f},ivory);
    plate.block({0,.353f,0},{.63f,.092f,.89f},night,.016f);
    // 反射镀层保持在局部 y=0。圆斑外的压框、侧口和接触簧片不侵入光路。
    for(int s:{-1,1}){
        T end=P(.498f*s,.103f,0);
        plate.box(end*P(0,-.071f,0),{.046f,.057f,.66f},night,.008f);
        plate.box(end*P(-.013f*s,-.095f,0),{.012f,.011f,.503f},nickel);
        for(int d:{-1,1}){
            T clamp=P(.451f*s,.063f,.382f*d);
            plate.box(clamp,{.134f,.103f,.088f},blue,.012f);
            plate.box(clamp*P(0,-.052f,0),{.059f,.019f,.06f},nickel,.004f);
            plate.box(clamp*P(0,-.061f,0)*RY(.41f*s),{.043f,.007f,.01f},night);
            T axle=P(.393f*s,.333f,.487f*d);
            plate.ring(axle,.032f,.071f,.048f,night,20,.006f);
            plate.ring(axle*P(0,0,.026f*d),.016f,.053f,.019f,mirror,16,.003f);
            plate.box(axle*P(0,0,.035f*d)*RZ(-.61f*d),{.047f,.013f,.023f},night);
            plate.box(P(.24f*s,.144f,.45f*d),{.089f,.022f,.041f},frost,.004f);
        }
        plate.box(P(0,.055f,.39f*s),{.746f,.047f,.058f},night,.01f);
        plate.box(P(0,.049f,.421f*s),{.671f,.014f,.011f},mirror);
        plate.box(P(0,.335f,.465f*s),{.588f,.069f,.059f},night,.008f);
        for(int j=-6;j<=6;j++)
            plate.box(P(j*.044f,.337f,.496f*s),{.018f,.05f,.018f},j%3?nickel:frost);
        for(float x:{-.17f,.17f}){
            plate.rod({x,.105f,s*.436f},{x,.205f,s*.436f},.021f,nickel,8);
            plate.box(P(x,.149f,.432f*s),{.082f,.092f,.048f},night,.005f);
        }
    }
    dog.block({0,.138f,.476f},{.283f,.084f,.054f},nickel,.009f);
    dog.block({0,.138f,.503f},{.207f,.051f,.017f},night,.005f);
    dog.block({0,.138f,.516f},{.152f,.019f,.012f},ivory);
    for(float d:{-1.f,1.f})dog.block({.166f*d,.138f,.463f},{.057f,.041f,.078f},blue,.006f);
    for(int s:{-1,1}){
        T side=RX(s<0?piF:0);
        runway.box(side*P(0,1.496f,.389f),{10.17f,.239f,.161f},night,.027f);
        runway.box(side*P(0,1.496f,-.389f),{10.17f,.239f,.161f},night,.027f);
        for(int a:{-1,1}){
            runway.box(side*P(0,1.407f,a*.451f),{10.22f,.043f,.047f},mirror,.008f);
            runway.box(side*P(0,1.631f,a*.389f),{10.408f,.026f,.083f},nickel);
            runway.box(side*P(0,1.52f,a*.478f),{10.204f,.015f,.015f},blue);
        }
        for(int j=0;j<=100;j++){
            float y=j%10?.035f:.106f;
            runway.box(side*P(.10f*j-5,1.52f,.479f),{j%10?.011f:.026f,y,.016f},j%10?nickel:ivory);
        }
        // 地面固定在实验室系。反射点落在跨越导轨的白瓷基准片上。
        for(int j=0;j<=4;j++){
            float x=start+beta*distance*gammaV*j;
            runway.box(side*P(x,1.678f,0),{.169f,.077f,1.117f},frost,.018f);
            if((j%2?1:-1)==s)runway.box(side*P(x,1.677f,.568f),{.074f,.049f,.023f},vermilion);
        }
        // 外框在镜头一侧伸出两层长梁，托架的斜面朝向后轨。
        for(int k=0;k<2;k++){
            float y=2.074f+.423f*k,z=1.45f+1.56f*k;
            frame.box(side*P(0,y,z),{16.4f,.096f,.159f},night,.014f);
            frame.box(side*P(0,y-.054f,z),{16.4f,.018f,.082f},nickel);
            frame.box(side*P(0,y+.317f,z+.096f),{16.4f,.121f,.058f},blue,.01f);
            for(int j=-7;j<=7;j++){
                T brace=side*P(j*1.047f,y,z);
                frame.box(brace*P(0,.159f,.036f)*RX(.278f),{.068f,.431f,.13f},j%3?night:nickel,.012f);
                frame.box(brace*P(0,0,.083f),{.167f,.124f,.051f},blue,.008f);
                frame.box(brace*P(0,0,.112f),{.078f,.026f,.013f},j%4?nickel:frost);
                if((j+k)%3==0)for(int d=1;d<=5;d++)
                    frame.box(brace*P(.078f*d,.229f,.04f)*RZ(-.238f),{.022f,.181f,.047f},nickel);
            }
        }
        for(int j=-4;j<=4;j++){
            V p=side.pt({1.047f*j,1.708f,.277f}),q=side.pt({1.047f*j,2.074f,1.45f});
            V r=side.pt({1.047f*j,2.497f,3.01f});
            frame.line(p,q,.074f,.094f,night);
            frame.line(q,r,.047f,.061f,blue);
            frame.line(q+X*.039f,p+X*.039f,.015f,.042f,nickel);
        }
    }
    // 纵深框架由分开的平行薄鳍组成，轴心保留穿行通道。
    for(int s:{-1,1})for(int q:{-1,1}){
        tines.block({q*5.23f,s*1.65f,0},{.197f,.48f,.282f},nickel,.019f);
        tines.block({q*4.12f,s*1.947f,0},{2.396f,.084f,.133f},night,.018f);
        tines.block({q*4.994f,s*2.021f,0},{.688f,.041f,.096f},cyan.light(.57f));
        tines.block({q*5.48f,s*1.13f,0},{.104f,1.673f,.093f},blue);
        tines.box(P(q*5.395f,s*.316f,0)*RZ(q*s*.51f),{.183f,.401f,.118f},frost,.013f);
        for(int i=0;i<7;i++)tines.box(P(q*(5.537f+i*.095f),s*1.425f,0)*RZ(q*s*.24f),
                {.042f,1.28f-i*.13f,.138f},i%3?blue:nickel);
    }
    for(int s:{-1,1}){
        stud.block({0,s*1.713f,-9.215f},{.089f,.073f,19.23f},blue);
        stud.block({0,s*1.775f,-9.215f},{.022f,.021f,19.23f},ivory.light(.42f));
    }
    c.make("cs20_carriage",std::move(plate));c.make("cs20_rail",std::move(runway));
    c.make("cs20_bridge",std::move(frame));c.make("cs20_contact",std::move(dog));
    c.make("cs20_flash",std::move(flash));
    c.make("cs20_tail",std::move(tail));
    c.make("cs20_head",kernel(Paint{W,.22f,.12f,1.62f,Glow},32,20));
    c.make("cs20_ribs",std::move(tines));c.make("cs20_rod",std::move(stud));
    lightTools(c,"cs20_");
}
inline void clocks(Cast& c,T root,float phase,float energy){
    float t=sat(phase)*duration;
    c.show("cs20_rail",root);
    c.show("cs20_bridge",root);c.show("cs20_bridge",root*RY(piF));
    for(int i=0;i<18;i++)c.show("cs20_ribs",root*P(0,0,-i*1.067f),W/(1+.21f*i));
    for(float x:{-5.f,station,start,start+3,start+6,4.871f})c.show("cs20_rod",root*P(x,0,0));
    for(bool m:{false,true}){
        V p=photon(m,t);
        V tone=m?vermilion.c:cyan.c;
        float lap=distance*(m?gammaV:1);
        float flare=sq(1-sm(0,.19f,fabsf(t/lap-roundf(t/lap))));
        for(int s:{-1,1}){
            T mirrorSeat=root*P(p.x,s,0)*RX(s<0?piF:0);
            c.show("cs20_carriage",mirrorSeat);
            float hit=p.y*s>0?flare:0;
            for(float yaw:{0.f,piF})c.show("cs20_contact",mirrorSeat*RY(yaw)*P(0,.036f*hit,0),mix(W,tone,hit),.56f+2.92f*hit);
            if(hit>.001f)c.show("cs20_flash",mirrorSeat*P(0,-.002f,0)*S(.362f,1,.298f)*S(sqrtf(hit)),tone*hit,3.35f);
        }
        // 微弱的未到达段与已曝光的轨迹位置相同。双程重合的静钟只画一次。
        int legs=m?4:1;
        for(int i=0;i<legs;i++){
            float a=i*lap,b=a+lap,stop=std::clamp(t,a,b);
            segment(c,"cs20_beam",root,photon(m,a),photon(m,stop),.019f,tone,1.04f+.29f*energy);
            segment(c,"cs20_beam",root,photon(m,stop),photon(m,b),.006f,tone*.29f,.52f);
            if(m&&t>b)c.show("cs20_point",root*P(photon(m,b))*S(.035f),ivory.c);
        }
        // 尾迹在反射时刻切开，两段都沿光速轨迹，避免从镜前抄近路。
        float reflection=floorf(t/lap)*lap;
        for(int j=0;j<12&&t>.031f*j;j++){
            float end=t-.031f*j,begin=std::max(0.f,end-.031f);
            float radius=.047f*powf(.928f,j);
            auto draw=[&](float a,float b,float scale){
                segment(c,"cs20_tail",root,photon(m,a),photon(m,b),radius*scale,tone*(1-.041f*j));
            };
            if(begin<reflection&&reflection<end){
                draw(end,reflection,1);draw(reflection,begin,.955f);
            }else draw(end,begin,1);
        }
        c.show("cs20_head",root*P(p)*S(.092f+.022f*flare),mix(tone,W,.46f),2.18f+energy);
    }
}
inline V clockEye(float p){return mix(V{-3.65f,1.995f,10.73f},V{1.46f,-1.19f,9.39f},sm(p));}
inline V clockAim(float p){return V{-.35f+.46f*sm(p),0,0};}

// 闵可夫斯基图采用 (x, ct, z)；y=±sqrt(x²+z²)。
// 下方锥体通过以 X 为轴的半周旋转实例化，所有边界与节拍独立。
inline V boundary(float angle,float r){return V{r*cosf(angle),r,r*sinf(angle)};}
inline V simult(float x,float z,bool boosted){return V{x,boosted?beta*x:0.f,z};}
inline void makeCones(Cast& c){
    Geo shell,vanes,grid,tilted,axes,front;
    int rays=56;
    for(int j=0;j<rays;j++){
        float a=tau*j/rays;
        auto p=[&](float r){return boundary(a,r);};
        bool principal=j%(rays/4)==0;
        shell.rod(p(.057f),p(4.64f),principal?.012f:.0039f,principal?ivory:blue,6,principal?1.78f:2.04f);
        // 叶状铝片沿母线生长，末端截断，不给顶点加盖。
        float end=5.67f+.87f*rnd(732+j),base=1.55f+.97f*rnd(518+j);
        V normal=unit(spin(a)-Y);
        // 交替长短的镀膜鳍片，折缝、切边和铆合处的采样点均由同一锥面求出。
        float width=j%4?.021f:.042f;
        float middle=base+.59f*(end-base);
        V l=boundary(a-.003f,base),r=boundary(a+.003f,base);
        V l1=boundary(a-width,middle),r1=boundary(a+width*.66f,middle+.24f);
        V l2=boundary(a-width*.84f,end-.48f),r2=boundary(a+width,end);
        shell.plane(l,r,r1,l1,normal,j%4?blue.shade(.81f):nickel);
        shell.plane(l1,r1,r2,l2,normal,j%4?night:blue);
        shell.rod(r1,r2,.018f,j%4?nickel:ivory,6,.62f);
        shell.rod(l1,l2,.019f,night,5);
        if(j%4==0){
            shell.rod(l,l1,.01f,cyan.light(.47f),5,1.48f);
            shell.rod(l1,r1,.012f,mirror,5);
            for(int k=0;k<7;k++){
                float x=middle+.37f+.11f*k;
                shell.plane(boundary(a-width*.7f,x),boundary(a+width*.58f,x+.167f),
                            boundary(a+width*.58f,x+.196f),boundary(a-width*.7f,x+.029f),normal,k%3?nickel:frost);
            }
        }
        shell.rod(p(4.64f),p(5.11f+.38f*(j%3)),.016f,j%4?nickel:ivory,5,.44f);
        for(int k=0;k<6;k++){
            float r=1.56f+k*.494f;
            float u=j%2?.0052f:.0108f;
            shell.plane(boundary(a-u,r),boundary(a+u,r),boundary(a+u,r+.054f),
                        boundary(a-u,r+.054f),normal,k%3?nickel:ivory.light(.55f));
        }
    }
    // 弯片按对数旋线分组编织，保留中央事件的负空间。
    for(int s:{-1,1})for(int i=0;i<12;i++){
        float angle=tau*i/12;
        auto seam=[&](float u,float shift=0.f){
            return boundary(angle+s*.734f*logf(1+u*4)+shift,.59f+u*4.524f);
        };
        vanes.curve([&](float u){return seam(u);},.0048f,i%3?blue:cyan.light(.57f),56,5,1.87f);
        if((s<0?i:i+1)%3)continue;
        vanes.patch([&](float u,float v){return seam(u,s*v*(.006f+.068f*u));},56,1,nickel.shade(.72f));
        vanes.curve([&](float u){return seam(u,s*(.006f+.068f*u));},.005f,mirror,56,5,2.53f);
    }
    // 收缩与扩张的波前在任意一帧都有 r=|ct|，断口依次对准二十八个光点。
    for(int j=0;j<28;j++){
        float a=tau*j/28;
        front.curve([=](float u){return spin(a+.006f+.206f*u);},.0018f,j%4?nickel:ivory,9,5);
        front.curve([=](float u){return spin(a+.013f+.108f*u)*.996f+Y*.004f;},.0009f,cyan.light(.61f),6,4);
    }
    for(bool boost:{false,true}){
        Geo& g=boost?tilted:grid;
        Paint tone=boost?vermilion:cyan;
        auto coord=[&](float x,float z){return simult(x,z,boost);};
        // 同一固有标尺的 x′ 刻度在 t′=0 截面有 x=γx′。
        float stepX=(boost?gammaV:1.f)*.325f;
        for(int j=-16;j<=16;j++){
            float x=j*stepX;
            if(fabsf(x)>5.26f||j==0)continue;
            float extent=3.97f+.331f*cosf(.6f*j);
            g.rod(coord(x,-extent),coord(x,extent),j%4?.004f:.011f,tone.light(.38f).shade(j%4?.32f:.65f),5);
            for(int s:{-1,1}){
                V a=coord(x,s*extent),b=coord(x,s*(extent+.441f));
                g.rod(a,b,.021f,j%4?nickel:frost,6,.31f);
                // 两套同时面都以同样的固有间距把薄片向画外伸出。
                if(fabsf(x)<1.2f)continue;
                float z=extent+.31f,reach=z+1.018f+2.141f*sq(x/5.26f);
                V n=unit(V{boost?-beta:0.f,1,0});
                V dx=coord(1,0)-coord(0,0);
                V frontEdge=coord(x,s*z),farEdge=coord(x,s*reach);
                g.plane(frontEdge-dx*.011f,farEdge-dx*.073f,farEdge+dx*.077f,frontEdge+dx*.011f,
                        n,j%4?blue.shade(.61f):nickel);
                g.rod(frontEdge,farEdge,.009f,j%4?nickel:tone.light(.89f),5,2.39f);
                for(int k=1;k<5;k++){
                    V p=coord(x,s*(reach-.168f*k));
                    g.rod(p-dx*.054f,p+dx*.054f,.01f,k%3?frost:tone,5);
                }
            }
        }
        for(int j=-10;j<=10;j++){
            float z=j*.361f;
            g.rod(coord(-5.22f,z),coord(5.22f,z),j?.005f:.016f,j?tone.light(.47f).shade(.33f):tone,6);
            if(j%2)for(int s:{-1,1}){
                float x=4.45f+.29f*cosf(.71f*j);
                V a=coord(s*x,z),b=coord(s*5.77f,z);
                V d=Z*.059f;
                g.plane(a-d*.09f,b-d,b+d,a+d*.09f,unit(cross(Z,a-b)),j%3?tone.light(.41f):nickel);
                V tip=coord(s*(7.69f+.317f*j),z);
                if(fabsf(tip.x)>6.1f){
                    g.rod(b,tip,.022f,nickel,6,.72f);
                    g.rod(b-d*.82f,tip-d*.82f,.011f,tone.light(.63f),6);
                }
            }
        }
        V v=V{boost?beta:0,1,0};
        axes.rod(v*(-5.21f),v*5.21f,.016f,tone,7);
        for(int j=-8;j<=8;j++)if(j){
            float u=j*.505f*(boost?gammaV:1);
            axes.rod(v*u-Z*.059f,v*u+Z*.059f,.011f,ivory,6);
        }
    }
    axes.rod(-Z*5.031f,Z*5.031f,.009f,frost,6);
    c.make("cs21_grid",std::move(grid));c.make("cs21_boost",std::move(tilted));
    c.make("cs21_generators",std::move(shell));c.make("cs21_weave",std::move(vanes));
    c.make("cs21_wavefront",std::move(front));
    c.make("cs21_axes",std::move(axes));lightTools(c,"cs21_");
}
inline void cones(Cast& c,T root,float phase,float energy){
    c.show("cs21_grid",root);c.show("cs21_boost",root);c.show("cs21_axes",root);
    float ct=mix(-4.58f,4.58f,sat(phase));
    for(int s:{-1,1}){
        T t=root*RX(s<0?piF:0);
        c.show("cs21_generators",t);c.show("cs21_weave",t);
    }
    if(fabsf(ct)>.074f)c.show("cs21_wavefront",root*P(0,ct,0)*RX(ct>0?piF:0)*S(fabsf(ct)),W,.68f+.41f*energy);
    // 自过去锥向原点汇聚，然后沿相反母线离开。颜色变化只作用于光点。
    for(int j=0;j<28;j++){
        float a=j*tau/28;
        V v=spin(a)+Y;
        c.show("cs21_point",root*P(v*ct)*S(.026f+.023f*energy),ivory.c,1.21f+energy);
        segment(c,"cs21_beam",root,v*ct,v*(ct-.28f),.007f,ivory.c);
    }
    c.show("cs21_point",root*S(.087f+.061f*sm(.58f,0,fabsf(ct))),ivory.c,2.6f+energy);
}
inline V coneEye(float p){
    float t=sm(p),a=mix(-.916f,.30f,t);
    return V{11.82f*sinf(a),mix(3.73f,-1.81f,t),11.82f*cosf(a)};
}
inline V coneAim(float p){return Y*mix(-.281f,.281f,sm(p));}

// 候选轨迹围绕同一条平滑中轴收束三次，纵深始终严格单调。
// 飞行机位在空出的中轴附近，方位和曲率都由同一参数产生。
inline V spine(float u){
    return V{2.13f*sinf(tau*(1.43f*u-.16f))+.407f*sinf(3.73f*tau*u),
        1.27f*cosf(tau*(1.93f*u+.119f)),18-68*u};
}
inline float spread(float u){
    auto fall=[&](float x,float h){return sm(0,h,fabsf(u-x));};
    return fall(.249f,.172f)*fall(.583f,.202f)*fall(.899f,.168f);
}
inline float twist(float u){return tau*(.92f*u+.094f*sinf(2.17f*tau*u));}
inline V activePath(float u){
    float a=twist(u)+1.231f+.224f*cosf(3*tau*u);
    return spine(u)+polar(a)*(.361f+.995f*spread(u));
}
inline V possible(int id,float u){
    int family=id/8,twig=id%8;
    float width=spread(u),j=twig-3.5f;
    float a=twist(u)+tau*family/11+.034f*j+
            width*(.774f*sinf(2.487f*tau*u+family*.897f)+.29f*sinf(4.57f*tau*u+.47f*twig));
    float r=.771f+.029f*twig+width*(2.126f+2.787f*rnd(207+family)+
            .317f*j+1.013f*cosf(2.83f*tau*u+family*.521f));
    return spine(u)+polar(a)*r;
}
inline float flight(float phase){return .028f+.82f*sat(phase);}
inline V pathEye(float phase){
    float u=flight(phase);
    return spine(u)+polar(twist(u)-1.415f)*.19f;
}
inline V pathAim(float phase){
    float u=flight(phase)+.067f;
    return mix(spine(u),activePath(u),.56f);
}
inline void makePaths(Cast& c){
    Geo silk,tags,live;
    constexpr int n=224;
    for(int id=0;id<88;id++){
        float size=(id%8==1?.067f:.012f+.022f*rnd(id+439));
        Paint mat=id%8==1?frost:id%7==0?ivory.light(.61f):id%4==0?cyan.light(.61f):blue;
        Paint edge=id%8==1?cyan.light(.49f):id%5?nickel:ivory.light(.63f);
        uint32_t prev=0;
        for(int j=0;j<=n;j++){
            float u=float(j)/n;
            V p=possible(id,u),d=unit(possible(id,u+.0003f)-possible(id,u-.0003f));
            V out=unit(p-spine(u));
            V across=unit(cross(d,out)),normal=unit(cross(d,across));
            float w=size*(.37f+.58f*spread(u));
            auto k=silk.vert(p-across*w,normal,mat,u,0);
            silk.vert(p+normal*(.11f*w),unit(normal-.28f*across),edge,u,.56f);
            silk.vert(p+across*w,normal,mat,u,1);
            // 其余线保留间断，当前线从头至尾只有一条。
            if(j&&(j+id*3)%19!=0){
                silk.quad(prev,k,k+1,prev+1);
                silk.quad(prev+1,k+1,k+2,prev+2);
            }
            prev=k;
            if(j>3&&j<n-3&&(j+id*5)%17==0){
                V up=-normal;
                V mark=p+up*.007f;
                float h=(.076f+.26f*rnd(id*256+j))*(.375f+.625f*spread(u));
                float l=.12f+.275f*rnd(id*127+j);
                V a=mark-d*l,b=mark+d*l;
                tags.plane(a,b,b+up*h,a+up*(h*.312f),across,id%3?nickel:blue);
                tags.plane(a+up*(h*.312f),b+up*h,b+up*h+across*.039f,
                           a+up*(h*.312f)+across*.02f,up,id%7?frost:ivory);
                if(id%3==0)tags.rod(b+up*h,b+up*(h+.118f),.013f,ivory,4);
                if(id%8==1){
                    // 间断缎带边缘的半透明感来自侧面细缝与金属包边，不另加实线。
                    tags.plane(a+up*.009f,a+up*(h*.312f),a+up*(h*.312f)+across*.02f,
                               a+across*.02f+up*.009f,-d,frost);
                    for(int i=0;i<5;i++){
                        float t=.21f+i*.14f;
                        V foot=mix(a,b,t)+across*.008f,tip=foot+up*(h*mix(.312f,1.f,t)*.89f);
                        tags.plane(foot,tip,tip+d*.009f,foot+d*.009f,across,i%3?nickel:ivory.light(.41f));
                    }
                }
            }
        }
    }
    // 当前线用同一个连续的折面截带。外缘薄，中央有细窄脊线，转弯时露出暗红背折。
    // 以中轴为参照构造截面，机位移动不会使这条带子转向镜头。
    constexpr int steps=896;
    for(int j=0;j<=steps;j++){
        float u=float(j)/steps;
        V p=activePath(u),d=unit(activePath(u+.0002f)-activePath(u-.0002f));
        V side=unit(cross(d,p-spine(u))),n=unit(cross(d,side));
        float w=.0095f+.008f*spread(u);
        uint32_t k=live.vert(p-side*w,unit(n-side*.31f),vermilion.light(1.3f),u,0);
        live.vert(p-side*(w*.79f)+n*.001f,n,vermilion.light(.71f),u,.105f);
        live.vert(p-side*(w*.69f)+n*.001f,n,night,u,.155f);
        live.vert(p-side*(w*.39f)+n*.002f,n,night,u,.305f);
        live.vert(p-side*(w*.36f)+n*.002f,n,vermilion.light(2.27f),u,.32f);
        live.vert(p+n*.004f,n,vermilion.light(2.21f),u,.5f);
        live.vert(p+side*(w*.28f)+n*.003f,n,ivory.light(1.98f),u,.64f);
        live.vert(p+side*(w*.39f)+n*.002f,n,vermilion.light(2.26f),u,.695f);
        live.vert(p+side*w,unit(n+side*.32f),vermilion.light(.48f),u,1);
        live.vert(p-n*.003f,-n,vermilion.shade(.71f),u,.5f);
        if(j)for(int i=0;i<10;i++)live.quad(k-10+i,k+i,k+(i+1)%10,k-10+(i+1)%10);
    }
    c.make("cs23_ribbons",std::move(silk));c.make("cs23_tabs",std::move(tags));
    c.make("cs23_current",std::move(live));lightTools(c,"cs23_");
}
inline void paths(Cast& c,T root,float phase,float energy){
    c.show("cs23_ribbons",root);c.show("cs23_tabs",root);
    c.show("cs23_current",root,W,.89f+energy*.53f);
    float u=flight(phase)+.061f;
    for(int j=0;j<12;j++){
        float a=u-j*.00097f;
        V p=activePath(a),dir=activePath(a+.0002f)-activePath(a-.0002f);
        float r=(.071f+.025f*energy)*sq(1-.073f*j);
        c.show("cs23_point",root*P(p)*face(dir)*S(r,r,.112f),
               mix(ivory.c,vermilion.c,sm(0,3,j)),1.63f+energy);
    }
}
inline void build(Cast& c){makeClocks(c);makeCones(c);makePaths(c);}
} // namespace causality
