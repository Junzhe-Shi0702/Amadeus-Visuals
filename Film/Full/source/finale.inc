 void emerge(Stage& s,float t,Music m,float e){
   crossing05k::sunset(c,s,t,m,e);
 }
 void finishLight(Stage& s,int k,float t,Music m,float beat){
   if(k>=Title)return; // 曲名显影已跟最后一个重音同步，不再叠加全屏闪光。
   // Accents are releases of physical impulses, with quieter sections held.
   float force=0,drag=0;
   constexpr float strikes[]={13.220f,13.56f,13.900f,14.415f,14.925f,15.91f,16.595f,17.454f,18.014f,18.990f,19.664f,20.356f,21.356f,22.710f,23.737f,
     47.129f,48.613f,49.659f,51.843f,54.244f,55.268f,57.216f,58.757f,60.346f,62.931f,65.672f,69.063f,72.491f,75.406f,77.965f,79.672f,83.438f,86.144f,90.951f,96.443f,
     108.028f,110.76f,113.545f,119.117f,121.864f,126.26f,129.162f,134.826f,137.973f,140.68f,143.21f,146.358f,148.793f,149.781f,152.885f,155.092f,156.86f,160.149f,163.317f,166.092f,168.27f,173.472f,175.91f,177.974f,178.487f,179.832f,180.171f,181.54f,182.306f,183.059f,184.527f,186.315f,188.497f,
     196.151f,200.963f,204.031f,206.814f,209.581f,211.656f,215.041f,217.192f,219.913f,221.948f,223.297f,224.646f,226.016f,228.833f};
   for(float at:strikes){
      float h=t-at;
      if(h<-.039f||h>.47f)continue;
      float a=expf(-std::max(h,0.f)*10.53f)*sm(-.039f,.023f,h);
      force+=a;drag+=a*sinf((h+.021f)*20.1f);
   }
   float sensitivity=(k==Recording||k==Maho||k==Keepsake||k==Introduce||k==Familiar||k==NewName||k==Rain||k==Search)?.131f:(k==Cortex||k==Rail?.51f:.92f);
   // 网口特写停住后只保留灯的呼吸。镜头的节拍回弹必须在原地透景前归零。
   if(k==Link)drag*=1.f-sm(23.981f,1447.f/60.f,t);
   s.fov*=1.f-.0267f*drag*sensitivity;
   s.streak+=.0251f*force*sensitivity;
   s.bloom+=.012f*force*sensitivity;
   s.impact+=.063f*force*sensitivity;
   if(k==Home)s.grain=1.18f;
   struct Contact{float in,span,amount,left,tilt;};
   constexpr Contact plates[]={
    {13.344f,.207f,.67f,1,-.45f},{14.757f,.286f,.82f,-1,.31f},{16.559f,.251f,.77f,1,-.29f},
    {18.006f,.238f,.68f,-1,.24f},{20.321f,.315f,.79f,1,-.41f},{22.649f,.203f,.49f,-1,.22f},
    {57.824f,.291f,.78f,-1,.23f},{60.284f,.241f,.53f,1,-.26f},
    {62.107f,.359f,.73f,-1,.26f},{72.401f,.226f,.62f,-1,.06f},{75.295f,.37f,.79f,1,-.39f},{79.056f,.237f,.74f,-1,.18f},{82.731f,.262f,.63f,1,-.28f},
    {111.061f,.281f,.34f,-1,-.19f},{118.944f,.38f,.59f,1,-.34f},{121.786f,.329f,.55f,-1,.166f},
    {140.564f,.27f,.45f,1,-.18f},{149.774f,.272f,.69f,1,-.201f},{152.836f,.177f,.09f,-1,.19f},{160.024f,.376f,.65f,1,-.32f},{166.089f,.29f,.64f,-1,.282f},
    {173.429f,.382f,.72f,1,.23f},{178.421f,.266f,.79f,-1,.3f},{179.804f,.246f,.88f,1,-.2f},{181.504f,.271f,.761f,1,.197f},
    {184.431f,.382f,.73f,-1,.265f},{186.536f,.318f,.817f,1,-.21f},{188.309f,.281f,.62f,-1,.497f},{204.068f,.271f,.74f,-1,.29f},
    {217.131f,.282f,.64f,-1,.23f}
   };
   for(auto hint:plates)if(t>=hint.in&&t<hint.in+hint.span){
     float q=(t-hint.in)/hint.span,d=sinf(piF*q);
     s.other.x=hint.amount*d;s.drums={hint.left,hint.tilt,.033f+.5f*hint.tilt+1.28f*sm(q),.043f+.353f*d};
   }
   // 蒙太奇中优先保留人脸和实际笔触，节拍交给画内动作。
   if(t<13.8f||(t>=50.616f&&t<=59.15f)||(t>=63.2f&&t<69.1f)||(t>=102.7f&&t<108.03f)||
      (t>=138.f&&t<172.f)||(t>=176.5f&&t<=189.72f)||(t>=199.9f&&t<220.9f))s.other.x=0;
   if(k>=Flight)s.fade=1.f;
 }
