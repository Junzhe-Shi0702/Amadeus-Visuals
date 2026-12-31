 // C204 的停机坪接到旧会馆通风机组与楼梯间之间。承台下表面贴住屋顶。
 static T launchSite(){
    return P(electric05k::offset)*crossing05k::frontage()*P(2.15f,27.367f+1.1845f*.947f,-4.57f)*S(.947f);
 }
 void buildLanding(){
   using namespace roof::block;
   Geo apron;
   apron.block({0,-.613f,-.148f},{6.532f,1.143f,8.023f},concrete,.027f);
   for(int i=0;i<6;i++)for(int j=0;j<7;j++){
      V p={(i-2.5f)*1.084f,-.028f,(j-3.f)*1.136f-.132f};
      apron.block(p,{1.077f,.052f,1.128f},mortar.shade(.784f+.191f*rnd(9*i+j)),.005f);
      for(float d:{-1.f,1.f}){
        T seat=P(p+V{.481f*d,.027f,.514f*d})*RX(-piF*.5f);
        apron.disc(seat,.022f,.003f,ash,14);
        apron.disc(seat*P(0,0,.003f),.014f,.006f,roof::block::pipe,6);
      }
      // 迎风面分布细短的砂痕，中央留出搬运通道。
      for(int k=0;k<10;k++){
        int id=431+157*i+17*j+k;
        V u=p+V{.914f*(rnd(id)-.5f),.0269f,.915f*(rnd(id+79)-.5f)};
        if(fabsf(u.x)<2.07f&&fabsf(u.z)<2.11f)continue;
        apron.box(P(u)*RY(.19f+.14f*rnd(id+1)),{.025f+.129f*rnd(id+2),.001f,.003f+.006f*rnd(id+3)},sand.shade(.52f+.51f*rnd(id+4)));
      }
   }
   rail(apron,V{-3.1f,0,-3.962f},V{3.143f,0,-3.962f},7);
   for(float d:{-1.f,1.f}){
      rail(apron,V{3.107f*d,0,-3.96f},V{3.107f*d,0,3.561f},6);
      apron.block({d*2.71f,.021f,-.033f},{.177f,.044f,7.636f},roof::block::pipe,.017f);
      for(int j=0;j<73;j++){
         apron.block({d*2.714f,.044f,-3.73f+.101f*j},{.149f,.019f,.061f},black,.004f);
         if(j%3==0)apron.block({d*2.314f,.0017f,-3.73f+.101f*j},{.051f,.004f,.225f},tile);
      }
      for(int j=0;j<9;j++){
         V p={2.211f*d,.016f,-3.19f+.238f*j};
         apron.box(P(p)*RY(d*.349f),{.415f,.007f,.077f},j%2?zinc:sand,.001f);
      }
   }
   // 四块橡胶脚盘在水泥面上留下不连续的压痕。保持和 capsule::shell 的落脚点一致。
   int index=0;
   for(float angle:{-2.357f,-1.307f,.077f,1.55f}){
      T foot=altair::cabin()*RY(angle)*P(0,-.0009f,2.029f)*RX(-piF*.5f);
      for(int j=0;j<24;j++){
         int seed=2137+index*193+j*5;
         float a=tau*j/24.f+.051f*rnd(seed);
         float r=.093f+.009f*rnd(seed+1);
         if(rnd(seed+2)>.19f)
            apron.ring(foot,r,r+.008f+.009f*rnd(seed+3),.0007f,ash.shade(.65f+.51f*rnd(seed+4)),3,0,a,.213f);
         // 橡胶留下细小的定向擦痕，向外越过脚盘边缘后变淡。
         V p=polar(a)*(.091f+.035f*rnd(seed+1));
         apron.box(foot*P(p+Z*.00057f)*RZ(.24f+.134f*rnd(seed)),{.005f+.023f*rnd(seed+2),.003f,.00029f},ash.shade(.88f+.41f*rnd(seed+3)));
      }
      ++index;
   }
   c.make("last42_roof",std::move(apron));
   // EV083A 只保留原画人物。按原图像素坐标裁出轮廓，纹理坐标不随镜头或门扇变化。
   // 透过袖口、衣摆及两腿之间的空隙，看到的是同一台机器里实际建好的座位和舱壁。
   Geo pilot;
   struct Row{float x,y,z;};
   auto strip=[&](std::initializer_list<Row> rows){
     bool first=true;
     for(Row row:rows){
       float v=1.f-row.x/2160.f;
       for(float x:{row.y,row.z}){
         float u=x/1920.f;
         pilot.vert(V{(u-.5f)*1.264f-.05f,2.136f+(v-.5f)*1.422f,.729f},Z,Paint{W,.54f,.014f,1,45},u,v);
       }
       uint32_t n=pilot.v.size();
       if(!first)pilot.quad(n-2,n-1,n-3,n-4);
       first=false;
     }
   };
   // 回头时的发梢、脸和衣领。
   strip({{39,1062,1063},{53,1069,1093},{63,1045,1169},{76,1029,1201},{88,1009,1222},
          {108,1000,1239},{127,994,1250},{148,979,1252},{178,970,1261},{195,968,1285},
          {212,951,1272},{229,942,1253},{248,928,1236},{254,925,1228},{264,929,1222},{284,958,1189},
          {306,1012,1168},{329,1054,1154},{357,1098,1119}});
   strip({{234,846,857},{245,836,895},{261,824,949},{279,812,990},{295,805,1027},
          {308,800,1050},{329,772,1095},{354,747,1119},{387,718,1137},{413,698,1149},
          {447,677,1216},{449,676,1252},{470,663,1276},{479,658,1344},{526,641,1337},
          {566,632,1055},{619,621,1007},{674,605,981},{728,587,954},{779,575,902},
          {842,554,910},{895,534,900},{959,502,938},{1001,482,984},{1039,460,1028},
          {1091,415,1282},{1154,377,1463},{1200,351,1340},{1235,333,1203},{1276,314,1097},
          {1320,294,1024},{1372,265,978},{1423,239,985},{1491,199,1017},{1542,159,777},
          {1593,128,600},{1646,101,595},{1710,74,562},{1803,56,478},{1865,49,434},
          {1937,0,389},{2063,0,333},{2160,0,289}});
   // 右手与袖口，抬臂下方留出真实的座舱景深。
   strip({{259,1696,1701},{282,1684,1702},{310,1680,1708},{345,1651,1713},
          {388,1634,1719},{422,1614,1717},{436,1545,1712},{452,1474,1696},
          {455,1389,1689},{464,1368,1687},{473,1348,1689},{477,1253,1690},{506,1164,1698},{526,1114,1702},
          {552,1052,1710},{563,1032,1717},{568,1069,1719},{592,1178,1721},{612,1263,1717},{616,1295,1711}});
   strip({{1284,993,1001},{1362,932,1048},{1453,914,1097},{1555,929,1141},
          {1660,995,1191},{1760,1043,1244},{1847,1028,1243},{1967,1049,1224},
          {2097,1048,1188},{2160,1044,1176}});
   c.make("~cel#SG0_EV083A!pilot",std::move(pilot));
 }
 void farewell(Stage& s,float t,Music m,float beat){
   Stage town;
   emerge(town,t,m,beat);
   // The city and the launch vehicle remain in one frame of reference.
   // Remove only the utility equipment whose bases conflict with this roof.
   T loc=launchSite();
   for(auto& ob:c.all)if(ob.name=="city9_yagi"||ob.name=="city9_hvac"||ob.name=="city9_duct"||
      ob.name=="city9_service"||ob.name=="city9_chiller"||ob.name=="city9_stair"||ob.name=="city9_tank"){
       std::erase_if(ob.inst,[&](const Item& it){
         V q=travel::inverse(loc).pt(it.p.xyz);
         return fabsf(q.x)<4.12f&&fabsf(q.z)<4.26f&&fabsf(q.y)<2.384f;
       });
   }
   travel::Set site(c);Stage close;
   altair::play(c,close,t,m);
   removePrefix({"d31_skyline","d31_roof"});
   c.show("last42_roof");
   T cabin=altair::cabin();
   // 两扇实门在前景自然遮住人物，门完全锁紧后再撤掉已不可见的舱内原画。
   if(t<232.61f)c.show("~cel#SG0_EV083A!pilot",cabin,V{.613f,3.f,1.f},1,0,0,1,1);
   // 机位、焦点与进舱动作统一由 altair::play 求值。屋面始终在同一个街区。
   if(t>230.207f){
     close.bloom*=1-.762f*sm(229.584f,230.606f,t)*(1-sm(231.77f,232.527f,t));close.bloom+=.059f*altair::ignition(t);
     close.aimShadow=mix(close.aimShadow,cabin.pt({0,2.391f,1.311f}),sm(230.24f,230.763f,t)*(1-sm(232.251f,233.051f,t)));
   }
   site.pose(close,loc);
   // The same pylons are visible below the revolving beacons. The angle
   // opens first. The descent and final move toward the battery follow.
   if(t<227.211f){s=town;return;}
   if(t<228.36f){
      s=close;
      float x=ramp(227.373f,228.241f,t);
      s.cam(loc.pt({2.54f-1.52f*x,4.76f-x*.73f,9.44f-x*.94f}),
            loc.pt({0,2.24f,1.13f}),37.64f,-.39f,.003f);
      s.sky=town.sky;s.horizon=town.horizon;s.aimShadow=loc.p;
      s.sun=unit(mix(s.sun,town.sun,.355f));s.span=15.79f;s.depth=.017f;return;
   }
   Stage mount=close;
   float d=sm(227.441f,228.69f,t);
   mount.cam(loc.pt(V{2.04f,.0f+9.155f,10.129f}+V{-1.17f,-4.217f,-4.263f}*d),
             loc.pt({.014f,2.022f,1.006f}),47.9f-3.9f*d,7.61f-5.74f*d,.007f);
   mount.sky=town.sky;mount.horizon=town.horizon;mount.aimShadow=loc.p;
   mount.sun=unit(mix(mount.sun,town.sun,.455f));mount.span=15.79f;mount.depth=.022f;
   if(t<228.396f)s=travel::track(town,mount,ramp(227.213f,228.391f,t),V{3.514f,-.241f,2.865f},-5.122f,-.047f);
   else s=travel::track(mount,close,powf(ramp(228.396f,229.279f,t),.793f),loc.v({-.143f,.183f,.041f}),-2.441f,.013f);
 }
