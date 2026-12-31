 Stage asset(int k,int angle){
    c.reset(); Stage s=bench();s.aperture=.002f;s.bloom=.083f;s.depth=.011f;
    const bool side=angle==1,detail=angle==2;
    float a=detail?.77f:(side?.21f:.61f);
    auto frame=[&](V eye,V aim,float height,float roll=0){
       float f=2.f*atanf(height/(2*len(eye-aim)))/deg;
       s.cam(eye,aim,f,roll,.002f);
    };
    auto view=[&](V from,V to,float height,V close,V point,float crop){
       if(detail)frame(close,point,crop,-6);
       else if(side)frame(RY(.784f).v(from-to)+to+Y*.86f,to,height*1.28f,4);
       else frame(from,to,height,-3);
    };
    if(k==1){
      s=vault();s.other.y=1;s.bloom=.088;waveform::render(c,{},.39f,.34f);
      if(side)frame(V{-.53,-5.97,4.02},O,5.21f,6);
      else if(detail)frame(V{.12,-1.65,2.96},V{-.61,-.06,.04},1.97,-14);
      else frame(Z*8,O,5.31f);
    }else if(k==2){
      s=winter(.47f,.21f);s.other.y=1;s.other.z=0;s.span=8.6;
      waveform::skyPlates(c,{},detail?.14f:side?0.f:.19f,0);
      if(side)frame(V{6.57f,1.66f,6.14f},O,7.26f,-11);
      else if(detail)frame(V{2.91,-1.07,2.91},V{-.2f,.74f,.46f},1.68f,10);
      else frame(Z*8,O,6.44f);
    }else if(k==3){
      mobile::phone(c,{},.482f,detail?1:0,false,waveform::wave(39.47f),detail?3:0);correspondence::info(c,{},detail?1:0);
      if(side)frame(V{5.33,2.86,-6.98},O,7.42,-17);
      else if(detail)frame(V{2,2.9,3.21},V{.34,2.15,.23},1.5,-8);
      else frame(V{2.09,1.68,9.684},O,6.73f,-13);
    }else if(k==4){
      mobile::lens(c,{},side?.331f:.94f,.513f);s.other.y=1;
      if(side)frame(V{2.23,2.05,-7.32},O,6.24f,-12);
      else if(detail)frame(V{1.25,1.46,.57},V{.514,.62,-2.05},1.48f,-15);
      else frame(V{6.48,2.7,5.23},O,6.85f,-13);
    }else if(k==5){
      lab::scope(c,{},31.14,.92f,.78f,a);
      view(V{2.73,1.71,10.81},V{0,-.12,-.18},6.18,V{3.14f,1.19f,3.18f},V{2.41,.376,1.06},2.322);
    }else if(k==6){
      s=vault();flow::signal(c,{},a,.46f);s.other.y=1;
      if(detail){V q=flow::wireAt(.508f,1);frame(q+flow::axle(.508f,1).v(V{.56f,.53f,-.24f}),q,.705f,7);}
      else frame(side?V{-12.2f,6.2f,1}:V{13.4f,4.41f,3.52f},V{0,.116,-3.98},10.9f,-6);
    }else if(k==7){
      lab::relay(c,{},detail?.488f:side?1.f:.141f,.91f);
      if(detail){V j=lab::tip(.488f);frame(j+V{1.6,1.4,2.29},j+Z*.43f,2.16f,5);}
      else frame(side?V{-7.63,3.6,9.5}:V{5.69,5.90,9.95},V{0,-.22,.704},8.5f,-4);
    }else if(k==8){
      lab::dates(c,{},side?.24f:1.f);
      if(side)frame(V{5.39,1.55,-8.02},O,6.95,-9);
      else if(detail)frame(V{-3.38f,.28f,4.161f},V{-1.47f,-.373f,.286f},2.29,-10);
      else frame(V{-1.24,1.02,9},O,5.65f,-3);
    }else if(k==9){
      s=winter(.19f,.107f);city(c,{},72.345f,.92f);
      if(side)sunOnCity(s,V{-27,65,-93},V{18,8,-38},56,4);
      else if(detail)sunOnCity(s,V{-1.13,-4.22,.66},V{-4.751,-4.58,-8.54},41,-2);
      else sunOnCity(s,roof::fly(.072f),V{.08f,1.23f,-9.62f},63,-7);
    }else if(k==10){
      s.other.w=1;terminal::computer(c,{},.82,1);terminal::text(c,{},1,.86f);
      view(V{-.7,.19,8.21},O,3.01f,V{1.61f,.23f,.704f},V{1.21f,-.051f,-.068f},.661f);
    }else if(k==11){
      s=vault();flow::grains(c,{},side?.318f:.51f,.61f,2524);
      view(V{1.69,.24,11.54},O,8.11,V{1.63f,1.1f,2.1f},V{.08f,.24f,1.2f},1.23f);
    }else if(k==12){
      s=winter(detail?.99f:side?.05f:.464f,side?.43f:.11f);s.other.z=0;
      c.show("t12_atmosphere",P(0,0,-1.16f)*S(1.27f));
      frame(V{0,.19f,7.8f},O,5.5f,0);
    }else if(k==13){
      terminal::computer(c,room::terminalRig(),.18f,1);room::set(c,{},.6f,.81f);labLight(s,.76f);
      if(side)frame(V{-4.88,5.23,-8.56},V{.13f,3.81f,-2.38f},7.53f);
      else if(detail)frame(V{2.27f,1.81f,3.91f},V{.49f,.774f,1.76f},1.78f,-7);
      else frame(V{4.61,6.27,14.51},V{0,3.014,-.12},9.52,-2);
    }else if(k==14){
      micro::pcb(c,{},.655f);
      if(side)frame(V{3.22,3.827,-11.48},O,7.f,4);
      else if(detail)frame(V{-2.68f,-1.217f,1.44f},micro::hole,1.54f,-7);
      else frame(V{3,-4.4,11},V{.17f,0,.21f},7.39,-5);
    }else if(k==15){
      micro::package(c,{},side?.03f:1.f,.61f);
      s.point(1,V{1.4f,-2.4f,4.9f},rgb(0xfff2dc)*4.6f,2.9f);
      if(side)frame(V{-4.11,-3.79,12.56},V{0,0,.581},9.1f,6);
      else if(detail)frame(V{-2.22,-1.164,2.362},V{-1.339,-.218,.748},1.96f,-11);
      else frame(V{2.1,-5.6,14},V{0,1.53,1.8},11.89,-3);
    }else if(k==16){
      micro::fet(c,{},side?.032f:.821f);
      view(V{2,2,12},V{0,0,-1.12},6.47f,V{1.44,1.84,2.32},V{.34,.37,-.1},2.f);
    }else if(k==17){
      s=vault();s.other.y=1;infer::sample(c,{},a,.718f);
      V q=infer::samplePoint(1,infer::scanAt(a),a);
      view(V{1.1,1.5,9.5},O,5.92f,q+V{-.89,.41,1.25},q,1.54f);
    }else if(k==18){
      s=vault();s.other.y=1;infer::network(c,{},a,.65f);
      V q=infer::follow(a);view(V{-2.7,-.17,9.65},O,5.846f,q+V{-1,.36,1},q,1.3f);
    }else if(k==19){
      s=vault();s.other.y=1;infer::attention(c,{},.895f,.76f);V q=infer::readout(.895f);
      view(V{1.5,.756,10.21},O,6.24f,q+V{-1.58,.725,1.45},q,1.73f);
    }else if(k==20){
      s=vault();causality::clocks(c,{},a,.58f);
      V q=causality::photon(true,a*10.f);view(causality::clockEye(a),causality::clockAim(a),6.76f,q+V{-.871f,1.067f,1.83f},q,1.986f);
    }else if(k==21){
      s=vault();causality::cones(c,{},a,.75f);
      view(causality::coneEye(a),O,11.93f,V{-1.47f,1.09f,3.63f},O,3.72f);
    }else if(k==22){
      s=vault();s.skyMode=3;s.ages={a,side?.24f:detail?.658f:.395f,0,0};s.sky=rgb(0x020612);s.accent=rgb(0x455a9a);
      frame(V{0,0,7},O,6.01f);c.show("t22_orbits",RZ(.257f)*S(s.ages.y*2.41f),W*.26f,.06f);
      if(angle==3)c.show("t22_shadow",RZ(.257f)*S(s.ages.y*2.41f));
    }else if(k==23){
      s=vault();causality::paths(c,{},a,.601f);
      s.cam(causality::pathEye(a),causality::pathAim(a),63,-10,.003f);
      if(side)s.cam(V{16,10,-4},V{0,0,-17},59,8,.005f);
    }else if(k==24){
      flow::record(c,{},side?.89f:.16f,.49f);
      correspondence::memory(c,{},!side);view(V{-.74,.55,9.56},O,5.31f,V{2.2,-.1,2.57},V{1.23,0,1.14},1.27f);
    }else if(k==25){
      s.other.y=1;discharge::show(c,{},1,.397f);s.point(2,V{0,.28f,1.77f},waveform::heat*.56f,2.19f);
      if(side)frame(V{6.23,2.47,4.19},V{.35,-.23,0},6.83f,6);
      else if(detail)frame(V{3.07f,.87f,2.85f},V{1.16f,-.014f,.134f},2.23f,-3);
      else frame(V{.77f,.58f,9.1f},V{0,-.334f,0},5.41f,-2);
    }else throw std::runtime_error("没有这项模型");
    return s;
 }
