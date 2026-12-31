#include <metal_stdlib>
using namespace metal;
constant float PI=3.14159265359,TAU=6.28318530718;
struct Frame{
    float4x4 vp,light;
    float4 eye,axisX,axisY,axisZ;
    float4 sun,sky,horizon,fog,accent,key;
    float4 lamp[3],radiance[3];
    float4 lens,fx,grade,dir,overlay,beat,curve,res,special,drums,ages,glow;
};
struct Vertex{float4 p,n,c,m;};
struct Item{float4 x,y,z,p,tint,extra;};
struct Interp{
    float4 position [[position]];
    float3 world;
    float3 normal;
    float2 uv;
    float3 local;
    float4 color [[flat]];
    float4 mat [[flat]];
    float4 extra [[flat]];
};
constexpr sampler wrapS(coord::normalized,address::repeat,filter::linear,mip_filter::linear);
constexpr sampler clampS(coord::normalized,address::clamp_to_edge,filter::linear);
constexpr sampler shadowS(coord::normalized,address::clamp_to_edge,filter::linear,compare_func::less_equal);
float sq(float x){return x*x;}
float p4(float x){return sq(sq(x));}
float p5(float x){return p4(x)*x;}
float luma(float3 x){return dot(x,float3(.2126,.7152,.0722));}
float2 nd(float2 uv){return (uv-.5)*float2(2.,-2.);}
float2 st(float2 p){return p*float2(.5,-.5)+.5;}
float noise(float2 p){return fract(52.982*fract(dot(p,float2(.06711056,.00583715))));}
float hash(float2 v){float3 x=fract(v.xyx*float3(.1031,.1030,.0973));x+=dot(x,x.yzx+33.33);return fract((x.x+x.y)*x.z);}
float3 ray(float2 p,constant Frame& f){return normalize(f.axisZ.xyz+p.x*f.axisX.w*f.axisX.xyz+p.y*f.axisY.w*f.axisY.xyz);}
float3 safe(float3 x){return select(float3(0),clamp(x,0.f,90.f),isfinite(x));}
float ns(texture2d<float> tex,float2 p){return tex.sample(wrapS,p,level(0)).r;}
float fbm(texture2d<float> tex,float2 p){
    float2x2 rot=float2x2(float2(1.616,1.212),float2(-1.212,1.616));
    float k=.52*ns(tex,p);
    p=rot*p+.32;k+=.26*ns(tex,p);
    p=rot*p-.28;k+=.133*ns(tex,p);
    p=rot*p-.28;k+=.066*ns(tex,p);
    return k+.033*ns(tex,rot*p);
}
float triNoise(texture2d<float> tex,float3 p){
    return ns(tex,p.xy+float2(.43,-.23)*p.z)*.61+ns(tex,p.zy+float2(.2,.8)*p.x)*.39;
}
vertex float4 shadowVertex(uint iv [[vertex_id]],uint ii [[instance_id]],const device Vertex *vs [[buffer(0)]],const device Item *items [[buffer(1)]],constant Frame& f [[buffer(2)]]){
    Item a=items[ii];
    float3 p=vs[iv].p.xyz;

    return f.light*float4(a.x.xyz*p.x+a.y.xyz*p.y+a.z.xyz*p.z+a.p.xyz,1);
}
vertex Interp mainVertex(uint iv [[vertex_id]],uint ii [[instance_id]],const device Vertex *vs [[buffer(0)]],const device Item *items [[buffer(1)]],constant Frame& f [[buffer(2)]]){
    Vertex v=vs[iv];Item a=items[ii];
    float3x3 b=float3x3(a.x.xyz,a.y.xyz,a.z.xyz);
    float3x3 inv=float3x3(cross(b[1],b[2]),cross(b[2],b[0]),cross(b[0],b[1]));
    float3 pt=v.p.xyz;
    float3 n=v.n.xyz;
    float3 p=b*pt+a.p.xyz;
    Interp o;
    o.position=f.vp*float4(p,1);
    o.world=p;o.local=v.p.xyz;
    o.normal=normalize(inv*n)*sign(dot(cross(b[0],b[1]),b[2]));
    o.uv=float2(v.p.w,v.n.w);o.color=v.c;o.mat=v.m;
    o.color.xyz*=a.tint.xyz;o.mat.z*=a.tint.w;o.extra=a.extra;
    return o;
}
struct SkyV{float4 position [[position]];float2 clip;};
vertex SkyV skyVertex(uint iv[[vertex_id]]){
    float2 v=float2(iv==1?3.:-1.,iv==2?3.:-1.);
    return {float4(v,1,1),v};
}
float shadowAt(float3 p,float3 n,float sunDot,depth2d<float> sh,constant Frame& f){
    float3 coord=(f.light*float4(p+n*(f.axisZ.w*.00067),1)).xyz;
    float2 uv=st(coord.xy);float fade=smoothstep(.88,1.,max(abs(coord.x),abs(coord.y)));
    if(fade>.999||coord.z<=0||coord.z>=1.)return 1;
    float depth=coord.z-(.000066+.000083*(1.-sunDot));
    float h=1.18/float(sh.get_width());
    float lit=sh.sample_compare(shadowS,uv+float2(h,h*.3),depth)+sh.sample_compare(shadowS,uv+float2(-h,-h*.3),depth)+
        sh.sample_compare(shadowS,uv+float2(h*.3,-h),depth)+sh.sample_compare(shadowS,uv+float2(-h*.3,h),depth);
    return mix(.16+.21*lit,1.,fade);
}
// 解析反射环境。侧窗和高处的窄条天光分开，以保留小金属件的明暗边缘。
float3 envReflection(float3 r,float rough,constant Frame& f){
    float3 a=f.sky.xyz,b=f.horizon.xyz,k=f.key.xyz;
    float v=rough*.25;
    float band=1.-smoothstep(.02,.063+v,abs(r.y-.24));
    float sides=smoothstep(.5,.85,abs(r.x));
    float tube=1.-smoothstep(.01,.045+v*.53,abs(dot(r,normalize(float3(.4,-.34,.78)))-.35));
    float3 base=mix(a*.33,b*.6,saturate(1.-abs(r.y-.18)*1.6));
    float win=smoothstep(.41,.9,r.y)*(.52+.48*sides);
    float3 e=base+.36*k*win+mix(b,k,.65)*band*(.3+1.35*sides)+(.4*k+.6*f.accent.xyz)*tube*1.45;
    return e*(.26+f.sky.w*.74);
}
float3 directBRDF(float3 l,float3 v,float3 n,float3 kd,float3 f0,float r,float nv){
    float nl=saturate(dot(n,l));
    float3 h=normalize(v+l);
    float nh=saturate(dot(n,h)),vh=saturate(dot(v,h));
    float a2=max(.0007,p4(r));float D=a2/(PI*sq(nh*nh*(a2-1.)+1.));
    float g=.5/max(.0001,nl*sqrt(nv*nv*(1.-a2)+a2)+nv*sqrt(nl*nl*(1.-a2)+a2));
    float3 spec=f0+(1.-f0)*p5(1.-vh);
    return (kd*.31831+spec*min(D*g,31.))*nl;
}
float3 irisColor(float x){return .52+.48*cos(TAU*(float3(.0,.33,.67)+x));}
float vein(float x,float w){return 1.-smoothstep(w,w+max(fwidth(x),.002),abs(x));}

// The sky is projected into world space. Separately advected, oblique cloud decks
// cut the sunlight. The same sky becomes one of the glass exposures.
float3 winterSky(float3 r,constant Frame& f,texture2d<float> tex){
    float t=f.eye.w;
    float a=max(0.,r.y+.11);
    float yaw=atan2(r.x,-r.z);
    float2 q=float2(yaw*.31,r.y*.94);
    float2 s=r.xz/(.17+abs(r.y+.025))*.051+float2(.32+t*.00028,.07);
    float3 high=f.sky.xyz, low=f.horizon.xyz;
    float3 bg=mix(low,high,saturate(pow(a*1.7,.67)));
    float mu=saturate(dot(r,f.sun.xyz)),halo=f.horizon.w;
    float n=fbm(tex,s+float2(.12,.03));
    float fuz=fbm(tex,s*2.8-float2(t*.0012,.5));
    float cirrus=fbm(tex,q*float2(1.28,2.63)+.08*n+float2(.14,t*.00034));
    float cov=smoothstep(.38,.685,n*.76+fuz*.24+.08*cirrus)*smoothstep(-.12,.014,r.y);
    float shadow=smoothstep(.38,.71,fbm(tex,s+.015*f.sun.xz));
    float rim=saturate((cov-shadow)*2.57);
    float3 whiteLight=mix(float3(.61,.79,1.),f.key.xyz,.65);
    float3 cloud=mix(high*.42+low*.22,.61*whiteLight+.16*low,saturate(.29+fuz-1.07*shadow));
    cloud+=rim*(.3+mu*mu*1.31)*f.key.xyz*halo;
    bg+=smoothstep(.51,.76,cirrus)*(.23*low+.07*whiteLight)*f.key.w;
    bg=mix(bg,cloud,cov*.92*f.key.w);
    bg+=f.key.xyz*halo*(.29*pow(mu,6.)+1.18*pow(mu,46.)+2.5*pow(mu,309.)+
                    9.2*smoothstep(.99981,.999925,mu))*(1.-.93*cov);
    float horizon=exp2(-abs(r.y+.017)*18.);
    bg+=low*horizon*(.17+.34*mu);
    return mix(f.fog.xyz*.42,bg,smoothstep(-.245,-.019,r.y));
}
float3 specks(float2 x,texture2d<float> tex){
    float2 tile=floor(x);
    float u=hash(tile),v=hash(tile+84.2);
    float r=length(fract(x)-float2(.5+.27*cos(TAU*v),.5+.27*sin(TAU*v)));
    return float3(.68+.32*v,.72+.28*v,1.)*smoothstep(.905,1.,u)*exp(-r*r*(410.-201.*v))*3.8;
}
// A lensed disc image around a dark shadow. This is an optical illustration.
float3 well(float2 p,constant Frame& f,texture2d<float> tex){
    float T=f.eye.w;
    float k=f.ages.x, size=max(.04,f.ages.y);
    p=p*float2(f.res.x/f.res.y,1.)-f.ages.zw;
    float b=.165+.15*k;
    p=float2(dot(p,float2(cos(b),sin(b))),dot(p,float2(-sin(b),cos(b))))/size;
    float len=max(.0001,length(p)),ang=atan2(p.y,p.x);
    float2 pushed=p-1.13*p/(.013+len*len);
    float2 u=pushed*.018+float2(.17,.19);
    float dust=fbm(tex,u);
    float3 col=(f.sky.xyz+.091*f.accent.xyz)*dust*dust
        +(.12+1.44*dust*dust)*specks(pushed*12.,tex)+.168*specks(pushed*36.,tex);
    float orbits=exp2(-8.*abs(len-1.046));
    float thickness=.092+.082*smoothstep(1.,4.,abs(p.x));
    float grad=.23+.74*smoothstep(-2.5,1.4,-p.x);
    float3 blue=float3(.244,.689,.94),orange=float3(1.36,.365,.127);
    float3 base=mix(blue,orange,smoothstep(-1.84,.56,-p.x));
    float arc=sqrt(max(0.,1.-.49*p.x*p.x));
    float warp=1.22*arc+.33*exp2(-1.07*p.x*p.x);
    float upper=(p.y-warp*.916)/(.125+arc*.291);
    float lower=(p.y+warp*.67)/(.069+.061*arc);
    float straight=(p.y+.174-.032*abs(p.x))/thickness;
    float lines=0.;
    for(int i=0;i<3;i++){
        float q=i==0?upper:(i==1?lower:straight);
        float s=i==0?1.12:(i==1?.49:1.);
        float x=length(float2(p.x*.36,q*.094));
        float n=fbm(tex,float2((ang-T*.54)*.026+x*.067,q*.088+.42*x));
        float fil=.18+.82*pow(saturate(n+.24),3.);
        float core=(.15*exp(-abs(q)*.31)+.91*exp(-q*q*1.9)+.22*exp(-q*q*.29))*fil;
        lines+=core*s*(i==2?1.:smoothstep(.0,.19,arc));
    }
    float arm=pow(saturate(1.-abs(len-1.02)),8.);
    col+=base*grad*lines*(.45+2.19/(.127+len))*(1.+orbits*.7);
    col+=mix(base,f.key.xyz,.47)*(.06/(.032+abs(len-1.012))+.59*arm)*(.45+.65*grad);
    col*=smoothstep(.955,.991,len);
    col+=float3(1.,.81,.65)*exp2(-abs(len-.995)*172.)*2.62;
    return col;
}
fragment half4 skyFragment(SkyV v[[stage_in]],constant Frame& f[[buffer(2)]],texture2d<float> tex[[texture(1)]]){
    float3 r=ray(v.clip,f);
    float2 uv=st(v.clip);
    float3 b;
    if(f.accent.w>2.5)b=well(v.clip,f,tex);
    else if(f.accent.w>.5 && f.accent.w<1.5)b=winterSky(r,f,tex);
    else{
        float2 u=float2(atan2(r.x,-r.z),r.y);
        float wr=fbm(tex,u*.098+float2(.78,.12));
        float k=dot(v.clip-float2(-.38,.17),v.clip-float2(-.38,.17));
        b=mix(f.sky.xyz*.43,f.horizon.xyz,exp(-k*1.75)*(.59+.51*wr));
        if(f.accent.w>1.5){
            float grain=fbm(tex,u*.119+.16);
            float gas=pow(saturate((grain-.205)*1.31),3.);
            b+=gas*f.accent.xyz*.19;
            b+=specks(u*49.,tex)*(.14+.35*gas)+specks(u*97.,tex)*.085;
        }
    }
    return half4(half3(safe(b)),half(500));
}
fragment half4 mainFragment(Interp v[[stage_in]],constant Frame& f[[buffer(2)]],
 depth2d<float> sh[[texture(0)]],texture2d<float> tex[[texture(1)]],texture2d<float> background[[texture(2)]]){
    float3 p=v.world, cp=f.eye.xyz-p;float dist=max(.0001,length(cp));float3 V=cp/dist;
    float3 N=normalize(v.normal);if(dot(V,N)<0.)N=-N;
    float nv=saturate(dot(N,V)),sn=saturate(dot(N,f.sun.xyz));
    float3 R=reflect(-V,N);float fres=p5(1.-nv);
    float3 a=v.color.xyz;int type=int(v.color.w+.25);
    float rough=clamp(v.mat.x,.075,.99),metal=saturate(v.mat.y),emit=max(v.mat.z,0.);
    float2 screen=v.position.xy*f.res.zw;
    float3 u=v.local;
    float3 pattern=u+u.yzx*.376;
    float micro=triNoise(tex,pattern*.87)-.5;
    float grain=triNoise(tex,pattern*.067)-.5;
    float3 key=f.key.xyz;
    float3 sky=f.sky.xyz;
    float sha=shadowAt(p,N,sn,sh,f);
    float3 reflection=envReflection(R,rough,f);
    float spec=saturate(.11+.91*metal);
    float3 tint=float3(1.);
    if(type==1){
        float scratches=ns(tex,float2(pattern.x*.143,pattern.y*4.6+pattern.z*.192));
        rough=clamp(rough+.106*(scratches-.5)+.048*grain,.084,.80);
        a*=.942+.14*scratches;
    }
    if(type==0||type==2||type==12||type==4||type==11){
        a*=1.+.09*micro+.12*grain;
        rough=clamp(rough+.04*micro,.093,.97);
    }
    if(type==13){
        float streak=ns(tex,float2(.26*u.x,.025*u.y+.037*u.z))*.26+ns(tex,u.xz*.03)*.11;
        a*=.787+streak;
    }
    // Weathered, tiled and ribbed elevation surfaces. Shadow lines stay world anchored.
    if(f.special.z>.5){
        float2 g=(abs(N.y)>.69?p.xz:(abs(N.z)>.69?p.xy:p.zy));
        float w=ns(tex,g*float2(.18,.011));
        float m=fbm(tex,g*.0201+.016);
        float drain=pow(max(0.,w),4.)*smoothstep(.5,.77,rough);
        if(rough>.53 && emit<.02){
            float2 cells=abs(fract(g*float2(2.41,4.8)+.031)-.5);
            float2 aa=max(fwidth(g)*float2(2.41,4.8),.002);
            float gap=max(1.-smoothstep(.0,.033+aa.x,cells.x),1.-smoothstep(.0,.037+aa.y,cells.y));
            gap*=1.-smoothstep(.1,.4,max(aa.x,aa.y));
            float mottling=1.+(m-.48)*.64+.21*micro-.23*drain-.29*gap;
            a*=max(.26,mottling);
        }
        if(rough<.25 && metal<.8 && emit<.03){
            float2 pane=floor(g*float2(.71,.38));
            float3 hv=float3(.4,.69,.85);
            float glint=smoothstep(.70,.998,dot(f.sun.xyz,R));
            float skyLine=.15+.23*ns(tex,R.xz*.36);
            float cap=smoothstep(skyLine-.016,skyLine+.01,R.y);
            reflection=mix(hv*.11,(f.horizon.xyz*.6+hv*.21)*(1.+glint*3.3),cap);
            reflection*=.76+.38*hash(pane);
            a*=.65;
        }
    }
    float3 F0=mix(float3(.037),a,metal);
    float3 albedo=a*(1.-metal);
    float3 light=directBRDF(f.sun.xyz,V,N,albedo,F0,rough,nv)*key*(f.sun.w*sha);
    float3 top=(.13*sky+.06*f.horizon.xyz+float3(.177,.229,.277))*f.sky.w;
    float3 bottom=float3(.064,.042,.067)*f.sky.w;
    float3 amb=mix(bottom,top,.5+.5*N.y);
    light+=albedo*amb;
    light+=reflection*(F0+(1.-F0)*fres)*(1.-.53*rough);
    float3 rimN=normalize(float3(-.79,.13,-.56));
    float rim=max(dot(N,rimN),0.)*.71+max(dot(N,normalize(float3(.24,.54,-.93))),0.)*.61;
    light+=rim*f.accent.xyz*f.sky.w*(.036+.13*fres+.11*metal)*(.34+a);
    for(int i=0;i<3;i++){
        float3 e=f.radiance[i].xyz;
        if(max(max(e.x,e.y),e.z)<.001)continue;
        float3 to=f.lamp[i].xyz-p;
        float d=max(.00001,length(to));
        float att=sq(f.lamp[i].w)/(sq(d)+sq(f.lamp[i].w));
        light+=directBRDF(to/d,V,N,albedo,F0,rough,nv)*e*att;
    }
    float z=max(.012,dot(-cp,f.axisZ.xyz));
    if(type==24){
        float film=v.mat.w>0.?v.mat.w:1.;
        float2 offset=float2(dot(N,f.axisX.xyz),-dot(N,f.axisY.xyz))*(.031*film)*(1.-.39*nv);
        float2 uv=screen+offset;
        float3 ref=f.special.y>.5?float3(background.sample(clampS,uv+offset*.05).r,background.sample(clampS,uv).g,background.sample(clampS,uv-offset*.041).b):f.horizon.xyz;
        float3 thinFilm=(.55+.45*cos(float3(.2,2.3,4.9)+nv*13.+grain))*film;
        float3 col=ref*(.76+.17*a)+light*.21+thinFilm*.042;
        light=mix(col,reflection*.91+thinFilm*.31,.031+.89*fres);
    }
    if(type==26){
        float2 g=v.uv;
        float3 rd=normalize(float3(g.x*2.-1.,(g.y-.50)*1.14,-1.27));
        float3 c=winterSky(rd,f,tex);
        float q=sin(729.*g.y);
        light=mix(c,light,.083+.30*fres)*(1.-.042*q)+.28*reflection*fres;
    }
    if(type==28){
        float2 q=v.uv;
        float edge=min(min(q.x,1.-q.x),min(q.y,1.-q.y));
        float2 d=(q-.5)*(.006+.026*exp(-edge*67.));
        float3 reflected=background.sample(clampS,screen+d).rgb;
        float ink=.067*exp(-sq((q.y-f.glow.y)*235.));
        float sheen=exp(-sq((q.x-.51*q.y-.42-f.glow.z)*14.))*.066;
        float dust=smoothstep(.54,.93,ns(tex,q*float2(.52,.91)))*
                   smoothstep(.63,.95,ns(tex,q*float2(.275,.41)));
        float3 dark=float3(.003,.009,.016)+.026*reflection;
        float3 c=mix(dark,reflected*float3(.74,.89,.96),f.glow.x)+ink*.19+sheen+dust*.115;
        light=c*(.68+.32*smoothstep(0.,.015,edge))+.012*grain;
    }
    if(type==27){
        float ripple=sin(v.local.y*357.);
        light+=float3(.026,.049,.038)*(.4+.19*ripple+.45*micro);
    }
    light+=a*emit;
    if(emit>.3 && type!=24 && f.special.w>.79){
        float width=fwidth(p.y)*147.;
        light*=1.-(.17+.14*cos(p.y*220.))*(1.-smoothstep(.1,1.5,width));
    }
    float haze=(1.-exp2(-dist*f.fog.w))*(1.-.44*saturate(emit));
    float mu=saturate(dot(-V,f.sun.xyz));
    light=mix(light,f.fog.xyz*(.75+.42*mu)+key*f.horizon.w*(.09*pow(mu,6.)+.41*pow(mu,30.)),haze);
    return half4(half3(safe(light)),half(z));
}
