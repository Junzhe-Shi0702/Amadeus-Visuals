#pragma once
#include "letterpress.hpp"

// 结尾街区只补原有外墙、屋面与地块。所有招牌固定在世界坐标里。
namespace neighborhood {
namespace craft {
const Paint dark{rgb(0x15202a),.588f,.163f},night{rgb(0x10131b),.581f,.072f};
const Paint bay{rgb(0x2c4f6b),.438f,.187f},teal{rgb(0x16615f),.436f,.182f},vermilion{rgb(0x9c2721),.463f,.177f};
const Paint cream{rgb(0xe8d7ad),.581f,.071f},orange{rgb(0xe06722),.423f,.164f};
const Paint stripe{rgb(0xffbd62),.432f,.069f,.551f},white{rgb(0xffecc1),.533f,.093f,.494f};
const Paint stone{rgb(0x7e7771),.813f,.049f},blue{rgb(0x6da3bc),.29f,.21f,.17f},scarlet{rgb(0xff3521),.361f,.15f,1.21f};
const Paint zinc{rgb(0x9e9a92),.36f,.731f,0,Alloy},iron{rgb(0x34383c),.466f,.671f,0,Alloy};
inline T transform(const Item& a){return {a.x.xyz,a.y.xyz,a.z.xyz,a.p.xyz};}
inline void quad(Geo& g,T f,float dx,float dy,Paint p){
    V l=X*(.5f*dx),u=Y*(.5f*dy);
    g.plane(f.pt(-l-u),f.pt(l-u),f.pt(l+u),f.pt(u-l),f.z,p);
}
inline void name(Cast& c,T f,const char32_t* text,float width,float height,int style,float light=1.f){
    letter::put(c,f*S(width),text,style,height/width,1,light);
}
inline T forecast(){return P(-10.527f,15.174f,-55.035f)*RY(.096f);}
inline V foot(float x){
    // 牌面偏转，脚座仍沿屋面排齐，给原有水管与检修梯让出空间。
    T f=forecast();
    return {x,-3.17f,(-56.105f-f.p.z-x*f.x.z)/f.z.z};
}
inline void weather(Cast& c){
    Geo g;
    // 屋顶边缘的检修走道。三脚斜撑退出屋角，灯面向来车偏转五度。
    for(float x:{-3.679f,-1.564f,1.994f,3.696f}){
        V leg=foot(x),knee={x,-1.913f,-1.279f};
        g.box(P(leg+Y*.078f)*RY(-.096f),{.564f,.155f,.493f},stone);
        g.line(leg,knee,.161f,.159f,iron);
        g.line(knee,V{x,2.12f,-1.279f},.148f,.18f,iron);
        g.line(leg+Y*.111f,V{x,-1.367f,-.226f},.127f,.14f,zinc);
        g.line(leg+Y*.12f,V{x,1.791f,-.215f},.158f,.19f,iron);
        for(float h:{-1.817f,.531f,1.762f})g.block({x,h,-.771f},{.112f,.097f,1.077f},iron);
        g.block({x,2.103f,-.964f},{.067f,.068f,.786f},iron);
    }
    for(float y:{-1.694f,.412f,1.753f})g.block({0,y,-1.289f},{7.58f,.148f,.134f},zinc);
    for(int k=0;k<13;k++)g.block({-3.891f+k*.649f,-2.033f,-.814f},{.17f,.124f,1.325f},iron);
    g.block({0,-1.955f,-.741f},{8.148f,.069f,.956f},zinc);
    g.block({0,.013f,-.136f},{8.24f,3.923f,.343f},iron,.049f);
    g.block({0,0,.038f},{8.129f,3.747f,.139f},dark,.028f);
    g.block({0,0,.111f},{7.964f,3.612f,.039f},night);
    // 与第一次进门相同的暖色点阵。字迹与太阳都在灯箱压条后。
    for(float s:{-1.f,1.f}){
        g.block({0,s*1.833f,.12f},{8.066f,.077f,.157f},zinc,.011f);
        g.block({s*4.031f,0,.128f},{.091f,3.724f,.133f},zinc,.011f);
        for(int j=0;j<14;j++)g.disc(P(-3.812f+.586f*j,s*1.833f,.202f),.016f,.011f,dark,8);
    }
    for(int j=0;j<41;j++)quad(g,P(0,-1.715f+.085f*j,.132f),7.894f,.012f,dark.shade(.483f));
    for(int j=0;j<7;j++)quad(g,P(-2.789f+j*.947f,-.105f,.134f),.015f,3.36f,dark.shade(.535f));
    g.block({-2.971f,-.019f,-.394f},{.918f,1.362f,.158f},zinc,.048f);
    for(int i=0;i<7;i++)g.block({-2.971f,.305f-.096f*i,-.477f},{.731f,.042f,.037f},dark);
    g.wire({V{-2.966f,-.596f,-.422f},V{-3.14f,-1.223f,-.473f},V{-3.624f,-1.567f,-.793f},V{-3.643f,-2.494f,-1.241f},V{-3.693f,-3.129f,-1.28f}},.036f,night,7);
    g.block({-2.224f,0,-.367f},{.166f,4.096f,.126f},dark);
    g.block({0,1.945f,.226f},{8.353f,.077f,.531f},dark,.022f);
    g.block({0,1.947f,.494f},{8.362f,.063f,.04f},zinc);
    quad(g,P(1.549f,.503f,.143f),4.437f,.024f,orange.light(.761f));
    c.make("dn51_weather",std::move(g));
    Geo sun;
    sun.disc({},.877f,.026f,lit(rgb(0xff7322),1.774f),72);
    sun.ring(P(0,0,.012f),.81f,.883f,.014f,lit(rgb(0xffc54e),2.147f),72);
    sun.disc(P(0,0,.017f),.751f,.011f,lit(rgb(0xff9e27),1.647f),60);
    for(int i=0;i<12;i++){
        float h=i%2?1.376f:1.57f;
        T r=RZ(i*tau/12);
        sun.extrude({{-.094f,1.024f},{.094f,1.024f},{.073f,h},{-.067f,h}},r,.017f,lit(rgb(0xffad43),1.569f));
    }
    c.make("dn51_sun",std::move(sun));
}
inline void report(Cast& c,float t,Music m){
    T f=forecast();c.show("dn51_weather",f);
    float hot=sm(220.84f,222.051f,t);
    c.show("dn51_sun",f*P(-2.322f,-.024f,.187f),W,.871f+.413f*hot+.078f*m.lead);
    name(c,f*P(1.471f,1.089f,.172f),U"あすの天気",4.569f,.811f,letter::Tube,.958f);
    name(c,f*P(1.477f,-.605f,.178f),U"晴れ",4.463f,1.864f,letter::Dotboard,1.18f);
}
} // craft
namespace craft {
enum Shop {Clock,Radio,Repair,Coffee,Station};
inline int tenant(T f){
    // 两座空桥商场在 -149 m 与 -57 m，按实际地块固定店号，不依赖绘制顺序。
    if(len(f.x)>1.45f)return f.p.z<-100?Clock:Radio;
    auto code=noiseInt(int(roundf(f.p.x))*151+int(roundf(f.p.z))*331);
    return Repair+code%3;
}
inline string boardName(int k){return "dn51_face"+std::to_string(k);}
inline void format(Cast& c,int k){
    Geo g;T a=P(0,4.876f,.662f);
    const Paint fronts[]={vermilion.shade(.84f),bay.shade(.806f),cream,teal,dark};
    const Paint accents[]={stripe,scarlet,vermilion,white,teal};
    Paint panel=fronts[k],bar=accents[k];
    // 旧面最突出的是两条斜压带，前缘 z=.6325。新面包到其前端，保持旧立柱和挑灯。
    g.box(a,{9.626f,5.023f,.154f},iron,.046f);
    g.box(a*P(0,0,.074f),{9.512f,4.934f,.051f},panel,.011f);
    T face=a*P(0,0,.109f);
    for(float side:{-1.f,1.f}){
        g.box(face*P(4.722f*side,0,0),{.069f,4.923f,.068f},zinc);
        g.box(face*P(0,2.434f*side,0),{9.491f,.074f,.077f},zinc);
        for(int j=0;j<6;j++)g.disc(face*P(4.722f*side,-2.25f+.894f*j,.044f),.021f,.014f,iron,8);
        // 背面检修框和电缆盒；反打时仍能读出金属背板的受力结构。
        g.block({side*2.134f,4.85f,-.043f},{.123f,5.173f,.194f},iron);
        g.line({side*.201f,2.417f,-.176f},{side*4.261f,7.196f,-.176f},.076f,.118f,zinc);
        g.block({side*3.142f,2.353f,-.489f},{3.155f,.137f,.943f},iron);
        for(int j=0;j<5;j++)g.block({side*(1.58f+.777f*j),2.784f,-.887f},{.049f,.863f,.054f},zinc);
        g.block({side*3.145f,3.217f,-.885f},{3.225f,.064f,.062f},zinc);
        g.block({side*3.145f,2.839f,-.883f},{3.225f,.042f,.051f},iron);
    }
    g.block({2.94f,4.74f,-.122f},{1.036f,1.32f,.23f},stone,.022f);
    g.block({2.94f,4.74f,-.242f},{.962f,1.239f,.068f},zinc);
    g.wire({V{2.87f,4.17f,-.201f},V{2.87f,3.86f,-.253f},V{2.762f,3.728f,-.272f},V{2.155f,3.698f,-.245f},V{2.138f,2.463f,-.221f}},.048f,night);
    T stamp=face*P(-2.765f,.137f,.054f);
    if(k==Clock){
        // 老钟表行的陶瓷表盘。两处不同的圈刻与后面的信标相呼应。
        for(int i=0;i<2;i++)quad(g,face*P(1.696f,-1.642f+.156f*i,.004f),5.223f,.077f,bar);
        g.disc(stamp,1.591f,.123f,cream.light(.911f),56,.025f);
        g.ring(stamp*P(0,0,.068f),1.48f,1.609f,.095f,brass,52,.021f);
        for(int i=0;i<12;i++)g.box(stamp*RZ(i*tau/12)*P(0,1.246f,.092f),{i%3?.126f:.169f,.312f,.064f},dark);
        for(float angle:{1.084f,-.751f}){
            float l=angle>0?.776f:1.227f;
            g.box(stamp*RZ(angle)*P(0,.419f*l,.137f),{angle>0?.206f:.159f,l,.073f},night);
        }
        g.disc(stamp*P(0,0,.192f),.173f,.119f,vermilion,18);
    }else if(k==Radio){
        quad(g,face*P(0,-1.834f,0),9.333f,.632f,bar);
        quad(g,face*P(0,-1.394f,0),9.327f,.073f,cream);
        T tower=stamp*P(0,.273f,.069f);
        for(float side:{1.f,-1.f}){
            g.line(tower.pt({side*.734f,-1.489f,0}),tower.pt({0,.237f,0}),.128f,.157f,white);
            for(int i=0;i<3;i++){
                float r=.61f+i*.397f;
                g.ring(tower*P(0,.367f,0)*RZ(side<0?piF:0),r,r+.158f,.066f,i==2?bar:white,25,0,-.65f,1.323f);
            }
        }
        g.box(tower*P(0,-.866f,0),{.864f,.119f,.076f},white);
        g.disc(tower*P(0,.343f,.021f),.258f,.128f,bar,21);
    }else if(k==Repair){
        quad(g,face*P(-2.581f,0,.011f),3.566f,4.17f,bay);
        g.box(stamp*P(0,-.314f,.053f)*RZ(-.718f),{.512f,2.339f,.128f},white,.046f);
        g.ring(stamp*P(.664f,.556f,.031f),.443f,.744f,.141f,white,25,.013f,1.729f,4.495f);
        g.ring(stamp*P(-.729f,-1.176f,.031f),.193f,.47f,.114f,white,16);
        quad(g,face*P(1.866f,-1.473f,.013f),4.938f,.261f,bar);
    }else if(k==Coffee){
        g.ring(stamp*P(.957f,-.264f,.051f),.304f,.51f,.12f,cream,23);
        g.extrude({{-1.121f,.101f},{1.121f,.101f},{.674f,-.941f},{-.674f,-.941f}},stamp*P(0,0,.111f),.082f,cream);
        g.box(stamp*P(0,-1.118f,.114f),{2.79f,.166f,.087f},cream);
        for(int j=0;j<3;j++)g.curve([&](float x){return stamp.pt({.522f*(j-1)+.083f*sinf(tau*x),.381f+x*.818f,.11f});},.063f,bar,12,6);
        quad(g,face*P(1.778f,1.577f,.017f),4.937f,.077f,bar);
        quad(g,face*P(1.778f,-1.577f,.017f),4.937f,.077f,bar);
    }else{
        quad(g,face*P(0,-1.572f,.012f),9.321f,.731f,bar);
        quad(g,face*P(.923f,-1.572f,.023f),2.772f,.731f,orange);
        g.disc(stamp*P(0,.253f,0),1.47f,.091f,white,36);
        g.box(stamp*P(0,.25f,.084f),{1.974f,.351f,.082f},bay);
        g.extrude({{-.14f,.25f},{.746f,1.092f},{.746f,-.594f}},stamp*P(-.877f,0,.103f),.095f,bay);
    }
    c.make(boardName(k),std::move(g));
}
inline void adverts(Cast& c){
    for(const Item& old:c.all.at(c.names.at("sk09_billboard")).inst){
        T f=transform(old);int k=tenant(f);
        c.show(boardName(k),f);
        T a=f*P(0,4.876f,.841f);
        if(k==Clock){
            name(c,a*P(1.669f,1.463f,0),U"東京",3.351f,.856f,letter::Milk,.911f);
            name(c,a*P(1.684f,-.196f,0),U"時計",5.077f,2.13f,letter::Milk,1.191f);
        }else if(k==Radio){
            name(c,a*P(1.67f,1.486f,0),U"秋葉原",4.719f,.869f,letter::Etch,1.125f);
            name(c,a*P(1.67f,-.167f,0),U"無線",4.897f,2.116f,letter::Milk,1.324f);
        }else if(k==Repair)name(c,a*P(1.811f,.297f,0),U"修理",4.832f,1.997f,letter::Paper);
        else if(k==Coffee)name(c,a*P(1.714f,.012f,0),U"喫茶",4.613f,2.045f,letter::Milk);
        else name(c,a*P(1.616f,.461f,0),U"電器",5.284f,2.071f,letter::Etch);
    }
}
}
namespace craft {
// 右侧商场沿街面在原机位最接近观众。用原商场的柱距与窗带高度接续侧面。
inline void annex(Cast& c){
    Geo g;
    for(int side:{-1,1}){
        T wall=RY(side*piF*.5f)*P(0,0,16.061f);
        for(int row=0;row<7;row++){
            float y=2.11f+3.91f*row;
            for(int j=0;j<8;j++){
                float x=(j-3.5f)*3.088f;
                T opening=wall*P(x,y,0);
                int seed=row*61+j+side*911;
                if(rnd(seed)<.423f)quad(g,opening,2.89f,1.395f,
                    rnd(seed+171)<.811f?blue.shade(.421f+rnd(seed+32)*.578f):stripe.shade(.558f));
                if((row+j)%3)quad(g,opening*P(.681f,-.07f,.011f),1.26f,1.24f,dark.shade(.854f));
                g.box(opening*P(0,0,.065f),{.066f,1.621f,.085f},zinc);
                g.box(opening*P(1.523f,0,.066f),{.129f,1.657f,.172f},iron);
                if((row+j)%4==0)g.box(opening*P(0,.537f,.073f),{3.077f,.066f,.082f},zinc);
            }
            g.box(wall*P(0,y-.837f,.013f),{25.29f,.131f,.424f},stone);
            g.box(wall*P(0,y-.87f,.221f),{25.33f,.062f,.101f},zinc);
        }
        for(float x:{-12.23f,-6.11f,6.11f,12.23f})g.box(wall*P(x,14.461f,.038f),{.194f,28.912f,.573f},stone.shade(1.527f));
        for(float x:{-11.692f,11.726f}){
            g.rod(wall.pt({x,.117f,.365f}),wall.pt({x,29.656f,.365f}),.121f,iron,8);
            for(int j=0;j<7;j++)g.box(wall*P(x,3.91f*j+.882f,.218f),{.382f,.122f,.436f},zinc);
        }
        // 货梯机房侧面的检修门、百叶进风口与系住的避雷带。
        T roof=P(-4.719f,31.47f,-2.217f)*RY(side*.5f*piF)*P(0,0,9.751f);
        g.box(roof*P(0,2.394f,.067f),{18.013f,.189f,.323f},zinc);
        g.box(roof*P(0,-1.947f,.067f),{17.987f,.168f,.303f},stone.shade(.546f));
        for(int j=0;j<5;j++){
            T vent=roof*P((j-2)*3.306f,-.076f,.022f);
            g.box(vent,{2.827f,2.446f,.18f},iron,.043f);
            g.box(vent*P(0,0,.092f),{2.568f,2.241f,.097f},night);
            if(j!=3){
                for(int k=0;k<8;k++)g.box(vent*P(0,.953f-.262f*k,.216f)*RX(-.451f),{2.556f,.082f,.274f},zinc);
                g.box(vent*P(0,0,.211f),{.074f,2.221f,.407f},iron);
            }else{
                for(int h:{-1,1}){
                    T door=vent*P(h*.635f,0,.123f);
                    g.box(door,{1.209f,2.143f,.108f},stone);
                    g.box(door*P(0,.501f,.079f),{.951f,.631f,.084f},blue.shade(.566f));
                    g.box(door*P(-.344f*h,-.149f,.106f),{.19f,.066f,.223f},zinc);
                }
                g.box(vent*P(0,1.48f,.194f),{1.556f,.131f,.388f},white);
                g.box(vent*P(0,-1.597f,.341f),{2.96f,.82f,.894f},stone);
            }
        }
        for(int i=0;i<12;i++){
            float z=(i-5.5f)*1.506f;
            g.block({-4.719f+side*9.589f,34.476f,-2.217f+z},{.058f,.992f,.066f},iron);
        }
        for(float h:{34.391f,34.955f})
            g.block({-4.719f+side*9.589f,h,-2.217f},{.076f,.072f,16.694f},zinc);
    }
    // 机房顶层小屋。层板、压条和避雷小灯在绕塔时从光束后露出。
    T plant=P(-9.513f,34.928f,-7.652f);
    for(int i=0;i<4;i++){
        T v=plant*RY(i*.5f*piF)*P(0,0,3.059f);
        g.box(v*P(0,.959f,.069f),{6.26f,.237f,.339f},zinc);
        g.box(v*P(0,-.375f,.074f),{5.648f,.748f,.217f},dark);
        for(int j=0;j<8;j++)g.box(v*P(.726f*(j-3.5f),-.375f,.198f),{.082f,.756f,.091f},stone);
        g.box(v*P(0,-.836f,.099f),{5.869f,.112f,.376f},iron);
    }
    T hatch=plant*P(-.753f,1.136f,.368f);
    g.box(hatch,{2.675f,.171f,2.573f},stone.shade(.723f));
    g.box(hatch*P(0,.156f,0),{2.354f,.16f,2.224f},zinc);
    for(int i=0;i<5;i++)g.box(hatch*P((i-2)*.478f,.218f,0),{.079f,.12f,2.219f},iron);
    for(float x:{-1.12f,-.61f}){
        g.wire({V{x,34.154f,-7.961f},V{x,34.112f,-2.117f},V{x-.186f,34.148f,-1.47f},V{x-6.416f,34.112f,-1.473f}},.089f,zinc,8);
    }
    for(int i=0;i<4;i++)g.block({-.886f,34.048f,-3.21f-i*1.423f},{1.112f,.117f,.154f},stone);
    g.block({-13.526f,34.103f,-3.19f},{.826f,.226f,.809f},stone);
    g.rod({-13.526f,34.186f,-3.19f},{-13.526f,37.167f,-3.19f},.068f,zinc,10);
    g.disc(P(-13.526f,37.283f,-3.19f)*RX(-piF*.5f),.118f,.228f,scarlet,12,.021f);
    g.block({-9.53f,34.117f,-1.898f},{7.117f,.223f,2.426f},iron);
    c.make("dn51_mall",std::move(g));
}
inline void addMall(Cast& c){
    for(const Item& m:c.all.at(c.names.at("sk09_mall")).inst){
        T f=transform(m);
        c.show("dn51_mall",f);
        for(float x:{-11.21f,-7.821f})c.show("city9_chiller",f*P(x,34.219f,-1.898f));
    }
}
}
namespace craft {
// 普通中层楼以原有檐高和既有窗带为准。背阴侧留出雨水管和防火楼梯的位置。
inline Geo mid(int k){
    Geo g;int n=4+k;
    float top=n*3.16f;
    for(int i=0;i<4;i++){
        T wall=RY(i*piF*.5f);
        for(int j=0;j<n;j++){
            float y=1.651f+j*3.16f;
            if(i==2&&k%2){
                T exit=wall*P(-3.231f,y,6.396f);
                g.box(exit*P(0,-.137f,.019f),{4.307f,2.343f,.17f},iron);
                g.box(exit*P(-.118f,.018f,.118f),{3.941f,1.756f,.094f},j%3?dark:blue.shade(.81f));
                g.box(exit*P(1.214f,-.166f,.137f),{1.327f,2.251f,.132f},stone);
                g.box(exit*P(1.214f,.315f,.216f),{.916f,.687f,.082f},blue.shade(.616f));
                g.box(exit*P(0,-1.321f,.72f),{4.538f,.218f,1.469f},zinc);
                for(int v=0;v<=4;v++)g.box(exit*P((v-2)*1.059f,-.794f,1.368f),{.062f,1.041f,.076f},iron);
                for(float h:{-.298f,-.751f})g.box(exit*P(0,h,1.37f),{4.461f,.071f,.109f},zinc);
                if(j){
                    int sign=j%2?1:-1;
                    V a=exit.pt({-sign*1.864f,-4.462f,1.58f}),b=exit.pt({sign*1.864f,-1.302f,1.58f});
                    g.line(a,b,1.173f,.225f,stone);
                    g.line(a+Z*(-.562f)+Y*.942f,b+Z*(-.562f)+Y*.942f,.066f,.078f,zinc);
                    for(int u=0;u<5;u++){
                        V p=mix(a,b,.25f*u)-Z*.562f;
                        g.rod(p,p+Y*.942f,.038f,iron,5);
                    }
                }
                T side=wall*P(4.812f,y,6.406f);
                g.box(side,{2.13f,1.651f,.168f},iron);
                g.box(side*P(0,0,.092f),{1.894f,1.373f,.066f},j%3?blue.shade(.619f):stripe.shade(.6f));
                g.box(side*P(0,0,.156f),{.061f,1.415f,.093f},zinc);
                g.box(side*P(0,-.836f,.179f),{2.381f,.131f,.402f},stone);
                continue;
            }
            float w=i==1?7.31f:10.866f;
            T sill=wall*P(i==1?-1.47f:0,y,6.402f);
            int count=i==1?4:6;
            for(int u=0;u<=count;u++)
                g.box(sill*P((u/float(count)-.5f)*w,0,.039f),{u%2?.061f:.092f,1.793f,.12f},u%2?zinc:iron);
            g.box(sill*P(0,.481f,.056f),{w,.053f,.062f},iron);
            g.box(sill*P(0,-.831f,.059f),{w+.166f,.092f,.267f},zinc);
            if(j%3==1&&i)g.box(sill*P(-.279f*w,.879f,.181f),{.413f*w,.125f,.833f},k%2?teal:stone);
        }
    }
    for(int i=0;i<4;i++){
        T parapet=RY(i*piF*.5f);
        for(int j=-3;j<=3;j++)g.box(parapet*P(j*1.992f,top+1.002f,6.24f),{.081f,.51f,.076f},iron);
        g.box(parapet*P(0,top+1.264f,6.24f),{12.51f,.065f,.083f},iron);
    }
    for(int j:{-1,1}){
        T head=P(-2.579f,top+1.41f,-3.476f)*RY(j*piF*.5f)*P(0,0,2.681f);
        g.box(head,{2.443f,1.717f,.116f},iron);
        for(int i=0;i<6;i++)g.box(head*P(0,.662f-.27f*i,.104f)*RX(-.39f),{2.306f,.086f,.213f},zinc);
    }
    for(float z:{1.817f,2.161f}){
        g.block({1.935f,top+.193f,z},{4.018f,.113f,.111f},zinc);
        g.block({3.886f,top+.199f,.003f},{.11f,.11f,2*z},iron);
    }
    for(int j=0;j<3;j++)g.block({-2.569f,top+3.071f,-4.53f+1.124f*j},{4.952f,.072f,.084f},zinc);
    if(k%2){
        g.block({-4.918f,top+3.184f,-4.692f},{.271f,.303f,.282f},iron);
        g.block({-4.918f,top+3.38f,-4.692f},{.193f,.242f,.192f},scarlet.shade(.588f));
    }
    return g;
}
// 远处薄幕墙沿用现有实例的非均匀比例，正反两面都在各自立面的外面。
inline Geo outer(int k,bool far){
    Geo g;
    int rows=4+k;
    for(int face=0;face<4;face++){
        auto t=RY(face*piF*.5f);
        for(int i=0;i<rows;i++){
            int seed=791*k+face*419+i*37;
            T w=t*P(0,(i+.55f)/rows,.509f);
            if(far||(k==4&&face%2))quad(g,w,.846f,.478f/rows,i%3?blue.shade(.386f):dark);
            if(rnd(seed)>.693f)
                quad(g,w*P((rnd(seed+1)-.5f)*.453f,0,.001f),.213f,.441f/rows,i%2?stripe.shade(.57f):blue);
            if(!far)quad(g,w*P(0,-.243f/rows,.002f),.891f,.041f/rows,zinc);
        }
        for(int j=-1;j<=1;j++)quad(g,t*P(j*.237f,.501f,.512f),.011f,.992f,stone);
        quad(g,t*P(0,.994f,.514f),1.017f,.024f,zinc);
        if(!far){
            g.box(t*P(0,1.013f,.487f),{.99f,.037f,.021f},stone);
            g.box(t*P(0,1.037f,.489f),{1.01f,.011f,.032f},zinc);
        }
    }
    if(!far){
        g.block({-.332f,1.03f,.055f},{.167f,.062f,.572f},iron);
        g.block({.351f,1.024f,.279f},{.204f,.057f,.181f},stone);
        g.block({.37f,1.061f,.251f},{.094f,.023f,.114f},dark);
    }
    return g;
}
inline void towers(Cast& c){
    for(int k=0;k<6;k++){
        string n=std::to_string(k);
        c.make("dn51_mid"+n,mid(k));
        if(k<5){
            c.make("dn51_fringe"+n,outer(k,false));
            c.make("dn51_far"+n,outer(k,true));
        }
    }
}
inline void addTowers(Cast& c){
    for(int k=0;k<6;k++){
        string n=std::to_string(k);
        auto units=[&](const string& what,float limit){
            int mesh=c.names.at("dn51_"+what+n);
            for(auto& it:c.all.at(c.names.at("sk09_"+what+n)).inst){
                V p=it.p.xyz;
                if(sq(p.x)+sq(p.z+58.f)>sq(limit))continue;
                c.show(mesh,transform(it),it.tint.xyz,.873f);
            }
        };
        units("mid",82.1f);
        if(k<5){units("fringe",155.1f);units("far",247.f);}
    }
}
}
namespace craft {
inline T up(V p){return P(p)*RX(-.5f*piF);}
inline void signals(Geo& g,T f){
    g.disc(f*RX(-piF*.5f),.226f,.224f,stone,14);
    g.rod(f.p,f.pt({0,4.827f,0}),.094f,iron,10,.742f);
    g.box(f*P(.93f,4.319f,0),{1.903f,.103f,.141f},iron);
    g.line(f.pt({0,3.845f,0}),f.pt({.887f,4.323f,0}),.085f,.085f,zinc);
    g.box(f*P(2.247f,4.103f,.076f),{1.392f,.509f,.373f},dark,.089f);
    for(int j=-1;j<2;j++){
        T light=f*P(2.247f+j*.423f,4.098f,.296f);
        g.disc(light,.167f,.113f,j<0?lit(rgb(0x5df4c1),1.443f):iron,16,.029f);
        g.ring(light*P(0,0,.093f),.176f,.209f,.297f,dark,14,0,.08f,piF-.16f);
    }
    g.box(f*P(.159f,2.064f,0),{.331f,.715f,.379f},iron,.047f);
    for(int i=0;i<2;i++)g.box(f*P(.16f,1.914f+.301f*i,.198f),{.227f,.25f,.061f},i?scarlet:dark);
}
inline void streets(Cast& c){
    Geo g;
    const Paint chalk=cream.shade(.719f),yellow=orange.shade(.994f);
    constexpr float paint=-12.001f,street=-12.107f,junction=-88.413f;
    // 三条平行道路在高架前汇合。侧街位于 12 m 宽的老街楼与第一排普通楼之间。
    auto segment=[&](float x,float z,float w,float h,Paint mat){
        g.block({x,paint,z},{w,.018f,h},mat);
    };
    for(float s:{-1.f,1.f}){
        float cx=21.638f*s;
        g.block({cx,street,-48.504f},{6.794f,.192f,81.198f},skyline::asphalt.shade(.913f));
        for(float q:{-1.f,1.f}){
            g.block({cx+3.093f*q,-11.983f,-46.677f},{.591f,.144f,75.002f},stone);
            segment(cx+2.621f*q,-46.677f,.093f,75.012f,chalk);
            for(int j=0;j<65;j++){
                float z=-9.896f-1.145f*j;
                g.block({cx+2.844f*q,-11.89f,z},{.142f,.126f,1.125f},j%5?stone:zinc);
            }
        }
        for(int i=0;i<19;i++)segment(cx,-11.642f-i*3.979f,.112f,1.783f,chalk);
        for(float z:{-27.616f,-52.882f,-71.138f,-83.012f}){
            segment(cx,-.302f+z,.096f,1.285f,chalk);
            for(int i=-3;i<=3;i++)segment(cx+.673f*i,z,.298f,1.728f,chalk);
        }
        for(int k=0;k<3;k++){
            float z=-47.809f-k*5.489f;
            segment(cx+1.689f,z,1.822f,.117f,chalk);
            segment(cx+1.689f,z-4.811f,1.822f,.117f,chalk);
            segment(cx+.834f,z-2.431f,.093f,4.772f,chalk);
        }
        for(float z:{-18.351f,-33.321f,-59.774f,-82.111f}){
            T pole=P(cx+s*3.126f,-11.917f,z)*RY(s*piF*.5f);
            g.rod(pole.p,pole.pt({0,4.472f,0}),.061f,iron,8);
            g.rod(pole.pt({0,4.472f,0}),pole.pt({0,4.911f,-1.067f}),.061f,iron,8);
            g.box(pole*P(0,4.935f,-1.227f),{.349f,.192f,.766f},zinc,.037f);
            g.box(pole*P(0,4.814f,-1.227f),{.281f,.081f,.628f},white);
        }
        for(float z:{-63.421f,-75.819f}){
            T cover=up(V{cx+1.283f,paint,z});
            g.disc(cover,.349f,.025f,iron,14);
            g.ring(cover*P(0,0,.0141f),.252f,.293f,.019f,zinc,14);
        }
        for(float z:{-66.671f,-79.531f}){
            T r=P(1.813f*s,paint,z)*RY(s>0?piF:0);
            g.box(r*P(0,0,.151f),{.135f,.018f,1.561f},chalk);
            for(float a:{-.357f,.357f})g.box(r*P(.397f*a,0,-.589f)*RY(-a),{.137f,.024f,.823f},chalk);
        }
        g.block({s*10.78f,street,junction},{21.65f,.175f,6.399f},skyline::asphalt);
        for(int j=0;j<4;j++)segment((6.991f+3.65f*j)*s,junction,1.474f,.098f,chalk);
        for(float q:{-1.f,1.f})segment(s*11.915f,junction+q*2.897f,13.247f,.107f,chalk);
        for(int j=-3;j<=3;j++)segment(4.919f*s,junction+j*.758f,1.679f,.408f,chalk);
        segment(6.306f*s,junction-s*1.431f,.178f,2.693f,chalk);
        signals(g,P(-3.961f*s,-11.845f,junction+3.662f*s)*RY(s>0?0:piF));
        for(int j=-4;j<=4;j++)segment(.715f*j,junction+s*4.611f,.368f,1.779f,chalk);
        segment(1.69f*s,junction-s*6.009f,3.065f,.192f,chalk);
        for(int j=0;j<10;j++)g.block({s*4.383f,-11.831f,junction+s*4.765f+j*.411f*s},{.343f,.023f,.345f},yellow);
    }
    // 局部台阶和停靠指示。沿街已有的停车与两处斑马线沿用原位置。
    for(float x:{-1.136f,1.136f}){
        T t=P(1.43f*x,paint,-57.421f)*RY(x>0?piF:0);
        g.box(t,{.137f,.014f,2.041f},chalk);
        for(float a:{-1.f,1.f})g.box(t*P(.171f*a,0,-.736f)*RY(-.487f*a),{.131f,.014f,.829f},chalk);
    }
    c.make("dn51_cross",std::move(g));
}
inline void addStreets(Cast& c){
    c.show("dn51_cross");
    // 靠路边的搬运车，侧街另一侧留出转弯空间。
    for(float x:{-21.638f,21.638f}){
        c.show("st09_delivery",P(x+1.731f,-12.003f,-50.163f));
        c.show("st09_compact",P(x+1.734f,-12.003f,x<0?-55.691f:-61.176f));
    }
}
}
inline void build(Cast& c){
    craft::weather(c);
    craft::annex(c);
    craft::towers(c);
    craft::streets(c);
    for(int k=0;k<5;k++)craft::format(c,k);
}
inline void dress(Cast& c,Stage& s,float t,Music m){
    craft::report(c,t,m);
    craft::adverts(c);
    craft::addMall(c);
    craft::addTowers(c);
    craft::addStreets(c);
}
}
