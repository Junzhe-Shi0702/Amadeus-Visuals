#pragma once
#include "../../source/crt.hpp"
// NEC PC-9801RX2。1988 年 9 月公布的 380 × 335 × 150 mm 横机箱。
// 以 50 mm 为一个场景单位，桌面为原点。按样机在前面板与键盘保留机型文字。
namespace pc88 {
namespace c=terminal::shop;
constexpr float mm=.02f,width=380*mm,height=150*mm,depth=335*mm;
constexpr float keyWidth=435*mm,keyDepth=180*mm,keyHeight=34*mm;
constexpr float rise=height+2.7705f-4.251f;
inline T tube(){return room::terminalRig()*P(0,rise,-.17f);}
const Paint shell{rgb(0xd2d1c8),.56f,.07f,0,Shell},faceplate{rgb(0xc5c5bb),.541f,.049f,0,Shell},
 ivory{rgb(0xe9e6d9),.596f,.04f,0,Shell},slate{rgb(0x505251),.482f,.08f},
 ink{rgb(0x383e40),.61f,.018f},blue{rgb(0x24538a),.53f,.031f};
inline void floppy(Geo& g,T f,int slot){
 using lab::work::housing;using lab::work::label;
 // 5.25 英寸软驱，盘片从上缝送入，右下方为机械锁杆。下沿两灯分属两个驱动器。
 housing(g,f,V{2.992f,.854f,.112f},.056f,.011f,c::charcoal);
 housing(g,f*P(0,0,.057f),V{2.947f,.807f,.079f},.046f,.016f,faceplate);
 g.box(f*P(-.039f,.091f,.099f),{2.737f,.174f,.024f},slate,.008f);
 g.box(f*P(-.039f,.087f,.114f),{2.683f,.094f,.018f},c::slit,.006f);
 g.box(f*P(-.039f,.046f,.123f),{2.551f,.012f,.008f},c::metal);
 for(float s:{-1.f,1.f})g.box(f*P(s*1.349f-.039f,.104f,.118f),{.047f,.204f,.036f},c::dust,.008f);
 g.disc(f*P(1.062f,-.156f,.114f),.113f,.049f,c::smoke,24,.007f);
 g.disc(f*P(1.062f,-.156f,.141f),.081f,.047f,c::dust,24,.006f);
 T lever=f*P(1.062f,-.156f,.171f)*RZ(slot?0.f:piF*-.5f);
 g.box(lever*P(-.161f,0,0),{.454f,.139f,.111f},c::old,.018f);
 g.box(lever*P(-.299f,0,.029f),{.164f,.16f,.135f},shell,.014f);
 for(int j=0;j<5;j++)g.box(lever*P(-.349f+.025f*j,0,.097f),{.009f,.099f,.006f},c::old);
 g.box(f*P(-1.219f,-.213f,.101f),{.222f,.088f,.013f},c::dust);
 g.box(f*P(-1.219f,-.213f,.113f),{.157f,.049f,.014f},slot?c::charcoal:lit(rgb(0xe69048),.47f));
 label(g,f*P(-.933f,-.212f,.099f),slot?"2":"1",.086f,c::dust);
}
inline void din(Geo& g,T f,int pins){
 g.disc(f,.185f,.024f,c::smoke,32,.006f);
 g.ring(f*P(0,0,.017f),.129f,.148f,.021f,c::metal,32,.004f);
 g.disc(f*P(0,0,.019f),.126f,.021f,c::charcoal,32);
 for(int j=0;j<pins;j++){
    float x=0,y=0;
    if(j<3){x=(j-1)*.061f;y=.060f;}
    else if(j<6){x=(j-4)*.075f;y=-.009f;}
    else{x=(j-6.5f)*.067f;y=-.081f;}
    g.disc(f*P(x,y,.031f),.015f,.005f,c::slit,8);
 }
}
inline void front(Geo& g){
 using lab::work::housing;using lab::work::label;
 // 向后收的钣金顶罩与前框分体。机脚和显像管底盘分别接触桌面与上盖。
 housing(g,P(0,1.552f,-3.483f),V{width-.044f,2.896f,depth-.266f},.129f,.043f,faceplate);
 housing(g,P(0,1.537f,-.157f),V{width,2.926f,.314f},.178f,.061f,shell);
 for(float s:{-1.f,1.f}){
    for(float d:{-.574f,-6.058f})
      g.block({s*3.098f,.062f,d},{.651f,.124f,.701f},c::charcoal,.029f);
    for(int i=0;i<20;i++){
       g.block({s*3.779f,1.879f,-1.123f-i*.197f},{.012f,1.118f,.078f},c::smoke,.004f);
       g.block({s*3.786f,1.903f,-1.123f-i*.197f},{.009f,1.067f,.047f},c::charcoal);
    }
    for(int j=0;j<28;j++)g.block({s*(1.62f+j*.069f),2.9994f,-5.49f},{.035f,.006f,1.247f},c::smoke);
 }
 g.block({0,1.545f,-.32f},{7.509f,2.808f,.026f},slate);
 // 右部双软驱。留出顶盖边和下方检修挡板的开合缝。
 for(int j=0;j<2;j++)floppy(g,P(1.95f,2.291f-.882f*j,-.045f),j);
 g.block({1.95f,.65f,.004f},{3.011f,.475f,.01f},c::smoke);
 g.block({1.95f,.65f,.018f},{2.991f,.454f,.031f},faceplate,.011f);
 label(g,P(-2.423f,2.453f,.0031f),"PC-9801",.198f,ink,.161f);
 label(g,P(-1.529f,2.454f,.0031f),"RX",.199f,blue,.177f);
 label(g,P(-2.018f,2.204f,.003f),"PERSONAL COMPUTER",.065f,c::dust);
 for(int j=0;j<2;j++){
    T lamp=P(-3.157f,1.816f-.24f*j,.013f);
    g.box(lamp,{.268f,.102f,.029f},c::smoke,.008f);
    g.box(lamp*P(0,0,.018f),{.214f,.067f,.016f},j?c::charcoal:c::green,.006f);
    label(g,lamp*P(.461f,0,-.01f),j?"DISK":"POWER",.084f,ink);
 }
 housing(g,P(-.338f,1.776f,.006f),V{.931f,.793f,.038f},.076f,.012f,slate);
 housing(g,P(-.338f,1.776f,.052f),V{.853f,.709f,.092f},.062f,.021f,faceplate);
 g.block({-.338f,1.76f,.096f},{.658f,.032f,.018f},c::old);
 label(g,P(-.338f,1.147f,.003f),"POWER",.069f,c::dust);
 // 正面左下的键鼠端子、复位和时钟滑钮。按 12/10 MHz 标示，不使用现代接口。
 T f=P(-3.205f,.666f,.014f);
 din(g,f,8);din(g,f*P(.613f,0,0),8);
 label(g,f*P(0,.253f,-.011f),"KEY",.063f,c::dust);
 label(g,f*P(.613f,.253f,-.011f),"MOUSE",.061f,c::dust);
 g.disc(f*P(1.217f,0,0),.113f,.032f,c::dust,26);
 g.disc(f*P(1.217f,0,.018f),.091f,.027f,c::old,24,.011f);
 label(g,f*P(1.217f,.251f,-.011f),"RESET",.058f,c::dust);
 g.box(f*P(1.742f,0,.001f),{.34f,.162f,.034f},c::charcoal,.012f);
 g.box(f*P(1.677f,0,.039f),{.159f,.126f,.079f},slate,.013f);
 label(g,f*P(1.742f,.249f,-.011f),"12 10",.063f,ink);
 g.block({-.545f,.698f,.004f},{1.358f,.581f,.008f},c::smoke);
 g.block({-.545f,.698f,.017f},{1.327f,.554f,.029f},faceplate,.011f);
 g.block({-.545f,.934f,.031f},{.273f,.043f,.026f},c::dust,.008f);
 // 四个背部扩展槽及固定螺钉。
 for(int j=0;j<4;j++){
    T p=P(1.133f,2.461f-.383f*j,-6.703f)*RY(piF);
    g.box(p,{4.279f,.345f,.023f},c::metal,.009f);
    for(float x:{-1.96f,1.96f})lab::work::screw(g,p*P(x,0,.015f),.061f,j*.82f);
 }
 T base=tube();
 g.disc(base*P(0,-2.546f,-1.929f)*RX(piF*.5f),1.714f,.292f,c::old,64);
 g.disc(base*P(0,-2.703f,-1.929f)*RX(piF*.5f),1.824f,.135f,c::dust,64);
}
inline T deck(){return P(0,.243f,2.452f)*RX(-piF*.5f+.065f);}
inline void keyset(Geo& g){
 using lab::work::housing;using lab::work::label;
 T d=deck();
 housing(g,d,V{keyWidth,keyDepth,.254f},.184f,.067f,faceplate);
 housing(g,d*P(0,.015f,.118f),V{keyWidth-.055f,keyDepth-.038f,.136f},.163f,.048f,shell);
 auto key=[&](float x,float y,float w,const string& text,bool fn=false,int row=0,int col=0){
    T keyFrame=d*P(x+w*.5f,y,.19f)*S(1.26f,1.26f,1.26f);
    c::key(g,keyFrame,(w-.023f)/1.26f,.273f,fn?faceplate:ivory);
    if(!text.empty())c::legend(g,keyFrame,(w-.023f)/1.26f,text,ink,row,col);
 };
 // 三个独立凹槽。功能键分两组，编辑区和数字区分开，不出现 Win、Fn 或 F11。
 for(float x:{-3.61f,3.61f})for(float y:{-1.496f,1.481f}){
    float base=.243f+y*sinf(.065f)-.116f;
    g.block({x,base*.5f,2.452f-y*cosf(.065f)},{.465f,base,.199f},slate,.013f);
 }
 for(auto b:{V{-1.247f,5.736f,0},V{2.118f,.815f,0},V{3.414f,1.563f,0}})
    g.box(d*P(b.x,-.27f,.183f),{b.y,1.953f,.013f},slate,.005f);
 constexpr float step=.371f;
 const char* names[][15]={
   {"ESC","1","2","3","4","5","6","7","8","9","0","-","^","YEN","BS"},
   {"TAB","Q","W","E","R","T","Y","U","I","O","P","@","[",""},
   {"CTRL","CAPS","A","S","D","F","G","H","J","K","L",";",":","]"},
   {"SHIFT","Z","X","C","V","B","N","M",",",".","/","_","SHIFT"}};
 for(int r=0;r<4;r++){
    float x=-4.081f,y=.458f-r*step;constexpr int counts[]={15,13,14,13};int n=counts[r];
    for(int j=0;j<n;j++){
       float w=step;
       if(!j&&r==1)w*=1.57f;
       if(r==0&&j==14)w*=1.25f;
       if(r==3&&(j==0||j==12))w*=2.117f;
       int sub=j-(r==2);
       key(x,y,w,names[r][j],!j||sub<1||j==14||(r==3&&j==12),r+1,sub);x+=w;
    }
 }
 key(1.114f,.087f,.457f,"",true);key(1.114f,-.284f,.457f,"RET",true);
 key(-3.874f,-1.026f,.507f,"KANA",true);key(-3.342f,-1.026f,.523f,"GRPH",true);
 key(-2.798f,-1.026f,.554f,"NFER",true);key(-2.222f,-1.026f,2.951f,"");
 key(.764f,-1.026f,.718f,"XFER",true);
 const char* number[][4]={{"HOME","HELP","-","/"},{"7","8","9","*"},{"4","5","6","+"},{"1","2","3","="},{"0",",",".","ENT"}};
 for(int r=0;r<5;r++)for(int k=0;k<4;k++)key(2.671f+k*step,.458f-r*step,step,number[r][k],r==0||k==3);
 key(1.742f,.458f,step,"INS",true);key(1.742f+step,.458f,step,"DEL",true);
 key(1.742f,.087f,step,"R UP",true);key(1.742f+step,.087f,step,"R DN",true);
 key(1.742f,-.284f,2*step,"UP");key(1.742f,-.655f,step,"LT");
 key(1.742f+step,-.655f,step,"RT");key(1.742f,-1.026f,2*step,"DN");
 key(-4.041f,1.089f,.42f,"STOP",true);key(-3.541f,1.089f,.42f,"COPY",true);
 for(int j=0;j<10;j++)key(-2.948f+(j/5)*2.304f+(j%5)*.443f,1.089f,.44f,"F"+std::to_string(j+1),true);
 label(g,d*P(3.373f,1.269f,.189f),"PC-9801R",.113f,c::dust,.149f);
 for(int j=0;j<3;j++)g.box(d*P(3.059f+.245f*j,.986f,.196f),{.167f,.052f,.031f},j?c::smoke:c::green,.009f);
}
inline void cord(Geo& g){
 // 键盘从左后方引出卷线，连接前方小圆口，绕开软驱和桌边的硬盘。
 V plug={-3.205f,.666f,.064f},port=deck().pt({-3.708f,1.806f,0});
 g.disc(P(plug+Z*.124f),.142f,.284f,c::old,22,.016f);
 for(int j=0;j<6;j++)g.disc(P(plug+Z*(.286f+j*.020f)),.076f-j*.004f,.015f,faceplate,14);
 g.curve([&](float t){
    float u=1-t;
    return (plug+Z*.388f)*(u*u*u)+V{-3.207f,.666f,.597f}*(3*u*u*t)+
        V{-3.61f,.482f,.459f}*(3*u*t*t)+V{-3.789f,.401f,.401f}*(t*t*t);
 },.036f,c::old,21,9);
 g.curve([&](float t){
    float a=20*piF*t;
    return V{-3.789f-.832f*t,.29f+.111f*cosf(a),.401f+.111f*sinf(a)};
 },.036f,c::old,172,8);
 g.curve([&](float t){
    float u=1-t;
    return V{-4.621f,.401f,.401f}*(u*u*u)+V{-4.791f,.407f,.182f}*(3*u*u*t)+
       V{-3.729f,.402f,.072f}*(3*u*t*t)+port*(t*t*t);
 },.036f,c::old,23,9);
 g.disc(P(port),.081f,.167f,c::old,16,.012f);
}
// 继承旧工作台的 DE-9 和日式两扁脚插头。两根软线从键盘外缘前方绕开。
inline Geo leads(){
    using namespace room::work;
    Geo g;
    T data=P(-3.394f,.191f,5.543f)*RY(.749f);
    dataPlug(g,data);
    room::work::cord(g,{data.pt(-Z*.846f),data.pt(-Z*1.072f),V{-4.35f,.093f,4.592f},
        V{-4.952f,.071f,4.516f},V{-5.354f,.067f,4.741f},V{-5.489f,.067f,5.179f},
        V{-6.427f,.069f,5.461f},
        V{-7.23f,.067f,6.357f}},.064f,room::work::gray);
    g.curve([](float u){
        float a=tau*2.785f*u;
        return V{-8.711f+1.481f*cosf(a),.067f+.426f*u,6.357f+1.542f*sinf(a)};
    },.064f,gray,159,10);
    room::work::cord(g,{V{-8.388f,.493f,4.852f},V{-7.436f,.52f,5.11f},V{-6.973f,.402f,6.779f},
        V{-7.141f,.067f,8.78f},V{-11.233f,.067f,8.169f},V{-11.176f,.067f,1.941f},
        V{-11.211f,1.443f,-.818f},V{-10.821f,1.481f,-1.491f}},.064f,room::work::gray);
    T plug=P(.361f,.179f,6.475f)*RY(-1.026f);
    mainsPlug(g,plug);
    room::work::cord(g,{plug.pt(-Z*.71f),plug.pt(-Z*.927f),V{1.45f,.072f,5.887f},V{1.661f,.067f,5.386f},
        V{1.872f,.067f,4.621f},V{2.927f,.067f,4.492f},V{4.917f,.067f,4.732f},
        V{4.453f,.067f,6.76f},V{4.229f,.069f,7.521f},V{3.528f,.069f,8.64f},
        V{1.346f,.066f,9.241f},V{1.437f,.066f,10.112f},V{1.461f,.027f,10.926f},
        V{1.463f,.013f,11.09f},V{1.421f,-.838f,11.142f},V{1.461f,-9.761f,11.168f},V{1.462f,-14.44f,11.204f},
        V{2.026f,-14.46f,11.802f},V{3.941f,-14.46f,16.19f}},.061f,room::work::rubber);
    return g;
}

// 机壳比小样深了 110 毫米，插排和机后的供电线一起往窗边退让。
// 示波器的两条前端探头保留原路。电源线末端贴住机箱后的插座。
inline Geo feed(){
 Geo rear=room::work::feeds();
 for(auto &v:rear.v){
   V p=v.p.xyz;
   if(p.x<-.84f&&p.z< -4.016f){
      float amt=1.f-sm(-4.642f,-4.106f,p.z);
      float shift=mix(1.586f,2.256f,sm(-6.57f,-4.777f,p.z));
      v.p.z-=amt*shift;
   }else if(p.z< -5.691f){
      v.p.z-=1.586f*(1.f-sm(-5.912f,-5.691f,p.z));
   }
 }
 return rear;
}
inline void build(Cast& cast){
 cast.make("pc88_leads",leads());cast.make("pc88_feeds",feed());
 Geo body,keys,wire;front(body);keyset(keys);cord(wire);
 cast.make("pc88_rx",std::move(body));cast.make("pc88_keys",std::move(keys));cast.make("pc88_cord",std::move(wire));
}
inline void desk(Cast& cast,T bench,float power){
 // 只替换主工作台。旧电视和背景机分开摆放，留在原来的格子里。
 T original=bench*room::terminalRig(),now=bench*tube();
 auto remove=[&](const string& n,V local){
   auto& a=cast.all.at(cast.names.at(n)).inst;
   std::erase_if(a,[&](const Item& i){return len(i.p.xyz-original.pt(local))<.0001f;});
 };
 for(auto n:{"crt13_monitor","crt13_drive","crt13_keyboard"})remove(n,O);
 remove("crt13_enter",terminal::shop::returnKey(0).p);
 remove("crt13_power",V{1.786f,-2.119f,.169f});
 remove("crt13_read",V{.248f,-3.292f,.088f});
 for(auto n:{"rm13_cord","rm13_small"}){
     auto& list=cast.all.at(cast.names.at(n)).inst;
     std::erase_if(list,[&](const Item& i){return len(i.p.xyz-bench.p)<.0001f;});
 }
 cast.show("pc88_leads",bench,W,power);cast.show("pc88_feeds",bench,W,power);
 cast.show("pc88_rx",bench);cast.show("pc88_keys",bench);cast.show("pc88_cord",bench);
 cast.show("crt13_monitor",now);
 cast.show("crt13_power",now*P(1.786f,-2.119f,.169f),W*(.04f+.96f*power),power);
}
}
