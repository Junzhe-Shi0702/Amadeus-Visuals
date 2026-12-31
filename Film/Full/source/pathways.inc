 void net(Stage& s,float t,Music m,float e){
   // Both solvers share a table; fly between output terminals instead of
   // replacing a finished model with an isolated close-up of the next one.
   float a=ramp(57.178f,60.373f,t),b=ramp(60.181f,62.995f,t);
   float slide=inout(ramp(59.78f,60.948f,t));
   float pull=sm(57.27f,58.562f,t),end=sm(61.495f,62.929f,t);
   T mat=P(7.66f,.072f,-2.343f)*RY(-.442f);
   s=art::vault();s.other.y=1;s.depth=.031f;s.bloom=.13f;
   infer::network(c,{},a,e);infer::attention(c,mat,b,e);
   for(int i=-1;i<3;i++)micro::substrate(c,P(i*9.42f,.021f,-7.741f)*RZ(.036f*i)*S(1.93f),sat(a+b*.46f));
   for(int k=0;k<2;k++)flow::signal(c,P(7.813f,k?3.99f:-3.898f,-4.38f)*RY(1.481f)*S(.84f),.05f+.44f*a+.45f*b,e,false);
   flow::dust(c,P(4.71f,0,-1.96f),774,8.4f,t,.58f,.007f);
   V fire=infer::follow(a),value=mat.pt(infer::readout(b));
   V first=mix(fire+V{-1.19f,.472f,1.916f},V{-.716f+3.981f*a,-1.f+1.58f*a,7.683f},pull);
   V focus=mix(fire,V{-.674f+.832f*a,.032f,.243f},pull);
   float leave=sm(58.883f,60.023f,t);
   first=mix(first,fire+V{-.597f,.617f,3.284f},leave*.75f);
   focus=mix(focus,fire,.78f*leave);
   V last=mat.pt(mix(V{-2.21f,1.61f,8.71f},V{1.61f,.77f,6.722f},b));
   V next=mix(mat.pt(V{-.22f,.584f-1.261f*b,0}),value,end);
   last=mix(last,value+mat.v(V{-.804f,.437f,2.53f}),end);
   V pos=mix(first,last,slide)+Y*1.122f*sinf(piF*slide);
   V target=mix(focus,next,slide);
   float shake=sm(62.05f,62.574f,t);
   float a1=sinf(93.f*t)*shake*.029f*e;
   s.cam(pos+X*a1,target,41.f+7.f*slide+8.22f*sinf(piF*slide),-12+25*a-24*slide+7*b-.72f*shake*e,.009f);
   s.point(0,fire+Y*.613f+Z*.57f,waveform::aquaLight*(1.34f+e),1.578f);
   s.point(2,value+mat.v(V{.29f,.532f,.76f}),waveform::heat*(1.83f+2.06f*e),1.568f);
   s.aimShadow=target;s.span=7.11f;s.echo=.096f*shake;
   if(t>62.106f){
    float noise=sm(62.106f,63.083f,t);
    flow::grains(c,P(value)*RY(-.42f)*S(.0003f+.68f*noise),1.f-.697f*noise,e,1251);
    s.fringe+=.0031f*noise;
   }
 }
 void promise(Stage& s,float t,Music m,float e){
   silverwire::rooftop(c,s,t,m,e);
 }
 void colleagues(Stage& s,int k,float t,Music m){
   float local=k==Keepsake?std::max(123.911f,t):t;
   maho::play(c,s,local,m);
   if(t>=103.612f&&t<107.3835f&&k!=Keepsake){
      // 视线穿过相纸，在照片里往右移动。后面的演算从纸纤维中浮出来，摄影机没有返程。
      float lock=inout(ramp(103.612f,104.524f,t)),flow=ramp(104.01f,107.94f,t);
      float size=1.046f+.397f*flow;
      T plane=maho::reminiscence::emulsion();
      float x=.015f+.097f*flow,y=.007f+.034f*flow;
      V aim=plane.pt({x*maho::reminiscence::width,y*maho::reminiscence::height,0});
      V eye=aim+plane.z*(.5f*maho::reminiscence::height/(size*tanf(16.f*deg)));
      s.up=unit(mix(s.up,plane.y,lock));
      s.cam(mix(s.eye,eye,lock),mix(s.look,aim,lock),mix(s.fov,32.f,lock),s.bank/deg*(1-lock),.0021f);
   }
   if(k==Cup&&t<6126.f/60.f){
      notes05n::unfold(c,t);return;
   }
   letter::put(c,maho::heading(local),k==Keepsake?U"実験記録":U"神経科学会",letter::Paper,.156f);
   if(k!=Keepsake)for(int i=0;i<2;i++)
     letter::put(c,maho::name(i,local),i?U"牧瀬 紅莉栖":U"比屋定 真帆",letter::Paper,.155f);
 }
 void oneWay(Stage& s,float t,Music m,bool controls=false){
   depart::play(c,s,t,m,controls);
   letter::put(c,depart::dateInk(),U"到着日",letter::Paper,.184f);
   if(t>140.237f)letter::put(c,depart::ticketInk(t),U"片道",letter::Paper,.184f);
 }
