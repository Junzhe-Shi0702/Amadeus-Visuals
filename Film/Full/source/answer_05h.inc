// 站在显示器前，以屏上的落点和所在高度选择景别。
// 改变机位时，两个听众与屏幕仍保持各自的物距和遮挡。
namespace answer05h {
inline void monitor(Stage& s,V eye,float x,float y,float height,float bank=0){
    V aim=display().pt({x,y,.017f});
    s.cam(eye,aim,2*atanf(.5f*height/len(eye-aim))/deg,bank,.00267f);
}
inline void compose(Stage& s,float t,int f){
    if(f>=5055&&f<5126){
        // 档案上的姓名和证件对切，再横移一次把两个名字并排放进画面。
        T card=idcard();
        float pass=ease(ramp(84.25f,84.755f,t)),pair=sm(84.76f,85.27f,t);
        V aim=card.pt({.027f-.034f*pass-.62f*pair,.022f+.019f*pair,.018f});
        V eye=aim+card.v({-.054f-.062f*pair,-.285f-.22f*pair,.782f+.18f*pass+1.395f*pair});
        s.up=card.y;s.cam(eye,aim,32.2f,.71f-4.24f*pass-6.19f*pair,.00164f);
    }else if(f>=5126&&f<5238){
        // 听到第一个「あの」才从冈部耳边让出屏幕。
        float face=ease(ramp(85.43f,86.1f,t)),turn=sm(86.108f,87.29f,t);
        monitor(s,V{-1.381f+.36f*face+.88f*turn,3.96f,10.316f-.397f*face+.536f*turn},
                -1.375f+.314f*face+.818f*turn,.189f-.132f*turn,2.2f+.12f*face+.682f*turn,-2.3f+2.f*face);
    }else if(f>=5238&&f<5341){
        // 第二个「あの」从另一侧掠过，沿着两道视线落到同一块屏幕。
        float pass=ease(ramp(87.3f,87.966f,t)),back=ramp(88.12f,89.004f,t);
        Stage over=s;
        monitor(over,V{.783f-.494f*pass,3.742f+.148f*pass,10.482f+.37f*pass},
                .694f-.428f*pass,.232f+.153f*pass,2.481f+.317f*pass,1.78f-1.331f*pass);
        s=travel::track(over,s,back,O);
    }
    // 叫出名字之后保持这一条连续的原始摄影轨。光束跟随屏上人像的眼位延伸。
}
// 两台设备上的包络来自同一份档案。按原有次序采样，抵达时不再循环播放。
inline float sample(int i){
    float u=i/140.f;
    float form=pulse(u,.27f,.071f)+.733f*pulse(u,.448f,.043f)+.877f*pulse(u,.671f,.131f);
    return .021f+(.134f+.719f*form)*(.151f+.849f*rnd(141+i));
}
inline void connect(Cast& c,float t,int f){
    if(f<5126||f>=5329)return;
    T d=display();
    float left=.24f*sm(85.43f,85.76f,t)+.21f*sm(85.76f,86.115f,t)+.55f*sm(86.115f,86.78f,t);
    float right=.32f*sm(87.3f,87.635f,t)+.68f*sm(87.635f,88.31f,t);
    float clear=sm(88.31f,88.815f,t);
    for(int i=0;i<=140;++i){
        float u=i/140.f;
        float front=u<.5f?1.057f*left-2*u:1.057f*right-2*(1-u);
        float trace=sm(-.01f,.043f,front)*(1-sm(fabsf(u-.5f),fabsf(u-.5f)+.41f,clear));
        if(trace<=.001f)continue;
        float tip=pulse(front,.058f,.068f);
        V ink=mix(aqua(),rust(),tip);
        c.show("~vc40_pixel",d*P(-1.73f+3.46f*u,-.576f,.012f)*S(.016f,.011f+.551f*sample(i)*trace,1),
               ink,(.633f+1.49f*tip)*trace);
    }
    float write=.608f*sm(85.641f,86.115f,t)+.392f*sm(86.115f,86.615f,t);
    if(write>.005f&&clear<.999f){
        constexpr float w=1.362f;
        cel::ink(c,d*P(.5f*w*(write-1),.175f,.014f),w*write,w*294/424,"Amadeus_原标记",
                 0,0,write,1,1.217f,0,1-clear);
    }
}
// 两侧中频起音带动原有的数据行。重音才换视点，屏幕中心留给人物。
inline void strings(Cast& c,float t,int f){
    if(f<5370||f>=5868)return;
    struct Stroke {float time,side,force;};
    constexpr Stroke strums[]={
        {89.5f,-1,.48f},{90.f,1,.59f},{90.485f,-1,.69f},
        {91.025f,-1,.97f},{91.35f,-1,.62f},{91.72f,-1,.85f},{92.035f,1,.6f},
        {92.395f,1,.82f},{92.715f,-1,.66f},{93.215f,1,.67f},{93.41f,-1,.59f},
        {93.57f,-1,.88f},{93.835f,1,.83f},{93.915f,-1,1.f},{94.075f,-1,.87f},
        {94.405f,-1,.65f},{94.58f,1,.53f},{94.92f,-1,.58f},{95.43f,1,.59f},
        {95.6f,-1,.57f},{96.105f,-1,.79f},{96.32f,1,.78f},
        {96.615f,1,.96f},{96.95f,1,.86f},{97.11f,-1,.68f},{97.285f,1,.82f}
    };
    T d=display();
    auto sound=envelope::get(t);
    for(auto q:strums){
        float u=(t-q.time)/.38f;
        if(u<0||u>1)continue;
        V color=q.time<94.2f?rust():aqua();
        float energy=(.78f+.34f*sound.held)*q.force*(1-sm(.53f,1,u));
        for(int i=0;i<32;++i){
            float row=i/31.f;
            float pos=q.side<0?row:1-row;
            float head=u-pos*.73f;
            if(head<-.021f||head>.27f)continue;
            float a=energy*expf(-std::max(head,0.f)*12.2f);
            float h=1.196f-.0792f*i;
            float w=.198f+.879f*rnd(i+(q.side>0?432:713));
            c.show("~vc40_pixel",d*P(q.side*(2.343f-.5f*w),h,.009f)*S(w,.013f,1),color,a);
        }
    }
}
}
