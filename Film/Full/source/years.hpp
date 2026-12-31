#pragma once
#include "../../source/look.hpp"

// 38　年轮是十二面的实体字模，月轮与它共轴而转速相差十二倍。
// 机头沿着街区上方的导轨逆行，止动后分出一根线，送入原有的世界线。
namespace yearrun {
constexpr float first=177.975f,stop=182.040f,release=182.210f,last=183.055f;
constexpr float strikes[]={177.965f,178.480f,178.990f,179.325f,179.830f,180.170f,
                         180.515f,180.855f,181.190f,181.525f,181.700f,182.040f};
constexpr float load[]={.7454f,.8821f,.5591f,.7889f,.7825f,.8820f,.5668f,.6168f,.6253f,.7123f,.7502f,.7507f};
constexpr float step=piF/6.f, radius=2.324f;
constexpr V axis={0,1.302f,-radius};
const Paint graphite{rgb(0x142434),.46f,.29f,0,Shell},tar{rgb(0x121720),.414f,.138f,0,Plain},
 ink{rgb(0x183749),.272f,.548f,0,Alloy},steelBlue{rgb(0x537585),.288f,.73f,0,Alloy},
 bronze{rgb(0x97532e),.275f,.78f,0,Alloy},metal{rgb(0xa9b3b1),.234f,.78f,0,Alloy},
 brass{rgb(0xdd9854),.213f,.82f,0,Alloy},horn{rgb(0xf3ead2),.298f,.165f,.234f,Porcelain},
 tan{rgb(0xc1a87d),.372f,.368f,.035f,Shell},scarlet{rgb(0xcf361f),.321f,.36f,.048f,Shell};
const V fire=rgb(0xff4d19),hot=rgb(0xffc370),cold=rgb(0x73d6e9);
inline float move(float t,float a,float b){return inout(ramp(a,b,t));}
inline float jolt(float t,float decay=22.f){
 float value=0;
 for(int i=0;i<12;i++)if(t>=strikes[i])value+=load[i]*expf(-(t-strikes[i])*decay);
 return value;
}
inline float ratchet(float t){
 float value=0;
 for(int i=1;i<12;i++){
   float duration=std::min(.269f,(strikes[i]-strikes[i-1])*.711f);
   float h=t-strikes[i];
   // 先蓄力，快速越过空档，落齿后极短的回弹不越过下一格。
   value+=move(h,-duration,0);
   if(h>0&&h<.127f)value+=.072f*load[i]*sinf(63.f*h)*expf(-h*27.f)*(1-sm(.096f,.127f,h));
 }
 return value;
}
inline float continuous(float t){
 float travel=0;
 for(int i=1;i<12;i++)travel+=sm(strikes[i-1],strikes[i],t);
 return travel;
}
inline float advance(float t){
 // 短暂抽空时，飞轮仍带着滑车滑行。所有机构在最后一次落齿同时停住。
 return 11.f-(.555f*continuous(t)+.345f*ratchet(t)+1.10f*sm(first,stop,t));
}
inline V anchor(){return causality::activePath(0)+V{0,1.f,8.f};}
inline T carriage(float t){return P(anchor()+Z*(4.86f*advance(t)));}
inline float lift(float t){return 2.29f*move(t,182.113f,182.586f);}
inline T drum(float t){return carriage(t)*P(axis+Y*lift(t))*RX(step*ratchet(t));}
inline T month(float t){return carriage(t)*P(axis+Y*lift(t))*RX(tau*continuous(t));}
inline void relay(Cast& c,Stage& s,Music m,float phase=0.f){
 s=art::vault();causality::paths(c,{},phase,m.kick);
 V eye=causality::pathEye(phase),aim=causality::pathAim(phase);
 V spot=causality::activePath(causality::flight(phase)+.061f);
 s.cam(eye,aim,65.f,17.6f,.003f);
 s.point(1,spot+V{.33f,.22f,.41f},waveform::heat*5.31f,1.91f);
 s.aimShadow=aim;s.depth=.027f;s.span=12.29f;
}
namespace make {
inline void screw(Geo& g,T t,float r){
 g.disc(t,r,.025f,metal,18,.006f);
 g.disc(t*P(0,0,.014f),r*.43f,.005f,tar,6);
}
// 字模的轮廓来自铸字中心线，正面是哑光瓷釉。侧壁、圆角与脊边分材质。
inline void relief(Geo& g,T t,int digit,Paint enamel){
 vector<V> path;
 auto p=[](float x,float y){return V{x*.562f,y*.813f,0};};
 auto at=[&](float x,float y){path.push_back(p(x,y));};
 auto turn=[&](float x,float y,float a,float b,float c,float d){
   V o=path.back(),l=p(x,y),m=p(a,b),n=p(c,d);
   for(int i=1;i<=11;i++){float u=i/11.f,v=1-u;
     path.push_back(v*v*v*o+3.f*v*v*u*l+3.f*v*u*u*m+u*u*u*n);}
 };
 auto cast=[&](bool loop=false){
   int n=path.size();if(loop&&len(path.front()-path.back())<.001f){path.pop_back();n--;}
   uint32_t start=g.v.size();
   constexpr float width=.062f;
   for(int i=0;i<n;i++){
     V l=unit(path[i]-path[(i+n-1)%n]),r=unit(path[(i+1)%n]-path[i]);
     if(!loop&&i==0)l=r;
     if(!loop&&i==n-1)r=l;
     V normal=unit(cross(Z,l+r));float k=1.f/std::max(.57f,dot(normal,cross(Z,r)));
     for(int j=0;j<6;j++){
       float s=j<3?-1.f:1.f;int tier=j<3?j:5-j;
       float edge=tier==2?width-.012f:width;
       float z=tier==0?0:tier==1?.038f:.052f;
       V pos=path[i]+normal*(k*s*edge)+Z*z;
       V out=tier==2?Z:tier==1?unit(Z+normal*s):normal*s;
       g.vert(t.pt(pos),unit(t.v(out)),tier==0?bronze:tier==1?tan:enamel);
     }
   }
   for(int i=0;i<(loop?n:n-1);i++)for(int j=0;j<5;j++){
     int a=start+i*6+j,b=start+((i+1)%n)*6+j;
     g.quad(a,b,b+1,a+1);
   }
   if(!loop)for(int i:{0,n-1}){
     int b=start+6*i;g.quad(b,b+1,b+4,b+5);g.quad(b+1,b+2,b+3,b+4);
   }
   path.clear();
 };
 auto oval=[&](float x,float y,float w,float h){
   for(int i=0;i<32;i++){V a=polar(i*tau/32.f);at(x+w*a.x,y+h*a.y);}cast(true);
 };
 switch(digit){
 case 0:
   at(-.399f,-.191f);at(-.399f,.191f);turn(-.399f,.527f,.399f,.527f,.399f,.191f);
   at(.399f,-.191f);turn(.399f,-.527f,-.399f,-.527f,-.399f,-.191f);cast(true);break;
 case 1:at(-.301f,.287f);at(.035f,.433f);at(.035f,-.434f);cast();
   at(-.284f,-.43f);at(.354f,-.43f);cast();break;
 case 2:at(-.399f,.194f);turn(-.382f,.57f,.444f,.526f,.39f,.161f);
   turn(.378f,-.031f,-.104f,-.157f,-.33f,-.352f);at(-.386f,-.432f);at(.441f,-.432f);cast();break;
 case 3:at(-.385f,.25f);turn(-.317f,.55f,.355f,.473f,.36f,.217f);
   turn(.364f,.066f,.204f,.015f,-.036f,.015f);cast();
   at(-.036f,.015f);turn(.295f,.015f,.394f,-.105f,.394f,-.226f);
   turn(.394f,-.498f,-.323f,-.519f,-.407f,-.236f);cast();break;
 case 4:at(.207f,-.506f);at(.207f,.452f);at(-.444f,-.166f);at(.487f,-.166f);cast();break;
 case 5:at(.396f,.431f);at(-.318f,.431f);at(-.359f,.041f);
   turn(-.187f,.14f,.389f,.181f,.389f,-.188f);
   turn(.389f,-.503f,-.283f,-.534f,-.392f,-.247f);cast();break;
 case 9:case 6:if(digit==9)t=t*RZ(piF);
   at(.334f,.292f);turn(.143f,.552f,-.38f,.465f,-.38f,.074f);at(-.38f,-.176f);cast();
   oval(.007f,-.171f,.387f,.259f);break;
 case 7:at(-.438f,.428f);at(.40f,.428f);at(-.168f,-.491f);cast();break;
 case 8:oval(0,.229f,.343f,.201f);oval(0,-.207f,.395f,.223f);break;
 }
}
inline Geo years(){
 Geo g;
 T axle=RY(1.5707963f);
 g.disc(axle,2.172f,3.604f,graphite,72,.045f);
 for(int k=0;k<12;k++){
   T face=RX(-k*step)*P(0,0,radius);
   Paint m=k==11?scarlet.shade(.57f):k==0?ink:graphite;
   g.box(face*P(0,0,-.086f),{3.73f,1.194f,.159f},m,.035f);
   for(float s:{-1.f,1.f}){
     g.box(face*P(0,s*.542f,.001f),{3.415f,.012f,.005f},k==11?brass:steelBlue);
     for(float y:{-.393f,.393f})screw(g,face*P(1.688f*s,y,.004f),.051f);
   }
   int year=2036-k;
   for(int i=3;i>=0;i--){
     relief(g,face*P(.745f*(i-1.5f),0,-.005f),year%10,horn);year/=10;
   }
 }
 for(float side:{-1.f,1.f}){
   T t=axle*P(0,0,1.871f*side);
   g.ring(t,1.991f,2.387f,.108f,bronze,96,.024f);
   g.ring(t,2.218f,2.403f,.068f,brass,96,.007f);
   for(int j=0;j<72;j++){
     T q=t*RZ(j*tau/72.f)*P(2.407f,0,0);
     g.box(q,{.028f,j%6==0?.101f:.033f,.073f},j%6?tar:horn,.008f);
   }
 }
 return g;
}
inline Geo rotor(){
 Geo g;
 g.disc(RY(piF*.5f),2.207f,.782f,bronze,72,.023f);
 for(int i=0;i<12;i++){
   T q=RX(-step*i)*P(0,0,2.312f);
   g.box(q*P(0,0,-.071f),{.77f,1.184f,.138f},horn.shade(.67f),.028f);
   int d=12-i;
   for(int k:{0,1})relief(g,q*P((k?1:-1)*.169f,0,0)*S(.418f),k?d%10:d/10,tar);
   for(float side:{-1.f,1.f}){
     g.box(q*P(0,side*.367f,0),{.46f,.014f,.006f},scarlet);
     screw(g,q*P(.265f*side,.478f*side,.003f),.029f);
   }
 }
 for(float x:{-.416f,.416f})g.ring(P(x,0,0)*RY(piF*.5f),1.076f,2.414f,.073f,metal,90,.017f);
 return g;
}
inline Geo drive(int count){
 Geo g;float r=count*.063f;
 g.ring({},r-.371f,r-.116f,.213f,bronze,count*3,.016f);
 g.ring({},r-.216f,r-.100f,.138f,brass,count*3,.016f);
 g.ring({},r-.404f,r-.332f,.182f,steelBlue,count*3,.013f);
 g.ring({},.104f,.349f,.329f,bronze,54,.017f);
 g.ring({},.113f,.253f,.361f,brass,42,.011f);
 for(int i=0;i<count;i++){
   T q=RZ(tau*i/count);
   // 一圈齿条的顶宽收窄，齿根略微倒角。
   g.extrude({{r-.133f,-.118f},{r+.074f,-.074f},{r+.101f,-.049f},
              {r+.101f,.049f},{r+.074f,.074f},{r-.133f,.118f}},q,.165f,brass);
   g.box(q*P(r+.104f,0,0),{.007f,.092f,.141f},metal);
   if(i%(count/6)==0){
     g.box(q*P(.5f*(r-.131f),0,0)*RZ(.091f),{r-.488f,.131f,.159f},bronze,.031f);
     for(float s:{-1.f,1.f}){
       g.box(q*P(.5f*(r-.14f),0,.079f*s)*RZ(.091f),{r-.534f,.042f,.009f},brass);
       screw(g,q*P(r-.26f,0,s*.112f)*RY(s<0?piF:0),.045f);
     }
   }
 }
 g.disc({},.107f,.57f,metal,27,.014f);
 return g;
}
inline Geo casing(){
 Geo g;
 g.disc(RY(1.5707963f),.177f,6.973f,steelBlue,44,.02f);
 for(float s:{-1.f,1.f}){
   // 前缘有两道开口，能看见瓷字沿着圆周离开观察面。
   float a=s>0?.286f:-1.409f,b=s>0?1.369f:-.299f;
   auto shield=[=](float x,float r,float theta){return RX(-theta).pt({x,0,r});};
   g.patch([&](float u,float v){return shield(mix(-1.935f,2.949f,u),2.478f,mix(a,b,v));},6,23,graphite);
   for(float theta:{a,b}){
     g.rod(shield(-1.954f,2.477f,theta),shield(2.964f,2.477f,theta),.041f,metal,14);
     g.rod(shield(-1.854f,2.513f,theta),shield(2.891f,2.513f,theta),.006f,brass,10);
   }
   for(int row=0;row<10;row++){
     float theta=mix(a,b,(row+1)/11.f);
     for(int x=0;x<8;x++){
       T q=RX(-theta)*P(-1.593f+.593f*x,0,2.49f);
       g.box(q,{.454f,.074f,.029f},tar,.01f);
       g.box(q*P(0,.036f,.016f),{.457f,.011f,.016f},steelBlue);
     }
   }
   for(float x:{-1.914f,1.93f,2.956f})for(float theta:{a,b}){
     T p=RX(-theta)*P(x,0,2.518f);
     g.box(p,{.15f,.175f,.047f},bronze,.011f);screw(g,p*P(0,0,.036f),.048f);
   }
 }
 for(float x:{-2.596f,3.156f}){
   T q=P(x,0,0)*RY(1.5707963f);
   g.ring(q,.216f,.622f,.313f,ink,60,.038f);
   g.ring(q,.285f,.379f,.335f,metal,48,.014f);
   for(int i=0;i<8;i++)screw(g,q*RZ(i*tau/8)*P(.488f,0,-.167f)*RY(piF),.056f);
   g.box(P(x,-1.321f,-.086f),{.284f,2.738f,.613f},ink,.052f);
   g.box(P(x,-1.721f,.237f),{.156f,2.073f,.054f},brass,.022f);
 }
 for(int j=0;j<7;j++){
   T p=P(3.142f,.746f-j*.247f,1.429f);
   g.box(p,{.62f,.139f,.435f},steelBlue,.029f);
   g.box(p*P(0,.021f,.221f),{.433f,.046f,.012f},j==3?scarlet:tar);
 }
 // 弹簧棘爪的支座。
 g.box(P(-2.217f,.072f,2.086f),{.321f,.582f,.615f},ink,.041f);
 g.box(P(-2.201f,.026f,2.413f),{.213f,.421f,.051f},bronze,.006f);
 screw(g,P(-2.191f,.119f,2.446f),.066f);
 screw(g,P(-2.191f,-.075f,2.446f),.066f);
 return g;
}
inline Geo hammer(){
 Geo g;
 g.disc(RY(1.5707963f),.109f,.631f,brass,36,.022f);
 g.disc(RY(1.5707963f),.069f,.686f,metal,26,.013f);
 g.box(P(0,.441f,.006f),{.161f,.884f,.176f},scarlet,.034f);
 g.box(P(0,.769f,-.118f)*RX(-.287f),{.187f,.194f,.316f},brass,.024f);
 g.box(P(0,.779f,-.273f)*RX(-.287f),{.13f,.118f,.084f},metal,.009f);
 for(int k=0;k<7;k++)g.box(P(0,.207f+k*.06f,.099f),{.123f,.018f,.026f},bronze,.005f);
 return g;
}
inline Geo engine(){
 Geo g;
 for(float x:{-2.749f,3.214f}){
   g.box(P(x,-1.638f,-2.32f),{.663f,1.386f,3.872f},ink,.083f);
   g.box(P(x,-1.132f,-2.32f),{.724f,.116f,4.131f},metal,.022f);
   for(float s:{-1.f,1.f}){
     g.rod({x+s*.211f,-2.115f,-2.48f},{x+s*.211f,3.194f,-2.48f},.086f,brass,14);
     for(int i=0;i<5;i++)g.box(P(x,-1.475f,-.644f-i*.741f)*RY(piF*.5f),{.277f,.594f,.737f},bronze,.037f);
   }
   for(int k=0;k<6;k++){
     T a=P(x+.013f*k,-1.731f,.031f);
     g.curve([=](float u){
       return a.pt({.537f*sinf(u*piF),.201f*k+.712f*sinf(u*piF*2),-4.4f*u});
     },.017f,k%3?bronze:tar,54,6);
   }
 }
 // 机头出线口的两层瓷套。
 T out=P(1.822f,.389f,.338f)*RY(-piF*.5f);
 g.ring(out,.093f,.202f,.569f,bronze,32,.012f);
 for(int j=0;j<4;j++)g.ring(out*P(0,0,.116f*j-.11f),.083f,.172f+.055f*(j%2),.074f,horn,32,.011f);
 g.ring(out*P(0,0,.325f),.057f,.143f,.159f,metal,32,.013f);
 g.box(P(1.938f,.389f,-.073f),{.227f,.278f,.669f},bronze,.025f);
 return g;
}
inline Geo crossing(){
 Geo g;
 for(float side:{-1.f,1.f}){
   float x=side<0?-2.749f:3.214f;
   g.box(P(x,-2.571f,0),{.491f,.502f,4.86f},graphite,.036f);
   for(float h:{-.199f,.199f})g.box(P(x,-2.571f+h,0),{.69f,.097f,4.86f},bronze,.013f);
   g.rod({x,-2.223f,-2.43f},{x,-2.223f,2.43f},.096f,metal,14);
   for(int n=0;n<24;n++)g.box(P(x+side*.331f,-2.328f,(n-11.5f)*.2025f),{.162f,.112f,.104f},metal,.008f);
   T beam=P(5.741f*side,.037f,0);
   g.box(beam,{.374f,10.701f,.427f},ink,.018f);
   g.box(beam*P(.201f*side,0,0),{.093f,10.717f,.68f},bronze,.01f);
   g.box(beam*P(-.183f*side,0,.251f),{.031f,5.32f,.031f},lit(cold,.528f));
   for(int i=0;i<5;i++){
     T ins=beam*P(-side*.284f,2.831f-i*.311f,0)*RY(piF*.5f);
     g.disc(ins,.066f,.51f,metal,12);
     for(int k=0;k<3;k++)g.disc(ins*P(0,0,side*(.009f-.111f*k)),.091f,.044f,horn,16,.006f);
   }
   g.line({x,-2.812f,0},{5.71f*side,-3.916f,0},.205f,.384f,ink);
   g.line({5.63f*side,3.642f,0},{3.68f*side,5.215f,0},.119f,.193f,bronze);
   for(int n=0;n<9;n++)g.rod({side*(5.28f+.061f*n),1.24f+.216f*n,-2.43f},
       {side*(5.28f+.061f*n),1.24f+.216f*n,2.43f},.017f,n%4?bronze:lit(fire,.44f),6);
 }
 g.block({0,-3.152f,0},{11.535f,.325f,.334f},steelBlue,.036f);
 g.block({0,5.365f,0},{11.83f,.227f,.473f},graphite,.033f);
 for(int k=0;k<7;k++)g.block({k*1.358f-4.074f,5.237f,0},{1.213f,.053f,.291f},lit(hot,1.281f));
 return g;
}
inline Geo city(int variant){
 Geo g;
 for(int side:{-1,1})for(int i=0;i<7;i++){
   int id=3763+variant*117+(side+1)*13+i;
   float x=side*(i<4?7.21f+1.317f*i:1.16f*(i-4)+.615f);
   float z=1.112f*(rnd(134+id)-.5f);
   float floor=i<4?-8.1f:-9.6f,top=i<4?1.352f+3.782f*rnd(312+id):-3.626f-2.683f*rnd(id);
   float w=i<4?1.302f:1.034f;
   T p=P(x,top,z);
   g.box(p*P(0,(floor-top)*.5f,0),{w,top-floor,3.361f},i%2?graphite:ink,.024f);
   g.box(p*P(0,.044f,0),{w*1.026f,.091f,3.493f},steelBlue,.022f);
   g.box(p*P(.066f,.24f,.651f),{.48f,.39f,.81f},graphite,.029f);
   g.rod(p.pt({-.249f,0,-.41f}),p.pt({-.249f,.99f,-.41f}),.016f,steelBlue,6);
   for(int h=0;h<11;h++){
     T q=p*P(-side*(w*.5f+.006f),-.241f-h*.429f,0)*RY(-side*piF*.5f);
     g.box(q*P(0,-.179f,0),{3.381f,.028f,.078f},ink,.004f);
     for(int r=0;r<8;r++){
       float x=(r-3.5f)*.401f;
       float light=rnd(id*932+r*17+h);
       Paint c=light>.76f?lit(light>.938f?hot:cold,.32f+.48f*rnd(h+id)):tar;
       g.plane(q.pt({x-.155f,-.109f,0}),q.pt({x+.155f,-.109f,0}),
               q.pt({x+.155f,.109f,0}),q.pt({x-.155f,.109f,0}),q.z,c);
     }
   }
 }
 return g;
}
inline Geo discarded(){
 Geo g;
 for(int i=0;i<34;i++){
   float s=i%2?1.f:-1.f;
   auto path=[=](float u){
     float h=.341f+.434f*rnd(93+i);
     return V{s*(1.596f+.021f*i+u*(2.331f+.779f*rnd(756+i))+.218f*sinf(u*5+i)),
              -1.294f-h-1.896f*u+.371f*sinf(piF*u*1.55f+i),-2.43f+4.86f*u};
   };
   g.curve(path,.009f+.009f*rnd(678+i),i%4?steelBlue:lit(cold,.77f),24,4,.318f);
   if(i%3==0){
     float u=.21f+.49f*rnd(1024+i);
     g.box(P(path(u))*face(path(u+.003f)-path(u))*RZ(i*.539f),{.081f,.029f,.176f},bronze,.004f);
   }
 }
 return g;
}
} // namespace make
inline V cubic(V a,V b,V c,V d,float t){
 float h=1-t;return a*(h*h*h)+b*(3*h*h*t)+c*(3*h*t*t)+d*(t*t*t);
}
// 前半是物理出线口，后半直接读取下一段的曲线；接缝切向连续。
inline V path(float x){
 if(x>=0)return causality::activePath(x);
 V q=anchor();
 if(x<-.092f)return q+cubic(V{1.432f,.389f,.338f},V{.55f,.389f,.338f},
   V{-.144f,-.688f,.246f},V{-.144f,-1.28f,-1.17f},ramp(-.148f,-.092f,x));
 V end=causality::activePath(0);
 V tangent=(causality::activePath(.0001f)-causality::activePath(-.0001f))/.0002f;
 return cubic(q+V{-.144f,-1.28f,-1.17f},q+V{-.144f,-1.96f,-2.797f},
              end-tangent*.03066667f,end,ramp(-.092f,0,x));
}
inline void build(Cast& c){
 c.make("yr38_die",make::years());c.make("yr38_month",make::rotor());
 c.make("yr38_shell",make::casing());c.make("yr38_pawl",make::hammer());
 c.make("yr38_drive",make::drive(36));c.make("yr38_pinion",make::drive(18));
 c.make("yr38_truck",make::engine());c.make("yr38_way",make::crossing());
 for(int i=0;i<3;i++)c.make("yr38_block"+std::to_string(i),make::city(i));
 c.make("yr38_archive",make::discarded());
 Geo tube;
 tube.curve([](float u){return path(mix(-.148f,0.f,u));},.021f,lit(fire,2.68f),136,10,.84f);
 tube.curve([](float u){return path(mix(-.148f,0.f,u))+Y*.015f;},.0068f,lit(hot,2.71f),136,6,.28f);
 c.make("yr38_out",std::move(tube));

}
struct Shot{float t;V eye,aim;float focal,bank;};
inline Shot camera(float t){
 // 把年号放在可读范围内做一次斜扫，数字停住以后才俯身钻入实物接线口。
 constexpr Shot shots[]={
   {177.975f,{-.913f,.287f,4.576f},{.12f,1.297f,-.123f},38.31f,2.04f},
   {178.467f,{-1.20f,.95f,4.384f},{-.135f,1.29f,-.10f},38.02f,.22f},
   {179.275f,{-2.138f,2.134f,4.84f},{-.462f,1.064f,-.36f},41.075f,-4.66f},
   {180.081f,{-1.092f,1.691f,3.987f},{-.346f,1.205f,-.08f},39.751f,-1.936f},
   {180.917f,{.88f,1.163f,4.219f},{.342f,1.214f,-.109f},39.04f,2.517f},
   {181.443f,{.823f,.698f,4.602f},{.271f,1.107f,-.15f},37.813f,1.448f},
   {181.921f,{.064f,1.057f,4.28f},{.034f,1.23f,-.051f},35.51f,-1.75f},
   {182.117f,{-.069f,1.34f,3.613f},{.02f,1.239f,-.062f},34.74f,-.31f},
   {182.302f,{.342f,.437f,3.12f},{.214f,.07f,-.372f},46.44f,7.79f},
   {182.48f,{.661f,-.921f,1.126f},{-.169f,-1.442f,-1.718f},62.17f,13.2f},
   {182.73f,{-.611f,-1.799f,-4.421f},{-.147f,-1.102f,-7.81f},67.14f,23.3f},
   {183.055f,{0,-1,-10},{0,-1,-14},65.f,17.6f}};
 const int n=int(std::size(shots));
 int i=0;while(i<n-2&&t>shots[i+1].t)i++;
 auto at=[](Shot s){if(s.t>=last-.001f){
     s.eye=causality::pathEye(0)-anchor();s.aim=causality::pathAim(0)-anchor();
   }return s;};
 auto a=at(shots[std::max(i-1,0)]),b=at(shots[i]),d=at(shots[i+1]),e=at(shots[std::min(i+2,n-1)]);
 float u=ramp(b.t,d.t,t),h=d.t-b.t;
 auto blend=[&](auto A,auto B,auto D,auto E){
   auto l=(D-A)*(h/(d.t-a.t)),r=(E-B)*(h/(e.t-b.t));
   if(i==n-2){
     if constexpr(std::is_same_v<decltype(A),float>)r=0.f;
     else{
       bool lens=len(D-(causality::pathEye(0)-anchor()))<.01f;
       float du=.0001f;
       V velocity=lens?causality::pathEye(du)-causality::pathEye(0):causality::pathAim(du)-causality::pathAim(0);
       r=velocity*(h/(du*(189.795f-last)));
     }
   }
   return B+(D-B)*(u*u*(3-2*u))+l*(u*sq(1-u))+r*(sq(u)*(u-1));
 };
 // 出线口后机头沿橙线下侧绕行，回到尾段之前已恢复原轨迹与切向。
 const float dip=.465f*move(t,182.433f,182.617f)*(1.f-move(t,182.617f,182.862f));
 return {t,blend(a.eye,b.eye,d.eye,e.eye)-Y*dip,blend(a.aim,b.aim,d.aim,e.aim),
         blend(a.focal,b.focal,d.focal,e.focal),blend(a.bank,b.bank,d.bank,e.bank)};
}
inline void play(Cast& c,Stage& s,float t,Music m){
 if(t>=last){relay(c,s,m);return;}
 float q=ratchet(t),beat=jolt(t),go=move(t,182.261f,182.861f);
 T car=carriage(t),mount=car*P(axis+Y*lift(t));
 for(int i=-1;i<14;i++){
   T p=P(anchor()+Z*(4.86f*i));
   c.show("yr38_way",p);
   c.show("yr38_block"+std::to_string((i+1)%3),p,W,.72f+.25f*m.lead);
   c.show("yr38_archive",p,W,.731f+1.46f*beat);
 }
 c.show("yr38_truck",car);c.show("yr38_die",drum(t));c.show("yr38_month",month(t)*P(2.438f,0,0));
 c.show("yr38_shell",mount);
 c.show("yr38_drive",mount*P(-2.151f,0,0)*RY(piF*.5f)*RZ(step*q));
 // 36 对 18 齿。两轴连线处，大轮的齿尖正对小轮的齿隙。
 const float meshPhase=3.f*atan2f(-2.691f,-2.09f)+piF-piF/18;
 c.show("yr38_pinion",mount*P(-2.151f,-2.691f,2.09f)*RY(piF*.5f)*RZ(-2.f*step*q+meshPhase));
 float stroke=sq(sinf(piF*q));
 c.show("yr38_pawl",mount*P(-2.287f,-.489f,2.67f)*RX(.142f+.502f*stroke-.126f*beat));
 if(t>182.136f){
   c.show("yr38_out",{},W,sm(182.063f,182.36f,t));
   c.show("cs23_ribbons");c.show("cs23_tabs");c.show("cs23_current",{},W,.89f+.53f*m.kick);
   float a=ramp(release-.074f,last,t);
   float u=mix(-.148f,.089f,sm(a)*.41f+.59f*a);
   // 进入世界线后按下一镜的前进速度收尾。
   float tail=sm(.80f,1.f,a);
   u=mix(u,.089f+.82f*(t-last)/(189.795f-last),tail);
   for(int j=0;j<12;j++){
     float x=u-j*.00097f;
     V spot=path(x),dir=path(x+.0002f)-path(x-.0002f);
     float r=(.071f+.025f*m.kick)*sq(1-.073f*j);
     c.show("cs23_point",P(spot)*face(dir)*S(r,r,.112f),
            mix(causality::ivory.c,causality::vermilion.c,sm(0,3,j)),1.63f+m.kick);
   }
 }
 s=art::vault();Stage next=s;
 s.sky=mix(rgb(0x111723),next.sky,go);s.horizon=mix(rgb(0x643a3b),next.horizon,go);
 s.key=mix(rgb(0xffdaa2),next.key,go);s.accent=mix(rgb(0xe9854c),next.accent,go);
 s.sun=unit(mix(unit(V{-.573f,.686f,.417f}),next.sun,go));
 s.keyPower=mix(2.69f,next.keyPower,go);
 s.point(0,mix(car.pt(V{-2.82f,2.753f,2.136f}),next.lamp[0],go),
          mix(cold*(2.91f+beat),next.radiance[0],go),mix(2.791f,next.lr[0],go));
 V active=causality::activePath(.089f);
 s.point(1,mix(car.pt(V{2.231f,1.14f,1.247f}),active+V{.33f,.22f,.41f},go),
          mix(fire*(2.761f+beat*3.452f),waveform::heat*5.31f,go),mix(2.511f,1.91f,go));
 s.point(2,car.pt(V{-.174f,-.122f,.728f}),hot*(1.64f+beat*2.141f)*(1.f-go),1.423f);
 auto cam=camera(t);
 float recoil=.0025f*beat*(1.f-go);
 s.cam(car.pt(cam.eye)+V{recoil,-recoil,0},car.pt(cam.aim),cam.focal,cam.bank,mix(.007f,.003f,go));
 s.depth=mix(.013f,.027f,go);s.span=mix(9.3f,12.29f,go);s.aimShadow=s.look;
 s.exposed=mix(.927f,1.f,go);s.bloom=mix(.108f+.031f*m.hat,next.bloom,go);
 s.echo=.033f*stroke*(1-go);
}
}
