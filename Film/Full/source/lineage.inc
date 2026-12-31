 void betaArchive(Stage& s,float t,float p,Music m,float e){
   s=art::bench();s.other.y=1;s.exposed=.93f;s.depth=.023f;s.span=6.673f;
   discharge::show(c,{},sm(186.224f,186.772f,t),e);
   removePrefix({"m25_live"});
   constexpr int record[3][7]={{1,1,2,9,8,4,8},{1,3,8,2,7,3,3},{1,1,2,9,9,5,4}};
   for(int j=0;j<7;j++){
     const float x=(j-3)*.951f,lag=.009f*(6-j);
     const float a=sm(187.261f+lag,187.356f+lag,t),b=sm(188.456f+lag,188.531f+lag,t);
     float weights[]={1-a,a-b,b};
     for(int n=0;n<3;n++)if(weights[n]>.0001f){
       int code=record[n][j];
       float val=weights[n]*sm(186.325f+.047f*j,186.459f+.047f*j,t);
       c.show("m25_live"+std::to_string(code),P(x,-.05f,discharge::planeOf(code)),rgb(0xff5a1c),val*(2.96f+e*.43f));
     }
   }
   for(int i:{-1,1}){
     T mount=P(i*4.286f,-.814f,-3.944f)*RY(-i*.65f);
     micro::substrate(c,mount*S(1.24f),p);
     flow::signal(c,mount*P(0,-2.131f,-1.522f)*RY(.97f)*S(.61f),p,e,false);
   }
   micro::substrate(c,P(0,-1.626f,-.3f)*RX(-piF*.5f)*S(1.37f),p);
   c.show("lab7_switch",P(0,-1.814f,-5.2f)*S(1.418f),W*.31f,.37f);
   flow::dust(c,{},481,6.9f,t,.45f);
   float v=sm(186.337f,186.926f,t),out=sm(189.245f,190.018f,t);
   V eye=mix(V{3.77f,.508f,3.563f},V{1.61f,.451f,8.739f},v);
   V aim=mix(V{1.437f,-.12f,0},V{-.013f,-.163f,-.12f},v);
   eye-=X*3.126f*sm(186.846f,189.372f,t);
   eye=mix(eye,V{-2.784f,-.191f,2.955f},out);aim=mix(aim,V{-2.894f,.077f,0},out);
   s.cam(eye,aim,30.2f-1.2f*v-1.4f*out,7.83f-12.4f*sm(p),.00491f);
   s.bloom=.147f;s.streak=.066f;
   s.point(2,V{0,.31f,1.49f},waveform::heat*(.45f+.72f*e),3.18f);
 }
