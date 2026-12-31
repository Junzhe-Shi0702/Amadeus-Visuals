// 摄录机右肩的翻折液晶屏。绕下铰链向拍摄对象展开，避开左侧热靴话筒和右侧转录线。
// 取景器、铭签、回放计时共用屏面坐标。此文件包含在 recorder 命名空间内。
namespace finder {
constexpr float width=1.168f,height=width*9.f/16;
inline T hinge(){return P(.948f,.654f,.532f);}
inline T front(){return hinge()*RX(.051f)*P(0,.532f,.112f);}
inline T tape(){return P(.008f,-.408f,.015f)*RZ(-.012f);}
inline void build(Cast& c){
 Geo g;
 T base=hinge();
 // 两翼叉耳抓住横轴，中心的阻尼套随屏框一起翻转。
 g.box(base*P(0,-.154f,-.021f),{.168f,.072f,.284f},charcoal,.018f);
 g.box(base*P(0,-.113f,-.021f),{.145f,.024f,.252f},alu,.006f);
 g.disc(base*RY(piF*.5f),.036f,.358f,nickel,28,.004f);
 for(float d:{-1.f,1.f}){
   T fork=base*P(d*.129f,0,0);
   g.box(fork*P(-d*.043f,-.086f,0)*RZ(.546f*d),{.061f,.193f,.097f},cast,.011f);
   g.disc(fork*RY(piF*.5f),.073f,.069f,black,28,.007f);
   g.disc(fork*RY(d*piF*.5f)*P(0,0,.037f),.057f,.016f,alu,28,.002f);
   screw(g,fork*RY(d*piF*.5f)*P(0,0,.048f),.032f);
 }
 g.disc(base*RY(.5f*piF),.076f,.186f,charcoal,32,.009f);
 for(int i=-4;i<=4;i++)g.ring(base*P(.017f*i,0,0)*RY(.5f*piF),.075f,.079f,.006f,nickel,22);
 T f=front();
 g.box(f*P(0,-.461f,-.105f),{.149f,.116f,.094f},cast,.014f);
 g.box(f*P(0,-.019f,-.096f),{1.328f,.931f,.162f},charcoal,.044f);
 g.box(f*P(0,-.019f,-.045f),{1.323f,.926f,.059f},nickel,.017f);
 g.box(f*P(0,-.019f,-.021f),{1.314f,.917f,.045f},black,.012f);
 g.box(f*P(0,.041f,.001f),{1.181f,.754f,.005f},leather.shade(.21f));
 for(float d:{-1.f,1.f}){
   g.box(f*P(.595f*d,.042f,.005f)*RY(-d*.293f),{.016f,.755f,.014f},cast,.002f);
   for(float y:{-.412f,.389f})screw(g,f*P(d*.628f,y,.003f),.016f);
   for(int j=0;j<8;j++)
     g.box(f*P(.664f*d,.293f-.046f*j,-.108f),{.006f,.017f,.066f},black,.002f);
 }
 // 纸签贴在屏框上，纸背下沿和右端露出残胶，不能压进有效像素。
 g.box(f*tape()*P(-.008f,-.005f,-.009f),{1.179f,.121f,.01f},brasswork,.002f);
 g.box(f*tape(),{1.144f,.105f,.009f},paper.light(.36f),.002f);
 model::rub(g,f*P(-.229f,.431f,.002f),.561f,.008f,.046f,16,375);
 c.make("v34_finder",std::move(g));
 Geo play,dot,bar;
 play.extrude({{-.023f,-.03f},{.026f,0},{-.023f,.03f}},{},.002f,lit(W,1.21f));
 dot.disc({},.023f,.002f,lit(W,1.36f),25);
 bar.block(O,{1,1,1},lit(W,.94f));
 c.make("v34_play",std::move(play));c.make("v34_rec",std::move(dot));c.make("v34_seek",std::move(bar));
}
inline void show(Cast& c,float t){
 T root=camera(),f=root*front();
 c.show("v34_finder",root);
 // 原画中冈部左方还有一台拍摄中的摄像机。只取冈部的头肩，保持原片比例。
 cel::ink(c,f*P(0,0,.005f),width,height,"SG0_EV082A",.178f,.055f,.498f,.375f,1.09f);
 legend(c,f*tape()*P(0,0,.0055f),U"岡部倫太郎 → 2010年の俺へ",1.091f,.083f,letter::Paper);
 bool play=t>=replay;
 float elapsed=std::clamp(t-(play?replay:record),0.f,replay-record);
 int frames=int(elapsed*30.f);
 char32_t code[]=U"00:00:00";
 code[4]+=frames/30;code[6]+=frames%30/10;code[7]+=frames%10;
 const V green=rgb(0x80e8b5);
 const float y=.374f;
 if(play)c.show("v34_play",f*P(-.533f,y,.007f),green);
 else if(t>=record)c.show("v34_rec",f*P(-.533f,y,.007f),redlight);
 legend(c,f*P(-.404f,y,.007f),play?U"PLAY":t>=record?U"REC":U"STBY",.187f,.071f,play?letter::Tube:letter::Amber);
 legend(c,f*P(-.018f,y,.007f),U"2025.07.28",.451f,.069f,letter::Frost,.848f);
 legend(c,f*P(.407f,y,.007f),code,.337f,.061f,letter::Frost,.92f);
 if(play){
   float k=elapsed/(replay-record);
   c.show("v34_seek",f*P(0,-.318f,.008f)*S(width,.019f,.002f),rgb(0x162326));
   if(k>0)c.show("v34_seek",f*P(.5f*width*(k-1),-.318f,.01f)*S(width*k,.009f,.002f),green);
   c.show("v34_seek",f*P((width-.012f)*(k-.5f),-.315f,.012f)*S(.012f,.026f,.002f),W);
 }
}
}
