// 只有明确的交叠窗口才渲染两次。在余下的帧上，单台摄影机直接出片。
inline float2 uvAt05l(float4 edgeA,float4 edgeB,float2 at){
    return mix(mix(edgeA.xy,edgeA.zw,at.x),mix(edgeB.xy,edgeB.zw,at.x),at.y);
}
inline float2 coordinates05l(float4 edgeA,float4 edgeB,float2 xy){
    float2 q=float2(.5);
    for(int n=0;n<3;n++){
        float2 residual=xy-uvAt05l(edgeA,edgeB,q);
        float2 x=mix(edgeA.zw-edgeA.xy,edgeB.zw-edgeB.xy,q.y);
        float2 y=mix(edgeB.xy-edgeA.xy,edgeB.zw-edgeA.zw,q.x);
        q+=float2(residual.x*y.y-residual.y*y.x,residual.y*x.x-residual.x*x.y)/max(.00001,x.x*y.y-x.y*y.x);
    }
    return q;
}
kernel void sharedExposure(texture2d<float> old[[texture(0)]],
 texture2d<float> arriving[[texture(1)]],
 texture2d<float> roof[[texture(2)]],
 texture2d<float,access::write> dst[[texture(3)]],
 constant float4* marks[[buffer(0)]],uint2 xy[[thread_position_in_grid]]){
 if(xy.x>=dst.get_width()||xy.y>=dst.get_height())return;
 float2 res=float2(dst.get_width(),dst.get_height());
 float2 uv=(float2(xy)+.5)/res,ratio=float2(16./9.,1.);
 float4 u=marks[0];
 float t=u.y/60.,one=1./res.y,blend=u.x;
 float3 a=old.read(xy).rgb,b=arriving.read(xy).rgb;
 float3 col;
 if(u.y>=5860.&&u.y<5910.){
    // 从迎面坐着的两人，绕回摄像头的前镜面。镜中的倒影按实际投影的局部标尺缩入。
    constexpr sampler lensS(coord::normalized,address::clamp_to_edge,filter::linear);
    float2 o=marks[3].xy,x=marks[3].zw-o,y=marks[4].xy-o;
    float2 d=uv-o;
    float det=x.x*y.y-x.y*y.x;
    float2 q=float2(d.x*y.y-d.y*y.x,d.y*x.x-d.x*x.y)/max(.000001,det);
    float r=length(q);
    float drift=smoothstep(5860.,5888.,u.y);
    float enter=smoothstep(5866.,5908.,u.y);
    float2 back=mix(uv,.5+q*float2(.374,.499)*(1.+.092*r*r),drift);
    float vignette=1.-smoothstep(.786,1.025,r);
    float3 glass=old.sample(lensS,clamp(back,.0004,.9996)).rgb;
    float edge=1.-smoothstep(.884,1.026,r);
    float lens=mix(1.,edge,smoothstep(5860.,5876.,u.y));
    float amount=lens*(1.-enter)*(1.-drift*(.14+.87*(1.-vignette)));
    float3 shine=float3(.427,.784,.892)*exp(-sq((q.x+.42*q.y+.411)/.28))*exp(-sq((q.y+.5)/.713));
    col=mix(b,glass*(1.-.265*drift)+.399*drift*b,amount)+.39*shine*drift*(1.-enter)*edge;
 }else if(u.y>=5910.&&u.y<5948.){
    float2 p=(uv-marks[1].xy)*ratio;
    float spread=smoothstep(5910.,5947.,u.y);
    float mask=1.-smoothstep(-.134,.146,length(p)-mix(-.194,1.227,spread));
    col=mix(a,b,mask);
 }else if(u.y>=13396.&&u.y<13456.){
    constexpr sampler ks(coord::normalized,address::clamp_to_edge,filter::linear);
    float pull=smoothstep(13396.,13428.,u.y),handover=smoothstep(13416.,13448.,u.y);
    float y=mix(.634,-.427,pull),width=.926;
    float2 lo=float2((1.-width)*.5,y),hi=lo+float2(width,.359);
    float4 top=float4(uvAt05l(marks[1],marks[2],lo),uvAt05l(marks[1],marks[2],float2(hi.x,lo.y)));
    float4 bottom=float4(uvAt05l(marks[1],marks[2],float2(lo.x,hi.y)),uvAt05l(marks[1],marks[2],hi));
    float2 q=coordinates05l(mix(top,marks[3],handover),mix(bottom,marks[4],handover),uv);
    float2 from=coordinates05l(marks[1],marks[2],uv);
    // 先露出信封内页的第一行字，再从纸边向外显出螺丝、护角和电池仓。
    float fold=.62257*(1.-2.*abs(from.x-.5))-from.y;
    float aa=one*3.4;
    float front=smoothstep(-aa,aa,fold);
    float2 delta=abs(q-.5)-.5;
    float r=max(delta.x*3.89,delta.y);
    float mask=(1.-smoothstep(-aa,aa,r))*mix(front,1.,smoothstep(13419.,13432.,u.y));
    float2 textureUV=uvAt05l(marks[3],marks[4],q);
    float3 paper=arriving.sample(ks,clamp(textureUV,.0001,.9999)).rgb;
    float edge=exp(-sq((r+.009)/.012));
    float grain=1.-smoothstep(13413.,13442.,u.y);
    paper*=1.+grain*float3(.396,.33,.213);
    paper+=grain*(edge*.206+.049)*float3(1.,.79,.452);
    float ink=exp(-sq((q.x+.239-pull*1.68)/.103));
    paper+=grain*ink*float3(.145,.107,.049);
    // 金属框依次从纸的四边生长。相机轻微斜转时，方向和速度均与后一个机位同步。
    float arrive=smoothstep(13417.,13455.,u.y);
    float2 w=abs((uv-.5)*ratio);
    float d=length(w*float2(.92,1.19));
    float aperture=1.-smoothstep(.066,.475,d-(1.76*arrive-.621));
    float outside=smoothstep(13419.,13448.,u.y);
    // 压暗手机边缘后再显影机舱，杜绝电池的第二行字透印到信封袋上。
    float leave=smoothstep(13418.,13437.,u.y);
    float2 lower=abs(uv-float2(.5,.825));
    float body=1.-smoothstep(.245,.355,max(lower.x,lower.y*.61));
    float reveal=max(aperture,.32*outside+.68*aperture);
    reveal=mix(reveal,smoothstep(13431.,13443.,u.y),.87*body);
    float3 screen=a*(1.-.792*leave);
    float3 surround=mix(screen,b,reveal);
    float shade=smoothstep(13400.,13420.,u.y)*(1.-smoothstep(13420.,13444.,u.y));
    surround*=1.-.386*shade*exp(-12.*max(.0,r))*front;
    col=mix(surround,paper,mask);
    col=mix(col,b,smoothstep(13442.,13455.,u.y));
 }else if(u.y>=6411.&&u.y<6483.){
    // 纸杯卷唇与偏折图最外圆共面。桌面先见底片，咖啡留到最后一圈才变成墨水。
    float2 center=marks[1].xy;
    float2 ex=marks[1].zw-center,ey=marks[2].xy-center;
    float2 d=uv-center;
    float det=ex.x*ey.y-ex.y*ey.x;
    float2 q=float2(d.x*ey.y-d.y*ey.x,ex.x*d.y-ex.y*d.x)/max(.00002,det);
    float r=length(q),theta=atan2(q.y,q.x);
    float paper=smoothstep(.041,.416,blend-.038*cos(4.*uv.x+uv.y*3.)+.141*(.48-uv.y));
    paper*=smoothstep(.0,.14,blend);
    float wick=smoothstep(.431,.836,blend+.143*(r-.72)+.026*sin(theta*7.+r));
    float hold=1.-smoothstep(.957,1.066,r);
    // 红莉栖的右杯与原圆心完全不动。左侧单独使用真帆纸页上投影的杯沿。
    float2 origin=marks[3].xy,bx=marks[3].zw-origin,by=marks[4].xy-origin;
    float2 rel=uv-origin;
    float2 lp=float2(rel.x*by.y-rel.y*by.x,bx.x*rel.y-bx.y*rel.x)/max(.00001,bx.x*by.y-bx.y*by.x);
    float lr=length(lp),phi=atan2(lp.y,lp.x);
    float latent=1.-smoothstep(.954,1.076,lr);
    float take=smoothstep(.354,.757,blend+.127*(lr-.624)+.012*sin(phi*8.));
    float k=mix(mix(paper,wick,hold),take,latent*smoothstep(.0,.163,blend));
    float stain=saturate(1.-abs(r-1.+.006*cos(theta*11.))/.061);
    float ink=smoothstep(.036,.27,blend)*(1.-smoothstep(.51,.99,blend));
    float spot=1.-smoothstep(.012,.041,abs(r-.969));
    float angle=abs(fract((theta+1.417)/6.283185-1.54*blend+.5)-.5);
    col=mix(a,b,k);
    col*=1.-.62*stain*ink*float3(.62,.87,1.);
    // 第二笔从外圈绕到内圈，咖啡的深色点落到纸面铅芯上。
    float sweep=exp(-sq(angle/.053)),core=smoothstep(.321,.763,blend);
    float ring=exp(-sq((r-mix(.993,.572,core))/.014));
    float tip=exp(-sq((r-mix(.993,.572,core))/.087))*sweep;
    col*=1.-.46*ring*ink*float3(.581,.826,1.);
    col+=float3(1.,.66,.283)*ink*(.036*spot+.293*tip+.85*ring*sweep);
    float lring=exp(-sq((lr-mix(.995,.444,smoothstep(.221,.761,blend)))/.018));
    float ltip=exp(-sq((fract((phi-.604)/6.283185+blend*1.422+.5)-.5)/.069));
    col*=1.-lring*ink*float3(.414,.185,.151);
    col+=float3(.259,.82,1.)*ink*lring*(.103+.516*ltip);
 }else if(u.z==1.){
    // 示波器玻璃内的反光先露出屋顶。亮着的曲线和刻度在玻璃被看穿后才退去。
    constexpr sampler ks(coord::normalized,address::clamp_to_edge,filter::linear);
    float focus=smoothstep(.018,.88,blend);
    float2 hot=float2(.393+.205*blend,.524-.166*blend);
    float2 aim=mix(hot,float2(.48,.477),focus);
    float2 q=hot+(uv-aim)/(1.+.376*focus+.554*focus*focus);
    float3 glass=old.sample(ks,q).rgb;
    float lum=smoothstep(.261,.761,max(max(glass.g,glass.r),glass.b));
    float streets=smoothstep(.046,.745,blend);
    float trace=lum*(1.-smoothstep(.485,.988,blend));
    float3 exposed=mix(glass,b,streets);
    float3 ink=glass*trace*smoothstep(0.,.46,blend);
    col=exposed+(1.-exposed)*ink*.949;
 }else if(u.z==2.){
    // 让纸上箭头从左向右把画面交给计算。整个画幅都有来源。
    float k=smoothstep(-.124,.124,blend*1.386-.193-uv.x+.043*(.5-uv.y));
    col=sqrt(max(float3(0.),mix(a*a,b*b,k)))*(1.-.261*sin(3.14159*k));
 }else if(u.z==3.){
    float join=smoothstep(166.965,168.26,t);
    float base=mix(1.14,.5,join);
    float d=uv.x-(base+.089*(.5-uv.y));
    float bar=1.-smoothstep(.0023,.0023+one,abs(d));
    float band=exp(-sq(d*113.));
    col=mix(a,b,smoothstep(-one,one,d));
    col=mix(col,float3(1.,.919,.744),bar*.881);
    col+=float3(.196,.092,.042)*band;
    if(u.y>10096.){
        constexpr sampler paper(coord::normalized,address::clamp_to_edge,filter::linear);
        // 上下两块保留满版，只有各自的金色内沿可见。到达上下分之后才有空隙。
        float F=u.y;
        float onset=smoothstep(10096.,10104.,F),turn=smoothstep(10129.,10175.,F);
        float theta=mix(atan(.089*ratio.x),1.570796327-.251,turn);
        float2 n=float2(cos(theta),sin(theta));
        float2 center=float2(.5,mix(.5,.414,turn));
        float h=dot((uv-center)*ratio,n);
        float part=smoothstep(10187.,10229.,F);
        float gap=.842*part*(.68+.32*part);
        float edge=abs(h)-gap;
        float speed=.842*(.68+.64*part)*6.*saturate((F-10187.)/42.)*saturate((10229.-F)/42.)/42.;
        float aa=one*1.55+.205*speed;
        float k=smoothstep(-aa,aa,h);
        float2 travel=float2(0.,gap/n.y);
        float3 left=old.sample(paper,uv+travel).rgb;
        float3 right=arriving.sample(paper,uv-travel).rgb;
        float3 layer=mix(left,right,k);
        float3 clear=roof.read(xy).rgb;
        float shade=smoothstep(0.,.036,gap)*(1.-smoothstep(.54,.65,gap));
        clear*=1.-shade*.31*exp(-abs(edge)*27.);
        float3 c=gap>0.?mix(clear,layer,smoothstep(-aa,aa,edge)):layer;
        float glow=exp(-sq(edge/(.014+.27*speed)));
        float core=1.-smoothstep(.0035,.0035+aa,abs(edge));
        float2 axial=float2(n.y,-n.x);
        float tip=exp(-sq((dot((uv-.5)*ratio,axial)-mix(-1.,1.,turn))/.164));
        float warm=sin(3.14159*turn);
        c=mix(c,float3(1.,.914,.756),.878*core);
        c+=float3(1.,.544,.193)*glow*(.183+.384*tip*warm)*(1.-smoothstep(.031,.046,abs(edge)));
        col=mix(col,c,onset);
    }
 }else{
    float k=smoothstep(0.,1.,blend);
    col=sqrt(max(float3(0.),mix(a*a,b*b,k)));
 }
 dst.write(float4(saturate(col),1.),xy);
}
