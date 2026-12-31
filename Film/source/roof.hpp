#pragma once
#include "palette.hpp"

// 米制街廓。首层在 -12，起飞屋面在 0，沿 -Z 进入街心。
namespace roof {
constexpr V beacon={10.6f,26.84f,-63.7f};
inline V fly(float u){
    constexpr V rail[]={V{-4.24f,1.43f,8},V{ -3.29f,1.72f,3},V{-.38f,1.42f,-4},
        V{.74f,1.55f,-14},V{-.65f,2.75f,-24},V{-.75f,6.1f,-32},V{1.15f,14,-42},
        V{1.75f,23,-54},V{2,36,-72}};
    float z=8*sat(u);
    int k=std::min(7,int(z));
    float t=z-k;
    V a=rail[k],b=rail[k+1],d=(b-rail[std::max(0,k-1)])*.5f,e=(rail[std::min(8,k+2)]-a)*.5f;
    return a+(d+(3.f*(b-a)-2.f*d-e+(2.f*(a-b)+d+e)*t)*t)*t;
}
namespace block {
const Paint mortar{rgb(0x888e92),.8f,.025f},tile{rgb(0xc0c2bf),.65f,.04f},
    ash{rgb(0x646c75),.69f,.12f},sand{rgb(0xa49b8c),.67f,.07f},tarmac{rgb(0x242930),.69f,.16f},
    tin{rgb(0x838e98),.36f,.73f,0,Alloy},pipe{rgb(0x485766),.43f,.65f,0,Alloy},
    black{rgb(0x171e27),.51f,.22f},zinc{rgb(0xacb8bc),.4f,.58f,0,Alloy},
    ceramic{rgb(0xc3cfc6),.32f,.13f},concrete{rgb(0x717779),.84f,.04f},
    enamel{rgb(0xd3dbd7),.46f,.17f},redOxide{rgb(0x8c3e31),.57f,.19f},
    blue{rgb(0x31506b),.4f,.37f},green{rgb(0x3c625e),.58f,.12f},
    glass{rgb(0x233645),.185f,.63f},wire{rgb(0x17191e),.4f,.28f},
    darkGlass{rgb(0x0f1923),.202f,.46f},ice{rgb(0xb7dded),.31f,.18f,.82f},
    warm{rgb(0xffcf98),.32f,.12f,.63f},lamp{rgb(0xe1f3fc),.36f,.12f,1.78f},
    warning{rgb(0xff3e22),.263f,.09f,2.61f};
inline void panel(Geo& g,V p,float w,float h,Paint m){
    V x=X*(w*.5f),y=Y*(h*.5f);
    g.plane(p-x-y,p+x-y,p+x+y,p-x+y,Z,m);
}
inline void span(Geo& g,V a,V b,float width,float h,Paint mat){
    g.box(between(a,b),V{width,h,1},mat);
}
inline void cable(Geo& g,V a,V b,float sag,float r,Paint mat,int n=22){
    g.curve([&](float t){return mix(a,b,t)-Y*(4*t*(1-t)*sag);},r,mat,n,5);
}
inline void cylinder(Geo& g,T axis,float r,float h,Paint m,int n=14){
    g.lathe(axis,{{r,-h*.5f},{r,.5f*h}},m,n);
    for(float s:{-1.f,1.f}){
        V p=axis.p+axis.z*(s*.5f*h);
        for(int i=0;i<n;i++)g.facet(p,p+axis.v(r*polar(tau*i*s/n)),p+axis.v(r*polar(tau*(i+1)*s/n)),m);
    }
}
inline void ledge(Geo& g,float z,float width,float elevation){
    int n=int(width/1.3f)+1;
    for(int i=0;i<=n;i++){
        float x=width*(float(i)/n-.5f);
        g.block({x,elevation+.67f,z},{.057f,1.03f,.057f},pipe);
        g.block({x,elevation+.226f,z},{.137f,.071f,.132f},zinc);
    }
    for(float y:{.57f,1.166f})g.block({0,elevation+y,z},{width+.038f,.049f,.049f},tin);
}
// 店铺的侧招以压边灯箱、涂色装饰带和雨搭识别，玻璃背后留出暗的进深。
inline void shops(Geo& g,int kind,Paint accent){
    for(int i=0;i<3;i++){
        float x=(i-1)*3.78f;
        g.block({x,1.41f,.095f},{3.728f,2.83f,.223f},pipe);
        if((kind+i)%3==1){
            panel(g,V{x,1.334f,.213f},3.473f,2.56f,ash);
            for(int k=0;k<17;k++)g.block({x,.104f+.149f*k,.235f},{3.54f,.028f,.064f},tin);
            g.block({x,1.241f,.285f},{.365f,.091f,.062f},black);
        }else{
            panel(g,V{x,1.393f,.214f},3.523f,2.598f,darkGlass);
            for(int k=-1;k<=1;k++){
                float u=x+1.147f*k;
                g.block({u-.566f,1.39f,.251f},{.044f,2.677f,.078f},zinc);
                panel(g,V{u,1.258f,.224f},1.057f,1.72f,k==0?glass:ice.shade(.21f));
                g.block({u,.389f,.257f},{1.101f,.055f,.088f},pipe);
            }
            g.block({x,2.256f,.265f},{3.57f,.076f,.1f},tin);
            g.block({x+.34f,1.23f,.301f},{.043f,.598f,.079f},zinc);
        }
        g.box(P(x,2.939f,.705f)*RX(.223f),{3.731f,.092f,1.338f},i==0?accent:ash);
        g.block({x,2.731f,1.329f},{3.735f,.186f,.089f},i==0?accent:ash);
        g.block({x,2.776f,.739f},{2.74f,.061f,.087f},lamp);
    }
    g.block({0,3.328f,.247f},{11.49f,.691f,.494f},pipe);
    panel(g,V{0,3.326f,.511f},11.386f,.561f,enamel.shade(.86f));
    panel(g,V{0,3.217f,.516f},11.39f,.143f,accent);
}
// 每层单独开洞。混凝土内芯退后 31 cm，再从孔内向外依次安装玻璃、压条、叠窗和披水板。
inline void windows(Geo& g,T f,float width,float height,int bays,Paint wall,int style,int seed,int lod){
    float pitch=width/bays;
    float h=height*(style==2?.55f:style==3?.726f:.63f);
    float sill=.5f*(height-h)+.143f;
    float top=height-sill-h;
    float rib=std::min(.985f,pitch*(style==1?.095f:style==2?.371f:.194f));
    float w=pitch-rib;
    auto box=[&](float x,float y,float z,float dx,float dy,float dz,Paint m){
        g.box(f*P(x,y,z),{dx,dy,dz},m);
    };
    // 玻璃与背板镶在沿四边闭合的框里，背后的混凝土内芯封底。
    auto inset=[&](float x,float y,float z,float dx,float dy,Paint m){
        V p=f.pt({x,y,z}),a=f.x*(dx*.5f),b=f.y*(dy*.5f);
        g.plane(p-a-b,p+a-b,p+a+b,p-a+b,f.z,m);
    };
    box(0,sill*.5f,-.143f,width,sill,.286f,wall);
    box(0,height-.5f*top,-.143f,width,top,.286f,wall);
    box(0,.056f,.017f,width+.042f,.109f,.131f,style==2?tile:tin);
    if(style==1||style==4){
        box(0,height-.053f,.092f,width+.073f,.091f,.325f,style==1?blue:ash);
        box(0,sill-.083f,.014f,width,.091f,.081f,pipe);
    }
    float center=sill+.5f*h;
    for(int j=0;j<=bays;j++){
        float x=pitch*(j-.5f*bays);
        bool corner=j==0||j==bays;
        float cw=corner?.5f*rib:rib;
        if(corner)x+=j==0?.25f*rib:-.25f*rib;
        box(x,center,-.141f,cw,h,.282f,wall);
        if(!corner&&style!=2)
            box(x,height*.5f,.034f,cw*(style==1?.71f:.42f),height,.092f,style==1?tin:wall.shade(.83f));
        if(j==bays)break;
        x=pitch*(j+.5f-.5f*bays);
        unsigned key=noiseInt(seed+j*197);
        Paint frame=style==2?ash:pipe;
        Paint glazing=key%9==0?warm.shade(.538f):key%4==0?ice.shade(.519f):
                      key%2==0?darkGlass:glass.shade(.68f+.413f*rnd(83+key));
        inset(x,center,-.211f,w+.038f,h+.025f,frame);
        inset(x,center,-.1895f,w-.101f,h-.117f,glazing);
        // 真正的四周内衬，窗侧向视角下能读出窗洞深度。
        for(float s:{-1.f,1.f}){
            box(x+s*(w-.066f)*.5f,center,-.126f,.064f,h,.182f,tin);
            box(x,center+s*(h-.052f)*.5f,-.132f,w,.051f,.171f,frame);
        }
        box(x,center,-.148f,.053f,h-.053f,.129f,frame);
        box(x,sill-.025f,.018f,w+.087f,.081f,.347f,style==2?sand:tile);
        if(lod>=2)continue;
        box(x,sill+.79f*h,-.123f,w,.057f,.128f,tin);
        if(style==1||style==3){
            for(float s:{-1.f,1.f})box(x+s*.277f*w,center,-.158f,.041f,h-.045f,.095f,frame);
        }
        if(key%5==0||key%9==0)
            inset(x,sill+h-.135f,-.1535f,.743f*w,.039f,lamp);
        if(lod==1&&key%3!=0)continue;
        if(key%5<2){
            int slats=5+int(key%10);
            for(int k=0;k<slats;k++)
                box(x+w*.232f,sill+.749f*h-.084f*k,-.168f,w*.418f,.049f,.023f,ash);
            box(x+w*.232f,sill+.706f*h-.084f*(slats-1),-.144f,w*.44f,.036f,.051f,tin);
        }
        if(lod==0){
            box(x-.072f,center-.148f,-.061f,.038f,.181f,.043f,zinc);
            box(x,sill-.041f,.194f,w+.092f,.026f,.034f,tin);
        }
        if((style==2&&j==1)||(style==0&&j==0)||(style==3&&j%2==0)){
            for(int k=-4;k<=4;k++)
                box(x+w*k/8.f,sill+.286f,.389f,.032f,.631f,.032f,pipe);
            box(x,sill+.608f,.389f,w+.069f,.049f,.052f,tin);
            box(x,sill-.044f,.284f,w+.12f,.086f,.408f,concrete);
        }
    }
}
inline Geo frontage(int index,int kind,int floors){
    Geo g;
    Paint wall[]={tile,ash,sand,mortar,concrete};
    Paint accent[]={blue,redOxide,green,ash,blue};
    Paint m=wall[kind].shade(.89f+.168f*rnd(index+601));
    float roof=3.f*floors;
    g.block({0,1.5f,-6},{12,3,12},m);
    shops(g,kind,accent[kind]);
    int count=kind==0||kind==2?3:4;
    // 临街面不变，后座的上层局部退台。四面都可绕拍。
    for(int k=1;k<floors;k++){
        float y=3.f*k;
        bool step=k>=floors-1-index%2;
        float cut=step?(.375f+.517f*(index%3)):0.f;
        float depth=12-cut;
        g.block({0,y+1.5f,-.5f*depth},{11.42f,3.f,depth-.58f},ash);
        windows(g,P(0,y,0),12,3,count,m,kind,index*577+k*631,0);
        windows(g,P(0,y,-depth)*RY(piF),12,3,(index%2)+3,m,(kind+2)%5,index*117+k*413,1);
        for(int side:{-1,1}){
            T edge=P(side*6.f,y,-depth*.5f)*RY(side*piF*.5f);
            windows(g,edge,depth-.509f,3,3,m,(kind+index+side+6)%5,index*91+k*61+side,index>6?2:1);
        }
        if(step&&k==floors-1-index%2){
            g.block({0,y,-12.f+cut*.5f},{12,.129f,cut+.04f},zinc);
            g.block({0,y+.246f,-11.89f},{11.91f,.481f,.127f},tile);
        }
    }
    // 顺墙立管与金属抱箍。
    g.rod({-5.733f,0,.167f},{-5.733f,roof,.167f},.086f,tin,8);
    for(int j=1;j<floors;j++)g.block({-5.733f,3.f*j,.136f},{.23f,.101f,.329f},pipe);
    float cut=.375f+.517f*(index%3);
    g.block({0,roof-.043f,-6+.5f*cut},{12.142f,.099f,12.115f-cut},concrete);
    for(float s:{-1.f,1.f}){
        g.block({5.91f*s,roof+.21f,-6+.5f*cut},{.178f,.423f,11.91f-cut},m);
        g.block({0,roof+.122f,5.9f*s-6+(s<0?cut:0)},{11.92f,.25f,.186f},m);
        g.block({0,roof+.255f,5.9f*s-6+(s<0?cut:0)},{11.948f,.047f,.22f},tin);
    }
    if(kind!=3)ledge(g,-.209f,11.72f,roof);
    // 顶楼维护踏板与雨水立管，低压线束沿墙斜跨到接线盒。
    for(float x:{5.329f,5.594f}){
        g.rod({x,3.452f,.241f},{x,roof,.241f},.051f,ash,8);
        g.rod({x,roof,.241f},{x,roof,-1.76f},.051f,ash,8);
    }
    for(int i=1;i<floors;i++){
        float y=3.f*i+.788f;
        g.block({5.461f,y,.159f},{.462f,.122f,.334f},tin);
        if(i%2==0){
            g.block({5.443f,y+.433f,.256f},{.654f,.582f,.348f},ash,.018f);
            g.block({5.443f,y+.448f,.444f},{.538f,.474f,.038f},tin);
            for(int j=0;j<2;j++)cable(g,V{5.452f,y+.251f+.102f*j,.281f},
                V{-5.717f,y-.008f+.101f*j,.23f},.342f+.158f*j,.023f,wire,13);
        }
    }
    if(kind==1||kind==4){
        for(int i=0;i<11;i++){
            float x=-5.18f+1.029f*i;
            g.block({x,roof-.102f,.384f},{.072f,.331f,.71f},ash);
        }
        g.block({0,roof+.019f,.385f},{11.695f,.097f,.877f},tin);
        g.block({0,roof+.088f,.731f},{11.714f,.111f,.054f},blue);
    }
    if(kind==1||kind==2){
        g.block({4.392f,roof*.51f,.732f},{.455f,roof*.556f,1.408f},pipe);
        for(float s:{-1.f,1.f}){
            g.block({4.392f+.236f*s,roof*.51f,.743f},{.041f,roof*.543f,1.226f},ice.shade(.55f));
            g.block({4.392f+.257f*s,roof*.371f,.743f},{.019f,.285f,1.227f},accent[kind]);
            for(int k=0;k<6;k++)
                g.block({4.392f+.263f*s,roof*(.282f+k*.091f),.739f},{.026f,.031f,1.261f},pipe);
        }
        g.block({4.392f,roof*.51f,1.453f},{.334f,roof*.533f,.049f},accent[kind]);
    }
    return g;
}
inline Geo outdoor(){
    Geo g;
    g.block({0,.734f,0},{1.945f,1.21f,.786f},enamel,.043f);
    g.block({0,1.334f,0},{1.999f,.057f,.863f},tile,.012f);
    for(float x:{-.69f,.698f})g.block({x,.094f,0},{.158f,.197f,.947f},tin,.019f);
    T hub=P(-.286f,.761f,.409f);
    cylinder(g,hub,.511f,.059f,black,28);
    for(int k=0;k<5;k++)g.box(hub*RZ(k*tau/5)*P(0,.238f,.041f)*RZ(.31f),{.185f,.41f,.018f},pipe);
    for(int j=2;j<=6;j++)g.ring(hub*P(0,0,.077f),.083f*j-.011f,.083f*j,.024f,tin,20);
    for(int k=0;k<4;k++)g.box(hub*RZ(k*piF*.25f)*P(0,0,.08f),{1.02f,.021f,.033f},tin);
    cylinder(g,hub*P(0,0,.079f),.104f,.055f,tin);
    for(int i=0;i<9;i++)g.block({.62f,.418f+.066f*i,.405f},{.464f,.028f,.026f},pipe);
    g.block({.617f,1.136f,.409f},{.377f,.085f,.038f},blue);
    g.wire({V{.86f,.358f,-.227f},V{1.083f,.317f,-.26f},V{1.18f,.224f,-.392f},V{1.19f,.08f,-1.467f}},
           .045f,tile,8);
    return g;
}
inline Geo tank(){
    Geo g;
    for(float s:{-1.f,1.f}){
        for(float t:{-1.f,1.f}){
            g.block({s*1.529f,1.445f,t*1.224f},{.132f,2.891f,.133f},pipe);
            g.block({s*1.529f,.136f,t*1.224f},{.439f,.269f,.451f},mortar);
            span(g,V{s*1.529f,.382f,1.222f*t},V{s*1.529f,2.623f,-1.222f*t},.057f,.079f,tin);
            span(g,V{s*1.529f,.382f,1.222f*t},V{-s*1.529f,2.623f,1.222f*t},.061f,.082f,tin);
        }
    }
    g.block({0,2.798f,0},{3.801f,.235f,3.177f},pipe);
    g.block({0,4.122f,0},{3.545f,2.502f,2.943f},sand,.075f);
    for(float s:{-1.f,1.f}){
        for(int j=-1;j<=1;j++){
            g.block({1.156f*j,4.132f,s*1.497f},{.044f,2.427f,.059f},tin);
            g.block({1.798f*s,4.132f,.924f*j},{.057f,2.427f,.048f},tin);
        }
        for(int j=0;j<2;j++){
            float y=3.512f+j*1.224f;
            for(int k=0;k<3;k++){
                g.box(P((k-1)*1.145f,y,s*1.474f)*RZ(piF*.25f),{.675f,.675f,.114f},tile,.043f);
                g.box(P(s*1.783f,y,(k-1)*.943f)*RX(piF*.25f),{.119f,.561f,.561f},tile,.043f);
            }
        }
    }
    g.block({0,5.371f,0},{3.663f,.134f,3.051f},tile,.027f);
    cylinder(g,P(.773f,5.509f,0)*RX(-piF*.5f),.418f,.181f,tin,16);
    g.ring(P(.773f,5.604f,0)*RX(-piF*.5f),.279f,.393f,.061f,pipe,20);
    // 拼装水槽每块板沿边压合，法兰的连接件与顶板加强筋可直接从上方看到。
    for(int side=0;side<4;side++){
        float width=(side%2?2.943f:3.545f);
        T wall=RY(side*piF*.5f)*P(0,2.928f,side%2?1.807f:1.51f);
        for(int k=0;k<=3;k++){
            float x=width*(k/3.f-.5f);
            g.box(wall*P(x,1.212f,0),{.037f,2.418f,.087f},tin);
            for(int r=0;r<8;r++)g.box(wall*P(x,.149f+.299f*r,.05f),{.062f,.063f,.026f},pipe);
        }
        for(int k=0;k<3;k++)g.box(wall*P(0,k*1.21f,0),{width,.043f,.084f},tin);
    }
    for(float x:{-1.687f,-.574f,.574f,1.687f})g.block({x,5.438f,0},{.033f,.061f,2.88f},zinc);
    for(float z:{-1.387f,-.485f,.485f,1.387f})g.block({0,5.434f,z},{3.52f,.052f,.035f},zinc);
    g.wire({V{-1.222f,5.415f,.471f},V{-1.222f,5.751f,.471f},V{-1.16f,5.818f,.471f},
            V{-.985f,5.818f,.471f},V{-.926f,5.751f,.471f},V{-.926f,5.636f,.471f}},.049f,tin,8);
    for(float x:{-.978f,-.401f})g.rod({x,.261f,1.722f},{x,5.8f,1.722f},.042f,tin);
    for(int j=0;j<17;j++)g.rod({-.972f,.428f+.322f*j,1.722f},{-.391f,.428f+.322f*j,1.722f},.029f,tin,6);
    for(float x:{-.978f,-.401f})for(float y:{2.78f,4.86f,5.32f})
        g.rod({x,y,1.42f},{x,y,1.722f},.039f,tin);
    g.wire({V{.716f,3.133f,1.353f},V{.716f,3.133f,1.951f},V{.716f,3.001f,2.116f},
        V{.716f,.344f,2.116f},V{.923f,.137f,2.116f},V{2.27f,.137f,2.116f}},.099f,ash,10);
    return g;
}
inline Geo antenna(){
    Geo g;
    cylinder(g,P(0,2.19f,0)*RX(-.5f*piF),.042f,4.378f,tin,8);
    for(int j=0;j<3;j++){
        V d=spin(j*tau/3);
        g.rod({0,2.462f,0},d*1.342f,.012f,pipe,5);
        g.block(1.342f*d+Y*.068f,{.19f,.141f,.2f},mortar);
    }
    for(int i=0;i<2;i++){
        float y=4.17f-i*.962f;
        g.block({.119f,y,0},{2.668f,.049f,.049f},tin);
        for(int j=0;j<10;j++){
            float z=.641f-.034f*j;
            g.rod({-1.18f+.279f*j,y,z},{-1.18f+.279f*j,y,-z},.017f,zinc,5);
        }
    }
    cable(g,V{0,3.29f,0},V{.48f,.043f,.419f},.391f,.021f,wire,8);
    return g;
}
inline Geo stair(){
    Geo g;
    for(int k=0;k<12;k++)g.block({.247f*k-1.358f,.25f*k+.125f,0},{.267f,.062f,1.04f},tin);
    for(float s:{-1.f,1.f}){
        span(g,V{-1.49f,0,s*.518f},V{1.49f,3,s*.518f},.059f,.122f,pipe);
        for(int k=0;k<=4;k++)g.block({.742f*k-1.49f,.745f*k+.475f,s*.508f},{.041f,.957f,.041f},tin);
        g.rod({-1.488f,.954f,s*.508f},{1.49f,3.943f,s*.508f},.044f,tin,6);
    }
    g.block({2.023f,2.925f,0},{1.104f,.131f,1.114f},pipe);
    g.block({2.023f,3.03f,-.714f},{1.104f,.191f,.409f},pipe);
    g.block({2.023f,3.494f,.495f},{1.078f,.928f,.051f},ash);
    g.block({2.523f,3.496f,-.059f},{.05f,.926f,1.096f},tin);
    return g;
}
inline Geo ducts(){
    Geo g;
    // 三道接缝的镀锌风道，跨越屋面时由短支座垫起。
    for(int k=0;k<3;k++){
        float x=1.915f*k-1.915f;
        g.block({x,.452f,0},{1.91f,.565f,.728f},tin,.02f);
        g.block({x-.943f,.453f,0},{.048f,.641f,.797f},pipe);
        g.block({x,.084f,0},{.192f,.177f,1.018f},concrete);
        for(float s:{-1.f,1.f})span(g,V{x-.872f,.743f,.33f*s},V{x+.885f,.743f,-.33f*s},.018f,.023f,zinc);
    }
    g.block({2.786f,.692f,0},{.738f,1.159f,.814f},ash,.031f);
    g.block({2.786f,1.309f,0},{.943f,.132f,1.018f},tin,.032f);
    for(int i=0;i<5;i++)g.block({2.786f,1.17f-.076f*i,.419f},{.581f,.037f,.097f},black);
    return g;
}
// 一根杆的横担有三相瓷瓶。配电箱、两只变压器和引下线布置在临街面。
inline Geo pole(){
    Geo g;
    g.rod({0,-12,0},{0,5.69f,0},.255f,concrete,14,.568f);
    for(float y:{1.67f,2.114f,3.94f,4.396f,5.126f})
        g.ring(P(0,y,0)*RX(piF*.5f),.152f,.198f,.097f,pipe,12);
    for(float y:{3.967f,5.127f}){
        g.block({0,y,0},{3.129f,.126f,.113f},pipe);
        for(float s:{-1.f,1.f})span(g,V{0,y-.446f,0},V{s*1.228f,y,0},.038f,.062f,tin);
        for(float x:{-1.387f,-.524f,1.342f}){
            cylinder(g,P(x,y+.217f,0)*RX(piF*.5f),.056f,.421f,pipe,8);
            for(int i=0;i<3;i++)cylinder(g,P(x,y+.135f+.085f*i,0)*RX(piF*.5f),.107f,.046f,ceramic,10);
        }
    }
    for(float x:{-.541f,.541f}){
        T a=P(x,2.789f,.448f)*RX(piF*.5f);
        cylinder(g,a,.378f,1.223f,ash,16);
        for(float y:{-.623f,-.29f,.377f,.613f})g.ring(a*P(0,0,y),.36f,.415f,.057f,tin,16);
        cylinder(g,a*P(0,0,-.715f),.061f,.247f,ceramic,8);
        g.wire({V{x,3.592f,.448f},V{x*1.32f,3.937f,.376f},V{x*1.42f,4.481f,.244f},V{x*2.47f,4.391f,0}},
               .026f,wire,6);
    }
    g.block({0,2.063f,.381f},{1.983f,.165f,.693f},pipe);
    g.block({0,1.061f,.173f},{.797f,1.205f,.657f},tin,.03f);
    g.block({0,1.059f,.516f},{.706f,1.117f,.058f},ash,.019f);
    for(int k=0;k<5;k++)g.block({0,.77f+.057f*k,.55f},{.514f,.024f,.032f},black);
    g.block({.207f,1.39f,.551f},{.206f,.083f,.028f},redOxide);
    for(float x:{-.194f,.194f})g.rod({x,-11.443f,.149f},{x,.561f,.149f},.037f,black,7);
    for(float x:{-.299f,.299f})for(float y:{.593f,1.517f})
        cylinder(g,P(x,y,.551f),.021f,.019f,zinc,6);
    for(float x:{-.541f,.541f}){
        for(int k=0;k<10;k++){
            float a=tau*k/10;
            cylinder(g,P(V{x,3.425f,.448f}+spin(a)*.376f)*RX(.5f*piF),.026f,.046f,zinc,6);
        }
        for(int k=0;k<4;k++)
            cylinder(g,P(x,3.438f+.045f*k,.448f)*RX(piF*.5f),.092f,.021f,ceramic,10);
        g.block({x,2.711f,.824f},{.392f,.354f,.027f},pipe,.01f);
        for(float s:{-1.f,1.f})g.block({x+s*.381f,2.593f,.448f},{.041f,.685f,.149f},tin);
    }
    // 变压器下沿的检修标识、熔断器与路灯臂。
    g.block({0,-4.934f,.399f},{.372f,.726f,.079f},ceramic,.012f);
    g.block({0,-4.739f,.441f},{.326f,.154f,.022f},redOxide);
    g.block({0,-4.939f,.295f},{.127f,.416f,.254f},pipe);
    g.rod({0,-3.87f,0},{0,-3.366f,1.215f},.048f,tin);
    g.rod({0,-3.406f,0},{0,-3.366f,1.377f},.073f,pipe);
    g.block({0,-3.354f,1.52f},{.375f,.21f,.914f},tin,.054f);
    g.block({0,-3.473f,1.534f},{.29f,.079f,.769f},lamp,.02f);
    for(float s:{-1.f,1.f}){
        g.block({.14f*s,1.636f,.275f},{.137f,.231f,.29f},black,.014f);
        cable(g,V{.14f*s,1.691f,.39f},V{.553f*s,2.096f,.623f},.46f,.024f,wire,11);
        for(int k=0;k<4;k++)g.block({.541f*s,2.612f+.074f*k,.825f},{.32f,.021f,.043f},zinc);
    }
    g.block({0,-.588f,0},{2.11f,.111f,.123f},pipe);
    return g;
}
constexpr V poles[]={V{-3.43f,0,-.82f},V{-3.684f,0,-17.22f},V{-3.664f,0,-38.3f},
                     V{3.482f,0,-7.61f},V{3.584f,0,-26.8f},V{3.551f,0,-48.642f}};
inline Geo lines(){
    Geo g;
    for(int i:{0,1,3,4}){
        for(float y:{4.361f,5.523f})for(float x:{-1.387f,-.524f,1.342f}){
            V delta={x,y,0};
            cable(g,poles[i]+delta,poles[i+1]+delta,.591f+.22f*x,.028f,wire);
        }
        for(int k=0;k<4;k++){
            V d={-.881f+.582f*k,-.524f,0};
            cable(g,poles[i]+d,poles[i+1]+d,.689f+.238f*k,k==1?.069f:.039f,wire);
        }
    }
    for(int j=0;j<3;j++)for(int i=0;i<3;i++){
        V q={0,4.48f+i*.301f,0};
        cable(g,poles[j]+q,poles[j+3]+q,.654f-.165f*i,.031f,wire);
    }
    for(int i:{0,3})for(float x:{-1.387f,-.524f,1.342f}){
        V p=poles[i]+V{x,4.361f,0};
        cable(g,p,p+V{.19f,.223f,19.78f},.623f,.028f,wire);
    }
    // 通信缆留圈，跨街支线系在上层横担，沿楼一侧分到入户盒。
    for(int i=0;i<6;i++){
        V p=poles[i]; float s=i<3?-1.f:1.f;
        V q=p+V{.444f*s,-.434f,.32f};
        g.torus(P(q)*RY(piF*.5f),.37f,.032f,wire,24,5);
        g.torus(P(q+.073f*X)*RY(piF*.5f),.363f,.023f,black,24,5);
        g.block(q+.297f*Y,{.161f,.189f,.128f},pipe,.027f);
        for(int k=0;k<3;k++){
            V a=p+V{.81f*s,-.517f,.039f};
            V b={5.43f*s,-1.139f-.08f*k,p.z-.757f+.879f*k};
            cable(g,a,b,.273f+.09f*k,.023f,wire,10);
            g.block(b,{.251f,.138f,.11f},pipe);
        }
        for(int k=0;k<3;k++){
            float z=p.z+.124f*k;
            V a={p.x+.306f*s,4.047f,z},b={p.x+1.24f*s,4.231f,z+.085f};
            cable(g,a,b,.909f+.126f*k,.019f,wire,12);
        }
        if(i==2||i==5)continue;
        for(int k=1;k<6;k++){
            float u=k/6.f;
            V a=mix(p,poles[i+1],u);
            a.y=-.524f-.689f*4*u*(1-u);
            a.x-=.881f;
            g.block(a,{.105f,.16f,.068f},tin);
        }
    }
    return g;
}
// 塔楼屋面以信标垂足为局部原点。低区沿街外扩，高区逐级退台。
inline void rail(Geo& g,V a,V b,int n){
    for(int j=0;j<=n;j++){
        V p=mix(a,b,float(j)/n);
        g.block(p+.489f*Y,{.045f,.981f,.045f},tin);
        g.block(p+.053f*Y,{.121f,.112f,.121f},pipe);
    }
    for(float h:{.492f,.989f})g.rod(a+h*Y,b+h*Y,.029f,zinc,6);
}
inline void ladder(Geo& g,T t,float h){
    for(float x:{-.36f,.36f}){
        g.rod(t.pt({x,0,.26f}),t.pt({x,h+.693f,.26f}),.041f,zinc,7);
        for(float y=.242f;y<h;y+=1.241f)g.box(t*P(x,y,.126f),{.055f,.07f,.311f},pipe);
    }
    for(float y=.113f;y<h+.067f;y+=.311f)g.rod(t.pt({-.36f,y,.253f}),t.pt({.36f,y,.253f}),.029f,tin,6);
    for(float y=1.924f;y<h+.471f;y+=.83f)
        g.curve([&](float u){return t.pt({.401f*cosf(piF*u),y,.25f+.548f*sinf(piF*u)});},.023f,pipe,12,5);
    if(h>2.19f)for(float a:{.661f,1.571f,2.482f})
        g.rod(t.pt({.401f*cosf(a),1.908f,.25f+.548f*sinf(a)}),
              t.pt({.401f*cosf(a),h+.3f,.25f+.548f*sinf(a)}),.019f,tin,5);
}
inline Geo exchange(){
    Geo g;
    for(int k=0;k<8;k++){
        float y=3.f*k-27;
        float w=k<5?9.67f:8.15f;
        float d=k<5?7.711f:6.36f;
        float x=k<5?-.131f:.367f,z=k<5?.329f:-.207f;
        g.block({x,y+1.5f,z},{w-.57f,3,d-.57f},concrete);
        for(int j=0;j<4;j++){
            T f=P(x,y,z)*RY(piF*.5f*j)*P(0,0,.5f*(j%2?w:d));
            windows(g,f,(j%2?d-.505f:w),3,j%2?3:4,k<5?tile:mortar,k<5?3:1,k*313+j*557,0);
        }
        if(k==4){
            g.block({x,y+3.017f,z},{w+.217f,.189f,d+.278f},tin);
            rail(g,V{-4.93f,y+3.12f,4.175f},V{4.656f,y+3.12f,4.175f},9);
            rail(g,V{-4.93f,y+3.12f,-3.483f},V{-4.93f,y+3.12f,4.175f},7);
        }
    }
    g.block({.367f,-3.032f,-.207f},{8.38f,.227f,6.609f},tin);
    for(float s:{-1.f,1.f}){
        float x=.367f+s*4.03f,z=-.207f+3.142f*s;
        g.block({x,-2.774f,-.207f},{.129f,.356f,6.429f},mortar);
        g.block({.367f,-2.774f,z},{8.126f,.356f,.143f},mortar);
        rail(g,V{x,-2.62f,-3.373f},V{x,-2.62f,2.923f},6);
        rail(g,V{-3.68f,-2.62f,z},V{4.441f,-2.62f,z},8);
    }
    // 机房门、金属百叶、检修爬梯和线缆桥架。
    g.block({0,-1.51f,0},{3.468f,2.872f,3.331f},ash,.026f);
    g.block({0,-.084f,0},{3.668f,.168f,3.584f},tile);
    g.block({-.812f,-1.792f,1.69f},{1.218f,2.277f,.131f},pipe);
    g.block({-.812f,-1.811f,1.763f},{1.093f,2.151f,.032f},tin);
    g.block({-.453f,-1.799f,1.824f},{.22f,.045f,.118f},zinc);
    g.block({-.812f,-.489f,1.771f},{1.176f,.087f,.279f},lamp);
    for(float s:{-1.f,1.f}){
        g.block({1.749f*s,-1.503f,.097f},{.088f,1.153f,2.484f},pipe);
        for(int k=0;k<12;k++)
            g.box(P(1.81f*s,-1.023f-.089f*k,.097f)*RZ(-.35f*s),{.153f,.041f,2.346f},tin);
        for(float y:{-2.731f,-2.469f})g.rod({1.928f*s,y,-1.974f},{1.928f*s,y,1.947f},.068f,pipe);
    }
    ladder(g,P(.871f,-2.884f,1.666f),2.978f);
    ladder(g,P(-2.943f,-11.894f,3.01f),9.268f);
    for(float x:{2.294f,2.532f,2.771f}){
        g.wire({V{x,-11.832f,3.546f},V{x,-11.382f,3.31f},V{x,-2.287f,3.31f},
                V{x,-2.098f,3.219f},V{x,-2.089f,2.61f},V{x,-2.598f,2.367f}},.064f,ash,7);
    }
    for(int i=0;i<8;i++)g.block({2.542f,-11.085f+1.216f*i,3.174f},{.728f,.066f,.373f},pipe);
    rail(g,V{-1.61f,.015f,1.659f},V{.38f,.015f,1.659f},2);
    rail(g,V{-1.61f,.015f,1.659f},V{-1.61f,.015f,-1.652f},3);
    rail(g,V{-1.61f,.015f,-1.652f},V{1.614f,.015f,-1.652f},3);
    return g;
}
// 双轴冷凝机柜，顶面保留完整风道、扇叶、保护网和吊耳。
inline Geo chiller(){
    Geo g;
    g.block({0,.892f,0},{2.916f,1.416f,1.653f},enamel,.041f);
    for(float s:{-1.f,1.f}){
        g.block({s*1.093f,.104f,0},{.283f,.206f,1.842f},concrete);
        T t=P(s*.692f,1.601f,0)*RX(-piF*.5f);
        cylinder(g,t,.606f,.091f,black,24);
        g.ring(t*P(0,0,.077f),.555f,.614f,.14f,ash,24);
        for(int k=0;k<7;k++)g.box(t*RZ(k*tau/7)*P(0,.316f,.059f)*RZ(.266f),{.156f,.424f,.022f},tin);
        for(int k=1;k<6;k++)g.ring(t*P(0,0,.132f),k*.097f-.01f,k*.097f,.018f,pipe,20);
        for(int k=0;k<4;k++)g.box(t*RZ(k*piF*.25f)*P(0,0,.136f),{1.127f,.018f,.023f},zinc);
        cylinder(g,t*P(0,0,.14f),.097f,.066f,tin,16);
        g.block({0,.846f,s*.836f},{2.675f,1.106f,.046f},pipe);
        for(int k=0;k<15;k++)
            g.box(P(0,.366f+.069f*k,.891f*s)*RX(.252f*s),{2.603f,.037f,.063f},tin);
        g.block({0,.852f,.941f*s},{.092f,1.084f,.097f},ash);
        g.block({1.469f*s,.932f,0},{.044f,.871f,.779f},ash);
        g.block({1.502f*s,.932f,0},{.035f,.803f,.691f},tile);
        g.block({1.526f*s,1.133f,0},{.016f,.086f,.323f},redOxide);
        g.wire({V{1.443f*s,.427f,-.515f},V{1.664f*s,.427f,-.515f},V{1.74f*s,.343f,-.515f},
                V{1.74f*s,.173f,-.515f},V{1.74f*s,.141f,-1.375f}},.069f,green,7);
    }
    return g;
}
inline Geo serviceRun(){
    Geo g;
    // 储水槽与机柜旁的管网有成对的弯头、托座和检修口。
    for(float s:{-1.f,1.f}){
        float lateral=-4.651f-.092f*s;
        float z=-2.32f+s*1.568f;
        g.wire({V{-3.093f,.153f,z},V{-4.469f,.153f,z},V{lateral,.153f,z-.198f},
                V{lateral,.153f,-7.93f},V{-4.515f,.153f,-8.07f},V{-3.334f,.153f,-8.07f}},
               .061f,s<0?green:tin,6);
        g.rod({lateral,.154f,-4.139f},{lateral,.154f,-4.503f},.077f,zinc,8);
    }
    for(int k=0;k<4;k++)g.block({-4.651f,.056f,-1.883f-k*1.809f},{.442f,.113f,.128f},ash);
    g.block({-.496f,.062f,-3.71f},{1.347f,.131f,1.365f},concrete);
    g.block({-.496f,.138f,-3.71f},{1.128f,.034f,1.148f},tin);
    for(float x:{-.891f,-.128f})g.block({x,.165f,-3.71f},{.043f,.034f,.905f},pipe);
    return g;
}
inline Geo mast(){
    Geo g;
    for(float x:{-1.f,1.f})for(float z:{-1.f,1.f}){
        auto p=[&](float y){return V{x*(1.011f-.078f*y),y,z*(1.011f-.078f*y)};};
        g.rod(p(0),p(10),.079f,ash,6,.54f);
        for(int i=0;i<5;i++){
            V a=p(2*i),b=p(2*i+2);
            Paint m=i%2?tile:redOxide;
            g.rod(a,b*V{-1,1,1},.036f,m,5);
            g.rod(a,b*V{1,1,-1},.036f,m,5);
        }
    }
    for(int i=1;i<=5;i++)g.block({0,2.f*i,0},{2.127f-.314f*i,.135f,2.127f-.314f*i},i%2?tile:redOxide);
    cylinder(g,P(0,10.826f,0)*RX(-.5f*piF),.086f,1.83f,pipe);
    cylinder(g,P(0,11.671f,0)*RX(-.5f*piF),.19f,.11f,black);
    return g;
}
inline Geo ground(){
    Geo g;
    g.block({0,-12.158f,-47.f},{232,.278f,173},tarmac);
    for(float s:{-1.f,1.f}){
        g.block({4.621f*s,-11.957f,-39},{1.817f,.178f,115},concrete);
        g.block({3.774f*s,-11.868f,-39},{.164f,.116f,115},mortar);
        g.block({3.454f*s,-12.f,-39},{.117f,.063f,115},tile);
        for(int i=0;i<40;i++)
            g.block({4.617f*s,-11.856f,8.327f-i*2.406f},{1.54f,.024f,.037f},ash);
    }
    for(int i=0;i<27;i++)if(fabsf(4.4f*i-18.f)>2.66f&&fabsf(4.4f*i-50.f)>2.66f)g.block({0,-12,-4.4f*i},{.095f,.063f,1.92f},tile);
    return g;
}
constexpr int floors[]={4,6,5,7,8};
struct Row {int type,side;float z,offset;};
constexpr Row streets[]={
    {0,-1,2,5.4f},{1,1,-1.7f,5.46f},{2,-1,-10.54f,5.71f},{0,1,-14.34f,5.671f},
    {3,-1,-23.13f,5.82f},{2,1,-27.42f,5.531f},{1,-1,-35.68f,5.42f},{4,1,-40.65f,5.67f},
    {2,-1,-48.31f,5.561f},{3,1,-53.38f,5.424f},{4,-1,-61.35f,5.71f},{0,1,-66.6f,5.46f},
    {0,-1,-74.25f,5.82f},{3,1,-79.62f,5.66f}};
inline T facade(Row r){
    return P(r.side*r.offset,-12,r.z)*RY(-r.side*piF*.5f);
}
inline T terrace(Row r){return facade(r)*P(0,3.f*floors[r.type],0);}
} // namespace block

inline void build(Cast& c){
    using namespace block;
    for(int i=0;i<14;i++)if(i!=11)c.make("city9_row_"+std::to_string(i),frontage(i,streets[i].type,floors[streets[i].type]));
    c.make("city9_exchange",exchange());
    c.make("city9_hvac",outdoor());
    Geo bracket;
    for(float x:{-.69f,.698f}){
        bracket.block({x,-.043f,-.139f},{.137f,.096f,1.347f},pipe);
        bracket.block({x,-.236f,-.745f},{.137f,.561f,.196f},tin);
        span(bracket,V{x,-.492f,-.686f},V{x,-.055f,.396f},.052f,.076f,pipe);
    }
    c.make("city9_bracket",std::move(bracket));
    c.make("city9_tank",tank());
    c.make("city9_yagi",antenna());
    c.make("city9_stair",stair());
    c.make("city9_duct",ducts());
    c.make("city9_chiller",chiller());
    c.make("city9_service",serviceRun());
    c.make("city9_pole",pole());
    c.make("city9_cables",lines());
    c.make("city9_mast",mast());
    c.make("city9_ground",ground());
    Geo light,landing;
    cylinder(light,RX(-piF*.5f),.154f,.249f,warning);
    c.make("city9_warning",std::move(light));
    landing.block({0,1.568f,0},{3.25f,3.139f,3.683f},mortar,.047f);
    landing.block({0,3.159f,0},{3.526f,.168f,3.956f},tile);
    landing.block({-.439f,1.172f,1.865f},{1.216f,2.314f,.079f},pipe);
    landing.block({-.438f,1.139f,1.916f},{1.085f,2.205f,.058f},ash);
    landing.block({-.44f,1.686f,1.953f},{.816f,.357f,.036f},darkGlass);
    landing.block({-.071f,1.057f,1.996f},{.236f,.041f,.097f},zinc);
    landing.block({-.438f,2.527f,1.967f},{.85f,.121f,.256f},ice);
    for(int i=0;i<8;i++)landing.block({.889f,2.299f-.087f*i,1.877f},{.83f,.044f,.102f},pipe);
    for(float s:{-1.f,1.f}){
        landing.block({s*1.648f,1.78f,.472f},{.074f,.754f,1.919f},pipe);
        for(int i=0;i<9;i++)landing.block({s*1.703f,2.061f-i*.077f,.472f},{.09f,.029f,1.813f},tin);
        landing.rod({1.728f*s,.125f,-1.782f},{1.728f*s,3.181f,-1.782f},.062f,ash);
    }
    rail(landing,V{-1.664f,3.219f,-1.845f},V{1.656f,3.219f,-1.845f},3);
    rail(landing,V{-1.664f,3.219f,-1.845f},V{-1.664f,3.219f,1.798f},4);
    ladder(landing,P(.085f,.016f,-1.854f)*RY(piF),3.17f);
    c.make("city9_hatch",std::move(landing));
}
inline void city(Cast& c,T root,float time,float power){
    using namespace block;
    auto show=[&](const string& key,T xf=T{},float tint=1.f){
        c.show("city9_"+key,root*xf,W*tint,sat(power));
    };
    show("ground");show("cables");
    for(V p:poles)show("pole",P(p));
    for(int i=0;i<14;i++){
        if(i==11)continue;
        Row b=streets[i];T f=terrace(b);
        show("row_"+std::to_string(i),facade(b),.82f+.173f*rnd(89+i));
        if(i%3==0||i==2)show("tank",f*P(-1.48f,0,-7.85f)*RY(.5f*b.side*piF)*S(.85f+.154f*rnd(i+51)));
        else show("chiller",f*P(-2.88f,0,-8.018f)*RY(piF*.5f));
        if(i%3!=0||i==0){
            show("hatch",f*P(2.44f,0,-8.46f));
            show("stair",f*P(1.668f,0,-5.797f));
        }
        if(i<10)show("yagi",f*P(3.67f,0,-3.024f)*RY(b.side*(.55f+.61f*rnd(i)))*S(.75f+.39f*rnd(i+14)));
        if(i>=9){
            show("service",f);
            show("chiller",f*P(-2.572f,0,-2.301f)*RY(piF*.5f));
            show("duct",f*P(2.223f,0,-3.148f)*RY(-piF*.5f)*S(.769f));
            show("yagi",f*P(i%2?4.567f:-4.935f,0,-5.328f)*RY(1.134f)*S(.662f));
        }
        if(i<9){
            show("hvac",f*P(-3.42f,0,-1.594f));
            show("hvac",f*P(-.99f,0,-1.595f));
            show("duct",f*P(-1.704f,0,-3.865f));
            if(i%2==0)show("duct",f*P(-1.704f,0,-4.992f));
            // 部分楼层将小外机挂在窗下双托架上。
            for(int j=2;j<floors[b.type];j+=2){
                float x=b.type==1?-3.89f:2.856f;
                T mount=facade(b)*P(x,j*3.f-.189f,.473f)*S(.622f);
                show("hvac",mount);
                show("bracket",mount);
            }
        }
    }
    // 右后方的屋面标灯为对位点，塔脚单独加高到标定位置。
    show("mast",P(beacon-Y*11.84f));
    T roof=P(beacon-Y*11.84f);
    show("exchange",roof);
    for(float s:{-1.f,1.f})for(float z:{-.989f,1.125f})
        show("hvac",roof*P(2.59f*s,-2.915f,z)*RY(s*piF*.5f)*S(.767f));
    show("yagi",roof*P(3.44f,-2.892f,-1.95f)*RY(1.382f)*S(.672f));
    auto blink=[&](V p,int k,float scale){
        float pulse=sm(.431f,.811f,sinf(3.43f*time+.799f*k));
        float intensity=(.226f+.774f*pulse)*(.35f+.65f*sat(power));
        c.show("city9_warning",root*P(p)*S(scale),W*intensity,intensity);
    };
    blink(beacon,0,1);
}
} // namespace roof
