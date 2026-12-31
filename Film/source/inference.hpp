#pragma once
#include "palette.hpp"

// 三种读出，各自保留静态几何。瞬态只改变发光和执行器，不能倒改样本、权重或因果顺序。
namespace infer {
using pigment::navy;
using pigment::alu;
using pigment::ink;
using pigment::iris;
using pigment::vermilion;
const V frost=rgb(0xc0f7ff), signal=rgb(0xff402d);
const Paint ceramic{rgb(0xd2e5ec),.31f,.18f,0,Porcelain},
    enamel{rgb(0x1b3a56),.21f,.46f,0,Shell}, lens{rgb(0x79cdf4),.16f,.14f,0,24};
// 局部 z 指向前端。短切面将光粒分成晶尖、折边与暗部，近景保留棱线。
inline void pulse(Geo& g){
    for(int i=0;i<8;i++){
        V p=polar(tau*i/8),q=polar(tau*(i+1)/8);
        V a=p*.84f,b=q*.84f;
        V l=p*.36f+Z*.73f,r=q*.36f+Z*.73f;
        V x=p*.74f-Z*.15f,y=q*.74f-Z*.15f;
        V u=p*.21f-Z*1.86f,v=q*.21f-Z*1.86f;
        g.facet(l,r,Z*1.32f,lit(W,1.28f),p);
        g.facet(a,b,r,lit(W,i%2?.082f:.44f),p);
        g.facet(a,r,l,lit(W,i%2?.51f:.16f),p);
        g.plane(a,b,y,x,unit(p+q-Z*.92f),lit(W,.81f));
        g.facet(u,v,y,lit(W,i%2?.16f:.072f),p);
        g.facet(u,y,x,lit(W,i%2?.054f:.24f),p);
        g.facet(v,u,-Z*3.8f,lit(W,.68f),p);
        if(i%2==0)g.facet(a+Z*.018f,l+p*.183f,x+p*.232f,alu,p);
    }
}

// 17　两片向内卷的读写面。u 与圆柱中心线的弧长成正比。
constexpr int intervals=48;
inline bool recorded(int j){return j<21||j>24;}
inline T carrier(float u){
    float a=(u-.5f)*2.14f;
    return P(4.5f*sinf(a),0,4.5f*cosf(a)-3.44f)*RY(a)*RX(.73f*sinf(tau*u+.51f)-.14f);
}
inline T rail(int channel,float u){return carrier(u)*P(0,channel?-.84f:.84f,0);}
inline float scanTime(float u){return .04f+.76f*u;}
inline float scanAt(float phase){return ramp(.04f,.8f,phase)-.75f*sm(.824f,1,phase);}
inline float wave(int channel,float u,float phase){
    float t=u-channel*.087f*sm(.19f,.85f,phase);
    float a=.047f*sinf(17*tau*t)+.029f*sinf(26*tau*t+.32f);
    for(float k:{.09f,.274f,.458f,.616f,.813f,.919f}){
        float d=(t-k)*93.f;
        a+=(.39f+.18f*sinf(k*11))*(expf(-sq(d))-.58f*expf(-sq((d-1.64f)*.66f)));
    }
    return a;
}
inline V samplePoint(int channel,float u,float phase){
    return rail(channel,u).pt({0,wave(channel,u,phase),.145f});
}
inline void buildSample(Cast& c){
    Geo ribs,film,dot,trace,pickup,peg,jaw;
    for(int h=0;h<2;h++){
        float side=h?-1:1;
        auto edge=[=](float u){return rail(h,u)*P(0,side*.64f,-.053f);};
        for(float y:{-.048f,.044f}){
            ribs.curve([=](float u){return edge(u).pt({0,y,0});},.028f,alu,120,8);
        }
        ribs.curve([=](float u){return edge(u).pt({0,0,-.088f});},.076f,navy,120,8);
        ribs.curve([=](float u){return rail(h,u).pt({0,0,-.021f});},.009f,iris,120,6);
        // 导轨的背面是一组错开深度的带状簧片，距离取样面越远，片距越开。
        for(int k=0;k<3;k++){
            float y=side*(.08f+.158f*k),z=-.41f-.43f*k;
            for(float offset:{-.056f,.056f})
                ribs.curve([=](float u){return edge(u).pt({0,y+offset,z});},.012f,k==1?alu:enamel,96,6);
        }
        for(int j=0;j<=intervals;j++){
            float u=float(j)/intervals;
            auto e=edge(u);
            bool major=j%4==0;
            // 刻线不断，缺口处刻意没有存储触片。
            ribs.box(e*P(0,-side*.07f,.038f),{major?.024f:.011f,major?.24f:.138f,.012f},major?ceramic:alu);
            ribs.box(e*P(0,0,-.104f),{.093f,.166f,.205f},major?enamel:ink,.018f);
            if(major){
                ribs.box(e*P(0,side*.056f,-.075f),{.189f,.077f,.264f},ceramic,.014f);
                ribs.box(e*P(0,side*.1f,-.091f),{.046f,.016f,.152f},vermilion);
                T support=e*P(0,0,-.18f)*RX(.35f*side);
                ribs.box(support*P(0,0,-.693f),{.154f,.083f,1.422f},navy,.01f);
                ribs.box(support*P(.069f,side*.041f,-.698f),{.022f,.012f,1.364f},alu);
                for(int k=0;k<3;k++){
                    T foot=e*P(0,side*(.08f+.158f*k),-.41f-.43f*k);
                    ribs.box(foot,{.186f,.175f,.077f},enamel,.013f);
                    ribs.box(foot*P(0,side*.093f,0),{.051f,.02f,.061f},k?alu:ceramic);
                }
            }
            if(recorded(j)){
                ribs.box(rail(h,u)*P(0,0,.006f),{.076f,.061f,.025f},navy);
                ribs.box(rail(h,u)*P(0,0,.022f),{.039f,.031f,.01f},alu);
                // 光栅只长在有存储触片的段上，孔带下方可以透出后侧的导线。
                T contact=e*P(0,-side*.161f,-.03f);
                ribs.box(contact,{.112f,.082f,.035f},ink);
                ribs.box(contact*P(0,0,.021f),{.074f,.054f,.017f},alu);
                for(float d:{-.046f,.046f})
                    ribs.box(e*P(d,-side*.348f,-.058f),{.009f,.318f,.012f},enamel);
            }
            if(j==intervals||!recorded(j)||!recorded(j+1))continue;
            T a=rail(h,u+.001f),b=rail(h,u+1.f/intervals-.001f);
            V l={0,-.61f,-.038f},r={0,.61f,-.038f};
            film.plane(a.pt(l),b.pt(l),b.pt(r),a.pt(r),unit(a.z+b.z),lens);
            ribs.line(a.pt(l),a.pt(r),.006f,.007f,enamel);
        }
    }
    // 双面取样头，前后两道夹片之间留出通道。
    pickup.box(P(0,0,-.265f),{.114f,1.49f,.104f},navy,.012f);
    for(float s:{-1.f,1.f}){
        pickup.box(P(0,s*.68f,.036f),{.141f,.1f,.65f},ceramic,.016f);
        pickup.box(P(0,s*.593f,.34f),{.087f,.18f,.079f},vermilion,.013f);
        T yoke=RX(s<0?piF:0);
        pickup.box(P(.008f,s*.68f,-.201f),{.242f,.216f,.211f},enamel,.021f);
        pickup.box(P(.028f,s*.68f,.263f),{.194f,.143f,.098f},alu,.013f);
        pickup.box(P(.056f,s*.643f,.334f),{.17f,.034f,.088f},ink,.009f);
        for(float d:{-1.f,1.f}){
            T axle=P(d*.123f,s*.685f,-.2f)*RY(piF*d*.5f);
            pickup.ring(axle,.028f,.083f,.042f,alu,16,.004f);
            pickup.ring(axle*P(0,0,.022f),.019f,.049f,.018f,navy,12);
            pickup.box(P(d*.079f,s*.68f,.021f),{.021f,.048f,.301f},navy);
        }
        for(int j=0;j<5;j++)
            pickup.box(P(.027f,s*.732f,.019f+j*.036f),{.072f,.011f,.014f},ink);
        pickup.curve([=](float u){return V{.099f+.142f*sinf(piF*u),s*(.68f-.151f*sinf(piF*u)),mix(-.217f,.242f,u)};},
                     .017f,ink,16,7);
        pickup.rod(yoke.pt({0,.486f,.34f*s}),yoke.pt({0,.577f,.34f*s}),.025f,alu,10);
    }
    pickup.box(P(0,0,.34f),{.009f,1.12f,.011f},lit(frost,1));
    jaw.box(P(0,0,.34f),{.108f,.052f,.108f},navy,.011f);
    jaw.box(P(0,-.024f,.34f),{.074f,.024f,.067f},alu,.006f);
    jaw.box(P(0,-.045f,.34f),{.024f,.021f,.036f},lit(W,1));
    jaw.box(P(0,0,.399f),{.07f,.013f,.013f},lit(W,.73f));
    dot.extrude({{-.062f,0},{0,-.078f},{.062f,0},{0,.078f}},T{},.055f,alu);
    dot.box(P(0,0,.041f)*RZ(piF*.25f),{.056f,.056f,.033f},lit(W,1),.006f);
    trace.rod(-Z*.5f,Z*.5f,.012f,lit(W,1),8);
    peg.block(O,{.023f,.026f,1},lit(W,1));
    c.make("in17_ribs",std::move(ribs));c.make("~in17_film",std::move(film));
    c.make("in17_peg",std::move(peg));c.make("in17_dot",std::move(dot));
    c.make("in17_pickup",std::move(pickup));c.make("in17_wave",std::move(trace));
    c.make("in17_jaw",std::move(jaw));
}
inline void sample(Cast& c,T root,float phase,float energy){
    c.show("in17_ribs",root);c.show("~in17_film",root);
    float u0=scanAt(phase);
    for(int h=0;h<2;h++){
        V hue=h?signal:ice;
        c.show("in17_pickup",root*rail(h,u0),W,1.7f+energy*2);
        // 回读经过空缺的一段时，夹片不压合。样本位置由 scanTime 锁存。
        float click=recorded(int(roundf(u0*intervals)))?sq(sat(1-2*fabsf(u0*intervals-roundf(u0*intervals)))):0;
        for(float s:{-1.f,1.f})
            c.show("in17_jaw",root*rail(h,u0)*P(0,s*(.521f-.046f*click),0)*RZ(s<0?piF:0),hue,.81f+2.4f*click);
        V a=samplePoint(h,0,phase);
        for(int i=1;i<=intervals*12;i++){
            float u=i/(12.f*intervals);
            V b=samplePoint(h,u,phase),d=unit(b-a)*.005f;
            c.show("in17_wave",root*between(a-d,b+d),hue,.85f+energy+2*expf(-sq(21*(u-u0))));
            a=b;
        }
        for(int j=0;j<=intervals;j++){
            float u=float(j)/intervals,t=scanTime(u);
            if(!recorded(j)||phase<t)continue;
            float f=sm(0,.024f,phase-t),hot=expf(-sq(24*(phase-t)))+sm(.82f,.88f,phase)*expf(-sq(26*(u-u0)));
            // 取样时锁存，之后读头回扫也不跟着波峰漂移。
            T base=rail(h,u);
            V p=base.pt({0,wave(h,u,t),.145f}),q=base.pt({0,0,.019f});
            c.show("in17_dot",root*P(p)*T{base.x,base.y,base.z}*S(.14f+.86f*f+.28f*hot*energy),mix(hue,W,.28f),1.5f+4*hot);
            c.show("in17_peg",root*between(q,p),hue,.46f+hot*2+energy*.25f);
        }
    }
}

// 18　5 → 7 → 3，权重按目标神经元逐行排列。
constexpr float input[5]={.75f,.32f,1,.14f,.56f};
constexpr float w1[7][5]={
    {-.45f,.63f,.1f,-.21f,-.35f},{.86f,.46f,.25f,-.48f,.16f},
    {.17f,-.43f,-.71f,.29f,.2f},{.24f,-.28f,1.19f,.16f,.46f},
    {-.31f,.79f,-.64f,.13f,-.57f},{.32f,-.18f,.23f,-.29f,.77f},
    {-.21f,-.52f,.34f,.23f,-.81f}};
constexpr float b1[7]={.07f,-.13f,.11f,-.03f,.12f,.05f,-.02f};
constexpr float w2[3][7]={
    {-.22f,.76f,-.47f,.22f,.36f,-.42f,.81f},
    {.42f,.22f,-.39f,1.07f,-.77f,.16f,.25f},
    {-.21f,.46f,.24f,-.72f,.13f,.52f,-.81f}};
constexpr float b2[3]={-.02f,.08f,-.08f};
struct Response{
    float hidden[7]{},output[3]{};
    constexpr Response(){
        auto relu=[](auto& a,auto& w,float b){
            for(int i=0;i<std::size(a);i++)b+=a[i]*w[i];
            return std::max(0.f,b);
        };
        for(int i=0;i<7;i++)hidden[i]=relu(input,w1[i],b1[i]);
        for(int i=0;i<3;i++)output[i]=relu(hidden,w2[i],b2[i]);
    }
};
constexpr Response response;
inline V soma(int layer,int i){
    float r=i-(layer==0?2.f:layer==1?3.f:1.f);
    if(layer==0)return V{-3.65f+.084f*r*r,-.78f*r,-.64f+.55f*r};
    if(layer==1)return V{-.04f-.085f*r*r,-.64f*r,1.03f-.26f*r*r};
    return V{3.62f-.21f*r*r,-1.15f*r,-.68f*r-.24f};
}
inline float weight(int layer,int i,int j){return layer?w2[j][i]:w1[j][i];}
inline V axon(int layer,int i,int j,float u){
    V a=soma(layer,i),b=soma(layer+1,j);
    // 导线在结点处分束。相邻导线经过不同的深度，给正中的轴突留出跟拍通道。
    float fan=(j-(layer?1:3))*.091f;
    float branch=(i-(layer?3:2))*.115f;
    float lift=weight(layer,i,j)>0?.11f:-.36f;
    return mix(a,b,sm(u))+(b-a)*V{u-sm(u),0,0}
        +V{0,-mix(fan,branch,u),lift-fabsf(fan+branch)}*sinf(piF*u);
}
inline float fired(int layer,float phase){return layer?ramp(.51f,.93f,phase):ramp(.04f,.46f,phase);}
inline V follow(float phase){
    return phase<.5f?axon(0,2,3,fired(0,phase)):axon(1,3,1,fired(1,phase));
}
inline T socket(int layer,int i){
    return P(soma(layer,i))*rot(.16f*(i-2),-.29f+.24f*layer,.31f+.72f*i)*S(layer==2?1.4f:1.f);
}
inline void buildNetwork(Cast& c){
    Geo shell,crystal,cell,fire,links,flight,shutter;
    // 斜切陶瓷座。正反两片弹簧衔铁沿滑槽分离，阈值下只露一条缝。
    const vector<V2> blank={{-.17f,-.212f},{.087f,-.212f},{.173f,-.116f},
                            {.173f,.212f},{-.086f,.212f},{-.17f,.118f}};
    shell.extrude(blank,P(0,0,-.112f)*S(1.04f,1.06f,1),.146f,enamel);
    shell.extrude(blank,P(0,0,-.027f),.036f,alu);
    shell.extrude(blank,P(0,0,.036f)*S(.967f,.978f,1),.097f,ink);
    shell.block({0,0,.085f},{.184f,.326f,.042f},navy,.009f);
    for(float side:{-1.f,1.f}){
        T half=RZ(side<0?piF:0);
        shell.box(half*P(.147f,.043f,.088f),{.067f,.318f,.038f},ceramic,.008f);
        shell.box(half*P(.123f,.135f,.113f),{.025f,.092f,.019f},alu,.005f);
        shell.box(half*P(.147f,-.057f,.109f),{.025f,.071f,.011f},ink);
        shell.box(half*P(.106f,-.127f,.078f)*RZ(.72f),{.038f,.142f,.056f},alu,.006f);
        shell.box(half*P(0,-.168f,.103f),{.165f,.056f,.057f},enamel,.009f);
        shell.box(half*P(.042f,-.17f,.138f),{.076f,.026f,.017f},side>0?vermilion:ceramic);
        shell.rod(half.pt({-.104f,.11f,.168f}),half.pt({.145f,.11f,.168f}),.012f,alu,8);
        for(int j=0;j<5;j++){
            T pin=half*P(.171f,.136f-.056f*j,-.094f);
            shell.box(pin,{.102f,.035f,.112f},j==4?vermilion:navy,.006f);
            shell.box(pin*P(.032f,0,.061f),{.038f,.029f,.018f},alu);
        }
        for(int j=0;j<3;j++)shell.box(half*P(.162f,.186f,.009f-.051f*j),
            {.035f,.067f,.022f},j?alu:ceramic);
    }
    shutter.extrude({{0,-.118f},{.052f,-.081f},{.052f,.125f},{0,.125f}},P(0,0,.196f),.039f,ceramic);
    shutter.block({.005f,.012f,.22f},{.011f,.189f,.01f},alu);
    shutter.block({.026f,.108f,.175f},{.066f,.043f,.073f},enamel,.006f);
    for(int j=0;j<3;j++)shutter.box(P(.031f,.069f-j*.026f,.217f)*RZ(.44f),{.029f,.008f,.004f},ink);
    crystal.box(P(.003f,0,.13f),{.209f,.255f,.037f},lens,.013f);
    cell.box(P(0,0,.159f),{.116f,.201f,.016f},lit(W,1.43f),.004f);
    for(float side:{-1.f,1.f}){
        cell.block({side*.067f,0,.156f},{.009f,.164f,.011f},lit(W,.6f));
        cell.block({side*.178f,0,-.03f},{.012f,.223f,.018f},lit(W,.64f));
    }
    pulse(fire);
    for(int l=0;l<2;l++)for(int i=0;i<(l?7:5);i++)for(int j=0;j<(l?3:7);j++){
        float w=weight(l,i,j),r=.007f+.025f*fabsf(w);
        auto path=[&](float u){return axon(l,i,j,u);};
        links.curve(path,r,w>0?iris:enamel,26,6);
        // 绝缘套管独立于内部光路，抑制支路保留暗红袖标。
        for(float end:{0.f,1.f}){
            float sign=end?-1:1;
            V a=path(end+.051f*sign),b=path(end+.084f*sign),d=path(end+.093f*sign);
            links.rod(a,b,r*2.21f,navy,8,.78f);
            links.rod(b,d,r*1.77f,w>0?alu:vermilion,8,.57f);
        }
    }
    // 主路径有独立的半剖导管和定间距卡箍，留出镜头侧的开口。
    for(int l=0;l<2;l++){
        auto path=[&](float u){return l?axon(1,3,1,u):axon(0,2,3,u);};
        auto seat=[&](float u){return P(path(u))*face(path(u+.001f)-path(u-.001f));};
        for(int j=0;j<5;j++){
            float t=.158f+j*.164f;
            T t0=seat(t);
            flight.ring(t0,.094f,.117f,.039f,j==2?ceramic:alu,14,.005f,-1.41f,2.82f);
            flight.box(t0*P(.125f,0,0),{.04f,.032f,.106f},j==2?vermilion:navy,.006f);
        }
        for(float s:{-1.f,1.f})
            flight.curve([&](float t){return seat(.12f+.73f*t).pt({.026f,s*.096f,0});},.008f,alu,26,6);
    }
    // 三座纵向背板伸出画外。每块陶瓷基片用不同长度的叉形悬臂固定，
    // 支路的线束从插座背面收进槽里，中央轴突的前方不放横梁。
    for(int layer=0;layer<3;layer++){
        int n=layer==0?5:layer==1?7:3;
        float side=layer==0?-1:1;
        T rack=P((layer-1)*4.76f,0,-3.19f-.43f*layer)*RZ((layer-1)*.16f)*RY(-side*.39f);
        for(float s:{-1.f,1.f}){
            links.box(rack*P(s*.167f,0,0),{.069f,13.f,.52f},navy,.014f);
            links.box(rack*P(s*.161f,0,.276f),{.061f,13.f,.034f},alu.shade(.54f));
        }
        for(int k=-12;k<=12;k++){
            links.box(rack*P(0,k*.49f,-.15f),{.446f,.06f,.162f},enamel);
            if(k%3==0)links.box(rack*P(-side*.17f,k*.49f,.297f),{.084f,.127f,.039f},ceramic);
        }
        for(int i=0;i<n;i++){
            V a=soma(layer,i);
            T contact=socket(layer,i);
            V joint=contact.pt({0,0,-.35f}),b=rack.pt({0,1.68f*a.y,.112f});
            links.box(contact*P(0,0,-.274f),{.254f,.296f,.21f},navy,.021f);
            links.box(contact*P(0,0,-.232f),{.279f,.337f,.061f},alu,.007f);
            T cradle=P(b)*face(joint-b);
            float span=len(joint-b);
            links.box(cradle,{.422f,.322f,.374f},enamel,.019f);
            for(float s:{-1.f,1.f}){
                links.box(cradle*P(s*.092f,0,span*.5f),{.04f,.138f,span},navy,.006f);
                links.box(cradle*P(s*.092f,.075f,span*.5f),{.041f,.014f,span},alu);
            }
            for(int j=1;j<=5;j++){
                T saddle=cradle*P(0,0,span*j/6);
                links.box(saddle,{.258f,.189f,.064f},j==5?ceramic:enamel,.009f);
                links.box(saddle*P(.103f,.074f,.041f),{.033f,.034f,.02f},j==5?vermilion:alu);
            }
            for(int j=-1;j<=1;j++){
                V lead=V{.04f*j,0,0};
                links.curve([&](float t){return mix(b,joint,t)+cradle.v(lead)-Y*(.37f*sinf(piF*t));},
                            .013f,j?ink:alu,14,5);
            }
        }
    }
    c.make("in18_shutter",std::move(shutter));
    c.make("in18_shell",std::move(shell));c.make("~in18_cover",std::move(crystal));
    c.make("in18_cell",std::move(cell));c.make("in18_fire",std::move(fire));
    c.make("in18_links",std::move(links));c.make("in18_flight",std::move(flight));
}
inline void network(Cast& c,T root,float phase,float energy){
    c.show("in18_links",root);c.show("in18_flight",root);
    for(int l=0;l<3;l++){
        float when=l==0?.02f:l==1?.46f:.93f;
        float hot=expf(-sq((phase-when)*19));
        for(int i=0;i<(l==0?5:l==1?7:3);i++){
            float value=l==0?input[i]:l==1?response.hidden[i]:response.output[i];
            float active=sm(when-.025f,when+.025f,phase)*value;
            T t=root*socket(l,i);
            c.show("in18_shell",t);
            c.show("~in18_cover",t);
            float travel=.004f+.058f*sat(.82f*active)+.016f*hot*sat(active)*energy;
            for(float a:{0.f,piF})c.show("in18_shutter",t*RZ(a)*P(travel,0,0));
            c.show("in18_cell",t*P(0,0,.007f*sat(active)*hot),
                mix(rgb(0x183149),l==2?signal:frost,sat(active*2)),.024f+active*(1.06f+hot*2.4f+.45f*energy));
            if(l==2||value==0)continue;
            float u=fired(l,phase);
            if(u<=0||u>=1)continue;
            for(int j=0;j<(l?3:7);j++){
                float v=weight(l,i,j)*value,r=.016f+.042f*sqrtf(fabsf(v));
                V p=axon(l,i,j,u),dir=axon(l,i,j,u+.002f)-axon(l,i,j,u-.002f);
                c.show("in18_fire",root*P(p)*face(dir)*S(r,r,.058f+.036f*energy),
                    v>0?frost:signal,1.5f+fabsf(v)*(2+energy));
            }
        }
    }
}

// 19　七个位置的一次单头注意力。输入为投影后的向量，维数 3。
// 位置按从左到右、从上到下编号，j>i 从来不参与 softmax。
constexpr int tokens=7;
constexpr V queries[tokens]={{1,1,-1},{2,-1,1},{-1,2,1},{-2,1,1},{1,1,-2},{1,-2,1},{-1,2,1}};
constexpr V keys[tokens]={{2,0,-1},{1,-1,1},{-1,2,1},{-1,1,-1},{1,1,-2},{-1,-2,1},{0,1,1}};
constexpr V values[tokens]={{.2f,.84f,.51f},{1,.12f,.35f},{.32f,.71f,1},{.24f,1,.33f},
    {.9f,.23f,.55f},{.67f,.5f,.17f},{.48f,.38f,.88f}};
struct Scores{
    float alpha[tokens][tokens]{};
    V output[tokens]{};
    int best[tokens]{};
    Scores(){
        for(int i=0;i<tokens;i++){
            float total=0;
            for(int j=0;j<=i;j++){
                alpha[i][j]=dot(queries[i],keys[j])/sqrtf(3);
                if(alpha[i][j]>alpha[i][best[i]])best[i]=j;
            }
            float top=alpha[i][best[i]];
            for(int j=0;j<=i;j++)total+=alpha[i][j]=expf(alpha[i][j]-top);
            for(int j=0;j<=i;j++)output[i]+=values[j]*(alpha[i][j]/=total);
        }
    }
};
inline const Scores attentionMap;
inline float column(int j){return -.53f+(j-3)*.682f;}
inline T page(int row){return P(.054f*(row-3),1.115f-.51f*row,.259f*(row-3))*RX(-.32f);}
inline V queryPort(int i){return page(i).pt({-3.47f,0,0});}
inline V valuePort(int i){return page(i).pt({3.29f,0,0});}
inline V slot(int i,int j){return page(i).pt({column(j),0,.065f+.216f*attentionMap.alpha[i][j]});}
inline V flightPoint(int i,int j,float t){
    V a=slot(i,j),b=valuePort(i)+page(i).z*.078f;
    float weight=attentionMap.alpha[i][j];
    return mix(a,b,t)+page(i).z*((.22f+weight*.84f)*sinf(piF*t));
}
inline float rowTime(int i){return .015f+.093f*i;}
inline float transport(int i,float phase){return ramp(rowTime(i)+.077f,rowTime(i)+.398f,phase);}
inline V readout(float phase){
    int last=tokens-1;
    return flightPoint(last,attentionMap.best[last],transport(last,phase));
}
inline void buildAttention(Cast& c){
    Geo plate,housing,symbol,sink,facet,ray,trail,tab,reed;
    // 相同的切口编码位置，让查询和键能按纹理对应。
    auto mark=[&](T base,int i,V q){
        symbol.box(base*P(0,0,-.093f),{.562f,.37f,.257f},navy,.026f);
        symbol.box(base*P(0,0,-.197f),{.59f,.402f,.054f},alu,.012f);
        for(float s:{-1.f,1.f}){
            symbol.box(base*P(s*.234f,-.009f,.038f),{.074f,.334f,.157f},ceramic,.011f);
            symbol.box(base*P(s*.234f,-.073f,.119f),{.044f,.093f,.013f},ink);
        }
        for(int k=0;k<3;k++){
            T pin=base*P(.123f*(k-1),0,0);
            symbol.box(pin*P(0,-.134f,.056f),{.082f,.036f,.068f},(i+1)&(1<<k)?alu:ink);
            symbol.rod(pin.pt({0,-.1f,.068f}),pin.pt({0,.154f,.068f}),.028f,alu,8);
            symbol.box(pin*P(0,.027f+.044f*q[k],.073f),{.087f,.057f,.096f},q[k]>0?iris:q[k]<0?vermilion:enamel,.009f);
        }
    };
    for(int i=0;i<tokens;i++){
        T row=page(i);
        float start=-3.22f,stop=column(i)+.317f;
        // 下三角由实体玻璃的切口决定。右上方没有虚拟或暗藏的候选。
        plate.box(row*P((start+stop)*.5f,0,-.046f),{stop-start,.398f,.074f},lens,.013f);
        // 右端挡块处截断陶瓷滑道，各行取值槽只能装入已知的列。
        for(float s:{-1.f,1.f}){
            housing.box(row*P((start+stop)*.5f,s*.194f,-.218f),{stop-start,.065f,.224f},enamel,.011f);
            housing.box(row*P((start+stop)*.5f,s*.205f,-.088f),{stop-start,.032f,.04f},alu);
        }
        housing.box(row*P(stop,.003f,-.127f),{.056f,.457f,.424f},ceramic,.009f);
        housing.box(row*P(stop,.003f,.086f),{.04f,.092f,.012f},vermilion);
        mark(row*P(-3.47f,0,0),i,queries[i]);
        // 查询的三路输入沿裸露铜排从画外弯入卡座。导线和末端插头均藏在光路后面。
        for(int k=-1;k<=1;k++){
            V a=row.pt({-3.47f,k*.084f,-.213f});
            auto lead=[=](float u){
                return a+V{-3.29f*u*u, (.66f-.18f*i)*u, -1.29f*sinf(u*2.38f)-.48f*u};
            };
            housing.curve(lead,k?.031f:.047f,k?enamel:alu.shade(.6f),24,7);
            V b=lead(.208f);
            housing.rod(b,lead(.277f),.049f,ink,8);
        }
        T key=P(column(i)-.162f,1.802f,-.847f)*RX(-.32f)*RY(-.31f);
        mark(key,i,keys[i]);
        // 同一玻璃切片的背部是值，前部是键。三个通道的长度与取值成正比。
        plate.box(key*P(0,.017f,-.19f),{.607f,.439f,.315f},lens,.023f);
        housing.box(key*P(0,.246f,-.147f),{.551f,.043f,.434f},alu,.01f);
        for(int k=0;k<3;k++){
            float h=.312f*values[i][k];
            symbol.box(key*P((k-1)*.123f,.263f+h*.5f,-.086f),{.061f,h,.068f},k==0?vermilion:iris,.01f);
            symbol.box(key*P((k-1)*.123f,.27f+h,-.086f),{.083f,.028f,.093f},alu,.004f);
        }
        symbol.box(key*P(0,.382f,-.392f),{.484f,.413f,.102f},navy,.016f);
        for(float s:{-1.f,1.f}){
            T edge=key*P(.21f*s,.243f,-.421f);
            symbol.box(edge*P(0,1.605f,-.15f),{.059f,3.25f,.291f},enamel,.009f);
            symbol.box(edge*P(.016f*s,1.605f,.007f),{.023f,3.25f,.018f},alu);
        }
        for(int k=0;k<11;k++)
            symbol.box(key*P(0,.714f+k*.205f,-.561f),{.453f,.061f,.157f},k%4?ink:enamel);
        for(int j=0;j<=i;j++){
            float a=attentionMap.alpha[i][j];
            T base=row*P(column(j),0,0);
            // 概率决定行程与前沿宽度。三根相互独立的簧片长度由值向量决定。
            float top=.045f+.216f*a;
            housing.box(base*P(0,0,-.335f),{.568f,.344f,.121f},navy,.016f);
            housing.box(base*P(0,0,top-.043f),{.416f,.263f,.066f},ink,.012f);
            for(float d:{-1.f,1.f}){
                T side=base*P(.239f*d,0,0);
                housing.box(side*P(0,0,.5f*top-.155f),{.078f,.252f,top+.322f},enamel,.013f);
                housing.box(side*P(0,.039f,top+.012f),{.089f,.188f,.043f},d>0?alu:ceramic,.006f);
                housing.box(side*P(0,.062f,top+.036f),{.041f,.017f,.011f},ink);
                housing.rod(side.pt({0,-.103f,-.273f}),side.pt({0,-.103f,top+.024f}),.018f,alu,7);
            }
            housing.rod(base.pt({-.241f,.083f,top}),base.pt({.241f,.083f,top}),.017f,alu,8);
            for(int k=0;k<3;k++){
                float h=.154f*values[j][k];
                T tongue=base*P(.115f*(k-1),.087f,top)*RX(-.43f);
                housing.box(tongue*P(0,-.5f*h,0),{.063f,h,.022f},iris,.004f);
                housing.box(tongue*P(0,-h,0),{.065f,.016f,.038f},alu);
                housing.box(base*P(.115f*(k-1),0,-.185f),{.043f,.196f,.226f},navy);
            }
            housing.box(base*P(0,-.128f,top),{.454f,.052f,.041f},enamel,.008f);
            // 背部的三根馈线沿阶梯从上一片逐层进入，第一片接键导柱。
            if(j<i)for(int k=-1;k<=1;k++)
                housing.rod(page(i-1).pt({column(j)+.107f*k,0,-.378f}),
                            base.pt({.107f*k,0,-.378f}),.017f,k?ink:alu,6);
        }
        T dst=row*P(3.29f,0,0);
        sink.box(dst*P(-.03f,0,-.108f),{1.019f,.398f,.314f},navy,.028f);
        sink.box(dst*P(.239f,0,-.03f),{.913f,.312f,.171f},enamel,.024f);
        for(float side:{-1.f,1.f}){
            sink.box(dst*P(-.116f,side*.175f,.041f),{.886f,.039f,.071f},alu,.008f);
            sink.box(dst*P(.432f,side*.156f,-.085f),{.108f,.097f,.337f},ceramic,.018f);
        }
        for(int k=0;k<3;k++){
            float y=.088f*(1-k);
            sink.box(dst*P(.415f,y,.067f),{.199f,.071f,.067f},k?alu:vermilion,.009f);
            sink.box(dst*P(.573f,y,.048f),{.164f,.038f,.037f},alu);
            sink.box(dst*P(.398f,y,.104f),{.013f,.064f,.011f},ink);
            auto outputWire=[=](float u){
                return dst.pt({.632f+3.915f*u,y+u*(3-i)*.14f,.048f-2.246f*sq(u)+.397f*sinf(6.71f*u)});
            };
            sink.curve(outputWire,.028f,k?enamel:alu,24,7);
            sink.rod(outputWire(.017f),outputWire(.058f),.043f,k?ink:vermilion,8,.76f);
            for(float sign:{-1.f,1.f}){
                T end=dst*P(-.111f+.352f*sign,y,.122f);
                sink.box(end,{.052f,.068f,.088f},alu,.009f);
                sink.box(end*P(0,0,.045f),{.027f,.012f,.012f},ink);
            }
            plate.rod(dst.pt({-.462f,y,.123f}),dst.pt({.24f,y,.123f}),.037f,lens,12);
        }
        for(int k=0;k<7;k++)
            sink.box(dst*P(.201f+k*.047f,0,-.27f),{.016f,.284f,.143f},alu);
        // 键和值共用一根沿页面深度延伸的导光柱。因果遮罩以上的柱芯在背面，避免从正面读成网格。
        V anchor=key.pt({0,0,-.429f});
        housing.box(key*P(0,0,-.413f),{.457f,.351f,.123f},enamel,.026f);
        housing.box(key*P(0,0,-.493f),{.284f,.369f,.069f},alu,.009f);
        for(int k=0;k<3;k++){
            V bias=X*(k-1)*.104f;
            V target=page(i).pt({column(i),0,-.378f})+bias;
            V back=anchor+bias-Z*(.93f+.077f*i);
            auto guide=[&](float t){
                return mix(mix(anchor+bias,back,t),mix(back,target-Z*1.12f,t),t)*(1-t)
                     + mix(mix(back,target-Z*1.12f,t),mix(target-Z*1.12f,target,t),t)*t;
            };
            housing.curve(guide,.012f+.016f*values[i][k],k==1?enamel:ink,18,7);
        }
        sink.box(dst*P(-.117f,0,.065f),{.782f,.312f,.038f},ink,.01f);
        for(int k=0;k<3;k++)sink.box(dst*P(-.11f,(1-k)*.088f,.089f),{.667f,.066f,.015f},enamel);
    }
    reed.box(P(0,0,-.151f),{.029f,.264f,.314f},alu,.004f);
    reed.box(P(0,0,.019f),{.053f,.244f,.044f},navy,.006f);
    reed.box(P(0,.058f,.048f),{.046f,.104f,.018f},ceramic);
    reed.box(P(0,-.058f,.048f),{.046f,.041f,.018f},vermilion);
    facet.box(T{},{1,.036f,.017f},lit(W,1));
    tab.rod(-X*.5f,X*.5f,.021f,lit(W,1),10);
    pulse(ray);
    trail.rod(-Z*.5f,Z*.5f,1,lit(W,1),5);
    c.make("~in19_plate",std::move(plate));c.make("in19_housing",std::move(housing));
    c.make("in19_symbol",std::move(symbol));c.make("in19_sink",std::move(sink));
    c.make("in19_facet",std::move(facet));c.make("in19_ray",std::move(ray));
    c.make("in19_trail",std::move(trail));c.make("in19_tab",std::move(tab));
    c.make("in19_reed",std::move(reed));
}
inline void attention(Cast& c,T root,float phase,float energy){
    c.show("~in19_plate",root);c.show("in19_housing",root);
    c.show("in19_symbol",root);c.show("in19_sink",root);
    for(int i=0;i<tokens;i++){
        float t=transport(i,phase),d=phase-rowTime(i);
        float on=sm(.042f,.077f,d),hot=on*(1-sm(.37f,.442f,d));
        T row=root*page(i);
        for(int j=0;j<=i;j++){
            float a=attentionMap.alpha[i][j];
            bool first=j==attentionMap.best[i];
            V hue=first?signal:frost;
            // 释放前退回导针，给从右侧离开滑槽的值向量留出净空。
            float lift=sm(.012f,.043f,d)*(1-sm(.049f,.077f,d));
            float rise=.028f+.216f*a+lift*(.044f+.163f*a);
            for(float sign:{-1.f,1.f})
                c.show("in19_reed",row*P(column(j)+.184f*sign,0,rise));
            if(d>0&&d<.077f){
                float ask=d/.077f;
                V from=queryPort(i)+page(i).z*.126f,to=slot(i,j);
                auto path=[&](float u){
                    return mix(from,to,u)+page(i).z*((.224f+.046f*j)*sinf(piF*u));
                };
                V at=path(ask);
                c.show("in19_ray",root*P(at)*face(at-path(ask-.001f))*S(.029f,.029f,.063f),
                    ice,1.35f+energy);
            }
            c.show("in19_facet",row*P(column(j),-.119f,.078f+.216f*a)*S(.426f*a,1,1),
              hue,.096f+on+.52f*energy*hot+hot*2.8f);
            if(t<=0||t>=1)continue;
            V p=flightPoint(i,j,t),dir=p-flightPoint(i,j,t-.002f);
            float r=.096f*sqrtf(a);
            c.show("in19_ray",root*P(p)*face(dir)*S(r,r,.032f+.064f*a),hue,2.1f+energy*2);
            for(int k=1;k<=10;k++){
                float tt=t-.026f*k;
                if(tt<=0)break;
                V q=flightPoint(i,j,tt);
                c.show("in19_trail",root*between(p,q,.234f*r*(1-.08f*k)),hue,1.83f-.135f*k);
                p=q;
            }
        }
        float collect=sm(.94f,1.f,t);
        if(collect>0)for(int k=0;k<3;k++){
            float w=.667f*attentionMap.output[i][k]*collect;
            c.show("in19_tab",row*P(3.29f-.4435f+.5f*w,(1-k)*.088f,.123f)*S(w,1,1),
                k==0?signal:frost,1.21f+hot*energy*3.2f);
        }
    }
}
inline void build(Cast& c){buildSample(c);buildNetwork(c);buildAttention(c);}
}
