#pragma once
#include "palette.hpp"
namespace skyline {
const Paint cement{rgb(0x858788),.74f,.08f},grout{rgb(0x5c6269),.72f,.08f},tile{rgb(0xc0bcb1),.61f,.08f},
    cladding{rgb(0x8a9ba2),.43f,.45f,0,Alloy},zinc{rgb(0xbec7c5),.34f,.66f,0,Alloy},
    oxide{rgb(0x426663),.44f,.44f,0,Alloy},steel{rgb(0x3a4b55),.38f,.61f,0,Alloy},
    black{rgb(0x19242f),.38f,.27f},glass{rgb(0x233c51),.177f,.57f,0,Shell},
    smoke{rgb(0x3c5970),.239f,.57f,0,Shell},asphalt{rgb(0x30323b),.73f,.09f},
    sodium{rgb(0xffc391),.31f,.17f,.95f},tube{rgb(0xc3e3f4),.27f,.22f,.87f},
    enamel{rgb(0xecdfc6),.32f,.21f},scarlet{rgb(0xab3c32),.337f,.18f},
    signal{rgb(0xff5627),.28f,.11f,2.14f},blue{rgb(0x2a5782),.38f,.26f};
inline void faceplate(Geo& g,T t,float x,float y,Paint p){
    V u=t.x*x*.5f,v=t.y*y*.5f;
    g.plane(t.p-u-v,t.p+u-v,t.p+u+v,t.p-u+v,unit(t.z),p);
}
inline void axle(Geo& g,T t,float r,float h,Paint p,int n=10){
    g.lathe(t,{{r,-h*.5f},{r,h*.5f}},p,n);
    for(int s:{-1,1}){
        auto k=g.vert(t.pt(Z*(s*h*.5f)),t.z*s,p);
        for(int j=0;j<n;j++)g.vert(t.pt(Z*(s*h*.5f)+polar(tau*j/n)*r),t.z*s,p);
        for(int j=0;j<n;j++)g.tri(k,k+1+j,k+1+(j+1)%n);
    }
}
inline void brace(Geo& g,V a,V b,float w,Paint p){g.box(between(a,b),{w,w,1},p);}
constexpr float period=36.f,speed=13.f,arrival=72.345f,spacing=18.74f;
inline T viaduct(){return P(0,-2.34f,-102)*RY(atanf(.30f));}
inline float trainX(float time){return speed*period*(frac((time-arrival)/period+.5f)-.5f)-9.622f;}
inline V carriage(float time,int i=0){return viaduct().pt(V{trainX(time)-i*spacing,1.95f,0});}

inline V front(float time){return viaduct().pt(V{trainX(time)+9.622f,2.39f,0});}
inline void makeTrain(Cast& c){
    Geo car,cab,bow;
    car.block({0,1.198f,0},{18.229f,1.09f,2.938f},zinc,.063f);
    car.block({0,3.244f,0},{18.225f,.497f,2.937f},zinc,.048f);
    car.block({0,2.357f,0},{18.008f,1.402f,.041f},sodium.shade(.534f));
    car.block({0,.679f,0},{18.091f,.205f,2.883f},steel,.034f);
    car.block({0,3.482f,0},{18.023f,.278f,2.677f},cladding,.108f);
    for(int s:{-1,1}){
        car.block({s*9.066f,2.354f,0},{.128f,1.51f,2.831f},zinc);
        car.block({s*9.239f,1.944f,0},{.273f,2.271f,1.988f},black);
    }
    for(int s:{-1,1}){
        T side=S(1,1,s);
        for(int q:{-1,1})car.box(side*P(0,2.363f+.609f*q,1.402f),{18.137f,.16f,.156f},black);
        for(int j=0;j<4;j++)car.box(side*P((j-1.5f)*4.48f,2.353f,1.319f),{1.943f,1.39f,.306f},black);
        car.box(side*P(0,1.404f,1.47f),{17.98f,.238f,.027f},scarlet);
        car.box(side*P(0,1.188f,1.47f),{17.98f,.082f,.028f},steel);
        car.box(side*P(0,3.092f,1.47f),{17.975f,.083f,.035f},scarlet);
        car.box(side*P(0,3.322f,1.469f),{17.943f,.039f,.073f},zinc);
        for(int i=-1;i<=1;i++)for(int j:{-1,1}){
            T win=side*P(i*4.48f+.629f*j,2.363f,1.489f);
            car.box(win*P(0,0,-.472f),{1.259f,1.119f,.089f},(i==1&&j<0?tube:sodium).shade(.69f));
            for(int k:{-1,1}){
                car.box(win*P(.627f*k,0,-.09f),{.063f,1.169f,.174f},black);
                car.box(win*P(.592f*k,0,-.08f),{.023f,1.135f,.121f},zinc);
                car.box(win*P(.35f*k,0,-.254f),{.022f,1.134f,.021f},cladding);
            }
            car.box(win*P(0,.319f,-.046f),{1.191f,.044f,.079f},steel);
            car.box(win*P(0,.448f,-.072f),{1.184f,.206f,.021f},smoke);
            car.box(win*P(0,-.401f,-.309f),{1.201f,.321f,.173f},blue,.038f);
            car.box(win*P(0,.219f,-.349f),{.212f,.323f,.026f},tile);
            car.box(win*P(0,.337f,-.327f),{.178f,.048f,.012f},scarlet);
            car.box(win*P(0,.023f,-.116f),{1.234f,.024f,.033f},zinc);
        }
        for(int i=0;i<4;i++){
            T door=side*P((i-1.5f)*4.48f,1.927f,1.505f);
            car.box(door,{1.67f,2.345f,.051f},steel);
            for(int j:{-1,1}){
                T leaf=door*P(.396f*j,0,.031f);
                faceplate(car,leaf,.748f,2.27f,zinc);
                faceplate(car,leaf*P(0,.397f,.005f),.481f,1.064f,black);
                faceplate(car,leaf*P(0,.397f,.009f),.395f,.974f,tube.shade(.65f));
                faceplate(car,leaf*P(0,-.527f,.011f),.746f,.237f,scarlet);
            }
            car.box(door*P(0,-1.202f,0),{1.635f,.059f,.135f},cladding);
            car.box(door*P(0,1.246f,-.01f),{1.746f,.071f,.119f},zinc);
        }
        for(int j:{-1,1}){
            car.box(side*P(8.336f*j,2.351f,1.402f),{1.348f,1.212f,.156f},black);
            faceplate(car,side*P(8.233f*j,2.362f,1.49f),.93f,1.12f,smoke);
        }
        for(int b:{-1,1}){
            car.box(side*P(6.083f*b,.463f,.778f),{2.924f,.456f,.568f},steel);
            for(int j:{-1,1}){
                float x=6.083f*b+j*.913f;
                axle(car,side*P(x,.39f,.66f),.392f,.185f,black,12);
                axle(car,side*P(x,.391f,1.054f),.201f,.236f,steel,12);
                axle(car,side*P(x,.391f,1.173f),.112f,.069f,zinc,10);
                for(int l=0;l<3;l++)axle(car,side*P(x-j*.364f,.284f+l*.106f,1.078f)*RX(piF*.5f),.1f,.064f,black,8);
            }
        }
        for(int j=0;j<3;j++)
            car.box(side*P(0,3.632f,.89f+.141f*j),{17.374f,.036f,.051f},zinc);
    }
    for(int i=-1;i<=1;i++){
        T t=P(i*4.54f,3.764f,0);
        car.box(t,{3.233f,.35f,1.588f},cladding,.089f);
        car.box(t*P(.752f,.166f,0),{1.103f,.071f,1.227f},steel);
        for(int j=-3;j<=3;j++)car.box(t*P(.749f+j*.132f,.215f,0),{.051f,.048f,1.203f},zinc);
        axle(car,t*P(-.608f,.171f,0)*RX(-piF*.5f),.544f,.109f,black,18);
        for(int j=0;j<5;j++)car.box(t*P(-.608f,.235f,0)*RY(j*tau/5)*P(.248f,0,0),{.426f,.019f,.092f},cladding);
        car.box(P(i*3.223f,.411f,0),{2.494f,.421f,1.833f},grout);
    }
    // 两端驾驶室是一体式深色挡风玻璃和不对称窄门。
    cab.block({9.252f,2.105f,0},{.584f,2.835f,2.901f},zinc,.135f);
    cab.block({9.488f,2.511f,0},{.162f,1.735f,2.714f},black,.052f);
    cab.block({9.574f,2.521f,.372f},{.036f,1.199f,1.711f},smoke);
    cab.block({9.565f,1.957f,-.862f},{.094f,2.386f,.605f},steel,.039f);
    cab.block({9.617f,2.425f,-.861f},{.039f,1.119f,.443f},glass);
    cab.block({9.553f,1.481f,0},{.049f,.293f,2.701f},scarlet);
    cab.block({9.594f,3.19f,.495f},{.058f,.178f,.969f},sodium);
    for(int s:{-1,1}){
        cab.block({9.578f,1.09f,s*1.043f},{.157f,.24f,.332f},tube.light(2.8f),.043f);
        cab.block({9.546f,.546f,s*.813f},{.268f,.531f,.921f},steel,.052f);
    }
    // 雨刷、前窗密封胶、驾驶台和铝制贯通门。
    for(float z:{-.307f,.445f,1.173f}){
        cab.block({9.599f,2.526f,z},{.041f,1.211f,.041f},steel);
        brace(cab,V{9.628f,1.915f,z-.27f},V{9.635f,2.439f,z-.105f},.026f,black);
        brace(cab,V{9.651f,2.071f,z-.106f},V{9.654f,2.781f,z-.082f},.029f,cladding);
    }
    cab.block({9.603f,2.068f,.371f},{.061f,.145f,1.622f},steel);
    cab.block({9.613f,2.922f,.381f},{.03f,.152f,1.661f},glass);
    cab.block({9.612f,2.977f,.382f},{.043f,.05f,1.712f},black);
    cab.block({9.645f,1.741f,-.689f},{.053f,.217f,.046f},tile);
    for(int s:{-1,1}){
        cab.block({9.63f,2.515f,-.86f+.276f*s},{.046f,1.464f,.036f},cladding);
        cab.block({9.565f,1.102f,1.036f*s},{.038f,.356f,.527f},black,.014f);
        cab.block({9.586f,1.074f,.687f*s},{.063f,.134f,.123f},scarlet);
        cab.block({9.675f,.562f,.809f*s},{.053f,.048f,.766f},zinc);
        for(int i=0;i<3;i++)cab.block({9.546f,.966f+i*.088f,.392f*s},{.071f,.033f,.341f},black);
        for(int i=0;i<5;i++)car.block({1.923f-i*.069f,.456f,s*.94f},{.042f,.281f,.076f},steel);
    }
    cab.block({9.653f,.637f,0},{.302f,.296f,.446f},black,.044f);
    cab.block({9.824f,.624f,0},{.082f,.222f,.317f},steel,.026f);
    cab.block({9.883f,.623f,0},{.051f,.093f,.203f},black);
    for(int i=0;i<13;i++){
        float x=9.634f;
        cab.block({x,3.203f,.082f+i*.065f},{.021f,.094f,.018f},(i%4)?black:sodium);
    }
    bow.block({0,3.738f,0},{1.766f,.255f,1.511f},steel);
    for(int s:{-1,1}){
        V a={.657f,3.827f,.528f*s},b={-.688f,4.651f,.413f*s},d={.517f,5.384f,.371f*s};
        brace(bow,a,b,.069f,black);brace(bow,b,d,.072f,black);
        bow.block({-.332f,3.902f,.523f*s},{.174f,.192f,.193f},enamel);
    }
    bow.block({.526f,5.414f,0},{.163f,.081f,1.988f},steel);
    c.make("sk09_coach",std::move(car));c.make("sk09_cab",std::move(cab));c.make("sk09_pantograph",std::move(bow));
}
inline void makeBridge(Cast& c){
    Geo deck,pier,truss;
    deck.block({0,-.67f,0},{17.998f,.714f,4.625f},oxide);
    for(int s:{-1,1}){
        deck.block({0,-.122f,s*.655f},{17.998f,.239f,.112f},steel);
        deck.block({0,-.014f,s*.655f},{17.998f,.049f,.15f},zinc);
        deck.block({0,-.641f,s*2.241f},{17.998f,1.201f,.213f},oxide);
        deck.block({0,-1.246f,s*2.241f},{17.998f,.111f,.422f},steel);
        deck.block({0,.821f,s*2.19f},{17.998f,.063f,.066f},zinc);
        deck.block({0,.365f,s*2.19f},{17.998f,.045f,.047f},steel);
        for(int i=0;i<9;i++)deck.block({(i-4)*2.f,-.137f,s*2.221f},{.092f,2.058f,.239f},oxide);
    }
    for(int i=0;i<22;i++)deck.block({(i-10.5f)*.81f,-.243f,0},{.234f,.174f,2.526f},grout);
    pier.block({0,-5.796f,0},{1.489f,8.005f,2.356f},cement,.077f);
    pier.block({0,-1.747f,0},{2.072f,.833f,5.178f},cement,.069f);
    pier.block({0,-1.267f,0},{1.744f,.181f,4.532f},black);
    for(int s:{-1,1})brace(pier,V{0,-1.95f,s*2.221f},V{0,-3.47f,s*.741f},.452f,cement);
    pier.block({0,3.282f,-2.489f},{.233f,8.923f,.226f},steel);
    pier.block({0,6.44f,-.851f},{.157f,.185f,3.557f},steel);
    brace(pier,V{0,7.641f,-2.486f},V{0,6.44f,.735f},.074f,steel);
    pier.block({0,5.931f,0},{.051f,1.012f,.051f},black);
    for(int i=0;i<5;i++)axle(pier,P(0,6.096f-i*.12f,0)*RX(piF*.5f),.104f,.068f,enamel,7);
    deck.block({0,5.463f,0},{18,.034f,.037f},black);
    deck.curve([](float u){return V{18*u-9,6.62f-.57f*4*u*(1-u),.032f};},.027f,steel,12,4);
    for(int i=-2;i<=2;i++)deck.block({i*3.f,5.774f+.036f*i*i,0},{.025f,.608f+.135f*i*i,.03f},steel);
    // 河道上方的单跨钢桥，镜头一侧保留低护栏。
    for(int j=0;j<8;j++){
        float x=(j-4)*4.5f;
        V a={x,j%2?5.781f:-.515f,-2.317f},b={x+4.5f,j%2?-.515f:5.781f,-2.317f};
        brace(truss,a,b,.247f,oxide);
        brace(truss,a-Z*.204f,b-Z*.204f,.112f,zinc);
        truss.block({x,2.555f,-2.343f},{.146f,6.39f,.229f},oxide);
        truss.block({x,a.y,-2.317f},{.692f,.634f,.363f},steel,.041f);
        for(int k:{-1,1})for(int l:{-1,1})
            axle(truss,P(x+k*.214f,a.y+l*.166f,-2.121f),.049f,.045f,zinc,7);
    }
    truss.block({0,5.835f,-2.338f},{36.216f,.331f,.538f},oxide);
    truss.block({0,6.02f,-2.338f},{36.279f,.061f,.614f},zinc);
    for(int s:{-1,1}){
        deck.block({0,-.115f,2.342f*s},{17.988f,.093f,.223f},zinc);
        deck.block({0,-.737f,2.338f*s},{17.989f,.076f,.104f},oxide.shade(.72f));
        for(int j=-4;j<=4;j++){
            deck.block({j*2.f,-.666f,2.367f*s},{.136f,1.073f,.175f},steel);
            for(int q:{-1,1})
                deck.box(P(j*2.f,-.666f+q*.411f,2.449f*s),{.077f,.078f,.049f},cladding);
        }
        pier.block({.799f,-6.584f,1.006f*s},{.153f,6.946f,.148f},zinc);

        pier.block({0,-8.721f,1.179f*s},{1.398f,.491f,.066f},oxide);
        pier.block({0,-8.692f,1.216f*s},{1.29f,.12f,.033f},sodium);
    }
    Geo road;
    // 桥下检修道路保留贯穿主街的平交路口和柱下岛。
    road.block({0,-9.546f,0},{17.992f,.176f,11.816f},asphalt);
    for(int s:{-1,1}){
        road.block({0,-9.417f,s*5.248f},{17.984f,.155f,1.535f},grout);
        road.block({0,-9.341f,s*4.547f},{17.988f,.127f,.162f},tile);
        for(float z:{1.628f,4.177f})road.block({0,-9.446f,s*z},{17.989f,.028f,.102f},tile);
        road.block({0,-9.331f,s*5.679f},{17.996f,.184f,.091f},cement);
        for(int j=0;j<3;j++)road.block({(j-1)*6.f,-9.444f,s*3.12f},{1.799f,.033f,.079f},grout);
    }
    c.make("sk09_under",std::move(road));
    Geo crossing;
    crossing.block({0,-9.552f,0},{18.03f,.176f,11.846f},asphalt);
    for(int s:{-1,1}){
        crossing.block({s*7.829f,-9.441f,0},{.191f,.031f,7.775f},tile);
        for(int k=-4;k<=4;k++)crossing.block({s*6.651f,-9.441f,k*.869f},{1.445f,.031f,.421f},tile);
        for(int i=0;i<5;i++){
            float z=s*(6.375f+1.687f*i);
            T t=P(0,-9.545f,0)*RY(-atanf(.3f))*P(0,0,z);
            for(int q:{-1,1})crossing.box(t*P(q*3.434f,0,0),{.111f,.032f,1.621f},tile);
        }
    }
    c.make("sk09_crossing",std::move(crossing));
    c.make("sk09_span",std::move(deck));c.make("sk09_pier",std::move(pier));c.make("sk09_truss",std::move(truss));
}
inline void makeRoof(Cast& c){
    Geo fan,frame,aerial;
    fan.block({0,.586f,0},{2.249f,1.152f,2.193f},cladding,.089f);
    for(int i=0;i<7;i++)fan.block({0,.247f+i*.108f,1.101f},{1.914f,.057f,.047f},steel);
    axle(fan,P(0,1.175f,0)*RX(piF*.5f),.906f,.074f,black,16);
    fan.ring(P(0,1.232f,0)*RX(piF*.5f),.847f,.941f,.095f,zinc,18);
    for(int i=0;i<6;i++)fan.box(RY(tau*i/6)*P(.399f,1.242f,0)*RX(.13f),{.694f,.042f,.243f},grout);
    for(int j=-2;j<=2;j++)fan.block({j*.312f,1.293f,0},{.029f,.023f,1.772f-.157f*abs(j)},zinc);
    for(int j=-1;j<=1;j++){
        float x=j*4.386f;
        frame.block({x,3.786f,0},{.147f,7.595f,.163f},steel);
        brace(frame,V{x,0,-2.928f},V{x,5.117f,0},.126f,grout);
        frame.block({x,7.585f,.565f},{.077f,.082f,1.398f},black);
        frame.block({x,7.542f,1.27f},{.672f,.228f,.391f},steel);
        frame.block({x,7.419f,1.27f},{.536f,.041f,.344f},tube);
    }
    for(int i:{-1,1})brace(frame,V{0,2.062f,-.058f},V{i*4.363f,7.14f,-.058f},.12f,steel);
    frame.block({0,4.876f,.27f},{9.741f,5.167f,.457f},grout);
    frame.block({0,4.877f,.53f},{9.533f,4.962f,.092f},tube.shade(.77f));
    for(int s:{-1,1})frame.box(P(.235f*s,4.881f,.601f)*RZ(.556f),{.176f,5.321f,.063f},enamel);
    for(int i=0;i<4;i++)frame.block({0,2.598f+i*1.533f,.019f},{9.725f,.111f,.092f},steel);
    for(int s:{-1,1}){
        aerial.block({s*.583f,3.526f,0},{.148f,7.062f,.15f},steel);
        aerial.block({s*.58f,7.422f,0},{.28f,2.213f,.281f},tile);
        for(int i=0;i<4;i++)brace(aerial,V{s*.583f,i*1.73f,0},V{-s*.583f,(i+1)*1.73f,0},.063f,steel);
    }
    aerial.block({0,7.196f,0},{1.419f,.087f,.106f},steel);
    aerial.block({0,8.817f,0},{.058f,3.279f,.055f},zinc);
    aerial.block({0,10.386f,0},{.238f,.212f,.219f},signal);
    c.make("sk09_fan",std::move(fan));c.make("sk09_billboard",std::move(frame));c.make("sk09_antenna",std::move(aerial));
}
inline Geo midrise(int k){
    Geo g;
    Paint materials[]={tile,cement,grout,cladding,enamel,oxide};
    int floors=4+k;
    float h=floors*3.16f;
    g.block({0,h*.5f,0},{12.72f,h,12.72f},materials[k]);
    g.block({0,h-.122f,0},{12.941f,.363f,12.941f},grout);
    g.block({-2.579f,h+1.472f,-3.476f},{5.316f,2.969f,3.362f},materials[(k+2)%6]);
    g.block({-2.579f,h+2.954f,-3.476f},{5.475f,.163f,3.525f},grout);
    g.block({-2.579f,h+.917f,-1.776f},{1.296f,1.961f,.086f},steel);
    g.block({1.276f,h+.294f,-2.021f},{2.916f,.522f,.853f},zinc);
    g.block({2.548f,h+.298f,-.843f},{.826f,.54f,1.737f},zinc);
    for(int side=0;side<4;side++){
        T t=RY(side*piF*.5f);
        g.box(t*P(0,h+.429f,6.278f),{12.734f,.747f,.168f},materials[k]);
        g.box(t*P(0,h+.814f,6.278f),{12.763f,.073f,.279f},zinc);
        if(side==2&&k%2){
            g.box(t*P(1.181f,h*.561f,6.401f),{3.148f,.621f*h,.107f},cement);
            for(int j=0;j<3;j++)g.box(t*P(2.458f+j*.298f,.492f*h,6.555f),{.113f,h,.109f},steel);
            continue;
        }
        bool arcade=k%3==1&&side==0;
        for(int i=0;i<floors;i++){
            float y=1.651f+i*3.16f;
            unsigned seed=noiseInt(k*221+side*457+i);
            float w=side==1?7.31f:10.866f;
            float x=side==1?-1.47f:0;
            T sill=t*P(x,y,6.373f);
            faceplate(g,sill,w,1.693f,seed%5?glass:smoke);
            faceplate(g,sill*P((int(seed%3)-1)*w*.295f,.103f,.013f),w*.269f,1.37f,
                      seed%7<3?(seed%2?tube:sodium).shade(.64f):smoke);
            if(arcade){
                g.box(t*P(0,y-1.133f,6.781f),{11.197f,.246f,1.096f},grout);
                g.box(t*P(0,y-.691f,7.281f),{11.227f,.772f,.121f},zinc);
            }else if(k==2||k==4)faceplate(g,sill*P(0,-.938f,.022f),w+.483f,.126f,enamel);
        }
        if(k%2==0)for(int j:{-1,1})g.box(t*P(j*3.01f,.5f*h,6.426f),{.182f,h-.18f,.237f},tile);
        if(side==0){
            g.box(t*P(-4.838f,.549f*h,6.836f),{1.281f,h*.651f,.623f},k%2?scarlet:blue);
            for(int j=0;j<4;j++)faceplate(g,t*P(-4.838f,h*(.367f+.119f*j),7.161f),.889f,.209f,tube);
        }
    }
    return g;
}
inline Geo fringe(int kind,bool far){
    Geo g;Paint m[]={grout,tile,cladding,cement,smoke};
    g.block({0,.5f,0},{1,1,1},m[kind]);
    g.block({.11f,1.051f,-.116f},{.512f,.104f,.455f},m[(kind+1)%5]);
    if(kind%2)g.block({.143f,1.166f,-.095f},{.029f,.183f,.029f},steel);
    if(far){
        if(kind==1||kind==4)g.block({-.217f,1.095f,.317f},{.487f,.203f,.066f},sodium.shade(.371f));
        return g;
    }
    for(int s=0;s<4;s++){
        T t=RY(s*piF*.5f);
        if(kind==4&&s%2)continue;
        int levels=4+kind;
        for(int j=0;j<levels;j++){
            float y=(j+.55f)/levels;
            int flag=(noiseInt(619*s+451*j+kind))%11;
            faceplate(g,t*P(0,y,.503f),.857f,.51f/levels,flag>8?smoke:glass);
            if(flag>5)faceplate(g,t*P(flag%2?.215f:-.215f,y,.506f),.393f,.394f/levels,
                                 (flag%2?tube:sodium).shade(.512f));
        }
    }
    return g;
}
// 电器商场的横向楼带、斜跨中庭与外置运货井。
inline Geo mall(){
    Geo g;
    g.block({0,14.514f,0},{31.67f,29.03f,25.89f},cladding);
    g.block({-4.719f,31.47f,-2.217f},{19.437f,5.053f,18.062f},tile,.101f);
    g.block({-9.513f,34.928f,-7.652f},{6.082f,2.183f,5.992f},cement);
    g.block({8.232f,29.66f,-1.53f},{2.175f,1.419f,17.073f},zinc,.107f);
    g.block({9.986f,29.771f,-8.72f},{4.657f,1.582f,2.454f},grout,.104f);
    for(int s:{-1,1}){
        g.block({s*15.83f,29.36f,0},{.189f,.849f,25.79f},grout);
        g.block({0,29.371f,s*12.893f},{31.62f,.876f,.163f},grout);
        for(int i=0;i<7;i++){
            float y=i*3.91f+2.11f;
            T t=RY(s<0?piF:0);
            g.box(t*P(0,y,13),{31.35f,2.829f,.167f},glass);
            for(int j=-3;j<=3;j++){
                if((i+j)%4)faceplate(g,t*P(j*4.418f,y+.233f,13.097f),4.141f,1.899f,
                                      (i+j)%3?tube.shade(.514f):sodium);
                g.box(t*P(j*4.418f+2.145f,y+.074f,13.119f),{.111f,3.472f,.174f},steel);
            }
            g.box(t*P(0,y-1.437f,13.234f),{31.821f,.656f,.707f},tile);
            g.box(t*P(15.899f,y,0),{.26f,1.571f,24.992f},smoke);
        }
    }
    for(int i=0;i<4;i++){
        g.block({-12.556f+7.992f*i,26.774f,13.604f},{7.571f,3.101f,.432f},i%2?blue:scarlet);
        g.block({-12.556f+7.992f*i,25.603f,13.875f},{7.17f,.196f,.127f},enamel);
    }
    g.block({-13.641f,14.851f,13.944f},{3.485f,29.711f,2.237f},scarlet);
    for(int j=0;j<7;j++)g.block({-13.641f,3.843f+j*3.809f,15.116f},{2.512f,.776f,.119f},tube);
    g.block({4.723f,13.832f,13.721f},{12.771f,26.861f,1.039f},glass);
    for(int j=0;j<6;j++){
        int s=j%2?-1:1;
        V a={4.723f-4.41f*s,2.069f+j*3.91f,14.399f},b={4.723f+4.41f*s,5.979f+j*3.91f,14.399f};
        brace(g,a,b,.684f,zinc);
        brace(g,a+.672f*Y,b+.672f*Y,.127f,tube);
    }
    return g;
}
// 偏心的服务塔和切角的双层幕墙。高低两层退台之间留出检修通道。
inline Geo tower(){
    Geo g;
    g.block({-8.93f,32.15f,-4.31f},{5.477f,64.31f,10.732f},grout,.129f);
    g.block({-9.279f,65.29f,-3.261f},{3.323f,2.89f,4.432f},tile);
    for(int j=0;j<2;j++){
        int floors=j?6:10;
        float width=j?16.177f:22.923f,depth=j?13.783f:21.822f;
        T t=P(j?1.214f:0,j?36.11f:0,j?1.627f:0)*RY(j?.108f:0);
        g.box(t*P(0,floors*1.8f,0),{width,3.6f*floors,depth},smoke,.237f);
        for(int k=0;k<4;k++){
            T side=t*RY(k*piF*.5f);
            float x=k%2?depth:width,z=(k%2?width:depth)*.5f;
            for(int i=0;i<floors;i++){
                g.box(side*P(0,i*3.6f+.484f,z+.017f),{x,.731f,.242f},cladding);
                for(int j=0;j<6;j++){
                    float a=(j-2.5f)*(x-.522f)/6;
                    T pane=side*P(a,i*3.6f+2.1f,z+.019f);
                    unsigned m=noiseInt(349*k+i*11+j);
                    faceplate(g,pane,(x-.633f)/6,2.126f,m%5?glass:m%2?tube.shade(.67f):sodium.shade(.58f));
                }
            }
            for(int i:{-1,1})g.box(side*P(i*(x*.5f-.288f),floors*1.8f,z),
                                    {.615f,floors*3.6f+.422f,.87f},tile);
            g.box(side*P(0,floors*3.6f+.562f,z),{x,1.317f,.481f},zinc);
        }
        for(int i=0;i<3;i++)g.box(t*P(-5+i*3.15f,3.6f*floors+.459f,0),{2.482f,.979f,6.376f},grout);
    }
    for(int j=0;j<4;j++){
        float x=8.552f-4.37f*j;
        g.block({x,60.614f-.46f*j,7.966f},{.318f,6.143f-.91f*j,.443f},zinc);
        brace(g,V{x,63.665f-.92f*j,7.966f},V{x,57.626f,-3.548f},.296f,steel);
    }
    brace(g,V{-4.772f,60.99f,7.96f},V{8.779f,63.737f,7.96f},.312f,tile);
    g.block({8.602f,64.03f,7.962f},{.464f,.514f,.444f},signal);
    return g;
}
// 弧面转角商业塔与一侧连续的设备核心。
inline Geo crescent(){
    Geo g;
    g.block({-3.66f,27.542f,-.78f},{9.27f,55.08f,16.02f},cement);
    g.block({-5.8f,30.215f,-2.342f},{5.777f,60.43f,10.483f},cladding);
    T drum=P(1.528f,26.662f,.41f)*RX(-.5f*piF);
    axle(g,drum,8.95f,53.34f,glass,26);
    for(int i=1;i<=15;i++){
        T t=P(1.528f,3.54f*i,.41f)*RX(-.5f*piF);
        g.lathe(t,{{8.85f,-.767f},{9.116f,-.651f},{9.116f,.347f},{8.85f,.48f}},i==15?tile:cladding,26);
        for(int j=0;j<5;j++){
            float a=-1.24f+(noiseInt(i*113+j)%15)*tau/26;
            g.lathe(t,{{9.027f,-2.718f},{9.027f,-1.036f}},j%3?tube.shade(.531f):sodium.shade(.62f),1,a,.179f);
        }
    }
    for(int i=0;i<14;i++)g.box(P(1.528f,26.826f,.41f)*RY(-.64f+i*tau/26)*P(0,0,9.11f),
        {.136f,53.414f,.216f},zinc);
    axle(g,P(1.528f,54.565f,.41f)*RX(piF*.5f),5.561f,2.71f,grout,24);
    g.block({-5.751f,60.721f,-2.964f},{5.619f,.756f,9.911f},steel);
    for(int i=0;i<4;i++)g.block({-7.52f+i*1.083f,32.121f,2.922f},{.37f,56.63f,.53f},steel);
    return g;
}
inline Geo incline(){
    Geo g;
    g.block({0,22.11f,-1.541f},{21.68f,44.21f,16.385f},glass);
    for(int i=0;i<14;i++){
        float y=i*3.202f+1;
        for(int j:{-1,1}){
            g.block({0,y,-1.541f+j*8.219f},{21.992f,.651f,.31f},grout);
            g.block({j*10.861f,y,-1.541f},{.244f,.621f,16.523f},cladding);
        }
        for(int j=0;j<6;j++)if((i+3*j)%7<3)
            faceplate(g,P((j-2.5f)*3.545f,y+1.55f,6.741f),3.242f,1.876f,j%3?tube.shade(.54f):sodium.shade(.441f));
    }
    for(int i=0;i<7;i++){
        float x=-9.2f+i*3.031f,h=5.87f+i*2.731f;
        g.block({x,44.13f+h*.5f,-.883f},{2.977f,h,13.289f},i%2?smoke:steel);
        g.block({x,22+h*.5f,7.051f},{.37f,43.9f+h,.697f},tile);
        g.box(P(x,44.67f+h,-.883f)*RZ(.733f),{4.121f,.41f,13.381f},zinc);
    }
    for(int j:{-1,1}){
        g.block({10.26f*j,25.351f,7.142f},{.726f,50.288f,1.087f},tile);
        for(int k=0;k<6;k++){
            V a={j*10.12f,1.764f+k*7.181f,7.69f};
            brace(g,a,a+V{-j*9.987f,7.181f,0},.301f,cladding);
        }
    }
    return g;
}
struct Parcel{float x,z,size,angle;bool office;};
constexpr Parcel landmarks[]={{-42,-124,1.f,.11f,true},{50,-155,1.19f,-.044f,false},
    {46,-62,.96f,-.14f,false},{-69,-33,.85f,-.204f,true},
    {89,-124-52,1.33f,.16f,true},{-15,-192,1.32f,-.16f,true},
    {129,-25,1.24f,.36f,true},{-89,-194,.93f,.22f,true},{-161,-126,1.17f,-.24f,true},
    {69,37,.88f,.43f,true},{-51,78,.98f,-.03f,false},{46,-245,1.615f,.074f,true}};
inline void build(Cast& c){
    makeTrain(c);makeBridge(c);makeRoof(c);
    for(int k=0;k<6;k++)c.make("sk09_mid"+std::to_string(k),midrise(k));
    for(int k=0;k<5;k++){
        c.make("sk09_fringe"+std::to_string(k),fringe(k,false));
        c.make("sk09_far"+std::to_string(k),fringe(k,true));
    }
    c.make("sk09_crescent",crescent());c.make("sk09_incline",incline());
    c.make("sk09_office",tower());c.make("sk09_mall",mall());
    Geo ground;
    ground.block({0,-12.494f,-75},{955,.301f,913},asphalt);
    c.make("sk09_base",std::move(ground));
}
inline void district(Cast& c,T root,float time,float power){
    auto add=[&](const string& what,T t,V color=W){c.show("sk09_"+what,root*t,color,sat(power));};
    T road=viaduct();
    add("base",{});
    for(int i=-18;i<=18;i++){
        if(i&&abs(i)<10)add("under",road*P(i*18.f,0,0));
        add("span",road*P(i*18.f,0,0));
        if(i)add("pier",road*P(i*18.f,0,0));
    }
    add("truss",road);add("crossing",road);
    for(int i=0;i<5;i++){
        T t=road*P(trainX(time)-i*spacing,0,0);
        add("coach",t);
        if(i%2)add("pantograph",t*P(-6.917f,0,0));
        if(i==0||i==4)add("cab",t*RY(i?piF:0));
    }
    for(auto p:landmarks){
        T t=P(p.x,-12,p.z)*RY(p.angle)*S(p.size);
        if(p.office&&(p.x==-89||p.x==89||p.x==69)){
            add("crescent",t);
            add("antenna",t*P(-5.87f,61.07f,-3.028f));
            for(int i=-1;i<=1;i++)add("fan",t*P(1.582f,55.941f,i*2.773f));
        }else if(p.office&&(p.x==-15||p.x==-69||p.x==129)){
            add("incline",t);add("antenna",t*P(7.62f,65.442f,-3.247f)*S(1.41f));
        }else if(p.office){
            add("office",t);add("antenna",t*P(-9.419f,66.68f,-3.39f)*S(1.39f));
            for(int i=0;i<3;i++)add("fan",t*P(-3.113f+3.22f*i,57.779f,-3.329f));
        }else{
            add("mall",t);add("billboard",t*P(-4.586f,33.933f,4.445f)*S(1.71f),V{.4f,.85f,1});
            for(int i=0;i<5;i++)add("fan",t*P(12.189f,29.034f,-6.561f+3.498f*i)*S(1.171f));
        }
    }
    for(int j=-23;j<=14;j++)for(int i=-20;i<=20;i++){
        float x=16.f*i,z=16.f*j+7;
        if(fabsf(x)<24&&z>-95&&z<20)continue;
        if(fabsf(z+102.f+.3f*x)<14.76f)continue;
        bool collision=false;
        for(auto& p:landmarks){
            float r=p.size*(p.office?14.229f:19.341f)+7.828f;
            if(fabsf(x-p.x)<r&&fabsf(z-p.z)<r){collision=true;break;}
        }
        if(collision)continue;
        int n=(j+41)*193+(i+31)*3;
        float d=hypotf(x,z+58);
        float w=.796f+.258f*rnd(n+81),l=.733f+.303f*rnd(n+419);
        T t=P(x,-12.279f,z)*RY((noiseInt(n)%4)*piF*.5f);
        if(d<82.f){
            int k=noiseInt(n+92)%6;
            float h=(4+k)*3.16f;
            T m=t*S(w,.856f+.292f*rnd(n+444),l);
            add("mid"+std::to_string(k),m,W*(.701f+.291f*rnd(n+311)));
            add("fan",m*P(3.867f,h,-3.711f));
            if(n%4==0)add("antenna",m*P(-2.961f,h+2.991f,-3.441f)*S(.85f));
            if(n%3!=1){
                V clr[]={V{1,.179f,.094f},V{.227f,.65f,1},V{.278f,.751f,.592f},V{1,.751f,.323f}};
                add("billboard",m*P(0,h,5.295f)*S(.927f),clr[(n/3)%4]);
            }
        }else{
            int k=noiseInt(n)%5;
            float h=10.56f+3.31f*k+9.f*rnd(n+97);
            if(d<122.f&&(n%4==0||n%7==0)){
                add("antenna",t*P(1.49f*w,h*1.099f,-1.62f*l)*S(.728f));
                add("fan",t*P(-2.417f*w,h,3.253f*l)*S(1.09f));
            }
            if(d>160.f&&noiseInt(n+45)%13==0)h*=1.86f;
            if(d>245.f&&noiseInt(n+1)%19==0)h*=2.11f;
            add((d<155.f?"fringe":"far")+std::to_string(k),t*S(13.578f*w,h,13.978f*l),W*(.636f+.32f*rnd(n+78)));
        }
    }
}
} // namespace skyline
