#pragma once
#include "palette.hpp"

namespace mobile {
const Paint carbon{rgb(0x10141d),.37f,.08f,0,Shell},rubber{rgb(0x171c25),.66f,.04f},
    ceramic{rgb(0xe2e5df),.292f,.11f,0,Shell},titanium{rgb(0x8a959f),.29f,.81f,0,Alloy},
    brushed{rgb(0x505c6c),.34f,.69f,0,Alloy},silver{rgb(0xd3e0ea),.186f,.86f,0,Alloy},
    lacquer{rgb(0x131b2c),.16f,.23f,0,Shell},lumen{rgb(0xe5f6ff),.39f,.04f,1.04f,Glow},
    ember{rgb(0xff4f23),.26f,.17f,1.46f,Glow},indigo{rgb(0x324480),.31f,.49f,0,Alloy},
    lcd{rgb(0x101c36),.205f,.17f,.35f,Shell},paleBlue{rgb(0x76c3ee),.34f,.06f,.78f,Glow},
    copper{rgb(0xd28b51),.28f,.82f,0,Alloy},window{rgb(0x799ccc),.106f,.17f,0,24};

constexpr float mid=.12f,screenZ=.196f;
struct Edge {float x,y,r,z,shift=0;};
inline V arc(Edge e,int i,int n){
    int quadrant=i/(n+1),j=i%(n+1);
    V center=V{quadrant==0||quadrant==3?1.f:-1.f,quadrant<2?1.f:-1.f,0};
    return center*V{e.x-e.r,e.y-e.r,0}+polar((quadrant+float(j)/n)*piF*.5f)*e.r+V{0,e.shift,e.z};
}
// 同一段圆弧对应前壳、腰线、后壳和显示窗。圆角处插值法向，平边保持笔直。
inline void wrap(Geo& g,T t,Edge a,Edge b,Paint p,int n=8){
    int count=4*(n+1);
    T normal=t.normal();
    auto base=uint32_t(g.v.size());
    for(int i=0;i<count;i++){
        V u=arc(a,i,n),v=arc(b,i,n);
        V tangent=polar((i/(n+1)+float(i%(n+1))/n+1)*piF*.5f);
        V norm=unit(normal.v(cross(tangent,v-u)));
        g.vert(t.pt(u),norm,p,float(i)/count,0);
        g.vert(t.pt(v),norm,p,float(i)/count,1);
    }
    for(int i=0;i<count;i++){
        auto u=base+2*i,v=base+2*((i+1)%count);
        g.quad(u,v,v+1,u+1);
    }
}
inline void plate(Geo& g,T t,float width,float height,float radius,float thick,float bevel,Paint p,int n=5){
    float x=.5f*width,y=.5f*height,z=.5f*thick;
    float r=std::min({x,y,radius}),b=std::min({r*.88f,z*.84f,bevel});
    Edge a{x,y,r,-z+b},d{x,y,r,z-b};
    wrap(g,t,a,d,p,n);
    for(int side:{-1,1}){
        Edge e{x-b,y-b,r-b,z*side};
        if(b>0)wrap(g,t,side>0?d:e,side>0?e:a,p,n);
        V norm=unit(t.normal().z*side);
        int count=4*(n+1);
        auto k=g.vert(t.pt(Z*(z*side)),norm,p,.5f,.5f);
        for(int i=0;i<count;i++){
            V v=arc(e,i,n);
            g.vert(t.pt(v),norm,p,.5f+v.x/width,.5f+v.y/height);
        }
        for(int i=0;i<count;i++)g.tri(k,k+1+i,k+1+(i+1)%count);
    }
}
inline void boss(Geo& g,T t,float r,float h,Paint p,int n=16){
    float z=h*.5f;
    g.lathe(t,{{r,-z},{r,z}},p,n);
    for(int s:{-1,1}){
        V norm=unit(t.normal().z*s);
        auto base=g.vert(t.pt(Z*(s*z)),norm,p);
        for(int i=0;i<n;i++)g.vert(t.pt(polar(tau*i/n)*r+Z*(s*z)),norm,p);
        for(int i=0;i<n;i++)g.tri(base,base+i+1,base+(i+1)%n+1);
    }
}
inline void handset(Geo& g,T t,Paint p){
    // 弧形话筒，左右端的圆角胶垫略向内收。
    vector<V> stem;
    for(int i=0;i<=16;i++)stem.push_back(t.pt(V{.28f*(i/8.f-1),.077f*(1-sq(i/8.f-1)),0}));
    g.wire(stem,.042f*len(t.x),p,8);
    for(int s:{-1,1})plate(g,t*P(s*.253f,-.042f,0)*RZ(-s*.31f),.163f,.138f,.045f,.075f,.018f,p,3);
}
inline void makeCase(Cast& c){
    Geo g;
    Edge edges[]={{1.257f,2.08f,.038f,-.174f,mid},{1.306f,2.13f,.071f,-.193f,mid},
        {1.371f,2.654f,.243f,-.193f},{1.441f,2.73f,.286f,-.173f},
        {1.484f,2.778f,.311f,-.124f},{1.493f,2.791f,.314f,-.077f},
        {1.482f,2.78f,.308f,-.069f},{1.482f,2.78f,.308f,-.053f},
        {1.5f,2.8f,.316f,-.044f},{1.5f,2.8f,.316f,.049f},
        {1.487f,2.787f,.311f,.06f},{1.479f,2.779f,.307f,.072f},
        {1.472f,2.772f,.304f,.113f},{1.434f,2.734f,.276f,.162f},
        {1.397f,2.697f,.253f,.18f},{1.305f,2.127f,.068f,.18f,mid},
        {1.284f,2.105f,.049f,.193f,mid},{1.257f,2.08f,.038f,.193f,mid}};
    Paint paints[]={rubber,ceramic,ceramic,ceramic,ceramic,brushed,carbon,silver,
        titanium,silver,rubber,carbon,carbon,brushed,lacquer,brushed,carbon,rubber};
    for(int i=0;i<18;i++)wrap(g,{},edges[i],edges[(i+1)%18],paints[i],12);

    // 冲孔听筒面、卷边、下沉网孔。每个孔保留一圈背光金属倒角。
    T grill=P(0,2.472f,.18f);
    const Paint cavity{rgb(0x03060c),.83f,.04f};
    plate(g,grill,1.166f,.175f,.084f,.017f,.005f,cavity,9);
    plate(g,grill*P(0,0,.01f),1.135f,.147f,.072f,.019f,.008f,titanium,10);
    plate(g,grill*P(0,0,.018f),1.088f,.116f,.055f,.009f,.003f,rubber,10);
    plate(g,grill*P(0,0,.022f),1.053f,.097f,.048f,.007f,.002f,brushed.shade(.76f),10);
    for(int j=-1;j<=1;j++)for(int i=-15;i<=15;i++){
        T p=grill*P(i*.031f+(j?.013f:0),j*.026f,.0257f);
        g.lathe(p,{{.0093f,0},{.0116f,.0017f}},i%6?brushed:titanium,8);
        g.lathe(p,{{.0093f,0},{.0004f,0}},cavity,8);
    }
    for(int j=0;j<2;j++){
        T t=P(-.819f-j*.157f,2.477f,.183f);
        boss(g,t,.061f,.015f,brushed,28);
        boss(g,t*P(0,0,.009f),.054f,.01f,cavity,28);
        g.ring(t*P(0,0,.015f),.035f,.047f,.004f,j?rubber:indigo,24);
        g.ring(t*P(0,0,.017f),.026f,.033f,.004f,j?brushed:indigo.shade(.52f),24);
        g.ring(t*P(0,0,.019f),.032f,.039f,.003f,j?brushed:paleBlue.light(.11f),12,0,.6f,1.21f);
        boss(g,t*P(.013f,.018f,.019f),j?.004f:.007f,.003f,j?brushed:silver,12);
    }
    plate(g,P(.917f,2.479f,.185f),.249f,.093f,.043f,.018f,.005f,rubber);
    plate(g,P(.917f,2.479f,.194f),.213f,.064f,.031f,.008f,.003f,brushed);
    Geo led;plate(led,{},.178f,.043f,.021f,.015f,.004f,ember);
    for(int k=-4;k<=4;k++)
        led.box(P(k*.016f,0,.0078f),{.004f,.033f,.0011f},ember.light(.72f));
    c.make("m3_indicator",std::move(led));

    // 实体三键，中央导航键有两道台阶，麦克风偏在下沿。
    plate(g,P(0,-2.331f,.182f),2.342f,.443f,.135f,.036f,.011f,rubber);
    for(int s:{-1,1}){
        T t=P(s*.811f,-2.332f,.21f);
        plate(g,t*P(0,0,-.012f),.693f,.407f,.124f,.03f,.009f,cavity);
        plate(g,t,.649f,.363f,.099f,.068f,.028f,brushed);
        plate(g,t*P(0,0,.032f),.577f,.288f,.074f,.027f,.009f,carbon);
        wrap(g,t*P(0,0,.046f),{.269f,.129f,.067f,0},{.265f,.125f,.063f,0},brushed.shade(.5f),6);
        handset(g,t*P(0,.002f,.261f-.21f)*RZ(s>0?0:2.29f)*S(.447f,.447f,.135f),
                s>0?ember.light(.48f):lumen.light(.35f));
    }
    plate(g,P(0,-2.331f,.213f),.844f,.399f,.099f,.09f,.029f,silver);
    plate(g,P(0,-2.331f,.257f),.735f,.297f,.053f,.037f,.013f,brushed);
    plate(g,P(0,-2.331f,.271f),.506f,.194f,.043f,.045f,.011f,carbon);
    for(int s:{-1,1}){
        for(int i=-1;i<=1;i++)
            g.box(P(s*(.295f+.019f*i),-2.331f,.276f),{.009f,.098f-.021f*abs(i),.005f},titanium);
        g.box(P(0,-2.331f+s*.122f,.277f),{.143f,.009f,.003f},titanium);
    }
    wrap(g,P(0,-2.331f,.295f),{.094f,.048f,.019f,0},{.078f,.032f,.01f,0},lumen.light(.21f),3);
    boss(g,P(-1.268f,-2.33f,.18f),.033f,.012f,brushed);
    boss(g,P(-1.268f,-2.33f,.187f),.021f,.008f,rubber);
    g.ring(P(-1.268f,-2.33f,.19f),.015f,.024f,.005f,brushed,16,.001f);

    // 侧键、充电口舌片、充电触点与顶部耳机插孔。
    T left=P(-1.506f,.863f,.001f)*RY(-piF*.5f);
    plate(g,left,.145f,1.045f,.05f,.043f,.016f,brushed);
    for(int s:{-1,1}){
        T key=left*P(0,s*.255f,.027f);
        plate(g,key,.131f,.493f,.048f,.061f,.015f,titanium);
        g.box(key*P(0,0,.033f),{.018f,.123f,.006f},rubber);
        if(s>0)g.box(key*P(0,0,.034f),{.081f,.018f,.007f},rubber);
    }
    plate(g,P(1.501f,-1.21f,.003f)*RY(piF*.5f),.153f,.55f,.048f,.094f,.027f,titanium);
    plate(g,P(.76f,2.804f,0)*RX(-piF*.5f),.483f,.132f,.044f,.061f,.013f,brushed);
    T top=P(-.89f,2.802f,0)*RX(-piF*.5f);
    boss(g,top,.113f,.014f,silver,28);boss(g,top*P(0,0,.008f),.086f,.012f,rubber,28);
    g.ring(top*P(0,0,.015f),.069f,.089f,.005f,brushed,32,.001f);
    g.ring(top*P(0,0,.019f),.062f,.069f,.003f,copper,12,0,.327f,1.211f);
    boss(g,top*P(0,0,.015f),.062f,.004f,cavity,32);
    T usb=P(.064f,-2.803f,0)*RX(piF*.5f);
    plate(g,usb,.531f,.196f,.054f,.029f,.012f,brushed);
    plate(g,usb*P(0,0,.014f),.449f,.138f,.03f,.014f,.004f,rubber);
    plate(g,usb*P(0,.022f,.021f),.306f,.042f,.008f,.01f,.002f,titanium,2);
    for(int i=-2;i<=2;i++)g.box(usb*P(i*.054f,.019f,.026f),{.023f,.024f,.008f},copper);
    for(int s:{-1,1}){
        T t=usb*P(.81f*s,0,0);
        boss(g,t,.061f,.018f,brushed,20);
        g.ring(t*P(0,0,.009f),.041f,.054f,.008f,titanium,20,.002f);
        g.box(t*P(0,0,.011f)*RZ(s*.42f),{.072f,.015f,.012f},cavity);
        g.box(t*P(0,0,.011f)*RZ(s*.42f),{.015f,.072f,.012f},cavity);
        for(int i=-1;i<=1;i++){
            T hole=usb*P(s*(.534f+i*.072f),0,.007f);
            boss(g,hole,.028f,.006f,brushed,12);
            boss(g,hole*P(0,0,.004f),.019f,.004f,cavity,12);
        }
    }
    // 腰线只在局部保留浅擦痕。
    for(int i=0;i<17;i++){
        T side=P(1.501f,.65f+rnd(i+311)*1.22f,rnd(i+87)*.045f-.02f)*RY(piF*.5f);
        g.box(side*RZ((rnd(i+19)-.5f)*.57f),{.003f,.043f+rnd(i+88)*.071f,.0028f},
              i%4?titanium.shade(.68f):silver);
    }
    // 常握的两侧有断续镀层脱落，划痕只落在机边和按键护圈，避开取景净空。
    for(int i=0;i<68;i++){
        float s=(i%2)?1.f:-1.f;
        T f=P(1.404f*s+.014f*s*rnd(i+47),-2.43f+4.78f*rnd(i+178),.1778f)
                *RY(s*.42f)*RZ((rnd(i+633)-.5f)*.39f);
        float h=.007f+.069f*rnd(i+234);
        g.facet(f.pt({0,-h*.53f,0}),f.pt({.003f+.004f*rnd(i+802),h*.46f,0}),f.pt({0,h*.54f,0}),
                i%5?brushed:titanium,Z);
    }
    c.make("m3_enclosure",std::move(g));
}
inline void makeBack(Cast& c){
    Geo g;
    T t=P(-.82f,2.48f,-.201f)*RY(piF);
    plate(g,t*P(-.317f,0,0),1.128f,.43f,.154f,.083f,.029f,carbon,8);
    g.ring(t*P(0,0,.048f),.144f,.197f,.052f,titanium,40,.009f);
    boss(g,t*P(0,0,.055f),.151f,.026f,lacquer,40);
    g.ring(t*P(0,0,.067f),.086f,.119f,.014f,indigo,32);
    boss(g,t*P(0,0,.07f),.071f,.014f,rubber,32);
    g.ring(t*P(0,0,.076f),.051f,.059f,.007f,paleBlue.light(.19f),24,0,.73f,1.24f);
    plate(g,t*P(-.579f,0,.039f),.285f,.173f,.033f,.021f,.006f,silver);
    plate(g,t*P(-.579f,0,.048f),.234f,.128f,.023f,.022f,.005f,ceramic);
    for(int i=-3;i<=3;i++)g.box(t*P(-.579f+i*.03f,0,.06f),{.009f,.11f,.006f},silver);
    for(int i=-1;i<=1;i++){
        T f=P(.781f,2.478f+i*.082f,-.192f)*RY(piF);
        plate(g,f,.559f,.042f,.019f,.017f,.006f,brushed);
        plate(g,f*P(0,0,.008f),.519f,.028f,.012f,.006f,.002f,carbon);
        for(int k=-8;k<=8;k++)g.box(f*P(.028f*k,0,.011f),{.006f,.022f,.002f},titanium);
    }
    plate(g,P(0,-2.58f,-.193f)*RY(piF),.561f,.085f,.041f,.023f,.009f,titanium);
    c.make("m3_rear",std::move(g));
}
inline void makeScreen(Cast& c){
    Geo display,guide;
    plate(display,P(0,mid,-.031f),2.596f,4.24f,.056f,.326f,.018f,ceramic);
    plate(display,P(0,mid,.161f),2.548f,4.193f,.042f,.068f,.009f,lcd);
    for(int s:{-1,1})for(int v:{-1,1}){
        T t=P(s*1.209f,mid+v*2.035f,screenZ);
        guide.box(t*P(-s*.084f,0,0),{.186f,.018f,.007f},v>0&&s>0?ember:lumen);
        guide.box(t*P(0,-v*.086f,.001f),{.018f,.185f,.007f},v>0&&s>0?ember:lumen);
    }
    c.make("m3_sights",std::move(guide));
    for(int i=0;i<4;i++)display.block({-1.12f+.057f*i,1.986f+i*.014f,.198f},{.037f,.051f+i*.028f,.013f},lumen);
    wrap(display,P(.966f,2.019f,.2f),{.134f,.066f,.022f,0},{.113f,.046f,.014f,0},lumen,3);
    for(int i=0;i<3;i++)display.block({.881f+i*.055f,2.019f,.2f},{.044f,.063f,.01f},lumen);
    display.block({1.117f,2.019f,.2f},{.027f,.057f,.01f},lumen);
    // 早期蜂窝状态栏的 3G 字标，和电池、场强同一面。留空波形及通话计时区。
    const int status[2][7]={{30,1,1,14,1,1,30},{14,17,16,23,17,17,14}};
    for(int i=0;i<2;i++)for(int j=0;j<7;j++)for(int k=0;k<5;k++)if(status[i][j]&(16>>k)){
        V p={-.844f+i*.106f+k*.015f,2.068f-.015f*j,.201f};
        display.plane(p,p+X*.0152f,p+X*.0152f+Y*.0152f,p+Y*.0152f,Z,lumen.light(.72f));
    }
    for(float y:{-1.828f,1.82f})display.block({0,y,.197f},{2.463f,.007f,.002f},indigo.shade(.61f));
    for(int i=0;i<9;i++)display.block({(i-4)*.213f,-1.633f,.199f},{.123f,.017f,.008f},indigo);
    c.make("m3_lcd",std::move(display));
    Geo glyph,pulse,line,clock,colon;
    handset(glyph,{},lumen);
    pulse.ring({},.985f,1,.006f,lumen,80);
    line.box({},{1,1,1},lumen);
    plate(clock,{},.095f,.019f,.008f,.005f,.001f,lumen,2);
    for(int s:{-1,1})boss(colon,P(0,.048f*s,0),.014f,.005f,lumen,10);
    c.make("m3_receiver",std::move(glyph));c.make("m3_echo",std::move(pulse));
    c.make("m3_trace",std::move(line));c.make("m3_timer",std::move(clock));c.make("m3_colon",std::move(colon));
}
inline void phone(Cast& c,T root,float t,float call,bool viewfinder,const float* waveData=nullptr,float elapsed=-1){
    call=sat(call);t=sat(t);
    float buzz=(1-sm(.04f,.37f,call))*sm(-.08f,.12f,sinf(t*tau*3)+.54f);
    T r=viewfinder?root:root*P(.022f*buzz*sinf(42*tau*t),.009f*buzz*sinf(39*tau*t),0)*
                                   RZ(.006f*buzz*sinf(36*tau*t));
    c.show("m3_enclosure",r);c.show("m3_rear",r);
    float light=viewfinder?.17f:mix(.56f+.46f*cosf(5*tau*t),.89f,call);
    c.show("m3_indicator",r*P(.917f,2.479f,.194f),W*light);
    if(viewfinder){c.show("m3_sights",r);return;}
    c.show("m3_lcd",r);
    V tone=mix(rgb(0xff6734),rgb(0x70d8ff),sm(.28f,.71f,call));
    T icon=r*P(0,.568f,.215f);
    c.show("m3_receiver",icon*RZ(2.32f+.17f*buzz*sinf(t*17*tau))*S(1.2f,1.2f,.197f),tone);
    for(int i=0;i<3;i++){
        float x=frac(t*3+i/3.f),fade=sq(sinf(x*piF))*(1-call);
        if(fade>.002f)c.show("m3_echo",icon*P(0,0,-.009f)*S(.475f+x*.486f),tone*fade);
    }
    c.show("m3_echo",icon*S(.473f),tone);
    for(int k=-24;k<=24;k++){
        float x=k/24.f;
        float wave=sinf(piF*(t*14+x*1.6f))+.54f*cosf(t*tau*11+x*11);
        float h=.019f+(.055f+.24f*call)*fabsf(wave)*(1-x*x)*(.41f+.59f*rnd(k+849));
        if(waveData) h=.016f+(.13f+.97f*call)*waveData[k+24];
        c.show("m3_trace",r*P(x*1.06f,-.421f,.204f)*S(.021f,h,.007f),mix(rgb(0x406386),tone,1-x*x));
    }
    constexpr int digits[]={0x3f,6,0x5b,0x4f,0x66,0x6d,0x7d,7,0x7f,0x6f};
    V ink=mix(rgb(0x435273),rgb(0xb7e2ff),call);
    T timer=r*P(0,-1.058f,.202f);
    c.show("m3_colon",timer,ink);
    int seconds=elapsed<0?int(t*9*sm(.63f,1.f,call)):int(std::clamp(elapsed,0.f,5999.f));
    int digitsNow[]={seconds/600,(seconds/60)%10,(seconds/10)%6,seconds%10};
    for(int i=0;i<4;i++){
        T col=timer*P((i-1.5f)*.18f+(i<2?-.021f:.021f),0,0);
        for(int k=0;k<7;k++)if(digits[digitsNow[i]]&(1<<k)){
            constexpr float x[]={0,1,1,0,-1,-1,0},y[]={2,1,-1,-2,-1,1,0};
            c.show("m3_timer",col*P(x[k]*.055f,y[k]*.054f,0)*RZ(k%3==0?0:piF*.5f),ink);
        }
    }
    c.show("m3_trace",r*P((call-.5f)*1.704f,-1.633f,.206f)*S(.122f,.028f,.006f),tone);
}
// 球面镜片，用带符号曲率区分正透镜、负透镜与弯月透镜。边缘厚度独立控制。
inline Geo element(float r,float half,float front,float rear,Paint tint){
    Geo g;
    constexpr int rings=14,sectors=72;
    for(int side:{-1,1}){
        float k=side>0?front:rear;
        auto sag=[&](float x){return sqrtf(1-sq(k*x))/k;};
        // 两个实际曲面共用原有的 24 号透射着色。膜层的径向光程只调入射色，
        // 观察角度和背景折射仍由着色器决定，不叠第二层共面透明网格。
        auto film=[&](float rho){
            float cosT=sqrtf(1-sq(k*rho/1.38f)),thickness=(side>0?101.f:118.f)*(1-.064f*sq(rho/r));
            V lambda={630,532,458},transmit=W;
            for(int i=0;i<3;i++){
                float phase=2*tau*1.38f*thickness*cosT/lambda[i];
                transmit[i]=.94f-.06f*cosf(phase);
            }
            Paint coat=tint.tint(transmit);
            coat.rough+=.035f*sq(rho/r);
            return coat;
        };
        auto center=g.vert(Z*(side*half+sag(0)-sag(r)),Z*side,film(0),.5f,.5f);
        for(int j=1;j<=rings;j++){
            float rho=r*j/rings;
            Paint coat=film(rho);
            for(int i=0;i<sectors;i++){
                V v=polar(i*tau/sectors);
                V p=v*rho+Z*(side*half+sag(rho)-sag(r));
                V normal=side*(v*(k*rho)+Z*sqrtf(1-sq(k*rho)));
                g.vert(p,normal,coat,.5f+.5f*p.x/r,.5f+.5f*p.y/r);
            }
            for(int i=0;i<sectors;i++){
                auto u=center+1+(j-1)*sectors+i,v=center+1+(j-1)*sectors+(i+1)%sectors;
                if(side<0)std::swap(u,v);
                if(j==1)g.tri(center,u,v);else g.quad(u-sectors,u,v,v-sectors);
            }
        }
    }
    g.lathe({},{{r,-half},{r,half}},tint,sectors);
    return g;
}
inline void makeLenses(Cast& c){
    constexpr float sizes[]={1.075f,.962f,.899f},thick[]={.066f,.171f,.092f};
    constexpr float front[]={.356f,-.173f,.215f},rear[]={-.145f,.271f,.294f};
    for(int j=0;j<3;j++){
        Geo sleeve;
        string id=std::to_string(j);
        float r=sizes[j],h=thick[j];
        Paint tint=window.tint(j==0?V{.74f,1,1}:j==1?V{.94f,.79f,1}:V{.64f,.91f,1});
        c.make("~m4_glass"+id,element(r,h,front[j],rear[j],tint));
        sleeve.lathe({},{{r-.047f,h+.041f},{r,h},{r,-h},
            {r-.043f,-h-.028f},{r+.034f,-.203f},{1.307f,-.203f},{1.381f,-.155f},
            {1.381f,.171f},{1.319f,.221f},{r+.084f,.221f},{r-.047f,h+.041f}},rubber,80);
        sleeve.ring(P(0,0,.224f),r+.089f,r+.107f,.013f,j==1?indigo:brushed,80,.003f);
        sleeve.ring(P(0,0,.22f),1.278f,1.297f,.022f,titanium,80,.004f);
        sleeve.ring(P(0,0,-.112f),1.375f,1.407f,.057f,j==0?silver:brushed,80);
        sleeve.ring(P(0,0,h+.028f),r-.028f,r+.032f,.034f,indigo,80);
        // 前缘的消光刀口、后部止挡和筒身车槽。
        sleeve.ring(P(0,0,h+.043f),r-.042f,r-.022f,.011f,carbon,80,.003f);
        sleeve.ring(P(0,0,-.203f),r+.056f,r+.077f,.013f,brushed,80,.004f);
        sleeve.ring(P(0,0,-.204f),1.255f,1.302f,.017f,carbon,80,.004f);
        for(int i=0;i<3;i++)sleeve.ring(P(0,0,-.067f+i*.028f),1.379f,1.388f,.013f,brushed,80,.003f);
        for(int i=0;i<72;i++){
            T t=RZ(i*tau/72);
            if(i%24!=6){
                sleeve.box(t*P(1.383f,0,.082f)*RX(.19f),{.022f,.046f,.133f},i==18?ember.light(.29f):brushed,.005f);
            }
            if(i<16||i>20){
                bool major=i%6==0;
                float l=major?.062f:.029f;
                sleeve.box(t*P(1.253f-.5f*l,0,.223f),{l,major?.011f:.007f,.004f},major?ceramic:titanium);
            }
        }
        // 耳座分成连接肋、开孔的滑套与两只压入衬套。导柱半径 .040，滑套内径 .096。
        for(int i=0;i<3;i++){
            T t=RZ((30+120*i)*deg);
            T hub=t*P(1.538f,0,0);
            sleeve.box(t*P(1.4f,0,0),{.127f,.203f,.206f},carbon,.016f);
            sleeve.ring(hub,.076f,.134f,.235f,carbon,28,.011f);
            sleeve.ring(hub,.048f,.076f,.27f,titanium,28,.005f);
            for(int s:{-1,1})sleeve.ring(hub*P(0,0,.122f*s),.076f,.105f,.014f,brushed,28,.003f);
            T lock=t*P(1.222f,0,.222f);
            boss(sleeve,lock,.039f,.009f,carbon,18);
            sleeve.ring(lock,.025f,.035f,.014f,brushed,18,.003f);
            sleeve.box(lock*P(0,0,.006f)*RZ(.43f+j*.21f),{.041f,.009f,.004f},titanium);
        }
        for(int i=0;i<j+1;i++)sleeve.box(RZ((90+i*3-j*1.5f)*deg)*P(1.192f,0,.235f),
                                        {.093f,.029f,.009f},ember);
        c.make("m4_cell"+id,std::move(sleeve));
    }
    Geo pin;
    pin.lathe({},{{.04f,-.5f},{.04f,.5f}},silver,24);
    c.make("m4_rail",std::move(pin));
    Geo cap;
    cap.ring(P(0,0,-.05f),.043f,.093f,.014f,silver,24,.003f);
    boss(cap,{},.074f,.086f,brushed,24);
    cap.ring(P(0,0,.043f),.042f,.073f,.015f,titanium,24,.005f);
    boss(cap,P(0,0,.044f),.041f,.007f,carbon,6);
    c.make("m4_screw",std::move(cap));
}
inline void makeChip(Cast& c){
    Geo board,pixel,gate,read;
    // 中间开孔，陶瓷封装、黑色硅衬底与焊盘逐级凹下。
    auto surround=[&](float x,float y,float a,float b,float z,float h,Paint p){
        for(int s:{-1,1}){
            board.block({s*(x+a)*.5f,0,z},{x-a,2*y,h},p,.014f);
            board.block({0,s*(y+b)*.5f,z},{2*a,y-b,h},p,.014f);
        }
    };
    surround(1.632f,1.65f,.549f,.549f,-.134f,.203f,indigo.shade(.38f));
    surround(1.533f,1.532f,1.18f,1.18f,.035f,.166f,ceramic);
    surround(1.216f,1.216f,.548f,.548f,-.013f,.075f,carbon);
    for(int i=0;i<3;i++){
        T seat=RZ((30+120*i)*deg)*P(1.538f,0,0);
        if(i==2)board.box(seat*P(0,0,.043f),{.149f,.184f,.15f},ceramic,.008f);
        board.ring(seat*P(0,0,.133f),.041f,.086f,.031f,brushed,24,.005f);
        board.ring(seat*P(0,0,.167f),.041f,.064f,.038f,titanium,24,.003f);
        board.ring(seat*P(0,0,-.241f),.042f,.095f,.015f,titanium,24,.004f);
        boss(board,seat*P(0,0,-.241f),.039f,.013f,carbon,6);
    }
    for(int i=0;i<4;i++){
        T t=RZ(piF*.5f*i);
        // 每一侧的读出母线、背部焊脚和盖板定位。四角留给螺钉。
        board.box(t*P(0,1.278f,.119f),{2.247f,.011f,.004f},brushed);
        board.box(t*P(0,1.315f,.119f),{2.247f,.009f,.004f},titanium);
        for(int k=0;k<3;k++)board.box(t*P(0,.871f+.023f*k,-.236f),{1.687f,.011f,.004f},k?indigo:copper);
        board.box(t*P(0,.655f,-.237f),{1.28f,.031f,.006f},brushed);
        for(int j=-9;j<=9;j++){
            float x=j*.123f;
            if((i==1&&(j==6||j==7))||(i==3&&(j==-6||j==-7))||(i==2&&!j))continue;
            board.box(t*P(x,1.436f,.127f),{.067f,.154f,.028f},copper);
            board.box(t*P(x,1.405f,.144f),{.039f,.068f,.008f},pale,.003f);
            board.box(t*P(.95f*x,1.142f,.033f),{.046f,.068f,.017f},silver,.003f);
            board.lathe(t*P(.95f*x,1.136f,.041f),{{.017f,0},{.016f,.004f},{.007f,.012f}},pale,10);
            board.curve([&](float u){return t.pt(V{x*(1-.05f*sm(u)),1.409f-sm(u)*.273f,
                        .147f+.14f*sinf(piF*u)-.102f*u});},.0055f,pale,12,6);
            board.box(t*P(x,1.602f,-.019f),{.073f,.125f,.045f},titanium);
            board.box(t*P(x,1.479f,-.238f),{.058f,.198f,.008f},copper);
            board.box(t*P(x,1.414f,-.245f),{.047f,.063f,.009f},silver,.003f);
            board.box(t*P(x,1.233f,-.237f),{.014f,.306f,.004f},brushed);
            board.ring(t*P(x,1.064f,-.237f),.009f,.023f,.006f,copper,10);
        }
        T corner=t*P(1.358f,1.358f,.118f);
        boss(board,corner,.109f,.036f,brushed,18);
        board.ring(corner,.109f,.126f,.015f,titanium,24,.004f);
        board.ring(corner*P(0,0,-.354f),.048f,.089f,.011f,titanium,24,.003f);
        board.box(corner*P(0,0,.019f)*RZ(.42f),{.145f,.029f,.013f},carbon);
    }
    for(int i=0;i<2;i++){
        float s=i?1.f:-1.f;
        board.box(P(1.708f,.462f*s,-.122f),{.227f,.641f,.115f},rubber,.02f);
        for(int j=-4;j<=4;j++)board.box(P(1.744f,.462f*s+.068f*j,-.065f),{.147f,.033f,.017f},copper);
    }
    // 像素缝里是行列金属栅，顶面由连续法线的球冠微透镜覆盖，避免六角台阶。
    for(int j=-15;j<=15;j++){
        for(int s:{-1,1}){
            float u=.069f*j;
            for(int k=0;k<2;k++){
                T t=k?RZ(.5f*piF):T{};
                board.box(t*P(.828f*s,u,.027f+.003f*k),{.548f,.0037f,.003f},k?brushed:titanium);
                if(std::abs(j)>=8)board.box(t*P(.276f*s,u,.027f+.003f*k),{.552f,.0037f,.003f},k?brushed:titanium);
            }
        }
    }
    pixel.box(P(0,0,-.002f),{.063f,.063f,.015f},Paint{W*.41f,.29f,.28f,.088f,Shell});
    Paint microGlass{W,.128f,.31f,.137f,Crystal};
    int core=pixel.vert(Z*.018f,Z,microGlass);
    for(int j=1;j<=4;j++){
        float a=.81f*j/4;
        for(int i=0;i<12;i++){
            V normal=Z*cosf(a)+polar(i*tau/12)*sinf(a);
            pixel.vert(normal*.0418f-Z*.0238f,normal,microGlass.shade(1-.29f*sq(j*.25f)));
        }
        for(int i=0;i<12;i++){
            int k=core+1+(j-1)*12+i,l=core+1+(j-1)*12+(i+1)%12;
            if(j==1)pixel.tri(core,k,l);else pixel.quad(k-12,k,l,l-12);
        }
    }
    // 逐行读出越过开孔时，分成左右两段。
    read.box({}, {1,.011f,.007f},ember.light(1.95f));
    read.box(P(0,.013f,-.001f),{1,.005f,.005f},ember.light(.52f));
    for(int i=0;i<4;i++){
        T t=RZ(piF*.5f*i);
        gate.box(t*P(0,.586f,0),{1.128f,.029f,.054f},brushed);
        gate.box(t*P(.479f,.585f,.029f),{.111f,.018f,.009f},paleBlue);
        gate.box(t*P(0,.578f,-.027f),{1.111f,.009f,.005f},titanium);
        gate.ring(t*P(.586f,.586f,0),.015f,.034f,.055f,brushed,12,.003f);
        for(int j=0;j<7;j++)gate.box(t*P(.212f+.031f*j,.584f,.027f),{.008f,.014f,.004f},silver);
    }
    Geo guide;
    for(int i=0;i<4;i++)guide.lathe(RZ(i*piF*.5f)*P(.586f,.586f,0),{{.014f,-1},{.014f,0}},titanium,12);
    c.make("m4_guide",std::move(guide));
    c.make("m4_sensor",std::move(board));
    c.make("m4_photosite",std::move(pixel));
    c.make("m4_gate",std::move(gate));
    c.make("m4_scan",std::move(read));
}
inline void lens(Cast& c,T root,float explode,float scan){
    float e=sat(explode),s=sat(scan);
    float depth[]={1.06f+1.32f*e,.39f+.44f*e,-.26f-.44f*e,-.94f-1.32f*e};
    for(int j=0;j<3;j++){
        string id=std::to_string(j);
        T t=root*P(0,0,depth[j]);
        c.show("~m4_glass"+id,t);c.show("m4_cell"+id,t);
        T guide=root*RZ((30+120*j)*deg)*P(1.538f,0,0);
        c.show("m4_rail",guide*P(0,0,(depth[0]+depth[3]+.149f+.118f)*.5f)*S(1,1,depth[0]-depth[3]+.031f));
        c.show("m4_screw",guide*P(0,0,depth[0]+.192f));
    }
    T chip=root*P(0,0,depth[3]);
    c.show("m4_sensor",chip);
    V colors[]={rgb(0xb86755),rgb(0x438f89),rgb(0x438f89),rgb(0x485db5)};
    float row=mix(1.087f,-1.087f,s);
    for(int j=-16;j<16;j++)for(int i=-16;i<16;i++){
        float x=(i+.5f)*.069f,y=(j+.5f)*.069f;
        if(fabsf(x)<.55f&&fabsf(y)<.55f)continue;
        V tint=colors[(i&1)+2*(j&1)]*(.78f+.18f*rnd(128*j+i)+1.58f*sm(.167f,0,fabsf(y-row)));
        c.show("m4_photosite",chip*P(x,y,.034f),tint);
    }
    if(fabsf(row)<.568f)for(int i:{-1,1})c.show("m4_scan",chip*P(i*.83f,row,.07f)*S(.54f,1,1));
    else c.show("m4_scan",chip*P(0,row,.07f)*S(2.198f,1,1));
    float pitch=.132f+.136f*e;
    c.show("m4_guide",chip*P(0,0,-.235f)*S(1,1,.071f+6*pitch));
    for(int i=0;i<7;i++)c.show("m4_gate",chip*P(0,0,-.276f-i*pitch));
}
inline void build(Cast& c){
    makeCase(c);makeBack(c);makeScreen(c);makeLenses(c);makeChip(c);
}
} // namespace mobile
