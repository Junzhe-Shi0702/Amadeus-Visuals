 void animateArchive(Stage& s,float t,Music m,float e){
    cortex::play(c,s,t,m);
    if(t<72.246f||t>77.961f)return;
    // A glass portrait at the exit of the fibre, built from separate rigid
    // half-silvered squares. The camera gets there slightly before the music.
    // The archive breaks up while the first moving neural impulses are still
    // visible through the gaps. Each square lands beyond the passing camera.
    constexpr int nx=40,ny=64;
    const float form=sm(72.246f,74.154f,t),shine=sm(73.13f,74.498f,t);
    float cast=sm(75.4f,76.367f,t);
    if(form<.001f)return;
    float pulse=art::kick(t,75.407f,.24f);
    T origin=P(-.486f,.104f,-12.706f)*RY(-.102f+.111f*sm(73.17f,75.4f,t))*RZ(-.086f+.132f*sm(73.576f,75.406f,t));
    float side=3.551f/ny;
    for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
       int ix=j*nx+i;
       float x=(i+.5f)/nx-.5f,y=.5f-(j+.5f)/ny;
       float a=1.f-inout(ramp(72.633f+.49f*rnd(ix+31),73.541f+.958f*rnd(ix+71),t));
       float delay=.106f*(x+.5f)+.138f*rnd(ix+611);
       float out=std::max(0.f,t-75.323f-delay);
       float release=1-expf(-out*(3.79f+1.1f*rnd(ix+234)));
       float v=sm(75.62f,77.702f,t);
       float width=form*(1-sm(76.103f+.841f*rnd(ix+718),77.713f,t));
       if(width<.002f)continue;
       float r=.013f+sq(rnd(ix+39));
       V seed={x*nx*side,y*ny*side,.008f*sinf(i*.437f)};
       float angle=atan2f(y,x)+r*tau*.1f;
       V dir=V{cosf(angle),sinf(angle),0}*(1.14f+3.17f*rnd(ix+119));
       V far=V{.014f+.49f*(i%2?-1.f:1.f),-.383f-.282f*rnd(ix+151),-18.698f-4.21f*rnd(ix+644)};
       V pos=seed+a*(dir*.87f-Z*(4.61f*r))+
         release*(dir*.936f+V{(rnd(87+ix)-.5f)*2,(rnd(782+ix)-.5f)*2,-3.74f-.41f*r});
       pos=mix(pos,far,v);
       float spin=.808f*a+release;
       T tr=origin*P(pos)*RY(spin*4.93f*rnd(ix+24))*RX(spin*1.61f)*RZ((a*2.93f+release*3.81f)*rnd(ix+67));
       float edge=side*(.988f+.097f*release)*(.947f+.053f*shine)*width;
       cel::ink(c,tr,edge,edge,"CRS_JLD_01_0",float(i)/nx,float(j)/ny,float(i+1)/nx,float(j+1)/ny,
          (.014f+shine*.754f+e*.034f+pulse*.51f)*(1-.714f*release),3);
    }
    s.bloom*=.99f-.342f*shine*(1-cast);
 }
