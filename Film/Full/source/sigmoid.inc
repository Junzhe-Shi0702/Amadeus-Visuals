// D-RINE 的示波器通道。横坐标是加权输入 z。末级继电器、指针和两组数字共读同一个值。
namespace activation {
constexpr float crossing=3842.f/60.f;
inline float input(float t){
  float k=sm(crossing-.817f,crossing+.817f,t)*2.f-1.f;
  return k*(1.556f+2.444f*k*k);
}
inline float sigmoid(float z){return 1.f/(1.f+expf(-z));}
inline float output(float t){return sigmoid(input(t));}
constexpr float left=-2.236f,right=-.138f,low=-.598f,high=.231f;
static V graph(float z){
  return {mix(left,right,.5f+.1f*z),mix(low,high,sigmoid(z)),.170f};
}
static void make(Cast& c){
  Geo panel,cursor,ring;
  panel.plane({-.5f,-.5f,0},{.5f,-.5f,0},{.5f,.5f,0},{-.5f,.5f,0},Z,lit(W,.931f));
  cursor.disc({},1,.001f,lit(W,1.06f),48);
  ring.ring({},.814f,1,.001f,lit(W,1.03f),48);
  c.make("d24_scope",std::move(panel));
  c.make("d24_probe",std::move(cursor));
  c.make("d24_responsering",std::move(ring));
}
inline std::u32string value(float y,bool signedValue){
   int k=int(roundf(100.f*fabsf(y)));
   std::u32string n;
   if(signedValue)n+=y<-.00499f?U'-':U'+';
   n+=U'0'+(k/100)%10;n+=U'.';n+=U'0'+(k/10)%10;n+=U'0'+k%10;
   return n;
}
inline void plot(Cast& c,float t){
  float z=input(t),y=sigmoid(z);
  float wake=sm(62.78f,63.313f,t),bright=.195f+.805f*wake;
  // 数码表锁存整帧，避免一次快门扫出两组数值。光点与指针仍连续运动。
  float displayIn=input(roundf(t*60.f)/60.f),displayOut=sigmoid(displayIn);
  const V phosphor=rgb(0x6df1ed),dormant=rgb(0x3c7c87),warm=rgb(0xffb44c);
  auto segment=[&](V a,V b,float thick,V color,float intensity){
     V d=b-a;float l=len(d);
     if(l<=.00001f)return;
     c.show("d24_scope",P((a+b)*.5f)*RZ(atan2f(d.y,d.x))*S(l+.0008f,thick,1),color*(intensity*bright),.913f);
  };
  auto line=[&](float x,float y,float x1,float y1,float depth,float r,V col,float gain){
    segment(V{x,y,depth},V{x1,y1,depth},r,col,gain);
  };
  auto text=[&](float x,float y,float width,float height,const std::u32string& name,int ink,float power){
    letter::put(c,P(x,y,.178f)*S(width),name,ink,height/width,1,bright*power);
  };
  // 台面扫描线透过网格。屏右只留一个输入和一个输出读数。
  const char32_t* channel=U"SIGMOID";
  for(int j=0;j<7;j++)text(-.262f+j*.118f,.643f,.219f,.135f,std::u32string(1,channel[j]),letter::Tube,.839f);
  for(int a=0;a<=10;a++){
    float x=mix(left,right,a/10.f);
    line(x,low,x,high,.162f,a==5?.0065f:.0036f,dormant,a==5?.814f:.385f);
    line(x,low-.032f,x,low+.007f,.164f,.007f,phosphor,.32f);
  }
  for(int a=0;a<=4;a++){
    float w=mix(low,high,a/4.f);
    line(left,w,right,w,.163f,a==2?.006f:.0036f,dormant,a==2?.805f:.435f);
    line(left-.035f,w,left,w,.164f,.006f,phosphor,.36f);
  }
  // 同年代数字示波器的 XY 显示。中心线每格五分，坐标读数保留输入与输出。
  for(int k=1;k<50;k++)if(k%5){
     float x=mix(left,right,k/50.f),y=(low+high)*.5f;
     line(x,y-.011f,x,y+.011f,.164f,.0038f,phosphor,.421f);
  }
  for(int k=1;k<20;k++)if(k%5){
     float x=(left+right)*.5f,y=mix(low,high,k/20.f);
     line(x-.011f,y,x+.011f,y,.164f,.0038f,phosphor,.421f);
  }
  text(left+.01f,-.717f,.267f,.094f,U"-5",letter::Tube,.68f);
  text((left+right)*.5f,-.717f,.171f,.094f,U"0",letter::Tube,.68f);
  text(right-.018f,-.717f,.264f,.094f,U"+5",letter::Tube,.68f);
  text(-2.184f,.31f,.194f,.089f,U"1",letter::Tube,.61f);
  text(-2.278f,low+.012f,.115f,.089f,U"0",letter::Tube,.61f);
  line(-.017f,-.729f,-.017f,.305f,.165f,.007f,dormant,.741f);
  V p=graph(z);
  const float contact=expf(-z*z*2.f);
  for(int k=0;k<128;k++){
     float a=-5.f+k*(10.f/128),b=a+10.f/128;
     V u=graph(a),v=graph(b);
     float front=sm(a-.089f,b+.089f,z);
     float pulse=expf(-.57f*sq(a-z));
     segment(u,v,.0197f+.0052f*pulse,mix(dormant,phosphor,.306f+.694f*front),.834f+.902f*front+.418f*pulse);
  }
  // 读数十字准线与量程刻度共面，落点由真实响应求得。
  line(p.x,low-.036f,p.x,p.y,.166f,.009f,warm,1.087f);
  line(p.x,p.y,right+.062f,p.y,.167f,.0066f,warm,.916f);
  c.show("d24_probe",P(p+Z*.004f)*S(.036f,.036f,1),warm*bright*2.842f,1);
  float radius=.059f+.022f*contact;
  c.show("d24_responsering",P(p+Z*.005f)*S(radius,radius,1),warm*bright*(1.326f+contact),1);
  text(.286f,.233f,.415f,.122f,U"IN",letter::Tube,.858f);
  text(.830f,.233f,.457f,.082f,U"CH1 X",letter::Tube,.737f);
  text(.541f,.019f,.983f,.234f,value(displayIn,true),letter::Frost,.931f);
  text(.326f,-.318f,.519f,.121f,U"OUT",letter::Amber,.974f);
  text(.830f,-.318f,.457f,.082f,U"CH2 Y",letter::Amber,.873f);
  text(.525f,-.581f,1.10f,.313f,value(displayOut,false),letter::Amber,1.119f+.326f*contact);
  for(int j=0;j<10;j++){
    float fill=sm(j/10.f-.012f,(j+1)/10.f,y);
    float x=.644f+.038f*j;
    line(x,-.402f,x,-.386f,.166f,.029f,mix(dormant,warm,fill),.245f+1.37f*fill);
  }
}
}
