
 // No.8 的顶板、排线、头箍和插头使用同一套局部坐标。两端的相切方向和下个镜头共用。
 static T leapRig(){return P(7.17f,-.317f,.92f);}
 static T leapHarness(){
   return P(11.49f,-2.126f,3.46f)*RY(-1.3963f)*S(.52f)*P(-flow::wireAt(0,0));
 }
 static V leapBend(V p,V a,V b,V q,float u){
   return mix(mix(mix(p,a,u),mix(a,b,u),u),mix(mix(a,b,u),mix(b,q,u),u),u);
 }
 static T leapBand(){return P(3.029f,-1.424f,1.231f)*RY(-.42f);}
 static T leapCup(int k){
   float side=k?1.f:-1.f;
   return leapBand()*P(.751f*side,0,0)*RY(side*piF*.5f)*S(.93f,1,1);
 }
 static V leapBridge(float u){
   return leapBand().pt(V{-.751f*cosf(u*piF),.327f+.799f*sinf(piF*u),-.32f*sinf(piF*u)});
 }
 static V leapFeed(float u){
   V a=travel::inverse(leapRig()).pt(V{2.691f,.061f,.044f});
   return leapBend(a,V{-3.64f,.42f,1.21f},V{-3.59f,2.41f,.922f},V{.617f,1.99f,.858f},u);
 }
 static V leapRibbon(float u){
   V start={1.773f,1.937f,.264f},fold={2.041f,.417f,.444f};
   if(u<.49f)return leapBend(start,V{2.536f,2.311f,.269f},V{1.874f,1.472f,.361f},fold,u/.49f);
   return leapBend(fold,V{2.18f,-.398f,.518f},V{1.778f,-.783f,.822f},leapBridge(0),(u-.49f)/.51f);
 }
 static V leapLead(float u,int k){
   T base=travel::inverse(leapRig())*leapHarness();
   V end=base.pt(flow::wireAt(0,k));
   V dir=unit(base.v(flow::wireAt(.001f,k)-flow::wireAt(0,k)));
   V from=leapCup(k).pt(V{k?-.277f:.277f,-.312f,.044f});
   return leapBend(from,from+V{-.123f,-.116f,k?.398f:.973f},end-dir*(k?.416f:.864f),end,u);
 }
 void buildLeap(){
   Geo g,readout,wire;
   const Paint tin{rgb(0xbac4cd),.357f,.69f,0,Alloy},casework{rgb(0x7a8291),.44f,.51f,0,Alloy};
   const Paint trim{rgb(0x374554),.28f,.59f,0,Alloy},rubber{rgb(0x11181e),.557f,.07f};
   const Paint enamel{rgb(0xd0d1c4),.38f,.24f},wine{rgb(0xaf302d),.43f,.14f};
   const Paint board{rgb(0x226951),.406f,.23f},copper{rgb(0xb98446),.291f,.66f,0,Alloy};
   const Paint pad{rgb(0x202328),.691f,.051f,0,Fabric},mark=lit(rgb(0xff903c),2.51f);
   auto screw=[&](T t,float r){
     g.disc(t,r,.014f,tin,12,.002f);
     for(int j=0;j<2;j++)g.box(t*P(0,0,.008f)*RZ(.36f+j*1.571f),{r*1.4f,r*.27f,.003f},rubber);
   };
   auto up=[](V p){return P(p)*RX(-piF*.5f);};
   // 卷边台面与折弯钢板。底垫落在台面，前端给两根出线留空。
   g.block({.74f,-1.954f,.04f},{6.903f,.172f,4.028f},Paint{rgb(0x2b404c),.466f,.297f,0,Alloy},.042f);
   g.block({.74f,-1.947f,2.056f},{6.84f,.054f,.011f},trim,.004f);
   for(float x:{-2.301f,3.603f}){
     g.block({x,-2.118f,-1.447f},{.156f,.163f,5.77f},trim,.014f);
     g.block({x,-2.841f,-4.279f},{.251f,1.943f,.172f},casework,.017f);
     g.line({x,-3.584f,-4.173f},{x,-2.153f,.09f},.092f,.109f,tin);
     for(float y:{-2.437f,-3.694f})screw(P(x,y,-4.181f),.058f);
   }
   // 机身左侧的小托盘，薄壁围起空腔。
   g.block({-2.192f,.207f,.086f},{.627f,.038f,.94f},casework,.01f);
   g.block({-2.495f,.327f,.086f},{.031f,.253f,.941f},tin,.008f);
   for(float z:{-.37f,.542f})g.block({-2.192f,.327f,z},{.626f,.253f,.027f},tin,.006f);
   for(float x:{-1.604f,1.604f})for(float z:{-1.09f,1.09f})g.disc(up(V{x,-1.807f,z}),.107f,.126f,rubber,16,.01f);
   g.block({0,-.473f,0},{3.781f,2.546f,2.636f},casework,.077f);
   g.block({0,-.479f,1.306f},{3.697f,2.441f,.147f},rubber,.038f);
   g.block({-.352f,-.473f,1.405f},{2.981f,2.442f,.131f},tin,.038f);
   g.block({-.352f,-.561f,1.478f},{2.69f,1.916f,.028f},rubber,.012f);
   g.block({-.352f,-.567f,1.492f},{2.454f,1.623f,.012f},Paint{rgb(0x344555),.22f,.541f,0,Shell},.005f);
   for(int j=-23;j<=23;j++)g.block({-.352f+.051f*j,-.567f,1.499f},{.007f,1.59f,.003f},trim);
   for(int j=-14;j<=14;j++)g.block({-.352f,-.567f+.055f*j,1.5f},{2.434f,.006f,.003f},trim);
   for(float side:{-1.f,1.f}){
     g.rod({-.352f+1.18f*side,.527f,1.438f},{-.352f+1.18f*side,.527f,1.675f},.063f,tin,16);
     g.disc(P(-.352f+1.18f*side,.527f,1.484f),.088f,.053f,trim,20,.008f);
     g.bead({-.352f+1.18f*side,.527f,1.675f},.062f,tin,14,8);
   }
   g.rod({-1.532f,.527f,1.674f},{.828f,.527f,1.674f},.063f,tin,18);
   for(int k=0;k<19;k++)g.block({1.891f,.318f,-1.076f+.081f*k},{.009f,.527f,.031f},rubber,.003f);
   // 双旋钮、机械拨轮和四只独立的发光读数管。
   g.block({1.501f,-.476f,1.411f},{.684f,2.46f,.152f},casework,.019f);
   for(float y:{-1.382f,-.793f}){
     T d=P(1.501f,y,1.498f);
     g.disc(d,.276f,.029f,enamel,46,.007f);
     for(int i=-11;i<=11;i++)g.box(d*RZ(i*.222f)*P(0,.233f,.018f),{.011f,i%3?.019f:.051f,.007f},rubber);
     g.disc(d*P(0,0,.092f),.184f,.173f,rubber,36,.021f);
     g.torus(d*P(0,0,.157f),.181f,.01f,tin,32,6);
     g.box(d*P(0,0,.205f),{.056f,.372f,.081f},trim,.013f);
     g.box(d*P(0,.071f,.245f),{.017f,.191f,.012f},tin);
   }
   g.block({1.501f,.038f,1.498f},{.655f,1.067f,.039f},rubber,.013f);
   for(int j=0;j<4;j++){
      float x=1.265f+j*.157f;
      T n=P(x,.281f,1.573f);
      g.disc(n*RX(-piF*.5f),.071f,.471f,trim,16,.013f);
      for(float dy:{-.216f,.216f})g.disc(n*P(0,dy,0)*RX(-piF*.5f),.076f,.041f,tin,16,.005f);
      lab::work::label(readout,n*P(0,0,.074f),"0",.16f,mark,.102f);
      T dial=P(x,-.296f,1.526f);
      g.disc(dial*RY(piF*.5f),.139f,.15f,rubber,22,.012f);
      lab::work::label(g,dial*P(0,0,.141f),j?"0":"1",.154f,enamel);
   }
   for(float y:{-.456f,-.137f,.003f,.574f})g.block({1.501f,y,1.61f},{.667f,.04f,.092f},tin,.009f);
   // 原装金属外壳上加装的标尺、开关、No.8 铭牌和顶板。
   g.block({0,1.107f,0},{3.707f,.617f,2.584f},trim,.021f);
   g.block({0,1.423f,0},{3.73f,.039f,2.599f},tin,.009f);
   g.block({0,1.107f,1.311f},{3.667f,.58f,.053f},casework,.021f);
   lab::work::label(g,up(V{-.681f,1.447f,.352f}),"NO.8",.324f,rubber,.088f);
   g.block({-.402f,1.108f,1.349f},{2.104f,.377f,.026f},Paint{rgb(0xffda99),.43f,.09f,.418f},.009f);
   g.block({-.402f,1.192f,1.364f},{2.073f,.032f,.006f},wine);
   for(int j=0;j<42;j++){
     float x=-1.417f+.049f*j;
     g.block({x,1.245f,1.368f},{.009f,j%5?.043f:.1f,.004f},rubber);
     if(j%4==0)g.block({x,1.055f,1.366f},{.01f,.246f,.004f},trim);
   }
   g.disc(P(-1.674f,1.11f,1.374f)*RY(piF*.5f),.188f,.113f,rubber,26,.01f);
   for(int k=-7;k<=7;k++)g.box(P(-1.674f,1.11f,1.374f)*RX(k*.174f)*P(0,0,.184f),{.119f,.009f,.009f},tin);
   for(int j=0;j<4;j++){
     T key=P(.849f+.29f*(j%2),.996f+.231f*(j/2),1.379f);
     g.box(key,{.241f,.193f,.109f},j%2?enamel:trim,.012f);
     lab::work::label(g,key*P(0,0,.056f),j%2?"OFF":"ON",.067f,j%2?rubber:mark);
   }
   g.block({1.592f,1.114f,1.359f},{.145f,.356f,.06f},rubber,.009f);
   g.box(P(1.592f,1.087f,1.397f)*RX(-.32f),{.114f,.232f,.073f},wine,.012f);
   for(float x:{-1.684f,1.684f})for(float z:{-1.145f,1.145f})screw(up(V{x,1.446f,z}),.043f);

   // 三层板由四根隔离柱固定。正面一排裸焊盘沿同一总线接到排线。
   for(float x:{.659f,1.687f})for(float z:{-.818f,.817f}){
     g.rod({x,1.442f,z},{x,1.961f,z},.033f,copper,8);
     screw(up(V{x,1.966f,z}),.039f);
   }
   for(int i=0;i<3;i++){
     float h=1.524f+.201f*i;
     g.block({1.17f,h,0},{1.186f,.044f,1.815f},board,.009f);
     for(int j=0;j<3;j++){
       T chip=P(.963f,h+.062f,-.536f+.502f*j);
       g.box(chip,{.413f,.087f,.279f},rubber,.016f);
       for(float s:{-1.f,1.f})for(int k=-2;k<=2;k++)
         g.box(chip*P(.229f*s,-.017f,.048f*k),{.066f,.038f,.023f},tin);
       lab::work::label(g,chip*P(0,.045f,0)*RX(-piF*.5f),j?"1R2":"IC",.073f,enamel);
       g.block({1.534f,h+.066f,-.536f+.502f*j},{.161f,.101f,.324f},enamel,.012f);
       for(int n=0;n<6;n++)g.block({1.526f,h+.118f,-.656f+.502f*j+.047f*n},{.096f,.007f,.015f},copper);
     }
     for(int n=0;n<11;n++)g.block({.834f+.064f*n,h+.025f,.815f},{.032f,.011f,.147f},copper);
     for(float x:{1.301f,1.493f}){
       g.disc(up(V{x,h+.103f,.611f}),.063f,.157f,trim,16,.006f);
       g.disc(up(V{x,h+.182f,.611f}),.06f,.013f,tin,16,.004f);
     }
   }
   g.block({.563f,1.841f,-.034f},{.033f,.761f,1.623f},board,.008f);
   g.block({.621f,1.976f,.853f},{.218f,.103f,.136f},copper,.009f);
   g.block({1.742f,1.948f,.264f},{.138f,.135f,.474f},trim,.016f);
   // 耳机弧形弹片、皮垫、铰链、冲孔面罩。内侧留空，耳垫在台面上承重。
   for(float z:{-.096f,.096f})g.curve([=](float u){return leapBridge(u)+leapBand().v(Z*z);},.023f,tin,45,10);
   g.patch([](float u,float v){return leapBridge(u)+leapBand().v(Z*((v-.5f)*.187f));},48,3,trim);
   g.curve([](float u){return leapBridge(.31f+.38f*u)-Y*.066f;},.071f,pad,27,11);
   for(int k:{0,1}){
     T p=leapCup(k);
     g.disc(p,.443f,.151f,trim,48,.033f);
     g.torus(p*P(0,0,-.124f),.337f,.104f,pad,42,12);
     g.disc(p*P(0,0,-.088f),.239f,.021f,rubber,34);
     g.disc(p*P(0,0,.087f),.387f,.053f,rubber,46,.019f);
     g.torus(p*P(0,0,.105f),.392f,.016f,tin,48,8);
     for(int n=-9;n<=9;n++){
       float w=sqrtf(.346f*.346f-sq(.036f*n));
       g.box(p*P(0,.036f*n,.115f)*RZ(.039f),{2*w,.006f,.004f},trim);
     }
     g.disc(p*P(0,0,.126f)*S(.598f,1,1),.118f,.015f,tin,24,.006f);
     g.box(p*P(0,.374f,0),{.282f,.14f,.22f},trim,.028f);
     screw(p*P(0,.383f,.117f),.054f);
     for(float s:{-1.f,1.f})g.rod(p.pt({s*.201f,.288f,.046f}),p.pt({0,.424f,.036f}),.027f,tin,9);
     V a=leapLead(0,k),b=leapLead(.074f,k);
     g.rod(a,b,.062f,trim,13,.768f);
     for(int j=1;j<=4;j++)g.ring(P(leapLead(.014f*j,k))*face(b-a),.043f,.065f,.008f,tin,14);
     wire.curve([=](float u){return leapLead(u,k);},.043f,k?wine:trim,52,11);
   }
   g.box(P(leapBridge(0))*RY(-.42f),{.297f,.148f,.423f},casework,.034f);
   for(int n=-7;n<=7;n++)wire.curve([=](float u){return leapRibbon(u)+Z*(n*.024f);},.013f,n==7?wine:tin.shade(.69f),59,7);
   wire.curve([](float u){return leapFeed(u);},.038f,copper,72,11);
   V pin=leapFeed(0);
   g.disc(P(pin-Z*.027f),.066f,.041f,copper,18,.006f);
   g.disc(P(pin),.048f,.019f,tin,16,.003f);
   g.rod(pin,leapFeed(.023f),.052f,copper,12,.747f);
   wire.curve([](float u){return leapBus(u);},.018f,copper,42,8);
   c.make("leap8_oven",std::move(g));
   c.make("leap8_readout",std::move(readout));
   c.make("leap8_wire",std::move(wire));
 }
 static V leapBus(float u){
   if(u<.63f)return mix(V{.617f,1.99f,.858f},V{1.69f,1.99f,.858f},u/.63f);
   return mix(V{1.69f,1.99f,.858f},V{1.773f,1.937f,.264f},(u-.63f)/.37f);
 }
 void leapPulse(float t,float beat){
   c.show("leap8_oven");
   c.show("leap8_wire");
   c.show("leap8_readout",{},W,.05f+sm(18.642f,18.84f,t)*(1.3f+.37f*beat));
   auto send=[&](auto route,float a,float b,V color,float r){
      float h=(t-a)/(b-a);
      if(h<0.f||h>1.27f)return;
      for(int j=0;j<13;j++){
        float f=1.f-j/13.f;
        V p=route(sat(h-.02f*j)),q=route(sat(h-.02f*j-.02f));
        travel::line(c,p,q,r*(.7f+.3f*f),color,(.45f+2.9f*f)*f);
      }
      if(h<=1)travel::speck(c,route(h),1.36f*r,mix(color,W,.41f),4.51f);
   };
   send(leapFeed,18.168f,18.641f,waveform::aquaLight,.062f);
   send(leapBus,18.641f,18.991f,waveform::aquaLight,.047f);
   send([](float u){return leapRibbon(u)+Z*(.168f*sm(0,.08f,u)*(1-sm(.915f,1,u)));},18.991f,19.497f,waveform::aquaLight,.046f);
   send(leapBridge,19.497f,19.846f,waveform::heat,.048f);
   for(int k:{0,1}){
     send([=](float u){return leapCup(k).pt(V{(k?-1.f:1.f)*.416f*sinf(2.414f*u),.416f*cosf(2.414f*u)-.089f*(1-sm(0,.13f,u)),.044f*sm(0,.13f,u)});},
          k?19.846f:19.497f,k?20.006f:19.661f,k?waveform::heat:waveform::aquaLight,.056f);
     send([=](float u){return leapLead(u,k);},k?20.006f:19.661f,k?20.268f:19.922f,k?waveform::heat:waveform::aquaLight,.061f);
   }
 }
