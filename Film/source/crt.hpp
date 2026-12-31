#pragma once
#include "lab.hpp"

// 旧工作站。显像管最前端为原点，键盘朝 +Z 伸出，背壳向 -Z 收窄。
namespace terminal {
inline float glassZ(float x,float y){return -.034f*x*x-.031f*y*y;}
namespace shop {
using lab::work::housing;
using lab::work::disc;
using lab::work::screw;
using lab::work::label;
const Paint shell{rgb(0xc6beaa),.62f,.055f},old{rgb(0xa39d8c),.68f,.037f},
    bone{rgb(0xdad6c6),.54f,.04f},smoke{rgb(0x69695f),.62f,.08f},
    dust{rgb(0x514f46),.79f,.02f},charcoal{rgb(0x262723),.72f,.05f},
    slit{rgb(0x111311),.8f,.05f},cable{rgb(0x2e302f),.58f,.05f},
    glassCoat{rgb(0x111b1b),.243f,.26f},metal{rgb(0x838984),.41f,.75f},
    green{rgb(0x91e7a2),.41f,.07f,.95f},amber{rgb(0xec8431),.41f,.08f,.92f},
    phosphor{rgb(0xbbe6d8),.62f,.01f,1.06f},decay{rgb(0x66988b),.54f,.06f,.43f};
inline V surface(float x,float y,float dz=0){return {x,y,glassZ(x,y)+dz};}
inline V normal(float x,float y){return unit(V{.068f*x,.062f*y,1});}
// 四条长边也细分，让内框接触整块凸玻璃，侧面无悬空。
inline vector<V> outline(float w,float h,float r,float y,float z,bool curved=false){
    vector<V> p;
    auto corner=[&](int j,float t){
        V center=V{(j==1||j==2)?r-w:w-r,j>=2?r-h:h-r,0};
        return center+polar((j+t)*piF*.5f)*r+Y*y;
    };
    for(int j=0;j<4;j++){
        for(int k=0;k<6;k++)p.push_back(corner(j,k/6.f));
        for(int k=0;k<16;k++)p.push_back(mix(corner(j,1),corner((j+1)%4,0),k/16.f));
    }
    for(auto& v:p)v.z=z+(curved?glassZ(v.x,v.y):0);
    return p;
}
inline void join(Geo& g,const vector<V>& a,const vector<V>& b,Paint mat){
    for(int i=0,n=int(a.size());i<n;i++){
        int j=(i+1)%n;
        g.plane(a[i],a[j],b[j],b[i],unit(cross(a[j]-a[i],b[i]-a[i])),mat);
    }
}
inline void chassis(Geo& g){
    // 连续剖面依次经过后盖、颈部、前框合模缝、斜面和玻璃压边。
    auto back=outline(1.874f,1.579f,.121f,-.253f,-4.436f);
    for(int i=0,n=int(back.size());i<n;i++)
        g.facet({0,-.253f,-4.436f},back[(i+1)%n],back[i],old);
    auto next=[&](float w,float h,float r,float y,float z,Paint m,bool curved=false){
        auto q=outline(w,h,r,y,z,curved);join(g,back,q,m);back=std::move(q);
    };
    next(1.944f,1.644f,.175f,-.253f,-4.332f,old);
    next(2.079f,1.762f,.179f,-.221f,-2.827f,shell);
    next(2.684f,2.191f,.204f,-.132f,-2.041f,old);
    next(2.731f,2.249f,.21f,-.131f,-1.91f,shell);
    next(2.749f,2.265f,.217f,-.128f,-.773f,shell);
    next(2.724f,2.239f,.21f,-.128f,-.742f,dust);
    next(2.726f,2.24f,.209f,-.128f,-.703f,charcoal);
    next(2.79f,2.311f,.226f,-.128f,-.661f,old);
    next(2.796f,2.315f,.226f,-.128f,.018f,shell);
    next(2.745f,2.264f,.182f,-.128f,.089f,bone);
    next(2.538f,1.936f,.183f,0,.089f,shell);
    next(2.506f,1.9f,.182f,0,.071f,old);
    next(2.334f,1.732f,.192f,0,.049f,old,true);
    next(2.294f,1.689f,.202f,0,.022f,dust,true);
    next(2.292f,1.687f,.204f,0,-.034f,charcoal,true);
    g.patch([](float u,float v){return surface(4.68f*(u-.5f),3.461f*(v-.5f));},56,38,glassCoat);
    // 机背有电源座和视频插座，侧面与上表面都开散热槽。
    for(float s:{-1.f,1.f}){
        for(int j=0;j<12;j++){
            float z=-1.794f+.081f*j;
            g.box(P(2.743f*s,.718f,z)*RY(.015f*s),{.029f,1.737f,.041f},dust,.009f);
            g.box(P(2.752f*s,.725f,z)*RY(.015f*s),{.02f,1.691f,.026f},charcoal);
        }
        for(int j=0;j<21;j++){
            float x=(.172f+j*.112f)*s;
            g.box(P(x,2.132f,-1.356f)*RX(-.017f),{.06f,.032f,.94f},dust,.009f);
            g.box(P(x,2.139f,-1.356f)*RX(-.017f),{.038f,.031f,.901f},charcoal);
        }
        for(float y:{1.022f,-1.443f})screw(g,P(s*1.632f,y,-4.444f)*RY(piF),.08f,s+y);
        for(int i=0;i<12;i++)
            g.block({s*.811f,.947f-.099f*i,-4.445f},{1.16f,.041f,.024f},charcoal,.007f);
    }
    housing(g,P(0,-.984f,-4.451f),V{2.854f,.955f,.071f},.062f,.014f,smoke);
    housing(g,P(.589f,-.968f,-4.526f),V{.753f,.499f,.224f},.046f,.014f,charcoal);
    housing(g,P(-.59f,-.968f,-4.579f),V{.948f,.416f,.284f},.049f,.013f,old);
    for(float x:{-.965f,-.222f})screw(g,P(x,-.968f,-4.735f)*RY(piF),.071f,.8f);
    for(float s:{-1.f,1.f}){
        V q=V{s*.59f,-.968f,-4.581f};
        g.curve([&](float u){
            return q+V{s*.424f*sm(u),-2.624f*sm(u),-.756f*sinf(piF*u)-.01f+.149f*u};
        },.066f,s>0?cable:old,36,10);
    }
    // 凹槽中的两枚滚花调节轮及自锁电源开关。
    housing(g,P(1.546f,-2.123f,.104f),V{1.973f,.312f,.067f},.049f,.012f,smoke);
    for(float x:{.864f,1.386f}){
        g.block({x,-2.122f,.143f},{.398f,.216f,.019f},slit,.011f);
        T t=P(x,-2.12f,.107f)*RX(piF*.5f);
        disc(g,t,.172f,.161f,old,28);
        for(int i=0;i<12;i++)g.box(t*RZ(i*tau/24)*P(.173f,0,0),{.023f,.021f,.148f},shell);
    }
    g.block({2.19f,-2.123f,.19f},{.427f,.216f,.137f},shell,.025f);
    g.block({2.19f,-2.123f,.262f},{.019f,.101f,.009f},dust);
    g.block({1.786f,-2.119f,.147f},{.113f,.079f,.035f},charcoal,.012f);
    g.block({-2.044f,-2.089f,.102f},{.892f,.188f,.031f},smoke,.012f);
    label(g,P(-2.044f,-2.089f,.121f),"CRT 12",.091f,shell);
    using lab::work::print;
    // 显像管压边积灰、老化浅斑，以及面板滚轮对应的亮度、对比度图示。
    for(float x:{.864f,1.386f}){
        T d=P(x,-2.326f,.091f);
        g.ring(d,.029f,.041f,.002f,dust,20);
        if(x>1.f)g.ring(d*P(0,0,.001f),.001f,.031f,.002f,dust,12,0,piF*.5f,piF);
        else for(int i=0;i<8;i++)print(g,d*RZ(i*tau/8)*P(.059f,0,0),.02f,.008f,dust);
        for(int k=-2;k<=2;k++)print(g,P(x+k*.064f,-2.246f,.139f),.009f,k?.026f:.041f,shell);
    }
    label(g,P(2.191f,-2.337f,.092f),"POWER",.046f,dust);
    for(int i=0;i<84;i++){
        float x=4.305f*(rnd(862+i)-.5f),y=-1.691f-rnd(228+i)*.036f;
        lab::work::scuff(g,P(surface(x,y,.031f+(fabsf(y)-1.69f)*.61f))*RZ(rnd(831+i)*.28f),
                    .009f+.012f*rnd(i+328),.024f+.059f*rnd(i+539),i%4?dust:old);
    }
    for(int i=0;i<96;i++){
        float x=4.957f*(rnd(639+i)-.5f),y=-2.35f+.348f*rnd(583+i);
        lab::work::scuff(g,P(x,y,.0901f)*RZ((rnd(32+i)-.5f)*.69f),.005f+.009f*rnd(i+328),
                         .017f+.104f*rnd(i+152),i%3?old:bone);
    }
}
inline void base(Geo& g){
    // 旋转底托、横置主机和两只 5.25 英寸驱动器。
    disc(g,P(0,-2.546f,-1.929f)*RX(piF*.5f),1.714f,.292f,old,48);
    disc(g,P(0,-2.703f,-1.929f)*RX(piF*.5f),1.824f,.135f,dust,48);
    housing(g,P(0,-3.441f,-2.311f),V{6.188f,1.389f,4.31f},.107f,.036f,old);
    housing(g,P(0,-3.442f,-.141f),V{6.218f,1.401f,.245f},.094f,.04f,shell);
    for(float s:{-1.f,1.f}){
        for(float z:{-.586f,-3.947f})
            g.block({s*2.45f,-4.19f,z},{.593f,.122f,.552f},charcoal,.028f);
        for(int i=0;i<16;i++)
            g.block({s*3.1f,-3.448f,-3.696f+.125f*i},{.028f,.839f,.056f},smoke,.009f);
        for(float y:{-2.989f,-3.917f})screw(g,P(s*2.852f,y,-4.467f)*RY(piF),.075f,s+y);
    }
    g.block({.012f,-3.557f,-4.477f},{2.811f,.582f,.051f},metal,.014f);
    for(int j=0;j<2;j++){
        T f=P(1.327f,-3.16f-.569f*j,-.018f);
        housing(g,f,V{2.864f,.55f,.077f},.042f,.014f,dust);
        housing(g,f*P(0,0,.048f),V{2.791f,.499f,.068f},.032f,.009f,old);
        g.box(f*P(0,.042f,.087f),{2.319f,.121f,.022f},charcoal,.007f);
        g.box(f*P(0,.04f,.099f),{2.265f,.059f,.011f},slit);
        g.box(f*P(.968f,-.137f,.128f),{.403f,.118f,.125f},shell,.019f);
        g.box(f*P(-1.079f,-.132f,.087f),{.201f,.071f,.027f},charcoal);
        label(g,f*P(-.76f,-.134f,.084f),j?"B - 2HD":"A - 2HD",.064f,dust,.144f);
        label(g,f*P(.526f,-.135f,.084f),"EJECT",.05f,dust);
        for(int k=-3;k<=3;k++)g.box(f*P(.968f+.033f*k,-.135f,.191f),
                                          {.012f,.069f,.009f},old,.003f);
        for(float s:{-1.f,1.f}){
            g.box(f*P(1.174f*s,.043f,.09f),{.042f,.153f,.019f},smoke,.005f);
            g.box(f*P(.71f*s,.018f,.105f),{.521f,.006f,.002f},charcoal);
        }
        for(int i=0;i<32;i++){
            float x=(rnd(j*64+i+25)-.5f)*2.131f;
            lab::work::scuff(g,f*P(x,-.041f-.027f*rnd(16+i),.0836f)*RZ(.26f*rnd(i+417)),
                             .007f,.024f+.094f*rnd(i+86),i%4?smoke:shell);
        }
    }
    for(int i=0;i<13;i++){
        g.block({-1.759f+i*.104f,-3.474f,-.014f},{.061f,.948f,.021f},smoke,.007f);
        g.block({-1.754f+i*.104f,-3.472f,-.002f},{.039f,.925f,.013f},charcoal);
    }
    housing(g,P(-2.415f,-3.333f,.003f),V{.674f,.564f,.095f},.075f,.022f,smoke);
    housing(g,P(-2.419f,-3.322f,.087f),V{.502f,.385f,.134f},.047f,.014f,charcoal);
    label(g,P(-2.414f,-3.322f,.156f),"ON",.124f,shell);
    label(g,P(-2.416f,-2.941f,-.015f),"POWER",.068f,dust);
    for(int k=0;k<12;k++)g.block({-1.136f,-3.89f+.075f*k,.0074f},{1.316f,.009f,.003f},smoke);
    g.block({-2.457f,-3.786f,.008f},{.331f,.093f,.063f},dust);
}

inline T desk(){return P(0,-3.899f,1.795f)*RX(-1.378f);}
inline float crown(float x,float y,float w,float d){
    return .146f+.009f*sq(std::max(fabsf(x)/(w*.5f-.031f),fabsf(y)/(d*.5f-.031f)));
}
inline void key(Geo& g,T f,float w,float d,Paint m){
    // 围绕凹面做连续的圆角裙边。外沿泛黄，底口留一道注塑分模线。
    auto path=[&](float inset,float r,float z,float scale=1.f){
        vector<V> out;
        for(int j=0;j<4;j++)for(int i=0;i<4;i++){
            V p=V{(j==0||j==3?1.f:-1.f)*(.5f*w-inset-r),
                  (j<2?1.f:-1.f)*(.5f*d-inset-r),0}+r*polar((j+i/3.f)*.5f*piF);
            out.push_back(f.pt(scale*p+Z*z));
        }
        return out;
    };
    auto a=path(.001f,.026f,.018f),b=path(.004f,.026f,.035f);
    join(g,a,b,m.shade(.64f));
    auto c=path(.019f,.022f,.131f),edge=path(.024f,.021f,.148f);
    auto face=path(.031f,.018f,.155f);
    join(g,b,c,m.shade(.87f));join(g,c,edge,m);join(g,edge,face,m.shade(1.04f));
    for(float t:{.75f,.5f,.25f}){
        auto q=path(.031f,.018f,.146f+.009f*t*t,t);
        join(g,face,q,m);face=std::move(q);
    }
    for(size_t i=0;i<face.size();i++){
        size_t j=(i+1)%face.size();
        g.facet(f.pt({0,0,.146f}),face[i],face[j],m,f.z);
        g.facet(f.pt({0,0,.018f}),a[j],a[i],dust,-f.z);
    }
}
// 旧式日文键盘的片假名副刻。按键位排布在右下角，不复用显像管的点阵字库。
inline void subLegend(Geo& g,T t,int row,int col,Paint ink){
    static const char* kana[4][13]={
        // ヌ フ ア ウ エ オ ヤ ユ ヨ ワ ホ ヘ ー
        {"0969542210 174260","0969473411","09696546 363320","393a 06085867634210",
         "1959 3931 0161","0969 494030 482311","076845 1940","195950 0060","09595000 0555",
         "060959563210","0868 3930 1501 5561","032763","0565"},
        // タ テ イ ス カ ン ナ ニ ラ セ ゛ ゜
        {"291607 1859563300 1624","1959 0767 373310","692605 3630","0959472401 3460",
         "09696040 39362410","1937 674210","0868 49443110","1757 0161",
         "1959 0767554320","066856 292160","1836 3856","2848462628",nullptr},
        // チ ト シ ハ キ ク マ ノ リ レ ケ ム
        {"1859 0666 383310","1910 1653","1937 1735 674210","2701 4761","1858 0666 2940",
         "293906 2859563310","09695533 143240","59442100","1915 595320","19106065",
         "293906 1767 47443110","290160 4560",nullptr},
        // ツ サ ソ ヒ コ ミ モ ネ ル メ ロ
        {"0916 2936 695330","0767 1915 595320","1936 69442100","191160 1557",
         "09595000","1957 1654 1350","1959 0767 292160","393a 09692300 3430 3460",
         "292301 49406265","59452300 174360","0959500009",nullptr,nullptr}
    };
    auto path=kana[row-1][col-1];
    if(!path)return;
    auto decode=[](char c){return float(c=='a'?10:c-'0');};
    V a=O;bool fresh=true;
    while(*path){
        if(*path==' '){fresh=true;path++;continue;}
        V b={(decode(path[0])-3)*.0082f,(decode(path[1])-5)*.0064f,0};
        if(!fresh){
            V u=b-a;
            lab::work::print(g,t*P((a+b)*.5f)*RZ(atan2f(u.y,u.x)),len(u)+.0032f,.0084f,ink);
        }
        a=b;path+=2;fresh=false;
    }
}
inline void legend(Geo& g,T f,float w,const string& word,Paint ink,int row=0,int col=0){
    Geo pad;
    bool sub=row>0&&row<5&&col>0&&col<=(row==1?13:row==4?11:12);
    bool arrow=word=="LT"||word=="UP"||word=="RT"||word=="DN";
    T origin=sub?P(-.041f,.033f,0):P(0,.006f,0);
    float h=word.size()==1?.082f:std::min(.059f,(w-.068f)/(.89f*word.size()));
    if(arrow){
        T a=RZ(word=="UP"?0.f:word=="LT"?piF*.5f:word=="RT"?-piF*.5f:piF);
        lab::work::print(pad,a*P(0,-.009f,0),.016f,.092f,ink);
        for(float s:{-1.f,1.f})
            lab::work::print(pad,a*P(s*.022f,.021f,0)*RZ(.747f*s),.016f,.071f,ink);
    }else if(word=="YEN"){
        label(pad,origin,"Y",.08f,ink,.14f);
        for(int j=0;j<2;j++)lab::work::print(pad,origin*P(0,-.003f-j*.016f,0),.055f,.009f,ink);
    }else label(pad,origin,word,h,ink,.152f);
    if(sub)subLegend(pad,P(.054f,-.043f,0),row,col,smoke.shade(.86f));
    // 所有油墨贴合键面，同一个局部坐标系跟随下压。
    for(auto& v:pad.v){
        float x=v.p.x,y=v.p.y;
        v.p.z=crown(x,y,w,.266f)+.0012f;
        v.n.xyz=unit(V{-.93f*x,-.93f*y,1});
    }
    g.add(pad,f);
    if(word=="F"||word=="J"||(word=="5"&&!row))
        g.box(f*P(-.022f,-.066f,.151f),{.069f,.015f,.013f},bone,.004f);
}
inline void keyboard(Geo& g,Geo& enter){
    static const char* keys[6][15]={
        {"ESC","F1","F2","F3","F4","F5","F6","F7","F8","F9","F10","F11","F12","INS","CLR"},
        {"KAN","1","2","3","4","5","6","7","8","9","0","-","^","YEN","BS"},
        {"TAB","Q","W","E","R","T","Y","U","I","O","P","@","[","HOME","UP"},
        {"CAPS","A","S","D","F","G","H","J","K","L",";",":","]","DEL",""},
        {"SHIFT","Z","X","C","V","B","N","M",",",".","/","_","LT","DN","RT"},
        {"CTRL","ALT","FN","","FN","ALT","CTRL","END","PG"}
    };
    static const char* pad[6][4]={{},{"NUM","/","*","-"},{"7","8","9","+"},{"4","5","6","="},{"1","2","3","C"},{"0","00",".","ENT"}};
    T deck=desk();
    housing(g,deck,V{6.17f,2.117f,.283f},.132f,.047f,old);
    housing(g,deck*P(0,0,.116f),V{6.144f,2.093f,.13f},.13f,.026f,shell);
    housing(g,deck*P(0,.025f,.179f),V{5.876f,1.858f,.033f},.063f,.009f,charcoal);
    for(int row=0;row<6;row++){
        float y=.804f-.289f*row-(row?.093f:0.f);
        float start=-2.865f;
        int count=row==0?15:row==5?9:15;
        for(int col=0;col<count;col++){
            float width=.285f;
            if(!row&&col>0&&col<13&&col%4==1)start+=.098f;
            if(row>0&&row<5){
                if(!col)width+=.087f*(row-1);
                if(col==count-1)width=.473f-.053f*(row-1);
            }
            if(row==5)width=col==3?1.623f:.35f;
            T f=deck*P(start+width*.5f,y,.18f);
            start+=width;
            if(row==3&&col==14){
                // 回车的箭头与键帽共用局部坐标，按下时其余键保持不动。
                key(enter,{},width-.014f,.267f,smoke);
                enter.block({0,-.029f,.152f},{.162f,.015f,.006f},bone);
                enter.block({.081f,-.005f,.152f},{.015f,.058f,.006f},bone);
                enter.extrude({{-.112f,-.029f},{-.062f,-.057f},{-.062f,-.001f}},P(0,0,.152f),.006f,bone);
                label(enter,P(-.021f,.052f,.154f),"ENTER",.04f,bone,.164f);
                continue;
            }
            bool func=!row||col==0||col==14||row==5;
            Paint top=func?(col==0&&!row?smoke:old):bone;
            float age=rnd(526+row*17+col);
            top.rough=.41f+.186f*age;
            key(g,f,width-.017f,.266f,top.tint({1.f,.98f-.041f*age,.94f-.122f*age}));
            if(row==5&&col==3)continue;
            legend(g,f,width-.017f,keys[row][col],!row&&!col?bone:dust,row,col);
        }
        for(int j=0;j<4;j++){
            T f=deck*P(1.827f+.292f*j,y,.18f);
            if(!row){
                constexpr const char* names[]={"NUM","CAPS","SCR","KANA"};
                g.box(f*P(0,.031f,.038f),{.145f,.058f,.065f},smoke,.009f);
                g.box(f*P(0,.031f,.073f),{.103f,.031f,.012f},j?charcoal:green,.005f);
                label(g,f*P(0,-.043f,.020f),names[j],.034f,old,.155f);
                continue;
            }
            key(g,f,.268f,.266f,row==1||j==3?old:bone);
            legend(g,f,.268f,pad[row][j],dust);
        }
    }
    // 键盘引线从右后方出，经应力护套回到主机背部。
    vector<V> wire;
    V socket=deck.pt({2.61f,1.022f,0});
    g.rod(socket,socket-Z*.258f,.114f,old,12,.8f);
    for(int i=0;i<=24;i++){
        float u=i/24.f;
        wire.push_back(socket+V{1.032f*sm(u),-.197f*u,-.214f-.426f*u});
    }
    wire.push_back(V{3.654f,-3.907f,-4.178f});
    for(int i=0;i<=24;i++){
        float t=piF*i/24;
        wire.push_back(V{3.023f+.63f*cosf(t),-3.903f+.213f*sm(t/piF),-4.19f-.782f*sinf(t)});
    }
    g.wire(wire,.061f,old,10);
    g.block({2.386f,-3.709f,-4.497f},{.431f,.258f,.266f},smoke,.041f);
}
inline T returnKey(float press){
    return desk()*P(-2.865f+.285f*14+.174f+.367f*.5f,.804f-.289f*3-.093f,.18f-.083f*sat(press));
}

// 8 × 12 等宽点阵。每个亮点分为两道独立扫行，玻璃余辉略宽于亮芯。
constexpr unsigned letters[7][12]={
    {0x18,0x3c,0x66,0x66,0xc3,0xc3,0xff,0xff,0xc3,0xc3,0xc3,0xc3},
    {0xc3,0xe7,0xff,0xdb,0xdb,0xc3,0xc3,0xc3,0xc3,0xc3,0xc3,0xc3},
    {0x18,0x3c,0x66,0x66,0xc3,0xc3,0xff,0xff,0xc3,0xc3,0xc3,0xc3},
    {0xf8,0xfc,0xce,0xc7,0xc3,0xc3,0xc3,0xc3,0xc7,0xce,0xfc,0xf8},
    {0xff,0xff,0xc0,0xc0,0xc0,0xfc,0xfc,0xc0,0xc0,0xc0,0xff,0xff},
    {0xc3,0xc3,0xc3,0xc3,0xc3,0xc3,0xc3,0xc3,0xc3,0x66,0x7e,0x3c},
    {0x3e,0x7f,0xe3,0xc0,0xe0,0x78,0x1e,0x07,0x03,0xc7,0xfe,0x7c}
};
constexpr float advance=.523f;
inline void dotCell(Geo& g,float x,float y){
    auto strip=[&](float y0,float w,float h,float z,Paint m){
        g.plane(surface(x-w,y0-h,z),surface(x+w,y0-h,z),surface(x+w,y0+h,z),
                surface(x-w,y0+h,z),normal(x,y0),m);
    };
    strip(y,.0254f,.0274f,.004f,decay);
    for(float s:{-1.f,1.f})strip(y+.01365f*s,.0241f,.0091f,.0054f,phosphor);
}
inline void characters(Cast& c){
    for(int k=0;k<7;k++){
        Geo g;
        for(int r=0;r<12;r++)for(int col=0;col<8;col++)
            if(letters[k][r]&(128u>>col))
                dotCell(g,(k-3)*advance+(col-3.5f)*.0523f,(5.5f-r)*.055f);
        c.make("crt10_char_"+std::to_string(k),std::move(g));
    }
    // 八种位置分别贴弧，避免行光标置于平面上穿进玻璃。
    for(int i=0;i<=7;i++){
        Geo cursor;
        for(int j=0;j<6;j++)dotCell(cursor,(i-3)*advance+(j-2.5f)*.0523f,-.366f);
        c.make("crt10_cursor_"+std::to_string(i),std::move(cursor));
    }
}
} // namespace shop

inline void build(Cast& c){
    Geo monitor,tower,keys,enter;
    shop::chassis(monitor);
    shop::base(tower);
    shop::keyboard(keys,enter);
    c.make("crt13_monitor",std::move(monitor));
    c.make("crt13_drive",std::move(tower));
    c.make("crt13_keyboard",std::move(keys));
    c.make("crt13_enter",std::move(enter));
    for(int i=0;i<2;i++){
        Geo led;
        led.block(O,i?V{.165f,.052f,.019f}:V{.088f,.053f,.016f},i?shop::amber:shop::green,.005f);
        c.make(i?"crt13_read":"crt13_power",std::move(led));
    }
    shop::characters(c);
}
inline void computer(Cast& c,T root,float press,float power){
    for(auto name:{"crt13_monitor","crt13_drive","crt13_keyboard"})c.show(name,root);
    c.show("crt13_enter",root*shop::returnKey(press));
    float p=sat(power),read=p*sat(press);
    c.show("crt13_power",root*P(1.786f,-2.119f,.169f),W*(.04f+.96f*p),p);
    c.show("crt13_read",root*P(.248f,-3.292f,.088f),W*(.042f+.958f*read),read);
}
inline void text(Cast& c,T root,float progress,float power){
    float p=sat(power),v=sat(progress)*7;
    if(p<=0)return;
    int count=int(v);
    for(int i=0;i<7;i++){
        float amount=sat((v-i)*5.f)*p;
        if(amount>0)c.show("crt10_char_"+std::to_string(i),root,W*amount,amount);
    }
    float cursor=(.23f+.15f*sq(cosf(v*piF)))*p;
    c.show("crt10_cursor_"+std::to_string(std::min(7,count+(frac(v)>.09f))),root,W*cursor,cursor);
}
} // namespace terminal
