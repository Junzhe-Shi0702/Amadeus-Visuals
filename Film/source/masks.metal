struct JoinUniform{float4 control,anchor,hue;};
// A translating edge, a growing aperture, and a line-by-line readout. Opaque at both ends.
kernel void cutComposite(texture2d<float> back[[texture(0)]],texture2d<float> next[[texture(1)]],
   texture2d<float> tex[[texture(2)]],texture2d<float,access::write> dst[[texture(3)]],
   constant JoinUniform& u[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
    float2 dim=float2(dst.get_width(),dst.get_height());
    if(any(xy>=uint2(dim)))return;
    float2 pos=(float2(xy)+.5)/dim;
    float q=u.control.x;
    float p=q*q*(3.-2.*q);
    float2 uv=(pos-u.anchor.xy)*float2(u.anchor.w,1.);
    float g=0.,e=0.;
    float m=u.control.y;
    float2 v=float2(.01,.0);
    if(m<1.5){
        g=uv.x+.07*sin(uv.y*3.)+u.anchor.z*uv.y-1.14+2.28*p;
        v=float2(.026,.014);
        e=.29*exp2(-abs(g+.037)*160.)+.21*exp2(-abs(g-.068)*49.);
    }else if(m<2.5){
        float r=length(uv);
        g=-r+1.108*p-.021;
        v=uv*.098;
        e=.39*exp2(-abs(g-.029)*202.)+.29*exp2(-abs(g-.07)*127.);
    }else{
        float band=floor(pos.y*19.);
        float random=hash(float2(band,u.anchor.z));
        g=.82*uv.x+.376*(random-.5)+.18*(hash(float2(floor(pos.y*107.),1.))-.5)-1.12+2.24*p;
        v=float2(.035*(.5+random),0.);
        e=.22*exp2(-abs(g)*18.)*smoothstep(.5,.9,random);
    }
    float k=exp2(-abs(g)*11.);
    float3 c=g<0.?sample3(back,pos-v*k*.37,v*(k*.13)):sample3(next,pos+v*k*.41,v*(k*.13));
    float stroke=exp2(-abs(g)*440.);
    c=mix(c,sqrt(u.hue.rgb),.71*stroke)+e*sqrt(u.hue.rgb);
    dst.write(float4(saturate(c),1.),xy);
}
