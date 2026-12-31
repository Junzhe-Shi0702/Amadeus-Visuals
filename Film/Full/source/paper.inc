// SG0_EV048A 的咖啡纸杯。坐标单位为 100 毫米。纸杯和小奶球分别建模。
// 两人的印刷图案不同，保留画面能看清的咖啡豆和花。左边被挡的字母按咖啡杯语义排版。
inline void takeaway(Geo& g,T t,bool left,bool wave=false,bool inPrint=false){
 constexpr float h=.85f+coffeeLift,fill=.51f+coffeeLift;
 constexpr float slope=.102f,dry=.0054f;
 auto radius=[](float z){return liquidRadius+.0054f+.102f*(z-(.51f+coffeeLift)-.022f);};
 float rb=radius(.011f),r=radius(h);
 Paint cream{rgb(0xf1e4ca),.573f,.017f,.052f,Stone},fold{rgb(0xfff4df),.436f,.021f,.072f,Stone};
 Paint shadow{rgb(0xbc9b73),.566f,.027f,.027f,Stone},dye{rgb(0x8f502b),.58f,.01f,.021f,Plain};
 Paint gold{rgb(0xb66832),.52f,.021f,.049f,Plain},inside{rgb(0xe2cfab),.35f,.044f,.038f,Stone};
 // 内壁与涟漪的弯月面相接，杯底收口后向内折，卷唇为封闭截面。
 g.lathe(t,{{rb-.029f,.047f},{rb-.019f,.002f},{rb,.001f},{rb,.011f},{r,h}},cream,112);
 g.lathe(t,{{r-dry,h},{radius(.049f)-dry,.049f},{0,.049f}},inside,112);
 g.ring(t*P(0,0,.012f),rb-.009f,rb+.0017f,.020f,shadow,88,.0015f);
 g.torus(t*P(0,0,h),r+.006f,.0148f,fold,112,12);
 g.torus(t*P(0,0,h-.014f),r+.004f,.0036f,shadow,112,7);
 g.lathe(t,{{rb+.0013f,.015f},{r+.0014f,h-.012f}},fold,4,.451f,.044f);
 g.lathe(t,{{rb+.0017f,.015f},{r+.0018f,h-.012f}},shadow,2,.449f,.006f);
 // 把油墨的坐标卷到锥面，和纸纤维共用法线。左杯为豆，右杯为花。
 auto point=[&](float x,float z,float extra=.0012f){
   float rr=radius(z),a=-.5f*piF+x/rr;
   return polar(a)*(rr+extra)+Z*z;
 };
 auto stroke=[&](auto curve,float w,Paint m,float offset=.0012f){
   size_t start=g.v.size();T inv=travel::inverse(t);
   g.patch([&](float u,float v){
      auto a=curve(u),d=curve(u+.0004f)-curve(u-.0004f);
      float k=w*(v-.5f)/std::max(1.e-5f,sqrtf(d.x*d.x+d.y*d.y));
      return t.pt(point(a.x-k*d.y,a.y+k*d.x,offset));
   },48,1,m);
   for(size_t j=start;j<g.v.size();j++){
      V local=inv.pt(g.v[j].p.xyz);local.z=0;
      g.v[j].n=to4(unit(t.v(unit(local)-Z*slope)));
   }
 };
 auto word=[&](const string& name,float y,float size,float bend){
   Geo letters;
   lab::work::label(letters,{},name,size,dye,.133f);
   for(auto& v:letters.v){
      V q=v.p.xyz;float z=y+q.y-bend*q.x*q.x;
      v.p.xyz=point(q.x,z,.0033f);v.n.xyz=unit(polar(-.5f*piF+q.x/radius(z))-Z*slope);
   }
   g.add(letters,t);
 };
 if(left){
   word("CUP OF",.987f,.098f,.53f);
   word("COFFEE",.357f,.086f,-.53f);
   for(int n:{-1,1}){
     float a=n*.48f;
     auto motif=[=](float x,float y){return V{x*cosf(a)-y*sinf(a)+n*.091f,.663f+y*cosf(a)+x*sinf(a),0};};
     stroke([&](float u){return motif(.078f*cosf(tau*u),.137f*sinf(tau*u));},.024f,dye);
     stroke([&](float u){return motif(.019f*sinf(u*tau),.236f*(u-.5f));},.025f,gold,.0021f);
   }
 }else{
   if(!inPrint)word("TAKE",.383f,.102f,-.26f);
   else{
     // 原画中下方只有花枝与叶，正面不补被手指遮住的字样。
     stroke([&](float u){return V{.022f*sinf(u*piF),.494f-.223f*u,0};},.014f,dye);
     for(float n:{-1.f,1.f}){
       stroke([&](float u){float a=tau*u;return V{n*(.083f+.068f*cosf(a)),.40f+.023f*cosf(a)+.023f*sinf(a)+n*.044f,0};},.011f,gold);
     }
   }
   stroke([&](float u){float a=tau*u,r=.151f+.025f*cosf(8*a);return V{r*cosf(a),.857f+r*sinf(a),0};},.025f,gold);
   stroke([&](float u){float a=4.f*piF*u,r=.021f+.091f*u;return V{r*cosf(a),.857f+r*sinf(a),0};},.019f,dye);
   stroke([&](float u){return V{-.023f*sinf(u*piF),.494f+.218f*u,0};},.021f,dye);
   for(float n:{-1.f,1.f})
     stroke([&](float u){float a=u*tau;return V{n*(.103f+.095f*cosf(a)),.601f+.048f*cosf(a)+.032f*sinf(a),0};},.016f,gold);
 }
 for(float side:{-1.f,1.f}){
   stroke([&](float u){return V{side*(.279f+.159f*u),.753f+.054f*cosf(piF*u),0};},.014f,gold);
   stroke([&](float u){return V{side*(.309f+.068f*cosf(tau*u)),.531f+.041f*sinf(tau*u),0};},.016f,gold);
 }
 float surface=left?fill:.493f;
 float rim=radius(surface+.021f)-dry;
 if(!wave){
    Paint coffee{rgb(left?0x391c12:0x74411f),.145f,.213f,.010f,Crystal};
    g.lathe(t,{{rim,surface+.021f},{rim-.012f,surface+.003f},{rim-.092f,surface},{0,surface}},coffee,108,0,tau,true);
 }
 // 杯内残留的浅褐液痕与气泡。避免气泡穿过锥壁。
 for(int k=0;k<3;k++){
   float z=h-.15f-.052f*k;
   for(int n=0;n<7;n++){
     float start=.29f*k+.898f*n+(left?3.395f:0.f),span=.24f+.627f*rnd(k*77+n+61);
     g.patch([=](float u,float v){
       float a=start+span*u,p=a-(left?3.395f:0.f);
       float y=z+.0038f*sinf(7*p+k)+.0021f*cosf(13*p+k*.351f)+(.0029f+.003f*sq(sinf(11.f*p)))*(.08f+.92f*sinf(piF*u))*v;
       return t.pt(polar(a)*(radius(y)-dry-.00089f)+Z*y);
     },28,1,stain.shade(1.28f+.57f*rnd(k*226+n)));
   }
 }
 for(int j=0;j<(wave?64:18);j++){
   float a=(left?3.395f+.904f+(j%3)*1.937f:2.783f)+.249f*(rnd(j+413)+rnd(j*11+279)-1);
   float w=.0025f+.0092f*sq(rnd(222+j)),rr=rim-.0087f-.038f*rnd(j+17);
   float e=wave?level(rr,first):.0014f;
   T p=t*P(polar(a)*rr+Z*(surface+e+.0006f));
   Paint foam{rgb(0x91643d),.207f,.084f,.039f,Crystal};
   g.ball(p*S(w,w,.46f*w),foam.shade(.629f+.34f*rnd(j+17)),16,8);
   if(wave)g.ring(p*P(0,0,.001f),w*.808f,w,.0011f,foam.shade(1.81f),14);
 }
}
inline void creamPortion(Geo& g,T t){
 Paint tub{rgb(0xf5ead6),.373f,.037f,.081f,Shell},foil{rgb(0xbdc7c8),.32f,.73f,.059f,Alloy};
 Paint cream{rgb(0xf1e0bc),.309f,.091f,.029f,Crystal};
 g.lathe(t,{{0,.002f},{.079f,.002f},{.089f,.009f},{.115f,.172f},{.114f,.182f},
            {.108f,.182f},{.084f,.018f},{0,.018f}},tub,43);
 for(int j=0;j<24;j++){
    V d=polar(j*tau/24);
    g.rod(t.pt(.089f*d+Z*.019f),t.pt(.113f*d+Z*.159f),.0027f,tub,5);
 }
 g.ring(t*P(0,0,.181f),.107f,.142f,.009f,tub,48,.002f);
 g.disc(t*P(0,0,.052f),.090f,.007f,cream,40);
 // 被揭起的铝箔紧贴杯棱，尾端卷向桌后。
 g.patch([&](float u,float v){
   float a=2*u-1,b=(2*v-1)*sqrtf(std::max(.0001f,1-a*a));
   return t.pt(V{.136f*b,.084f+.081f*sinf(1.27f*(a+1))-.048f*a,.184f+.127f*(a+1)+.011f*b*b});
 },18,7,foil);
 // 纸条略有折痕，接触点落在桌面。
 g.patch([&](float u,float v){
    return t.pt(V{.619f*(u-.46f),-.239f+.077f*u+.094f*(v-.5f),
                 .0032f+.0027f*sinf(31*u+2*v)+.034f*sq(sinf(2.51f*piF*u))});
 },29,3,tub);
}
inline void placeCups(Cast& c){
 Geo now,prior;
 for(int i=0;i<2;i++){
    float s=i?1.f:-1.f;
    T q=P(s*3.12f,i?.744f:1.245f,.004f);
    takeaway(now,q*RZ(i?-.32f:.135f),!i,!i);
    creamPortion(now,q*P(i?.158f:-.202f,-.634f,0)*RZ(i?-.173f:.267f));
    mug(prior,q*RZ(i?-.61f:3.53f),!i,!i);
 }
 c.make("mh30_rolled",std::move(now));
 c.make("mh30_beforeCup",std::move(prior));
}
