#pragma once
#include "palette.hpp"

// 台式仪器使用同一组加工尺寸。面板朝 +Z，显示内容和刻字均随实物运动。
namespace lab {
namespace work {
const Paint absWhite{rgb(0xd3d6cf),.54f,.05f},caseGrey{rgb(0x858f96),.51f,.14f},
    graphite{rgb(0x272f37),.48f,.18f},rubber{rgb(0x101721),.65f,.03f},
    alu{rgb(0x9ba6b0),.35f,.81f,0,Alloy},chrome{rgb(0xcedeeb),.22f,.92f,0,Alloy},
    copper{rgb(0xdfa951),.26f,.84f,0,Alloy},black{rgb(0x050810),.65f,.04f},
    orange{rgb(0xff5120),.39f,.10f,.045f},yellow{rgb(0xffc742),.47f,.12f},
    teal{rgb(0x38bfdf),.35f,.1f},lcd{rgb(0x06111a),.28f,.14f},
    rule{rgb(0x244455),.53f,.04f,.18f},board{rgb(0x104d50),.34f,.2f},
    whiteInk{rgb(0xf1f2e9),.62f,.03f},blueCable{rgb(0x1666a1),.52f,.11f},
    amber{rgb(0xffc354),.33f,.12f,1.15f},cyan{rgb(0x2ed3ff),.28f,.14f,1.25f},
    green{rgb(0x6eeec1),.31f,.12f,1.1f},orangeLED{rgb(0xff521e),.32f,.14f,1.0f};

// 带圆角的注塑壳及面板开孔。四段倒角共用轮廓，内圈法线朝开口。
inline void housing(Geo& g,T t,V dims,float round,float bevel,Paint m,float lip=0,int steps=5){
    float w=.5f*dims.x,h=.5f*dims.y,z=.5f*dims.z;
    float r=std::min(round,.96f*std::min(w,h));
    float b=std::min({bevel,r*.45f,z*.73f});
    auto path=[&](float cut,float height){
        vector<V> p;
        for(int j=0;j<4;j++)for(int k=0;k<=steps;k++){
            V origin=V{(j==1||j==2)?r-w:w-r,j>=2?r-h:h-r,height};
            p.push_back(t.pt(origin+polar((j+float(k)/steps)*piF*.5f)*(r-cut)));
        }
        return p;
    };
    auto ring=[&](const vector<V>& a,const vector<V>& d){
        for(size_t i=0;i<a.size();i++){
            size_t j=(i+1)%a.size();
            g.plane(a[i],a[j],d[j],d[i],unit(cross(a[j]-a[i],d[i]-a[i])),m);
        }
    };
    auto a=path(b,-z),l=path(0,b-z),u=path(0,z-b),f=path(b,z);
    ring(a,l);ring(l,u);ring(u,f);
    if(lip>0){
        auto inner=path(lip,z),back=path(lip,-z);
        ring(f,inner);ring(inner,back);ring(back,a);
    }else for(size_t i=0;i<f.size();i++){
        auto j=(i+1)%f.size();
        g.facet(t.p+z*t.z,f[i],f[j],m);
        g.facet(t.p-z*t.z,a[j],a[i],m);
    }
}
inline void disc(Geo& g,T t,float radius,float h,Paint m,int n=20){
    float z=h*.5f,b=std::min(h*.17f,radius*.105f);
    g.lathe(t,{{radius-b,-z},{radius,b-z},{radius,z-b},{radius-b,z}},m,n);
    for(int k=0;k<n;k++){
        V v=t.v((radius-b)*polar(k*tau/n)),u=t.v((radius-b)*polar((k+1)*tau/n));
        V top=t.p+z*t.z,bot=t.p-z*t.z;
        g.facet(top,top+v,top+u,m);
        g.facet(bot,bot+u,bot+v,m);
    }
}
inline void screw(Geo& g,T t,float r,float turn=0){
    T f=t*RZ(turn)*S(r);
    g.lathe(f,{{1.24f,-.09f},{1.24f,.09f},{.85f,.07f}},rubber,16);
    g.lathe(f,{{1.f,.015f},{1.f,.144f},{.86f,.26f},{.69f,.307f}},alu,20);
    disc(g,f*P(0,0,.241f),.692f,.134f,alu,16);
    for(int j=0;j<4;j++){
        T h=f*RZ(j*piF/2);
        g.plane(h.pt({-.18f,0,.314f}),h.pt({.18f,0,.314f}),
                h.pt({.102f,.597f,.314f}),h.pt({-.102f,.597f,.314f}),f.z/r,black);
        g.plane(h.pt({.133f,.161f,.316f}),h.pt({.204f,.194f,.316f}),
                h.pt({.14f,.592f,.316f}),h.pt({.102f,.593f,.316f}),f.z/r,j%2?chrome:graphite);
    }
}
// 丝印和磨痕用单层薄膜，避免小尺寸实心立方体侧面产生不合理的高光。
inline void print(Geo& g,T t,float w,float h,Paint m){
    V p=t.p,a=.5f*w*t.x,b=.5f*h*t.y;
    g.plane(p-a-b,p+a-b,p+a+b,p-a+b,unit(t.z),m);
}
inline void scuff(Geo& g,T t,float width,float length,Paint m){
    g.facet(t.pt({-.5f*length,0,0}),t.pt({.5f*length,-.5f*width,0}),
            t.pt({.45f*length,.5f*width,0}),m,t.z);
}

// 丝印字模，笔画中心点在 6 × 10 方格上，转角处以角平分线连接。
inline const char* glyph(char c){
    switch(c){
        case '1':return "083a30 1050";
        case '2':return "081a5a6867010060";
        case '3':return "091a5a68675425 45546261501001";
        case '4':return "505a0262";
        case '5':return "6a0a06466562501001";
        case '6':return "595a2a0802105062645505";
        case '7':return "0a6a20";
        case '8':return "251608091a5a696856251402105061635425";
        case '9':return "01104062685a1a08061565";
        case 'A':return "003a60 1353";
        case 'B':return "000a4a69684605 054565624000";
        case 'C':return "695a1a0802105061";
        case 'D':return "000a4a68624000";
        case 'E':return "6a0a0060 0555";
        case 'F':return "000a6a 0555";
        case 'G':return "695a1a08021050616535";
        case 'H':return "000a 0565 606a";
        case 'I':return "3050 10303a1a 3a5a";
        case 'J':return "1a6a 5a52401002";
        case 'K':return "000a 6a03 2560";
        case 'L':return "0a0060";
        case 'M':return "000a346a60";
        case 'N':return "000a606a";
        case 'O':return "0802105062685a1a08";
        case 'P':return "000a4a69674505";
        case 'Q':return "0802105062685a1a08 3360";
        case 'R':return "000a4a69674505 3560";
        case 'S':return "695a1a080716546462501001";
        case 'T':return "0a6a 3a30";
        case 'U':return "0a021050626a";
        case 'V':return "0a306a";
        case 'W':return "0a1036406a";
        case 'X':return "0a60 006a";
        case 'Y':return "0a356a 3530";
        case 'Z':return "0a6a0060";
        case '/':return "006a";
        case '+':return "0565 3832";
        case '=':return "0767 0363";
        case '.':return "3130";
        case ':':return "3736 3231";
        case '*':return "0169 0961 3a30";
        case '[':return "5a1a1050";
        case ']':return "1a5a5010";
        case '^':return "063a66";
        case '@':return "400002081a5a69634547171444";
        case ',':return "4210";
        case ';':return "3736 4210";
        case '_':return "0060";
        case '-':return "0565";
        case ' ':return "";
        default:throw std::invalid_argument("未知丝印字符");
    }
}
inline void label(Geo& g,T t,const string& line,float size,Paint ink,float thick=.122f){
    for(int k=0;k<int(line.size());k++){
        char letter=line[k];
        T f=t*P((k-(line.size()-1)*.5f)*.887f*size,0,0);
        auto path=[&](const vector<V>& p,bool loop){
            int n=p.size();
            vector<V> edge;
            for(int i=0;i<n;i++){
                V a=unit(p[i]-p[(i+n-1)%n]),b=unit(p[(i+1)%n]-p[i]);
                if(!loop&&i==0)a=b;
                if(!loop&&i+1==n)b=a;
                V m=unit(a+b);
                edge.push_back(cross(Z,m)*(.5f*size*thick/std::max(.46f,dot(a,m))));
            }
            for(int i=0;i<n-1+int(loop);i++){
                int j=(i+1)%n;
                g.plane(f.pt(p[i]-edge[i]),f.pt(p[j]-edge[j]),f.pt(p[j]+edge[j]),f.pt(p[i]+edge[i]),unit(f.z),ink);
            }
        };
        vector<V> p;
        if(letter=='0'){
            for(int j=0;j<24;j++)p.push_back(polar(tau*j/24)*V{.297f,.50f,0}*size);
            path(p,true);
            continue;
        }
        auto num=[](char c){return c=='a'?10:c-'0';};
        const char* s=glyph(letter);
        while(*s){
            if(*s==' '){path(p,false);p.clear();s++;continue;}
            p.push_back(V{num(*s)*.1f-.30f,num(*(s+1))*.1f-.5f,0}*size);
            s+=2;
        }
        if(!p.empty())path(p,false);
    }
}
inline void dial(Geo& g,T t,float radius,float rot,Paint m){
    T a=t*RZ(rot)*S(radius);
    disc(g,t*P(0,0,.13f*radius),radius*1.13f,.33f*radius,rubber,32);
    g.ring(a*P(0,0,.315f),.864f,1.068f,.107f,alu,36,.018f);
    disc(g,a*P(0,0,.75f),.973f,1.14f,m.shade(.77f),36);
    for(int k=0;k<32;k++){
        T f=a*RZ(k*tau/32);
        g.box(f*P(.988f,0,.797f),{.082f,.096f,.818f},m,.018f);
        print(g,f*P(.844f,0,1.326f),.095f,.032f,m.shade(.72f));
    }
    g.ring(a*P(0,0,1.327f),.71f,.786f,.027f,m.shade(.46f),36);
    disc(g,a*P(0,0,1.348f),.76f,.126f,m,32);
    g.box(a*P(0,.54f,1.412f),{.123f,.52f,.028f},rubber);
    print(g,a*P(0,.876f,1.328f),.127f,.172f,rubber);
    g.ring(a*P(0,0,1.415f),.459f,.476f,.005f,m.shade(.8f),32);
    for(int k=-10;k<=10;k++){
        T p=t*RZ(k*.235f)*S(radius);
        print(g,p*P(0,1.338f,.025f),k%2?.028f:.052f,k%2?.092f:(k%5?.168f:.255f),graphite);
    }
    for(int s:{-1,1})label(g,t*P(s*radius*.974f,-radius*1.166f,.004f),s>0?"+":"-",radius*.279f,rubber,.187f);
}
inline void bnc(Geo& g,T t,Paint color){
    disc(g,t*P(0,0,.02f),.206f,.068f,rubber,6);
    g.ring(t*P(0,0,.059f),.137f,.187f,.06f,color,32);
    g.ring(t*P(0,0,.186f),.111f,.145f,.262f,chrome,24,.01f);
    g.ring(t*P(0,0,.22f),.038f,.116f,.079f,absWhite,24);
    g.ring(t*P(0,0,.23f),.023f,.04f,.076f,copper,12);
    g.ring(t*P(0,0,.095f),.14f,.167f,.024f,alu,24,.004f);
    g.ring(t*P(0,0,.123f),.143f,.153f,.014f,graphite,24);
    for(int j=0;j<6;j++)g.ring(t*P(0,0,.106f+.018f*j),.143f,.15f,.006f,alu,28);
    g.ring(t*P(0,0,.295f),.142f,.151f,.014f,alu,24,.002f);
    for(int j=0;j<4;j++)print(g,t*RZ(j*tau/4)*P(.032f,0,.269f),.014f,.005f,rubber);
    for(float s:{-1.f,1.f})disc(g,t*P(.15f*s,0,.242f)*RY(piF*.5f),.028f,.054f,alu,12);
}
constexpr float displayX=-.93f,displayY=.264f;
inline void buildScope(Cast& c){
    Geo g;
    housing(g,P(0,0,-.496f),V{6.97f,3.935f,2.18f},.318f,.084f,caseGrey);
    housing(g,P(0,0,-.538f),V{7.002f,3.97f,1.66f},.327f,.065f,absWhite);
    housing(g,P(0,0,.51f),V{6.96f,3.92f,.178f},.298f,.026f,graphite);
    housing(g,P(0,0,.686f),V{7.07f,4.02f,.424f},.307f,.074f,absWhite);
    for(float s:{-1.f,1.f}){
        for(float z:{-1.118f,.411f})g.block({s*2.681f,-2.056f,z},{.74f,.261f,.49f},rubber,.047f);
        for(int j=0;j<14;j++)for(float y:{-.701f,.701f})
            g.block({s*3.503f,y,-1.19f+.098f*j},{.021f,.975f,.052f},graphite,.008f);
        for(int j=0;j<16;j++)
            g.block({s*(.363f+.156f*j),1.984f,-.54f},{.079f,.012f,.859f},graphite);
        for(float y:{-1.803f,1.803f})screw(g,P(3.286f*s,y,.899f),.061f,1.2f*y);
    }
    T screen=P(displayX,displayY,.904f);
    housing(g,screen*P(0,0,.012f),V{4.814f,3.037f,.067f},.221f,.022f,caseGrey,.166f);
    housing(g,screen*P(0,0,.049f),V{4.72f,2.956f,.123f},.178f,.019f,graphite,.117f);
    housing(g,screen*P(0,0,.041f),V{4.532f,2.766f,.094f},.083f,.017f,lcd);
    for(int k=-5;k<=5;k++)
        g.box(screen*P(.399f*k,0,.088f),{k==0?.011f:.006f,2.23f,.002f},rule);
    for(int k=-4;k<=4;k++)
        g.box(screen*P(0,.277f*k,.088f),{4.f,k==0?.011f:.006f,.002f},rule);
    for(int k=-24;k<=24;k++)g.box(screen*P(.0798f*k,0,.091f),{.007f,.045f,.002f},caseGrey);
    for(int k=-19;k<=19;k++)g.box(screen*P(0,.0554f*k,.091f),{.04f,.006f,.002f},caseGrey);
    for(int j=0;j<2;j++){
        Paint m=j?cyan:amber;
        float y=j?-.531f:.531f;
        g.extrude({{-2.198f,y-.066f},{-2.025f,y},{-2.198f,y+.066f}},screen*P(0,0,.091f),.005f,m);
        label(g,screen*P(-1.838f,1.225f-2.45f*j,.093f),j?"CH2":"CH1",.088f,m);
        label(g,screen*P(-1.319f,1.225f-2.45f*j,.093f),"1.00 V",.064f,m);
    }
    label(g,screen*P(1.838f,1.225f,.093f),"RUN",.081f,green);
    label(g,screen*P(.012f,-1.225f,.093f),"500 US",.074f,caseGrey);
    label(g,screen*P(0,1.225f,.093f),"TRIG  0.00 S",.058f,caseGrey);
    label(g,screen*P(1.553f,-1.225f,.093f),"AC   1X",.058f,caseGrey);
    for(int i=-3;i<=3;i++)if(i)for(int j=-4;j<=4;j++)if(j){
        print(g,screen*P(.399f*j,.277f*i,.093f),.036f,.005f,caseGrey.shade(.64f));
        print(g,screen*P(.399f*j,.277f*i,.093f),.005f,.036f,caseGrey.shade(.64f));
    }
    // 显示面右侧的五枚软键和独立通道旋钮。
    for(int k=-2;k<=2;k++){
        T t=P(1.721f,.26f+.518f*k,.902f);
        housing(g,t,V{.299f,.287f,.039f},.052f,.008f,rubber,0,2);
        housing(g,t*P(0,0,.047f),V{.263f,.245f,.106f},.046f,.012f,caseGrey,0,2);
        label(g,t*P(0,.013f,.102f),"F"+std::to_string(3-k),.055f,rubber,.148f);
        print(g,t*P(0,-.066f,.102f),.091f,.008f,absWhite);
        g.extrude({{-.236f,0},{-.193f,.026f},{-.193f,-.026f}},t,.003f,graphite);
    }
    housing(g,P(2.624f,.303f,.904f),V{1.317f,2.91f,.023f},.071f,.005f,caseGrey);
    label(g,P(2.628f,1.631f,.925f),"TRIGGER",.09f,black);
    dial(g,P(2.624f,1.138f,.92f),.266f,.63f,absWhite);
    for(int j=0;j<2;j++){
        float x=2.345f+.567f*j;
        Paint m=j?teal:yellow;
        g.block({x,.624f,.92f},{.448f,.156f,.024f},m,.009f);
        label(g,P(x,.624f,.935f),j?"CH2":"CH1",.094f,black);
        dial(g,P(x,.256f,.92f),.169f,(j?-1.f:.44f),absWhite);
        dial(g,P(x,-.447f,.92f),.179f,(j?.39f:-.61f),m);
        label(g,P(x,-.119f,.921f),"V/DIV",.057f,graphite);
        label(g,P(x,-.031f,.921f),"POS",.047f,graphite);
        housing(g,P(x,-.893f,.921f),V{.429f,.257f,.039f},.061f,.007f,graphite,0,3);
        housing(g,P(x,-.893f,.948f),V{.392f,.226f,.124f},.051f,.016f,j?orange:green,0,3);
        label(g,P(x,-.893f,1.012f),j?"STOP":"RUN",.071f,black);
        bnc(g,P(-.72f+1.13f*j,-1.555f,.905f),m);
        g.block({-.72f+1.13f*j,-1.823f,.91f},{.812f,.032f,.022f},m);
        label(g,P(-1.08f+1.13f*j,-1.454f,.901f),j?"CH2":"CH1",.064f,graphite);
        label(g,P(-.327f+1.13f*j,-1.65f,.901f),"1M",.066f,graphite);
    }
    bnc(g,P(2.546f,-1.559f,.905f),caseGrey);
    label(g,P(1.79f,-1.554f,.904f),"EXT",.122f,graphite);
    housing(g,P(-2.864f,-1.554f,.95f),V{.466f,.367f,.146f},.099f,.022f,graphite);
    g.ring(P(-2.864f,-1.554f,1.03f),.074f,.092f,.014f,green,24,0,2.10f,5.225f);
    g.block({-2.864f,-1.492f,1.033f},{.018f,.114f,.011f},green);
    g.block({-1.923f,-1.554f,.928f},{.527f,.22f,.074f},alu,.019f);
    g.block({-1.923f,-1.554f,.962f},{.47f,.168f,.019f},black);
    g.block({-1.923f,-1.521f,.972f},{.383f,.054f,.015f},caseGrey);
    for(int k=0;k<4;k++)g.block({-2.059f+.09f*k,-1.527f,.982f},{.037f,.029f,.007f},copper);
    label(g,P(-1.923f,-1.758f,.901f),"USB",.072f,graphite);
    label(g,P(-2.56f,1.865f,.9f),"DS-210   100 MHZ",.072f,graphite,.137f);
    label(g,P(1.08f,1.871f,.9f),"2 CH",.062f,graphite);
    for(float s:{-1.f,1.f}){
        float y=s*1.939f;
        print(g,P(0,y,.899f),6.416f,.009f,caseGrey);
        for(int k=0;k<72;k++)scuff(g,P((rnd(245+k)-.5f)*6.37f,s*(1.849f+.072f*rnd(k+386)),.8994f)
                         *RZ(.33f*rnd(927+k)),.003f+.008f*rnd(k+19),.088f*rnd(k+94)+.016f,k%3?absWhite.shade(.67f):caseGrey);
    }
    c.make("lab5_scope",std::move(g));
    for(int j=0;j<2;j++){
        Geo osc;
        osc.plane({0,-.5f,0},{1,-.5f,0},{1,.5f,0},{0,.5f,0},Z,j?cyan:amber);
        c.make(j?"lab5_response":"lab5_input",std::move(osc));
    }
}

// 以独立的双工 LC 光纤收发器和两个电口呈现转换关系。插接对象是右侧 RJ45。
constexpr V jack={.286f,-.156f,.41f};
constexpr float pitch=1.532f;
inline void buildRelay(Cast& c){
    Geo g;
    housing(g,P(0,0,-1.116f),V{7.146f,2.792f,1.05f},.164f,.054f,graphite);
    housing(g,P(0,0,-.107f),V{7.14f,2.78f,1.053f},.143f,.037f,graphite,.089f);
    g.block({0,1.002f,-.127f},{6.986f,.598f,1.053f},caseGrey,.033f);
    g.block({0,-1.116f,-.127f},{6.986f,.395f,1.053f},caseGrey,.033f);
    for(float s:{-1.f,1.f}){
        for(int j=0;j<12;j++)
            g.block({s*(.354f+j*.233f),1.394f,-.635f},{.114f,.012f,1.139f},rubber,.005f);
        for(float y:{1.07f,-1.10f})screw(g,P(3.217f*s,y,.402f),.089f,s*y);
        g.block({s*2.835f,-1.449f,-.667f},{.70f,.148f,.715f},rubber,.039f);
    }
    g.block({0,.811f,.399f},{6.908f,.045f,.027f},orange);
    g.block({-1.935f,-.11f,-.107f},{3.076f,1.692f,1.012f},graphite,.015f);
    g.block({2.984f,-.11f,-.107f},{.968f,1.692f,1.012f},graphite,.015f);
    label(g,P(-2.038f,1.072f,.407f),"OPTICAL",.173f,black);
    label(g,P(1.034f,1.072f,.407f),"LAN",.182f,black);
    label(g,P(2.938f,.284f,.408f),"LINK",.117f,absWhite);
    label(g,P(.286f,1.07f,.407f),"01",.098f,graphite);
    label(g,P(1.818f,1.07f,.407f),"02",.098f,graphite);
    label(g,P(1.066f,-1.12f,.407f),"10 / 100 / 1000 BASE-T",.086f,graphite);
    print(g,P(1.061f,-.987f,.409f),2.852f,.014f,graphite);
    print(g,P(-2.04f,-.987f,.409f),2.33f,.014f,graphite);
    T sfp=P(-2.036f,-.11f,.41f);
    housing(g,sfp*P(0,0,.024f),V{1.674f,1.14f,.24f},.113f,.02f,alu);
    g.box(sfp*P(0,0,.16f),{1.511f,.901f,.204f},rubber,.032f);
    for(float s:{-1.f,1.f}){
        T q=sfp*P(s*.342f,0,0);
        g.box(q*P(0,0,.336f),{.603f,.761f,.486f},blueCable,.029f);
        g.box(q*P(0,0,.641f),{.479f,.534f,.319f},caseGrey,.029f);
        g.box(q*P(0,.354f,.504f)*RX(-.23f),{.277f,.091f,.656f},teal,.02f);
        for(int k=0;k<5;k++)
            g.box(q*P(0,.354f,.504f)*RX(-.23f)*P(0,.046f,.031f+k*.049f),
                  {.212f,.019f,.018f},teal.shade(.66f),.004f);
        g.box(q*P(0,0,.784f),{.481f,.551f,.029f},alu,.006f);
        for(int k=0;k<6;k++)
            disc(g,q*P(0,0,.85f+.094f*k),.229f-.014f*k,.082f,blueCable,16);
        disc(g,q*P(0,0,.995f),.15f,.555f,blueCable);
        g.curve([&](float u){
            return q.pt({-.342f*s*u*u*u,-1.49f*sm(u),1.235f+.642f*sinf(piF*.5f*u)});
        },.068f,orange,32,10);
        label(g,q*P(0,-1.036f,0),s>0?"TX":"RX",.116f,black);
    }
    for(int j=0;j<2;j++){
        T f=P(jack+X*(pitch*j));
        // 八根弹性接触片向内倾斜，周围留出插舌空间。
        g.box(f*P(0,0,-.917f),{1.505f,1.493f,.088f},black);
        for(float s:{-1.f,1.f}){
            g.box(f*P(.485f*s,-.578f,-.421f),{.544f,.369f,.961f},rubber,.021f);
            g.box(f*P(.646f*s,0,-.42f),{.219f,.845f,.963f},black,.014f);
            g.box(f*P(0,.746f*s,.046f),{1.424f,.051f,.078f},alu,.013f);
            g.box(f*P(.718f*s,0,.045f),{.051f,1.476f,.078f},alu,.013f);
            g.box(f*P(.554f*s,0,.071f),{.053f,.786f,.033f},graphite,.006f);
            g.box(f*P(.593f*s,0,.075f),{.021f,.844f,.025f},alu,.004f);
            for(int i=-1;i<=1;i++){
                T clip=f*P(.646f*s,i*.247f,.065f);
                g.box(clip,{.092f,.157f,.013f},rubber,.003f);
                g.box(clip*RY(-s*.197f)*P(-s*.031f,0,.013f),{.095f,.104f,.022f},alu,.005f);
            }
            for(float y:{.312f,-.312f})
                g.box(f*P(s*.527f,y,-.39f),{.019f,.053f,.77f},alu,.004f);
        }
        for(int k=0;k<8;k++){
            T pin=f*P((k-3.5f)*.104f,.364f,-.339f);
            g.box(pin*RX(-.136f),{.044f,.026f,.609f},copper,.005f);
            g.box(f*P((k-3.5f)*.104f,.365f,.007f)*RX(.38f),{.041f,.026f,.11f},copper,.005f);
            g.box(f*P((k-3.5f)*.104f,.414f,.069f),{.064f,.087f,.017f},graphite,.004f);
            g.box(f*P((k-3.5f)*.104f,.398f,.081f),{.041f,.065f,.013f},copper,.003f);
            g.box(f*P((k-3.5f)*.104f,.073f,-.863f),{.032f,.548f,.02f},graphite);
        }
        g.box(f*P(0,.578f,-.421f),{1.514f,.369f,.961f},rubber,.021f);
        g.box(f*P(0,-.631f,-.421f),{.443f,.263f,.961f},rubber,.013f);
        label(g,f*P(0,-.582f,.065f),j?"02":"01",.116f,whiteInk);
        label(g,f*P(0,.611f,.065f),j?"TX":"RX",.067f,caseGrey);
        for(int i=0;i<3;i++)print(g,f*P(0,-.438f-.02f*i,.064f),.285f,.009f,caseGrey);
        for(float s:{-1.f,1.f}){
            g.box(f*P(s*.467f,.554f,.061f),{.272f,.121f,.033f},black,.011f);
            g.box(f*P(s*.467f,.554f,.081f),{.224f,.084f,.03f},graphite,.011f);
        }
    }
    for(int i=0;i<3;i++){
        float y=-.053f-.302f*i;
        disc(g,P(2.946f,y,.407f),.084f,.033f,rubber,16);
        g.ring(P(2.946f,y,.421f),.079f,.104f,.021f,alu,24,.003f);
        label(g,P(3.256f,y,.404f),i==0?"PWR":i==1?"ACT":"TX",.069f,caseGrey);
    }
    c.make("lab7_switch",std::move(g));
    Geo plug;
    // 透明壳的实体棱边、锁舌和穿线槽。透视窗口让八根内芯和卡位始终可辨。
    const Paint clear{rgb(0x97c6d7),.152f,.41f,.018f,Crystal};
    for(float s:{-1.f,1.f}){
        plug.block({s*.461f,0,.191f},{.063f,.545f,.377f},clear,.017f);
        plug.block({s*.461f,0,.762f},{.063f,.182f,.769f},clear,.017f);
        plug.block({s*.421f,.268f,.598f},{.103f,.055f,1.174f},chrome,.012f);
        plug.block({s*.391f,-.264f,.575f},{.164f,.055f,1.144f},clear,.015f);
    }
    plug.block({0,-.215f,.548f},{.923f,.082f,1.095f},clear,.015f);
    plug.block({0,0,.051f},{.977f,.552f,.106f},clear,.019f);
    for(float z:{.413f,1.075f})housing(plug,P(0,0,z),V{.981f,.612f,.123f},.094f,.017f,clear,.071f);
    const Paint colors[]={absWhite,orange,whiteInk,blueCable,absWhite,board,whiteInk,brass};
    for(int k=0;k<8;k++){
        float x=(k-3.5f)*.104f;
        plug.block({x,.283f,.239f},{.095f,.031f,.441f},clear,.006f);
        plug.block({x,.242f,.226f},{.069f,.142f,.391f},copper,.007f);
        plug.block({x,.311f,.297f},{.041f,.006f,.183f},copper.shade(.65f));
        for(int i=0;i<3;i++)
            plug.block({x,.313f,.078f+.052f*i},{.053f,.004f,.009f},copper.shade(.46f));
        plug.curve([&](float u){return V{x*(1-.687f*sm(u)),.194f-.171f*sm(u),.294f+.992f*u};},.041f,colors[k],12,8);
        if(k%2==0){
            Paint band=k==0?orange:k==2?board:k==4?blueCable:brass;
            plug.curve([&](float v){
                float u=.046f+.76f*v,a=1.7f*v;
                return V{x*(1-.687f*sm(u))+.039f*sinf(a),.194f-.171f*sm(u)+.039f*cosf(a),.294f+.992f*u};
            },.008f,band,12,5);
        }
    }
    plug.block({0,-.303f,.292f},{.346f,.132f,.211f},clear,.017f);
    Geo spring;
    spring.block({0,0,.415f},{.294f,.058f,.87f},clear,.011f);
    spring.block({0,0,.824f},{.343f,.084f,.237f},absWhite,.012f);
    for(int i=0;i<4;i++)spring.block({0,-.043f,.743f+i*.055f},{.287f,.017f,.024f},caseGrey,.004f);
    c.make("lab7_latch",std::move(spring));
    housing(plug,P(0,0,1.297f),V{1.011f,.688f,.388f},.111f,.044f,blueCable);
    T top=P(0,.345f,1.294f)*RX(-piF*.5f);
    print(plug,top,.558f,.216f,blueCable.shade(.48f));
    print(plug,top*P(0,0,.001f),.536f,.193f,blueCable.shade(.88f));
    label(plug,top*P(0,0,.003f),"CAT 5E",.079f,caseGrey,.143f);
    for(float s:{-1.f,1.f})for(int i=0;i<3;i++)
        plug.block({.351f*s,.345f,1.209f+.084f*i},{.083f,.019f,.029f},blueCable.shade(.56f),.004f);
    plug.lathe({},{{.309f,1.43f},{.193f,2.139f},{.093f,2.14f}},blueCable,24);
    for(int i=0;i<6;i++)disc(plug,P(0,0,1.537f+.104f*i),.313f-.017f*i,.061f,blueCable);
    plug.curve([](float u){return V{3.125f*u*u,-1.616f*sm(u),2.081f+1.408f*u-.971f*u*u};},.13f,blueCable,32,12);
    c.make("lab7_plug",std::move(plug));
    Geo port;
    port.block(O,{.224f,.084f,.023f},green,.009f);
    c.make("lab7_traffic",std::move(port));
    for(int i=0;i<2;i++){
        Geo lamp;
        disc(lamp,{},.064f,.019f,i?orangeLED:green,16);
        c.make(i?"lab7_wait":"lab7_link",std::move(lamp));
    }
}

// 纸签与阻燃膜分别压在冲压平台和板卡的隔离衬垫上。条码是几何图案。
inline void inventory(Geo& g,T t,bool modern){
    Paint paper=modern?Paint{rgb(0x263238),.59f,.065f}:Paint{rgb(0xd7cdb2),.76f,.019f};
    Paint ink=modern?Paint{rgb(0xe0e2cf),.56f,.05f}:Paint{rgb(0x292c2d),.68f,.016f};
    Paint stamp=modern?Paint{rgb(0x66a6a2)}:Paint{rgb(0x8d4430)};
    Paint faded=modern?Paint{rgb(0xa4b8ad)}:Paint{rgb(0x59605b)};
    if(modern)housing(g,t*P(0,0,-.011f),V{2.204f,1.177f,.022f},.043f,.003f,rubber,0,3);
    else housing(g,t*P(0,0,-.036f),V{2.245f,1.214f,.071f},.074f,.013f,alu,0,5);
    housing(g,t,V{2.156f,1.145f,.008f},.03f,.002f,paper,0,4);
    T p=t*P(0,0,.0053f);
    print(g,p*P(-.749f,.436f,0),.53f,.155f,stamp);
    label(g,p*P(-.749f,.436f,.001f),modern?"SSD":"HDD",.091f,paper,.154f);
    label(g,p*P(-.063f,.439f,0),modern?"NF-1024":"HD-0320",.086f,ink,.142f);
    label(g,p*P(.699f,.445f,0),modern?"3.3V DC":"5V DC",.059f,faded);
    for(float y:{.319f,-.193f})print(g,p*P(0,y,0),2.016f,.011f,faded);
    label(g,p*P(-.373f,.058f,0),modern?"2025":"2010",.356f,ink,.147f);
    print(g,p*P(.354f,.064f,0),.011f,.428f,faded);
    label(g,p*P(.685f,.186f,0),modern?"1024 GB":"320 GB",.082f,ink,.136f);
    label(g,p*P(.685f,.046f,0),modern?"FLASH":"5400 RPM",.059f,faded);
    label(g,p*P(.685f,-.079f,0),modern?"REV 03":"REV 01",.058f,faded);
    float x=-1.003f;
    for(int i=0;x<.447f;i++){
        float w=.008f*(1+int(noiseInt(i+100*modern)%4));
        print(g,p*P(x+w*.5f,-.339f,0),w,.177f,ink);
        x+=w+.009f*(1+noiseInt(i+27)%2);
    }
    label(g,p*P(-.273f,-.487f,0),modern?"S/N   N2C-38711509":"S/N   H7A-11804625",.051f,ink);
    label(g,p*P(.764f,-.306f,0),modern?"TYPE B":"TYPE A",.066f,ink);
    label(g,p*P(.764f,-.455f,0),"JAPAN",.054f,faded);
    // 边角沾污和细小磨白只占局部，年份不做随机破损。
    for(int k=0;k<(modern?17:68);k++){
        T q=p*P(2.014f*(rnd(874+k)-.5f),(k%2?1:-1)*(.525f+.043f*rnd(582+k)),.0017f)
             *RZ((rnd(83+k)-.5f)*.24f);
        scuff(g,q,.005f+.013f*rnd(732+k),.037f+.121f*rnd(199+k),paper.shade(k%4?.73f:1.19f));
    }
}
inline void components(Geo& g,T t){
    for(int j=0;j<2;j++)for(int k=0;k<9;k++){
        T f=t*P((k-4)*.108f,j*.163f,0);
        g.box(f,{.067f,.124f,.047f},j?graphite:brass,.006f);
        for(float s:{-1.f,1.f})g.box(f*P(0,s*.049f,.006f),{.069f,.027f,.046f},alu);
    }
}
inline void buildDates(Cast& c){
    Geo old;
    housing(old,P(0,0,-.087f),V{2.913f,3.979f,.454f},.196f,.049f,graphite);
    housing(old,P(0,.039f,.145f),V{2.896f,3.871f,.165f},.185f,.029f,alu);
    housing(old,P(0,.021f,.217f),V{2.764f,3.747f,.052f},.16f,.012f,chrome,.042f);
    // 冲压的金属盘盖，主轴圆台及支点。
    disc(old,P(0,.548f,.231f),1.171f,.067f,alu,64);
    old.ring(P(0,.548f,.268f),1.027f,1.10f,.031f,chrome,64,.009f);
    old.ring(P(0,.548f,.27f),.862f,.882f,.012f,graphite,64);
    disc(old,P(0,.548f,.281f),.313f,.063f,chrome,40);
    screw(old,P(0,.548f,.32f),.114f,.47f);
    disc(old,P(.838f,-1.35f,.243f),.279f,.072f,graphite,32);
    screw(old,P(.838f,-1.35f,.275f),.114f,.24f);
    for(float s:{-1.f,1.f}){
        for(float y:{-1.647f,0.f,1.665f})screw(old,P(s*1.234f,y,.234f),.077f,s+y);
        for(float y:{-1.281f,1.281f})screw(old,P(s*1.455f,y,-.047f)*RY(s*piF/2),.073f,y);
    }
    T axle=P(0,.548f,.265f);
    old.lathe(axle,{{.306f,.029f},{.368f,.012f},{.381f,.002f}},alu,48);
    old.ring(axle*P(0,0,.049f),.173f,.207f,.006f,alu,32);
    for(int i=0;i<6;i++){
        T f=axle*RZ(tau*i/6+.15f)*P(.25f,0,.048f);
        old.ring(f,.018f,.034f,.008f,alu,12);
        disc(old,f,.017f,.008f,graphite,12);
    }
    for(int i=0;i<3;i++)old.lathe(axle,{{.426f+i*.151f,.001f},{.443f+i*.151f,.009f},{.454f+i*.151f,.001f}},alu,56);
    for(float s:{-1.f,1.f}){
        T f=P(.927f*s,1.574f,.23f)*RZ(.57f*s);
        housing(old,f,V{.421f,.166f,.042f},.07f,.01f,chrome,0,3);
        housing(old,f*P(0,0,.016f),V{.356f,.112f,.024f},.048f,.007f,alu,0,3);
        for(int i=0;i<4;i++)print(old,P(s*1.226f,.853f+i*.058f,.229f),.103f,.024f,graphite);
    }
    for(int i=0;i<74;i++){
        T p=P(1.412f*(rnd(i+489)-.5f),.908f+.26f*rnd(i+841),.2656f)*RZ((rnd(i+558)-.5f)*1.1f);
        scuff(old,p,.003f+.006f*rnd(i+135),.076f+.24f*rnd(i+453),alu.shade(i%3?.5f:1.5f));
    }
    inventory(old,P(0,-.463f,.287f),false);
    label(old,P(-.586f,-1.217f,.229f),"SATA II",.097f,graphite);
    label(old,P(-.442f,-1.398f,.229f),"DATA     POWER",.065f,graphite);
    for(int i=0;i<2;i++)housing(old,P(-.485f,-1.55f-.112f*i,.231f),V{1.349f,.072f,.04f},.032f,.009f,alu,0,3);
    housing(old,P(.312f,-1.31f,.231f),V{.211f,.116f,.016f},.038f,.003f,graphite,0,3);
    old.ring(P(.838f,-1.35f,.284f),.143f,.216f,.017f,alu,32);
    old.block({-.12f,-2.006f,-.076f},{2.257f,.183f,.291f},rubber,.024f);
    for(int k=0;k<22;k++)old.block({-1.133f+k*.092f+(k>=15?.107f:0),-2.045f,.075f},{.058f,(k%4?.097f:.127f),.014f},copper);
    housing(old,P(0,-.35f,-.313f),V{2.405f,2.919f,.062f},.082f,.01f,board);
    old.block({.194f,-.995f,-.371f},{1.256f,.695f,.088f},black,.021f);
    components(old,P(0,.136f,-.373f));
    c.make("lab8_disk",std::move(old));
    Geo card;
    housing(card,P(0,0,-.054f),V{2.949f,3.998f,.308f},.185f,.028f,rubber);
    housing(card,P(0,0,.091f),V{2.947f,3.998f,.211f},.181f,.029f,caseGrey,.096f);
    housing(card,P(0,0,.133f),V{2.725f,3.726f,.099f},.123f,.019f,board);
    for(float s:{-1.f,1.f}){
        for(float y:{-1.695f,1.695f}){
            T f=P(s*1.188f,y,.19f);
            card.ring(f,.064f,.126f,.023f,copper,24);
            screw(card,f,.077f,s+y);
        }
        // 两枚 NAND 封装和扇出走线。
        T f=P(s*.619f,.968f,.239f);
        card.box(f,{.941f,1.01f,.114f},black,.035f);
        disc(card,f*P(-.345f,.392f,.06f),.035f,.009f,caseGrey,12);
        label(card,f*P(0,.162f,.059f),"NAND",.102f,caseGrey);
        label(card,f*P(0,-.014f,.059f),s>0?"K9-C324":"K9-C323",.057f,caseGrey.shade(.72f));
        label(card,f*P(0,-.126f,.059f),"L05  8B",.046f,caseGrey.shade(.57f));
        for(int i=0;i<5;i++)print(card,f*P(-.212f+i*.103f,-.329f,.059f),.068f,.027f,caseGrey.shade(.33f));
        for(float d:{-1.f,1.f}){
            print(card,P(.619f*s+.496f*d,.974f,.184f),.011f,1.044f,whiteInk.shade(.54f));
            for(float y:{.445f,1.497f})print(card,P(.619f*s+.438f*d,y,.184f),.127f,.012f,whiteInk);
        }
        for(int i=0;i<13;i++){
            T q=P(s*1.221f,.362f+.084f*i,.186f);
            card.ring(q,.012f,.023f,.006f,copper,10);
            print(card,q*P(0,0,.001f),.02f,.02f,rubber);
            if(i%3==1)print(card,q*P(-s*.056f,0,0),.061f,.012f,teal.shade(.6f));
        }
        for(int k=0;k<6;k++){
            float x=s*(.346f+k*.094f);
            card.wire({V{x,.5f,.185f},V{x,.391f,.185f},V{x+s*.159f,.229f,.185f},V{x+s*.159f,.079f,.185f}},.008f,teal,5);
        }
        components(card,P(.548f*s,1.563f,.204f));
    }
    inventory(card,P(0,-.463f,.202f),true);
    for(int i=0;i<9;i++){
        float x=-.916f+.055f*i;
        card.wire({V{x,-1.612f,.185f},V{x,-1.657f,.185f},V{x-.047f,-1.705f,.185f}},.005f,teal.shade(.73f),5);
    }
    for(float s:{-1.f,1.f}){
        for(int i=0;i<8;i++){
            T t=P(s*.079f,-.89f+i*.167f,.185f);
            card.ring(t,.012f,.023f,.005f,alu,10);
        }
        for(int i=0;i<8;i++)print(card,P(-.944f+.073f*i,-1.402f+.242f*s,.194f),.039f,.048f,alu);
    }
    card.block({-.691f,-1.402f,.228f},{.709f,.453f,.092f},graphite,.012f);
    label(card,P(-.691f,-1.362f,.276f),"CTRL",.077f,caseGrey);
    label(card,P(-.69f,-1.493f,.276f),"B32-01",.039f,caseGrey);
    label(card,P(.027f,-1.144f,.186f),"C11   R32",.044f,absWhite);
    label(card,P(-1.209f,.04f,.187f)*RZ(piF*.5f),"PCB  A-03",.064f,absWhite);
    label(card,P(1.182f,-.206f,.187f)*RZ(-piF*.5f),"U2   C09",.054f,absWhite);
    components(card,P(.522f,-1.468f,.213f));
    for(int k=0;k<29;k++)card.block({-1.002f+.072f*k+(k>20?.063f:0),-1.782f,.191f},{.051f,.157f,.019f},copper);
    c.make("lab8_card",std::move(card));
    Geo lamp;
    lamp.block(O,{.17f,.072f,.04f},green,.013f);
    c.make("lab8_status",std::move(lamp));
}
} // namespace work

inline void build(Cast& c){
    work::buildScope(c);
    work::buildRelay(c);
    work::buildDates(c);
}

// 以触发脉冲后的阻尼振铃模拟示波器采样。第二路延迟，先漏掉第三拍，再添一拍。
inline float sample(float u,float t,float phase,bool second){
    float x=u-(second?.039f:0);
    float voltage=.014f*sinf(169*x+12*t)+.009f*sinf(249*x-7*t);
    constexpr float trigger[]={.077f,.245f,.453f,.696f,.835f};
    for(int j=0;j<5;j++){
        float d=x-trigger[j]-.004f*sinf(t*5+j);
        float amp=(j==4?float(second)*sat(phase):second&&j==2?sat(phase):1.f);
        if(d>0)voltage+=amp*expf(-24*d)*sinf(227*d);
    }
    return voltage;
}
inline void scope(Cast& c,T root,float t,float call,float answer,float phase){
    c.show("lab5_scope",root);
    constexpr int n=240;
    for(int j=0;j<2;j++){
        int id=c.names.at(j?"lab5_response":"lab5_input");
        float strength=sat(j?answer:call);
        auto point=[&](float u){
            return V{work::displayX+(u-.5f)*3.982f,work::displayY+(j?-.531f:.531f)
                   +.51f*strength*sample(u,t,phase,j),1.007f};
        };
        V a=point(0);
        for(int k=1;k<=n;k++){
            V b=point(float(k)/n),d=b-a;
            V m=unit(d);
            c.show(id,root*T{d+.011f*m,cross(Z,m)*.018f,Z,a-.0055f*m},W,.47f+.73f*strength);
            a=b;
        }
    }
}
inline V tip(float change){return work::jack+Z*mix(1.037f,-.693f,sat(change));}
inline void relay(Cast& c,T root,float change,float step){
    c.show("lab7_switch",root);
    c.show("lab7_plug",root*P(tip(change)));
    float clamp=sm(.74f,.93f,change)*(1-sm(.93f,.965f,change));
    c.show("lab7_latch",root*P(tip(change))*P(0,-.313f,.292f)*RX(.205f-.17f*clamp));
    float ready=sm(.94f,.98f,change),traffic=ready*sat(step);
    for(int j=0;j<2;j++){
        float level=j?traffic:ready;
        for(float s:{-1.f,1.f}){
            float k=.055f+level*(s<0?1.f:.21f+.87f*traffic);
            c.show("lab7_traffic",root*P(work::jack+V{work::pitch*j+.467f*s,.554f,.104f}),W*k,k);
        }
    }
    for(int i=0;i<3;i++){
        float k=i==0?1.f:i==1?.055f+ready:.06f+traffic;
        c.show(i==2?"lab7_wait":"lab7_link",root*P(2.946f,-.053f-.302f*i,.433f),W*k,k);
    }
}
inline V datePosition(int i,float slide){
    float f=1-sat(slide);
    return i?V{1.574f,-.568f*f,.095f+.337f*f}:V{-1.574f,.568f*f,-.337f*f};
}
inline void dates(Cast& c,T root,float slide){
    for(int i=0;i<2;i++){
        T f=root*P(datePosition(i,slide));
        float on=i?.04f+sm(.76f,1.f,slide):.72f;
        c.show(i?"lab8_card":"lab8_disk",f);
        c.show("lab8_status",f*(i?P(.936f,-1.189f,.203f):P(.312f,-1.31f,.248f)),W*on,on);
    }
}
} // namespace lab
