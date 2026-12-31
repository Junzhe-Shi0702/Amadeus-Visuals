#pragma once
#include "palette.hpp"
namespace micro {
const Paint epoxy{rgb(0x183a32),.405f,.21f,0,Shell},mask{rgb(0x2e7053),.36f,.41f,0,Alloy},
    foil{rgb(0xca8341),.33f,.72f,0,Alloy},contact{rgb(0xf2c179),.23f,.89f,0,Alloy},
    tin{rgb(0xa8b4b6),.28f,.77f,0,Alloy},solder{rgb(0x7e878f),.24f,.79f,0,Alloy},
    resin{rgb(0x2b3036),.48f,.085f,0,Shell},dark{rgb(0x10171d),.38f,.19f},type{rgb(0xc3cbbd),.44f,.07f},
    silicon{rgb(0x394c78),.267f,.52f,0,Alloy},violetDie{rgb(0x594784),.28f,.56f,0,Alloy},
    pulse{rgb(0xff5625),.23f,.11f,1.64f,Glow},cool{rgb(0x70deff),.18f,.08f,1.2f,Glow};

constexpr V origin={.78f,.12f,.05f},hole={-1.49f,.06375f,.05f};
constexpr float step=.3375f;
inline void button(Geo& g,T t,float r,float h,Paint p,int n=18){
    float z=h*.5f;
    g.lathe(t,{{r,-z},{r,z}},p,n);
    for(int side:{-1,1}){
        V normal=unit(t.normal().z*side);
        auto k=g.vert(t.pt(Z*(z*side)),normal,p);
        for(int j=0;j<n;j++)g.vert(t.pt(Z*(z*side)+polar(tau*j/n)*r),normal,p);
        for(int j=0;j<n;j++){
            auto a=k+j+1,b=k+(j+1)%n+1;
            if(side>0)g.tri(k,a,b);else g.tri(k,b,a);
        }
    }
}
inline V walk(const vector<V>& line,float t){
    float d=0;
    for(size_t j=1;j<line.size();j++)d+=len(line[j]-line[j-1]);
    d*=sat(t);
    for(size_t j=1;j<line.size();j++){
        float l=len(line[j]-line[j-1]);
        if(d<=l)return mix(line[j-1],line[j],d/l);
        d-=l;
    }
    return line.back();
}
// 覆铜线的拐角采用斜接，避免两段在同一平面重叠。
inline void trace(Geo& g,T t,const vector<V>& line,float w,Paint p){
    V a=O,b=O;
    for(size_t j=0;j<line.size();j++){
        V u=unit(j?line[j]-line[j-1]:line[1]-line[0]);
        V v=j+1<line.size()?unit(line[j+1]-line[j]):u;
        V m=unit(u+v),d=cross(Z,m)*(.5f*w/dot(m,u));
        V x=t.pt(line[j]+d),y=t.pt(line[j]-d);
        if(j)g.plane(a,b,y,x,unit(t.z),p);
        a=x;b=y;
    }
}
inline void outline(Geo& g,T t,float x,float y,float w,Paint p){
    for(int s:{-1,1}){
        g.box(t*P(s*x,0,0),{w,2*y,.005f},p);
        g.box(t*P(0,s*y,0),{2*x-w,w,.005f},p);
    }
}
inline vector<V> leads(float x){
    vector<V> v={V{x,2.51f,.459f}};
    auto bend=[&](V a,V b,V c){
        for(int i=0;i<=5;i++){
            float u=i*.2f;
            v.push_back(mix(mix(a,b,u),mix(b,c,u),u));
        }
    };
    bend(V{x,2.96f,.459f},V{x,3.069f,.459f},V{x,3.115f,.351f});
    bend(V{x,3.196f,.164f},V{x,3.24f,.067f},V{x,3.343f,.067f});
    v.push_back(V{x,3.714f,.067f});
    return v;
}
// 钢印采用同一组窄字冲头，减少远景里点阵的闪烁。
inline void mark(Geo& g,T t,const string& text,float h,Paint ink){
    constexpr int digits[]={63,6,91,79,102,109,125,7,127,111};
    constexpr float dx[]={0,.29f,.29f,0,-.29f,-.29f,0},dy[]={.5f,.25f,-.25f,-.5f,-.25f,.25f,0};
    for(char ch:text){
        int code=ch>='0'&&ch<='9'?digits[ch-'0']:ch=='A'?119:ch=='C'?57:ch=='F'?113:
            ch=='J'?30:ch=='P'?115:ch=='U'?62:ch=='L'?56:ch=='-'?64:0;
        for(int k=0;k<7;k++)if((code>>k)&1){
            bool hor=k%3==0;
            float a=hor?.268f:.052f,b=hor?.052f:.23f;
            T m=t*P(dx[k]*h,dy[k]*h,0);
            g.plane(m.pt(V{-a,-b,0}*h),m.pt(V{a,-b,0}*h),m.pt(V{a,b,0}*h),m.pt(V{-a,b,0}*h),unit(t.z),ink);
        }
        t=t*P((ch==' '?.48f:.91f)*h,0,0);
    }
}
inline void stampedLead(Geo& g,float x){
    // 一条连续的冲压截面绕过两个折弯，脚底与焊盘间保留 0.014 厚的焊料。
    auto path=leads(x);
    V prev[8];
    constexpr float dx[]={-.067f,.067f,.079f,.079f,.067f,-.067f,-.079f,-.079f};
    constexpr float dz[]={.032f,.032f,.020f,-.020f,-.032f,-.032f,-.020f,.020f};
    for(int k=0;k<int(path.size());k++){
        V tangent=unit(path[std::min(k+1,int(path.size())-1)]-path[std::max(0,k-1)]);
        V up=cross(X,tangent),ring[8];
        for(int i=0;i<8;i++)ring[i]=path[k]+X*dx[i]+up*dz[i];
        for(int i=0;i<8;i++){
            int j=(i+1)%8;
            if(k)g.plane(prev[j],ring[j],ring[i],prev[i],unit(cross(ring[j]-ring[i],ring[i]-prev[i])),tin);
            if(k==int(path.size())-1)g.facet(path[k],ring[i],ring[j],tin,tangent);
            if(!k)g.facet(path[k],ring[j],ring[i],tin,-tangent);
        }
        std::copy(ring,ring+8,prev);
    }
    // 焊料沿引脚两边润湿，外脚趾有圆收边，内跟在弯脚处抬升。
    g.block({x,3.54f,.028f},{.216f,.535f,.014f},solder,.005f);
    for(int s:{-1,1})g.patch([&](float u,float v){
        return V{x+s*(.078f+.03f*u),3.303f+.412f*v,.035f+(.03f+.045f*sq(1-v))*sq(1-u)};
    },4,5,solder);
    g.patch([&](float u,float v){
        return V{x+.216f*(v-.5f),3.714f+.092f*u,.035f+.055f*sq(1-u)*(1-sq(2*v-1))};
    },4,6,solder);
}
inline void makeBody(Cast& c){
    Geo base,top,pins;
    base.block({0,0,.317f},{5.7f,5.7f,.473f},resin,.09f);
    for(int s:{-1,1}){
        base.block({s*2.63f,0,.739f},{.437f,5.649f,.42f},dark,.039f);
        base.block({0,s*2.63f,.739f},{4.82f,.437f,.42f},dark,.039f);
    }
    outline(base,P(0,0,.951f),2.56f,2.56f,.067f,foil);
    top.block({0,0,.997f},{5.69f,5.69f,.098f},dark,.023f);
    top.block({0,0,1.056f},{5.65f,5.65f,.046f},iron,.014f);
    top.block({0,0,1.193f},{5.59f,5.59f,.254f},resin,.096f);
    // 盖内的密封唇压在壳框上，避开最高的一根金丝。
    outline(top,P(0,0,.949f),2.628f,2.628f,.042f,solder);
    outline(top,P(0,0,.946f),2.342f,2.342f,.035f,iron);
    top.block({0,0,.944f},{4.564f,4.564f,.008f},iron.shade(.41f));
    for(int i=0;i<4;i++){
        T t=RZ(.5f*piF*i)*P(-2.24f,2.24f,1.32f);
        top.ring(t,.134f,.163f,.012f,i?resin.shade(.7f):tin,32,.004f);
        button(top,t,.132f,.006f,i?resin.shade(.84f):dark,32);
    }
    Paint laser{rgb(0x999e99),.61f,.12f,.055f,Shell};
    mark(top,P(-1.83f,.432f,1.324f),"A17-64",.434f,laser);
    mark(top,P(-1.92f,-.267f,1.324f),"F 1034  08",.25f,laser.shade(.84f));
    mark(top,P(-1.93f,-.706f,1.324f),"JP  0041",.187f,laser.shade(.68f));
    trace(top,P(0,0,1.326f),{V{.92f,.434f,0},V{1.16f,.434f,0},V{1.37f,.91f,0},V{1.68f,-.105f,0},
        V{1.865f,.434f,0},V{2.071f,.434f,0}},.062f,laser);
    for(int i=0;i<34;i++)
        top.block({-1.968f+i*.062f,-1.872f,1.322f},{.017f+rnd(i+117)*.032f,i%5?.244f:.309f,.005f},laser.shade(.72f));
    mark(top,P(.746f,-1.881f,1.324f),"P 14",.218f,laser);
    // 16 条鸥翼形引脚沿每条边分布，末端与焊盘直接接触。
    for(int i=0;i<16;i++){
        float x=(i-7.5f)*step;
        stampedLead(pins,x);
    }
    c.make("ic15_base",std::move(base));c.make("ic15_lid",std::move(top));c.make("ic15_pin",std::move(pins));
}
inline V bond(float x,float u){
    // 内端落在裸片铝焊盘，外端是引线框架的金指，弧顶在盖子内侧。
    float lift=(.196f+.009f*sq(x/2.54f))*sinf(piF*powf(u,.69f));
    return {x*mix(.431f,.726f,sm(u)),mix(1.288f,2.192f,.43f*u+.57f*sm(u)),mix(.768f,.622f,u)+lift};
}
// 存储区用成对的位线，逻辑区在隔行翻转的单元中布线。前景交叉处留出上下层间隔。
inline void tile(Geo& die,T t,bool logic,int row){
    auto strip=[&](float x,float y,float z,float w,float h,Paint ink){
        T u=t*P(x,y,z);
        die.plane(u.pt({-w,-h,0}),u.pt({w,-h,0}),u.pt({w,h,0}),u.pt({-w,h,0}),Z,ink);
    };
    Paint m1{rgb(0x759bb2),.25f,.64f,.076f,Alloy},m2{rgb(0xad8162),.28f,.65f,.083f,Alloy};
    die.box(t,{.62f,.441f,.018f},logic?violetDie.shade(.53f):silicon.shade(.65f),.005f);
    if(!logic){
        for(int j=0;j<24;j++){
            float x=(j-11.5f)*.024f;
            strip(x-.003f,0,.010f,.0045f,.196f,j%6?m1:m2);
            for(int s:{-1,1})strip(x+.006f,s*.109f,.010f,.0021f,.089f,m1.shade(.68f));
        }
        for(int j=-4;j<=4;j++){
            float y=j*.046f;
            strip(0,y,.011f,.296f,j?.002f:.009f,j?m2:m1);
            for(int s:{-1,1})strip(s*.293f,y,.012f,.008f,.008f,contact);
        }
    }else{
        for(int k=0;k<6;k++){
            float y=(k-2.5f)*.066f;
            strip(0,y-.031f,.010f,.3f,.003f,k%2?m1:m2);
            for(int j=0;j<9;j++){
                int code=(137*row+17*k+7*j)%11;
                float x=(j-4)*.066f,off=(k%2?1:-1)*.008f;
                strip(x,y,.010f,.029f,.023f,code%4?m1.shade(.33f):m2.shade(.47f));
                strip(x+off,y+.009f,.011f,.013f+.002f*(code%3),.005f,m1);
                strip(x-off,y-.009f,.011f,.011f+.003f*(code%4),.005f,m2);
                if(code%4==0){
                    for(int tap:{-1,1})strip(x+tap*.009f,y,.012f,.0025f,.021f,tin);
                    strip(x,y+.019f,.012f,.011f,.0025f,tin);
                }else{
                    float pos=off*(code%3-1);
                    strip(x+pos,y,.012f,.003f,.021f,code%3?tin:foil);
                    if(code%2)strip(x+pos+.008f,y-.018f,.012f,.009f,.0025f,foil);
                }
                if(code%4)strip(x-2*off,y-.009f,.012f,.005f,.004f,contact);
                if(code%3==0)strip(x+2*off,y+.019f,.013f,.003f,.018f,contact);
            }
        }
        for(int j=-3;j<=3;j++){
            float x=.067f*j;
            float y=.066f*((j+row+4)%4-2);
            trace(die,t*P(0,0,.014f),{V{x-.033f,-.203f,0},V{x-.033f,y,0},
                V{x+.033f,y+.066f,0},V{x+.033f,.208f,0}},.006f,m1);
            die.box(t*P(x+.033f,y+.066f,.013f),{.012f,.012f,.006f},contact);
        }
    }
    for(int s:{-1,1}){
        strip(0,s*.21f,.012f,.292f,.004f,foil);
        for(int j=-2;j<=2;j++)strip(.105f*j,s*.21f,.013f,.008f,.006f,tin);
    }
}
inline void makeDie(Cast& c){
    Geo die,bonds;
    die.block({0,0,.621f},{2.86f,2.86f,.161f},silicon,.029f);
    die.block({0,0,.703f},{2.744f,2.744f,.03f},violetDie,.01f);
    outline(die,P(0,0,.719f),1.161f,1.161f,.013f,tin);
    outline(die,P(0,0,.719f),1.191f,1.191f,.006f,contact);
    outline(die,P(0,0,.703f),1.397f,1.397f,.009f,foil);
    outline(die,P(0,0,.557f),1.493f,1.493f,.073f,solder);
    for(int i=0;i<16;i++){
        float x=(i-7.5f)*step;
        V a=bond(x,0),b=bond(x,1);
        bonds.block(a-Z*.033f,{.114f,.141f,.037f},tin,.006f);
        bonds.block(b-Z*.038f,{.159f,.426f,.062f},foil,.008f);
        bonds.block(b-Z*.011f,{.119f,.286f,.018f},contact,.007f);
        // 外焊端由楔焊压扁，内端球焊从焊盘中心缩颈抬起。
        bonds.lathe(P(a),{{.034f,-.015f},{.04f,-.009f},{.037f,.001f},{.018f,.012f},{.01f,.024f}},contact,16);
        bonds.box(P(b),{.047f,.094f,.015f},contact,.005f);
        for(int k=0;k<3;k++)bonds.box(P(b+Y*(.022f+k*.008f)+Z*.007f),{.038f,.004f,.005f},foil);
        bonds.curve([&](float t){return bond(x,t);},.011f,contact,23,8,.86f);
        auto bridge=V{b.x,2.364f,.572f},elbow=V{x,2.65f,.459f};
        bonds.line(bridge,elbow,.105f,.045f,foil);
        bonds.line(elbow,{x,2.814f,.459f},.132f,.059f,tin);
        float dx=x*.431f;
        trace(bonds,P(0,0,.734f),{V{dx,1.223f,0},V{dx,1.14f,0},V{dx*.935f,1.067f,0}},.017f,foil);
        bonds.block({dx*.935f,1.067f,.727f},{.025f,.025f,.018f},contact,.003f);
        bonds.block({dx,1.386f,.705f},{.033f,.019f,.009f},i%4?tin:foil);
    }
    // 片上存储区和逻辑区的节距不同，顶面金属线经垂直连接孔跨到下一层。
    for(int iy=0;iy<4;iy++)for(int ix=0;ix<3;ix++){
        T t=P((ix-1)*.701f,(iy-1.5f)*.535f,.722f);
        tile(die,t,ix==1,iy);
    }
    for(int i=0;i<9;i++){
        float y=(i/3-1)*.535f+(i%3-1)*.024f;
        die.block({0,y,.744f},{2.18f,.014f,.009f},i%3?contact:tin,.002f);
        for(int s:{-1,1})for(int k=0;k<6;k++){
            float x=s*(.451f+k*.121f);
            die.block({x,y,.734f},{.014f,.014f,.029f},k%3?tin:contact);
        }
    }
    for(int s:{-1,1})for(int j=0;j<3;j++){
        float x=s*(.326f+.024f*j);
        die.block({x,0,.76f},{.014f,2.149f,.01f},tin,.002f);
        for(int k=-1;k<=1;k++)button(die,P(x,k*.535f+(j-1)*.024f,.754f),.013f,.037f,contact,7);
    }
    // 与激励轨迹重合的顶层金属。画面沿左侧管脚进入，坐标在本地逆旋转。
    trace(die,RZ(.5f*piF)*P(0,0,.769f),{V{-.07273f,1.219f,0},V{-.07273f,1.089f,0},
        V{-.35f,1.089f,0},V{-.35f,0,0},V{0,0,0}},.021f,contact);
    for(auto p:{V{-.07273f,1.219f,.751f},V{-.35f,0,.751f},V{0,0,.751f}})
        button(die,RZ(.5f*piF)*P(p),.021f,.04f,foil,12);
    c.make("ic15_bonds",std::move(bonds));c.make("ic15_die",std::move(die));
}
inline void showBody(Cast& c,T root,float open){
    c.show("ic15_base",root);
    // 上沿为翻转支点。先沿法线抬升，再翻盖，给键合线让位。
    c.show("ic15_lid",root*P(0,2.85f,.95f+.19f*sm(0,.27f,open))*
        RX(-1.88f*sm(.15f,1,open))*P(0,-2.85f,-.95f));
    for(int j=0;j<4;j++)c.show("ic15_pin",root*RZ(j*piF*.5f));
}
inline void dotTrain(Cast& c,const string& name,T root,const vector<V>& line,float t,float radius){
    // 脉冲沿折弯逐段收尖。局部 Z 顺着走线，避免近景里裂成几颗等距的球。
    V head=walk(line,t),next=walk(line,t+.004f),prev=walk(line,t-.004f);
    float r=radius*.56f;
    c.show(name,root*P(head)*face(next-prev)*S(r,r,r*1.52f),V{1.75f,2.94f,3.86f});
    for(int j=0;j<18;j++){
        float u=t-j*.0036f;
        if(u<=0)break;
        V a=walk(line,u),b=walk(line,u-.0036f);
        float f=(18-j)/18.f,w=r*(.12f+.82f*sq(f));
        c.show(name,root*P(.5f*(a+b))*face(a-b)*S(w,w,.69f*len(a-b)+.72f*w),W*sq(f)*1.28f);
    }
}
inline void package(Cast& c,T root,float open,float signal){
    showBody(c,root,sat(open));c.show("ic15_die",root);
    for(int j=0;j<4;j++)c.show("ic15_bonds",root*RZ(j*piF*.5f));
    float x=-step*.5f;
    vector<V> path=leads(x);
    std::reverse(path.begin(),path.end());
    path.back()=V{x,2.65f,.459f};path.push_back(V{x*.726f,2.364f,.572f});
    for(int i=20;i>=0;i--)path.push_back(bond(x,i/20.f));
    path.insert(path.end(),{V{x*.431f,1.089f,.759f},V{-.35f,1.089f,.765f},
                            V{-.35f,0,.772f},V{0,0,.773f}});
    dotTrain(c,"ic15_pulse",root*RZ(piF*.5f),path,sat(signal),.052f);
}
// 主板分区绕过真实钻孔，环形铜箔与孔壁分开建模。
inline void laminate(Geo& g){
    constexpr float xs[]={-4,-3.22f,-.95f,3.22f,4},ys[]={-2.5f,-1.79f,1.79f,2.5f};
    constexpr float zs[]={-.12f,.05f};
    for(int i=0;i<4;i++)for(int j=0;j<3;j++){
        float x=xs[i],y=ys[j],w=xs[i+1]-x,h=ys[j+1]-y;
        V corners[]={V{x+w,y+h,0},V{x,y+h,0},V{x,y,0},V{x+w,y,0}};
        bool main=i==1&&j==1,support=(i==0||i==3)&&j!=1;
        V p=main?hole-Z*.05f:V{x+w*.5f,y+h*.5f,0};
        float r=main?.132f:.103f;
        for(float z:zs){
            if(!(main||support))g.plane(corners[0]+Z*z,corners[1]+Z*z,corners[2]+Z*z,corners[3]+Z*z,z>0?Z:-Z,epoxy);
            else{
                for(int k=0;k<4;k++)for(int a=0;a<10;a++){
                    auto edge=[&](int n){return mix(corners[k],corners[(k+1)%4],n/10.f)+Z*z;};
                    auto bore=[&](int n){return p+polar(piF*.25f+(k+n/10.f)*piF*.5f)*r+Z*z;};
                    g.plane(edge(a),edge(a+1),bore(a+1),bore(a),z>0?Z:-Z,epoxy);
                }
                g.ring(P(p+Z*z),r-.002f,r+.061f,.018f,main?foil:tin,40,.003f,piF*.25f);
                g.ring(P(p+Z*(z+.003f)),r+.098f,r+.114f,.007f,type,40);
            }
        }
        if(main||support)g.lathe(P(p),{{r,.051f},{r,-.121f}},foil,40,piF*.25f);
        if(main){
            // 孔壁外沿有吃锡的亮边，板底环与板顶同心。白色网印在信号线两侧断开。
            for(int s:{-1,1}){
                T via=P(p+Z*(s>0?.059f:-.129f))*(s>0?T{}:RY(piF));
                g.ring(via,.131f,.143f,.005f,contact,40,.001f,piF*.25f);
                for(int a=0;a<2;a++)g.ring(via,.176f,.189f,.004f,contact,16,0,a*piF+.31f,piF-.62f);
                for(int k=0;k<4;k++){
                    T slot=via*RZ((.25f+.5f*k)*piF);
                    g.box(slot*P(.259f,0,-.003f),{.069f,.011f,.004f},type);
                }
            }
        }
    }
    for(int s:{-1,1}){
        g.plane(V{4.f*s,-2.5f,-.12f},V{4.f*s,2.5f,-.12f},V{4.f*s,2.5f,.05f},V{4.f*s,-2.5f,.05f},s*X,epoxy);
        g.plane(V{-4,2.5f*s,-.12f},V{4,2.5f*s,-.12f},V{4,2.5f*s,.05f},V{-4,2.5f*s,.05f},s*Y,epoxy);
        for(float z:{-.084f,-.058f,-.012f,.014f}){
            g.block({4.0004f*s,0,z},{.001f,4.996f,.005f},foil.shade(.39f));
            g.block({0,2.5004f*s,z},{7.997f,.001f,.005f},foil.shade(.39f));
        }
    }
}
// 细铜线过渡到圆形测试焊盘，背面有对应的阻焊开窗。
inline void testPad(Geo& g,T t,float r,bool bare){
    g.ring(t,.51f*r,r,.012f,bare?foil:mask,12);
    g.ring(t*P(0,0,.006f),.5f*r,.66f*r,.003f,bare?contact:mask.shade(1.2f),12);
    button(g,t,.51f*r,.007f,dark,12);
}
inline void localBus(Geo& g){
    T front=P(0,0,.054f),back=P(0,0,-.124f)*RX(piF);
    // 排针旁边的并行支线沿主过孔上沿拐向阻容阵列。
    for(int i=0;i<6;i++){
        float x=-1.865f-.154f*i,y=-.686f+i*.158f,b=.404f+.036f*i;
        trace(g,front,{V{-3.53f,y,0},V{x-b+y,y,0},V{x,b,0},V{x,.64f,0}},.027f,mask.shade(.84f));
        testPad(g,front*P(x,b,0),.036f,i%3==0);
    }
    // 电容的极性、排针首脚和封装位号保留在元件外侧。
    for(int i=0;i<3;i++){
        float x=-2.672f+i*.823f;
        mark(g,P(x-.12f,2.104f,.056f),"C"+std::to_string(i+12),.088f,type);
        g.block({x-.285f,2.103f,.055f},{.08f,.014f,.007f},type);
        g.block({x-.285f,2.103f,.055f},{.014f,.08f,.008f},type);
        for(int s:{-1,1}){
            float u=x+.122f*s;
            trace(g,front,{V{u,1.567f,0},V{u,1.113f,0},V{u-.078f,1.035f,0},V{u-.078f,.858f,0}},.043f,mask);
            testPad(g,front*P(u,1.113f,0),.044f,true);
        }
    }
    mark(g,P(-3.73f,1.775f,.057f),"J1",.106f,type);
    mark(g,P(-.464f,1.673f,.057f),"U4",.096f,type);
    mark(g,P(-1.711f,-.299f,.057f),"P14",.084f,type);
    mark(g,P(3.454f,1.665f,.057f),"J2",.099f,type);
    mark(g,P(-2.844f,-2.308f,.057f),"A 104-02",.097f,type);
    g.facet({-3.817f,-1.785f,.057f},{-3.6f,-1.785f,.057f},{-3.71f,-1.659f,.057f},type,Z);
    // 小型 8 脚驱动器、去耦焊盘和相邻的测试点。
    T driver=P(-1.627f,-1.152f,.05f);
    g.box(driver*P(0,0,.094f),{.786f,.438f,.154f},resin,.028f);
    mark(g,driver*P(-.194f,.007f,.174f),"F 08",.105f,type.shade(.53f));
    button(g,driver*P(-.304f,.134f,.171f),.033f,.008f,dark);
    outline(g,driver*P(0,0,.008f),.466f,.439f,.013f,type);
    for(int s:{-1,1})for(int k=0;k<4;k++){
        T foot=driver*RZ(s>0?0:piF)*P((k-1.5f)*.186f,0,0);
        g.box(foot*P(0,.33f,.006f),{.12f,.173f,.012f},foil);
        g.box(foot*P(0,.344f,.023f),{.099f,.125f,.027f},solder,.007f);
        g.box(foot*P(0,.259f,.057f)*RX(-.547f),{.08f,.151f,.032f},tin,.006f);
        g.box(foot*P(0,.361f,.038f),{.083f,.094f,.023f},tin,.005f);
        trace(g,foot*P(0,0,.004f),{V{0,.404f,0},V{0,.488f,0},V{.055f,.543f,0}},.023f,mask);
        testPad(g,foot*P(.055f,.543f,.004f),.033f,true);
    }
    // 反面的测试点排和封装下的散热焊区。
    T thermal=back*P(.78f,-.12f,0);
    g.box(thermal,{1.112f,1.116f,.009f},mask.shade(.65f));
    outline(g,thermal*P(0,0,.004f),.625f,.626f,.016f,type);
    for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++)
        testPad(g,thermal*P(.207f*i,.207f*j,.009f),.058f,true);
    mark(g,back*P(-2.744f,2.169f,.003f),"F 104  02",.137f,type);
    for(int j=0;j<5;j++){
        float x=-2.84f+j*.149f;
        testPad(g,front*P(x,-1.011f,.002f),.046f,true);
        testPad(g,back*P(x,1.011f,.002f),.046f,true);
        trace(g,back,{V{x,1.011f,0},V{x,1.44f-.072f*j,0},V{x+.537f,1.977f-.072f*j,0}},.032f,mask);
    }
}
inline void makePCB(Cast& c){
    Geo g,cap,passive,header;
    laminate(g);localBus(g);
    for(int j=0;j<4;j++){
        T t=P(origin)*RZ(j*piF*.5f);
        for(int i=0;i<16;i++){
            float x=(i-7.5f)*step/3;
            float s=x<0?-1.f:1.f;
            g.box(t*P(x,1.188f,.003f),{.085f,.235f,.008f},foil,.002f);
            if(j==1&&i==7)continue;
            float l=1.344f+.026f*std::abs(i-7.5f);
            float extent=j==1?1.814f:j==3?2.611f:j==0?2.083f:2.357f;
            T track=t*P(0,0,.004f);
            float end=x+s*.213f;
            trace(g,track,{V{x,1.293f,0},V{x,l,0},V{end,l+.213f,0},V{end,extent,0}},.036f,mask);
            testPad(g,t*P(end,extent,.006f),.046f,true);
            T bottom=t*P(0,0,-.175f)*RY(piF);
            testPad(g,bottom*P(-end,extent,.002f),.046f,true);
            float d=extent-.216f-.032f*std::abs(i-7.5f);
            trace(g,bottom,{V{-end,extent,0},V{-end,d,0},V{-x,d-.213f,0},V{-x,.87f,0}},.029f,mask);
            testPad(g,bottom*P(-x,.87f,.002f),.034f,false);
        }
    }
    // 激励路径来自左侧双排排针，先拐向通孔，出孔后走向 QFP。
    trace(g,P(0,0,.055f),{V{-3.455f,-.91f,0},V{-2.737f,-.91f,0},V{-1.76325f,.06375f,0},V{-1.65f,.06375f,0}},
          .081f,foil);
    trace(g,P(0,0,.056f),{V{-1.318f,.06375f,0},V{-.49f,.06375f,0}},.072f,foil);
    trace(g,P(0,0,-.123f)*RY(piF),{V{1.676f,.06375f,0},V{2.346f,.06375f,0},V{3.606f,1.324f,0}},
          .078f,mask);
    for(int i=0;i<4;i++){
        float x=-2.618f-i*.14f,y=-1.114f-i*.107f;
        trace(g,P(0,0,.054f),{V{-3.65f,y,0},V{x,y,0},V{x+.386f,y-.386f,0},V{x+.386f,-1.877f,0}},
              .032f,mask);
    }
    // 侧边连接器和弯折的灰白扁平排线。
    g.block({3.636f,.166f,.204f},{.45f,2.667f,.298f},resin,.034f);
    for(int i=0;i<16;i++){
        float y=.166f+(i-7.5f)*.15f;
        g.block({3.348f,y,.061f},{.216f,.092f,.015f},foil,.003f);
        g.block({3.342f,y,.078f},{.144f,.079f,.031f},solder,.009f);
        g.block({3.365f,y,.175f},{.046f,.058f,.184f},tin,.009f);
        g.block({3.433f,y,.268f},{.185f,.072f,.062f},contact,.011f);
        g.curve([&](float u){return V{3.756f+.937f*u,y-.21f*u*u,.231f+.195f*sinf(piF*u)-.31f*u*u};},
                .0735f,i?type:pulse.light(.12f),12,8);
    }
    g.block({3.788f,.166f,.341f},{.177f,2.557f,.157f},tin,.022f);
    outline(g,P(.78f,.12f,.056f),1.331f,1.331f,.015f,type);
    g.block({-.47f,1.521f,.059f},{.153f,.027f,.01f},type);
    g.block({-.549f,1.601f,.059f},{.021f,.184f,.01f},type);
    g.block({-3.585f,0,.159f},{.58f,3.25f,.215f},dark,.034f);
    header.block({0,0,.235f},{.097f,.097f,.932f},contact,.014f);
    header.block({0,0,-.118f},{.165f,.165f,.067f},solder,.019f);
    header.lathe({},{{.058f,-.192f},{.069f,-.155f},{.093f,-.136f},{.103f,-.12f}},tin,14);
    header.ring(P(0,0,-.123f),.077f,.112f,.009f,foil,16);
    header.block({0,0,.228f},{.206f,.206f,.137f},resin,.022f);
    // 圆柱电解电容的压线、极性带和顶部防爆刻槽。
    cap.block({0,0,.042f},{.649f,.649f,.111f},dark,.046f);
    button(cap,P(0,0,.433f),.304f,.69f,silicon.shade(.53f),44);
    cap.lathe({},{{.306f,.106f},{.306f,.769f}},type,6,1.071f,.695f);
    cap.ring(P(0,0,.751f),.273f,.319f,.063f,tin,40,.013f);
    cap.ring(P(0,0,.161f),.295f,.313f,.058f,solder,40,.009f);
    button(cap,P(0,0,.778f),.274f,.028f,tin,40);
    for(int i=0;i<3;i++){
        cap.box(RZ(i*tau/3)*P(.107f,0,.793f),{.213f,.016f,.006f},dark);
        cap.box(RZ(i*tau/3)*P(.107f,.011f,.793f),{.213f,.005f,.004f},tin);
    }
    cap.ring(P(0,0,.792f),.242f,.256f,.005f,solder,48);
    for(int i=0;i<2;i++)cap.ring(P(0,0,.181f+.539f*i),.301f,.309f,.018f,dark,40,.003f);
    mark(cap,RZ(-.872f)*P(-.094f,-.307f,.558f)*RX(piF*.5f),"47",.122f,type);
    mark(cap,RZ(-.872f)*P(-.091f,-.307f,.372f)*RX(piF*.5f),"16",.098f,type);
    cap.ring({},.417f,.429f,.009f,type,32);
    for(int i=0;i<4;i++)cap.box(RZ(1.418f)*P(.308f,0,.274f+i*.121f),{.008f,.1f,.022f},dark);
    passive.block({0,0,.053f},{.242f,.118f,.11f},resin,.013f);
    for(int s:{-1,1}){
        passive.block({s*.123f,0,.048f},{.072f,.141f,.1f},solder,.017f);
        passive.block({s*.129f,0,-.003f},{.119f,.164f,.01f},foil,.003f);
    }
    mark(passive,P(-.044f,0,.11f),"103",.049f,type);
    c.make("ic14_board",std::move(g));c.make("ic14_cap",std::move(cap));
    c.make("ic14_header",std::move(header));c.make("ic14_smd",std::move(passive));
}
// 大特写与板上芯片共用同一套焊盘坐标。揭盖时只保留底板，换成带裸片的封装。
inline void substrate(Cast& c,T root,float signal){
    c.show("ic14_board",root);
    for(int j=0;j<12;j++)for(int s:{-1,1})
        c.show("ic14_header",root*P(-3.585f+s*.13f,(j-5.5f)*.26f,0));
    for(int i=0;i<3;i++)
        c.show("ic14_cap",root*P(-2.672f+.823f*i,1.563f,.057f)*RZ(.8f*i)*S(i==1?1.f:.824f));
    c.show("ic14_cap",root*P(3.068f,-1.645f,.057f)*S(.926f));
    for(int j=0;j<8;j++){
        c.show("ic14_smd",root*P(-2.73f+j*.217f,.772f,.058f)*RZ(piF*.5f));
        c.show("ic14_smd",root*P(-2.561f+j*.219f,-1.99f,.058f)*RZ(piF*.5f));
        c.show("ic14_smd",root*P(2.764f,j*.271f-.801f,.058f));
    }
}
inline void pcb(Cast& c,T root,float signal){
    substrate(c,root,signal);
    showBody(c,root*P(origin)*S(1.f/3),0);
    vector<V> path={V{-3.455f,-.91f,.30f},V{-3.211f,-.91f,.089f},V{-2.737f,-.91f,.089f},V{-1.76325f,.06375f,.089f}};
    for(int j=0;j<=24;j++)path.push_back(hole+polar(piF-j*piF/24.f)*.166f+Z*.035f);
    auto pin=leads(-step*.5f);
    for(auto i=pin.rbegin();i!=pin.rend()-1;i++)
        path.push_back(origin+RZ(.5f*piF).v(*i)/3.f+Z*.017f);
    dotTrain(c,"ic14_pulse",root,path,sat(signal),.055f);
}
// 扩散区在栅边变浅。硅和掺杂区共享连续的弧形边界，避免直角拼块之间透光。
inline void junction(Geo& g,T t,Paint bulk,Paint doped){
    float a=1.16f,b=3.01f;
    auto depth=[&](float u){return -.584f*sqrtf(std::max(0.f,1-powf(2*u-1,6)));};
    for(int i=0;i<32;i++){
        float u=i/32.f,v=(i+1)/32.f;
        V l=V{mix(a,b,u),depth(u),0},r=V{mix(a,b,v),depth(v),0};
        V lo={l.x,-.641f,0},ro={r.x,-.641f,0};
        V ll={l.x,0,0},rr={r.x,0,0};
        for(int k=0;k<2;k++){
            V d=Z*(-2.89f*k),n=t.z*(k?-1:1);
            auto pt=[&](V p){return t.pt(p+d);};
            g.plane(pt(lo),pt(ro),pt(r),pt(l),n,bulk);
            if(!i)g.facet(pt(l),pt(r),pt(rr),doped,n);
            else if(i==31)g.facet(pt(l),pt(rr),pt(ll),doped,n);
            else g.plane(pt(l),pt(r),pt(rr),pt(ll),n,doped);
            if(!k){
                V a=t.pt(l+Z*.002f),b=t.pt(r+Z*.002f);
                g.plane(a-Y*.019f,b-Y*.019f,b,a,n,silicon);
                g.plane(a-Y*.036f,b-Y*.036f,b-Y*.019f,a-Y*.019f,n,doped.shade(.56f));
            }
        }
    }
    g.box(t*P(2.085f,-.01f,-1.445f),{1.85f,.02f,2.89f},doped);
    // 浅层带与下部少量点阵提示掺杂浓度。保留正面主通道的运动空间。
    for(int row=0;row<4;row++)for(int j=0;j<15;j++){
        float x=1.365f+j*.101f+(row%2)*.047f;
        float y=-.295f-.069f*row;
        if(rnd(801+row*15+j)<.115f*row)continue;
        g.box(t*P(x,y,.002f),{.025f,.012f,.004f},pigment::alu.shade(.55f));
        g.box(t*P(x,y,.003f),{.011f,.026f,.004f},pigment::alu.shade(.55f));
    }
}
inline void viaCore(Geo& body,T t,float radius,float height,bool cut,Paint metal){
    float r=radius,h=height;
    // 剖面位于 z=0，前排的芯、阻挡层和金属环都截在同一平面。
    float arc=cut?piF:tau;
    body.ring(t,.77f*r,.94f*r,h,solder,24,0,0,arc);
    body.ring(t,.94f*r,r,h,dark,24,0,0,arc);
    if(cut){
        body.lathe(t,{{.77f*r,-h*.5f},{.77f*r,h*.5f}},metal,20,0,piF);
        body.plane(t.pt({-.77f*r,0,-h*.5f}),t.pt({.77f*r,0,-h*.5f}),
                   t.pt({.77f*r,0,h*.5f}),t.pt({-.77f*r,0,h*.5f}),Z,metal);
        for(int j=-3;j<=3;j++)body.box(t*P(j*r*.19f,-.001f,0),{.007f,.004f,.962f*h},metal.shade(.76f));
    }else button(body,t,.77f*r,h,metal,24);
    for(int s:{-1,1}){
        body.ring(t*P(0,0,s*(h*.5f-.043f)),r,1.103f*r,.086f,foil,24,0,0,arc);
        body.ring(t*P(0,0,s*(h*.5f-.091f)),r,1.062f*r,.015f,tin,24,0,0,arc);
    }
}
// 沿源漏方向切开的平面 nMOS，正面 z=0。薄栅氧与硅表面之间显示反型层。
inline void makeFet(Cast& c){
    Geo body,channel,field,gate;
    Paint bulk{rgb(0x47536a),.38f,.41f,0,Alloy},diffusion{rgb(0x35669b),.285f,.43f,0,Alloy};
    Paint oxide{rgb(0xa7c1cb),.355f,.19f,0,Stone};
    body.block({0,-1.18f,-1.445f},{7.54f,1.078f,2.89f},bulk);
    body.block({0,-.3205f,-1.445f},{2.32f,.641f,2.89f},bulk);
    body.block({0,-1.705f,-1.445f},{7.54f,.081f,2.891f},silicon,.012f);
    body.block({0,-1.77f,-1.445f},{7.51f,.049f,2.875f},iron,.009f);
    for(int j=-26;j<=26;j++)for(int k=0;k<5;k++){
        float y=-.834f-.153f*k,x=.137f*j+.068f*(k%2);
        body.block({x,y,.001f},{.034f,.009f,.004f},bulk.shade(1.38f));
    }
    for(int s:{-1,1}){
        body.block({s*3.39f,-.3205f,-1.445f},{.76f,.641f,2.89f},bulk);
        junction(body,S(s,1,1),bulk,diffusion);
        body.block({s*2.107f,.017f,-1.4f},{1.41f,.034f,2.8f},iron,.004f);
        body.block({s*2.107f,.0675f,-1.4f},{1.39f,.067f,2.8f},solder,.012f);
        // 圆头间隔介质与三列接触孔。最近一列纵剖开，露出孔芯。
        body.block({s*1.33f,.341f,-1.4f},{.14f,.682f,2.8f},oxide,.056f);
        body.block({s*1.253f,.36f,-1.399f},{.022f,.545f,2.798f},tin,.004f);
        for(int i=0;i<3;i++){
            T post=P(s*2.133f,.72325f,-i*1.115f)*RX(-piF*.5f);
            viaCore(body,post,.268f,1.2445f,!i,tin);
        }
        body.block({s*2.698f,1.45f,-1.375f},{1.779f,.209f,2.75f},foil,.019f);
        body.block({s*2.698f,1.392f,.002f},{1.731f,.018f,.007f},contact);
        body.block({s*2.698f,1.497f,.002f},{1.731f,.012f,.007f},solder);
        body.block({s*2.698f,1.571f,-1.39f},{1.74f,.067f,2.659f},solder,.014f);
        for(int j=0;j<5;j++)body.block({s*2.696f,1.608f,-.441f-.465f*j},{1.593f,.014f,.031f},tin);
        body.block({s*3.358f,.142f,-1.484f},{.764f,.291f,2.73f},oxide,.066f);
    }
    body.block({0,.052f,-1.426f},{2.504f,.104f,2.835f},oxide,.012f);
    body.block({0,.093f,-.008f},{2.47f,.016f,.009f},pigment::alu);
    body.block({0,.023f,-.008f},{2.47f,.012f,.009f},tin);
    body.block({0,.358f,-1.427f},{2.482f,.51f,2.748f},violetDie,.023f);
    body.block({0,.658f,-1.426f},{2.502f,.11f,2.758f},solder,.021f);
    for(int i=0;i<3;i++){
        T t=P(0,1.13425f,-i*1.115f)*RX(-piF*.5f);
        viaCore(body,t,.241f,.8425f,!i,contact);
    }
    body.block({0,1.672f,-1.426f},{.873f,.233f,2.822f},foil,.043f);
    body.block({0,1.808f,-1.426f},{.806f,.061f,2.773f},tin,.022f);
    // 曝露的剖面上保持栅氧绝缘，暖色为栅控，冷色表示电子从源区移向漏区。
    gate.block({0,.382f,-.048f},{2.384f,.36f,.016f},pulse.light(.34f),.006f);
    gate.block({0,.222f,-.039f},{2.366f,.024f,.008f},pulse);
    gate.block({0,.542f,-.039f},{2.366f,.019f,.008f},pulse);
    for(int j=-6;j<=6;j++){
        gate.block({j*.164f,.376f,-.038f},{.083f,.018f,.007f},pulse);
        gate.block({j*.164f,.376f,-.038f},{.017f,.086f,.009f},pulse);
    }
    gate.block({0,1.656f,-.006f},{.677f,.071f,.031f},pulse,.014f);
    field.box({},{.017f,1,.014f},pulse);
    channel.box({},{2.39f,.094f,.014f},cool);
    c.make("ic16_cross",std::move(body));c.make("ic16_gate",std::move(gate));
    c.make("ic16_field",std::move(field));c.make("ic16_channel",std::move(channel));
}
inline void fet(Cast& c,T root,float conduct){
    c.show("ic16_cross",root);
    float charge=sm(.04f,.39f,conduct),inversion=sm(.39f,.59f,conduct);
    c.show("ic16_gate",root,W*(.019f+.86f*charge));
    if(charge>0)for(int j=-6;j<=6;j++){
        float h=.187f*charge;
        c.show("ic16_field",root*P(.164f*j,.23f-.5f*h,.023f)*S(1,h,1),W*.677f*charge);
    }
    if(inversion>0)c.show("ic16_channel",root*P(0,-.052f,.009f),W*(.432f*inversion));
    if(conduct>.58f)for(int j=0;j<8;j++){
        float x=frac((conduct-.58f)*2.47f+j/8.f);
        float y=-.051f-.159f*sq(x*2-1);
        c.show("ic16_carrier",root*P(mix(-2.233f,2.233f,x),y,.031f)*S(.067f,.043f,.035f),
               W*(inversion*.83f));
    }
}
inline void build(Cast& c){
    makeBody(c);makeDie(c);makePCB(c);makeFet(c);
    Geo sparks,carrier;
    auto bead=[](Geo& g,Paint p){
        constexpr int n=12;
        g.vert(-Z,-Z,p);
        for(int j=1;j<=7;j++)for(int k=0;k<n;k++){
            V v=spherePoint(tau*k/n,-cosf(piF*j/8));
            g.vert(v,v,p);
        }
        auto cap=g.vert(Z,Z,p);
        for(int k=0;k<n;k++){
            int i=(k+1)%n;
            g.tri(0,1+i,1+k);
            for(int j=0;j<6;j++)g.quad(1+j*n+k,1+j*n+i,1+(j+1)*n+i,1+(j+1)*n+k);
            g.tri(cap,1+6*n+k,1+6*n+i);
        }
    };
    bead(sparks,pulse);bead(carrier,cool);
    c.make("ic14_pulse",sparks);c.make("ic15_pulse",std::move(sparks));c.make("ic16_carrier",std::move(carrier));
}
} // namespace micro
