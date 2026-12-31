kernel void lensPass(texture2d<float> src[[texture(0)]],texture2d<float,access::read_write> accum[[texture(1)]],depth2d<float> sh[[texture(2)]],
                     constant Frame& f[[buffer(0)]],constant float4& sampling[[buffer(1)]],uint2 xy[[thread_position_in_grid]]){
    if(any(xy>=uint2(f.res.xy)))return;
    float2 uv=(float2(xy)+.5)*f.res.zw;
    float4 c=src.read(xy);
    float z=c.w,focus=f.lens.x;
    float coc=min(.023,abs(1.-focus/z)*f.lens.y);
    float2 px=float2(f.res.y*f.res.z,1.);
    float3 color=c.xyz;
    float ao=0,seed=noise(float2(xy)+sampling.z*4.);
    float2 vec=float2(cos(seed*TAU),sin(seed*TAU));
    float2x2 rotate=float2x2(float2(-.73737,.67549),float2(-.67549,-.73737));
    if(z<410){
        for(int i=0;i<7;i++){
            vec=rotate*vec;
            float d=src.sample(clampS,uv+px*vec*(.0014+float(i)*.0019)).w;
            float q=(z-d)/max(.05,z);
            ao+=smoothstep(.0004,.009,q)*(1.-smoothstep(.029,.14,q));
        }
    }
    if(coc*f.res.y>.61){
        float wt=1.;
        int count=int(sampling.w);
        for(int i=0;i<count;i++){
            float r=sqrt((float(i)+.42)/float(count));
            vec=rotate*vec;
            float4 h=src.sample(clampS,uv+vec*px*coc*r);
            float w=1.-smoothstep(.024,.14,(z-h.a)/z)*(1.-smoothstep(.13,.68,abs(1.-focus/h.a)));
            float k=w*(1.+.19*min(luma(h.rgb),7.));
            color+=k*h.rgb;wt+=k;
        }
        color/=wt;
    }
    color*=1.-min(ao*.061,.36);
    if(f.grade.z>0){
        // 对太阳深度图作短段体积积分，浮尘中的光随廊柱遮挡而断开。
        float2 p=nd(uv);
        float3 rd=ray(p,f);float phase=saturate(dot(rd,f.sun.xyz));
        float span=f.axisZ.w,dist=min(z/max(.25,dot(rd,f.axisZ.xyz)),span*2.9);
        float3 q=(f.light*float4(f.eye.xyz,1.)).xyz;
        float3 step=(f.light*float4(rd*dist/14.,0.)).xyz;
        q+=step*seed;float sum=0;
        for(int i=0;i<14;i++){
            float2 v=st(q.xy);
            float test=sh.sample_compare(shadowS,v,q.z-.00023);
            float edge=smoothstep(.72,.99,max(abs(q.x),abs(q.y)));
            sum+=mix(test,.16,edge);
            q+=step;
        }
        float w=(1.-exp(-dist*f.fog.w))*f.grade.z*(.13+pow(phase,9.)*2.6+.57*phase);
        color+=w*f.key.xyz*sum*.07142857*f.horizon.w;
    }
    float3 outColor=safe(color)*sampling.y;
    if(sampling.x>.5)outColor+=accum.read(xy).rgb;
    accum.write(float4(outColor,1.),xy);
}
kernel void downPass(texture2d<float> src[[texture(0)]],texture2d<float,access::write> dest[[texture(1)]],constant float4& opt[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    uint2 size=uint2(dest.get_width(),dest.get_height());if(any(xy>=size))return;
    float2 uv=(float2(xy)+.5)/float2(size);float2 p=.64/float2(size);
    float3 a=src.sample(clampS,uv).rgb*4.;
    a+=src.sample(clampS,uv+p).rgb+src.sample(clampS,uv-p).rgb;
    a+=src.sample(clampS,uv+float2(p.x,-p.y)).rgb+src.sample(clampS,uv+float2(-p.x,p.y)).rgb;
    a*=.125;
    if(opt.x>0){
        float lum=max(.0001,luma(a));
        a*=.13+.87*smoothstep(.35,1.85,lum);
        a*=min(1.,10./lum);
    }
    dest.write(float4(a,1.),xy);
}
float3 film(float3 c){
    c=max(c,0.);
    return saturate((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14));
}
float3 encode709(float3 x){return select(1.099*pow(max(x,0.),float3(.45))-.099,4.5*x,x<.018);}
float3 sample3(texture2d<float> tex,float2 uv,float2 aberr){
    return float3(tex.sample(clampS,uv+aberr).r,tex.sample(clampS,uv).g,tex.sample(clampS,uv-aberr).b);
}
kernel void finishPass(texture2d<float> src[[texture(0)]],texture2d<float> b1[[texture(1)]],texture2d<float> b2[[texture(2)]],
              texture2d<float> b3[[texture(3)]],texture2d<float> b4[[texture(4)]],texture2d<float> b5[[texture(5)]],texture2d<float> b6[[texture(6)]],
              texture2d<float,access::write> dest[[texture(7)]],texture2d<float> sheet05[[texture(8)]],constant Frame& f[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    if(any(xy>=uint2(f.res.xy)))return;
    float2 o=(float2(xy)+.5)*f.res.zw;
    float2 p=nd(o);
    float r=dot(p,p);
    float t=f.eye.w,g=f.overlay.y;
    float2 uv=o+p*r*.00142*(f.ages.w==5313.?1.-f.ages.x:1.);
    // 两条内景采用直线透视。保留眼睛原画完整的采样坐标。
    if(f.ages.w==5326.)uv=mix(uv,o,saturate(f.ages.z));
    if(f.ages.w==5314.||f.ages.w==5315.){
       float u=f.ages.w==5314.?smoothstep(13562.,13619.,f.ages.z):smoothstep(5504.,5558.,f.ages.z);
       uv=mix(uv,o,u);
    }
    float2 aberr=(uv-.5)*f.fx.y*(.22+r);
    float3 rgb=sample3(src,uv,aberr);
    if(f.overlay.z>.001){
        float2 d=(uv-.5)*f.overlay.z*.045;
        float3 e=rgb;
        for(int j=1;j<=7;j++)e+=src.sample(clampS,uv-float(j)*d*.18).rgb;
        rgb=mix(rgb,e*.125,saturate(f.overlay.z*.76));
    }
    float3 bloom=b1.sample(clampS,uv).rgb*.14+b2.sample(clampS,uv).rgb*.22+b3.sample(clampS,uv).rgb*.31+
            b4.sample(clampS,uv).rgb*.34+b5.sample(clampS,uv).rgb*.42+b6.sample(clampS,uv).rgb*.53;
    float3 streak=0.;
    if(f.fx.x>.002){
        for(int i=-7;i<=7;i++)streak+=b4.sample(clampS,uv+float2(float(i)*.0131,.0)).rgb*(1.-abs(float(i))*.105);
        streak*=.145;
    }
    rgb+=bloom*f.lens.w+streak*f.fx.x;
    float v=1.-smoothstep(.21,1.93,r)*f.fx.z;
    rgb*=v*f.lens.z;
    rgb+=f.overlay.w*(.13+.28*bloom+.12*f.key.xyz)*(1.-.36*r);
    if(f.ages.w==5233.)rgb=codaPrint(rgb,o,t);
    float lum=luma(rgb);
    rgb=mix(float3(lum),rgb,f.grade.y);
    float peak=max(max(rgb.r,rgb.g),rgb.b);
    if(f.special.w<.5){
        // 只压高亮，不把白色辉光染到邻近的暗部。
        rgb=mix(rgb,float3(peak),.173*smoothstep(4.7,18.,peak));
        float rad=max(0.,luma(rgb)-.481);
        rgb*=1./(1.+.19*rad);
    }else rgb=mix(rgb,float3(peak),.34*smoothstep(3.,16.,peak));
    rgb=film(rgb*.88);
    rgb=mix(rgb,float3(luma(rgb)),f.curve.x);
    float grain=(noise(float2(xy)+floor(t*60.)*float2(5.7,1.931))-.5);
    float3 c=encode709(rgb);
    c=(c-.4)*f.grade.x+.4;
    if(f.special.x>.001){
        // A brief reprographic exposure uses real surfaces for the cut.
        float l=sqrt(saturate(luma(c)));
        float2 step=float2(1.45*f.res.z,0.);
        float3 neighbor=src.sample(clampS,uv+step).rgb;
        float edge=saturate(1.84*abs(luma(neighbor)-luma(src.sample(clampS,uv-step).rgb)));
        float2 h=float2(dot(uv,float2(.87,-.50)),dot(uv,float2(.50,.87)))*float2(264,144);
        float grainDot=length(fract(h)-.5);
        float screen=.067*(.5-smoothstep(.04,.55,grainDot));
        float3 low=float3(.04,.067,.125),paper=float3(.971,.934,.797);
        float3 blood=float3(.906,.118,.109),turq=float3(.087,.684,.714);
        float3 mid=f.drums.x>0.?blood:turq;
        float k=l+screen;
        float3 ink=mix(low,mid,smoothstep(.405,.446,k));
        ink=mix(ink,paper,smoothstep(.682,.731,k));
        ink=mix(ink,low,edge*.59);
        c=mix(c,ink,min(.58,f.special.x*.64));
    }
    c+=grain*f.fx.w*(.010+.009*(1.-luma(c)));
    if(f.curve.y>.001){
        float a=smoothstep(f.curve.y-.0025,f.curve.y+.0025,min(o.y,1.-o.y));c*=a;
    }
    dest.write(float4(saturate(grade05(c*f.grade.w,o,t,f.res.w,sheet05)),1.),xy);
}
