 // The farewell was painted looking into the capsule. Set its perspective
 // into the actual cabin before climbing the ladder. The hands then remain
 // registered to the handrails while the camera crosses the threshold.
 static T cabinFilm(){return P(0,2.301f,.184f);}
 void inDoor(T cabinet,float t){
   auto display=cabinet*cabinFilm();
   constexpr float width=2.49f;
   float smile=sm(165.929f,166.109f,t);
   if(smile<.9999f)cel::put(c,display,width,width*.5625f,"SG0_EV079A",.779f,3);
   if(smile>.0001f)cel::put(c,display*P(0,0,.0004f),width,width*.5625f,"SG0_EV079B",.791f,3,smile);
 }
 void embark(Stage& s,float t,Music m,float beat){
   if(t<=160.398f){sunset::play(c,s,t,m);return;}
   depart::play(c,s,t,m);
   if(t>164.359f){
     // Once through the jamb, the CG interior fills the camera. The physical
     // rear of the entrance has now passed behind the viewer.
     removePrefix({"d31_","~d31_"});
   }
   inDoor({},t);
   float turn=sm(163.777f,165.614f,t);
   auto at=vignette::mixView({.506f,.503f,1.035f,-.84f,.12f,0},{.489f,.368f,1.514f,1.27f,-.14f,0},turn);
   V target=cabinFilm().pt({(at.x-.5f)*2.49f,(.5f-at.y)*1.400625f,0});
   Stage b=s;float field=66.41f-5.128f*turn;
   float z=.5f*1.400625f/(tanf(field*deg*.5f)*at.size);
   V eye=target+V{at.parallax*.176f,.027f*at.parallax,z};
   b.cam(eye,target,field,at.tilt,.00081f);
   b.bloom=.044f;b.grain=.84f;b.streak=.025f;b.contrast=1.012f;b.shafts=.095f;
   b.exposed=.932f;b.vignette=.163f;b.impact=.008f;
   s=travel::track(s,b,ramp(161.886f,164.108f,t),V{-.043f,-.072f,.012f},-1.41f,-.047f);
   if(t>161.677f){
     for(int i=0;i<75;i++){
       float y=1.564f+1.583f*frac(rnd(i+88)-t*(.073f+.043f*rnd(i+427)));
       float x=(rnd(i+655)-.5f)*2.39f-.386f*(y-2.29f);
       float f=.00026f+.00144f*sq(rnd(i+248));
       V p={x,y,.238f+.466f*rnd(i+541)};
       travel::speck(c,p,f,rgb(0xffd887),.881f*sm(161.677f,162.453f,t)*sq(sinf(i+t*2.f)));
     }
   }
 }
