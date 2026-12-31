    // 只保存轮廓和投影，不写回原图。EV023 的黑色肩膀、下巴与指尖逐段贴边。
    Tex cutout05i[2]={nil,nil};
    id<MTLComputePipelineState> dreamPS=nil;
    Tex silhouette05i(int plate){
        if(cutout05i[plate])return cutout05i[plate];
        int width=plate?2880:1920,height=plate?1620:2160;
        vector<unsigned char> alpha(width*height,0);
        auto mono=CGColorSpaceCreateDeviceGray();
        auto g=CGBitmapContextCreate(alpha.data(),width,height,8,width,mono,kCGImageAlphaNone);
        CGColorSpaceRelease(mono);
        if(!g)throw std::runtime_error("无法建立投影轮廓");
        CGContextTranslateCTM(g,0,height);
        CGContextScaleCTM(g,3,-3);
        CGContextSetShouldAntialias(g,true);CGContextSetGrayFillColor(g,1,1);
        auto m=[&](float x,float y){CGContextMoveToPoint(g,x,y);};
        auto l=[&](float x,float y){CGContextAddLineToPoint(g,x,y);};
        auto b=[&](float x,float y,float a,float e,float r,float z){CGContextAddCurveToPoint(g,x,y,a,e,r,z);};
        auto fill=[&](){CGContextClosePath(g);CGContextFillPath(g);};
        if(!plate){
            m(235,12);b(285,10,314,37,319,78);l(315,119);l(309,133);
            b(287,152,250,161,236,171);b(220,183,218,210,219,244);
            b(222,266,209,265,209,289);l(202,312);l(196,320);
            b(178,319,175,373,199,397);l(185,411);
            b(165,444,163,465,177,500);b(161,469,163,439,166,421);
            b(155,447,127,451,120,458);l(112,471);
            b(92,484,76,498,78,531);b(65,492,81,478,82,457);
            b(77,438,73,429,76,400);b(55,336,75,326,114,263);
            l(143,219);b(108,249,63,260,41,303);
            b(21,346,29,376,32,404);b(21,317,36,278,83,251);
            l(136,221);b(84,250,12,215,8,305);
            b(-16,216,68,239,104,229);b(152,217,172,165,158,137);
            b(138,76,160,24,213,14);l(231,13);fill();
            CGContextSetGrayFillColor(g,0,1);
            m(96,475);b(88,432,109,399,130,366);b(117,415,103,450,96,475);fill();
            m(92,438);b(95,407,105,406,133,363);b(116,409,101,428,91,454);fill();
            CGContextSetGrayFillColor(g,1,1);
            m(201,399);b(187,416,186,444,156,491);b(178,464,192,443,213,399);fill();
            m(229,392);b(220,427,182,475,155,488);b(187,478,228,425,237,389);fill();
            m(234,382);b(259,361,280,300,298,295);b(318,291,326,361,327,388);
            l(316,414);b(337,461,348,539,336,578);l(310,583);l(289,618);l(285,611);l(289,599);
            l(261,615);l(266,602);l(281,585);l(258,590);l(279,569);l(254,581);l(265,558);
            l(262,543);b(225,622,148,686,104,719);l(206,488);l(237,443);fill();
            m(488,406);b(510,431,540,460,547,505);l(558,561);l(548,553);l(539,530);
            l(535,555);l(529,544);l(522,511);l(513,513);l(507,537);l(501,536);l(479,478);fill();
        }
        CGContextRelease(g);
        Tex out=texture(MTLPixelFormatR8Unorm,width,height,MTLTextureUsageShaderRead,true);
        [out replaceRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0 withBytes:alpha.data() bytesPerRow:width];
        cutout05i[plate]=out;return out;
    }
    // 每片天空和每块拼图使用各自的三维平面。把反投影矩阵按 32×18 个小区分发。
    struct Leaf05i {Q ix,iy,iz,uv,step,glint;};
    struct Leaves05i {
        static constexpr int nx=32,ny=18;
        static constexpr float ratio=16.f/9.f;
        vector<Leaf05i> list;
        std::array<vector<int>,nx*ny> bins;
        void leaf(V g,V a,V b,V uv,V u,V v,float seed,float opacity,float k,float tilt,bool tri){
           if(opacity<=.00001f)return;
           float left=2.f,right=-2.f,top=2.f,bottom=-2.f;
           g.z=1+g.z/1.284f;a.z/=1.284f;b.z/=1.284f;
           for(int i=0;i<(tri?3:4);i++){
              V p=tri?g+a*float(i==1)+b*float(i==2):g+a*((i&1)?.742f:-.742f)+b*((i&2)?.742f:-.742f);
              float x=.5f+p.x/(ratio*p.z),y=.5f+p.y/p.z;
              left=std::min(left,x);right=std::max(right,x);top=std::min(top,y);bottom=std::max(bottom,y);
           }
           float d=dot(a,cross(b,g));
           if(right<-.007f||left>1.007f||bottom<-.007f||top>1.007f||fabsf(d)<.000022f)return;
           int id=(int)list.size();
           list.push_back({to4(cross(b,g)/d,seed),to4(cross(g,a)/d,opacity),to4(cross(a,b)/d,k),
                           {uv.x,uv.y,u.x,u.y},{v.x,v.y,tilt,g.z},to4(unit(cross(a,b)),0)});
           for(int j=std::max(0,int((top-.008f)*ny));j<=std::min(ny-1,int((bottom+.008f)*ny));j++)
             for(int i=std::max(0,int((left-.008f)*nx));i<=std::min(nx-1,int((right+.008f)*nx));i++)
               bins[j*nx+i].push_back(id);
        }
        void burst(float t){
           constexpr int cols=11,rows=6;
           auto corner=[](int i,int j){
              int id=i+31*j+7551;
              return V{(i+(i>0&&i<cols?.74f*(rnd(id)-.5f):0))/cols,
                       (j+(j>0&&j<rows?.74f*(rnd(id+363)-.5f):0))/rows,0};
           };
           for(int j=0;j<rows;j++)for(int i=0;i<cols;i++)for(int side=0;side<2;side++){
              int id=2*(i+j*cols)+side+10031;
              V a=corner(i,j),b=corner(i+1,j),c=corner(i+1,j+1),d=corner(i,j+1);
              if((i+j)%2)std::swap(a,b),std::swap(c,d);
              V A=side?c:a,B=side?d:b,C=side?a:c,O1=(A+B+C)/3.f;
              V axis={(O1.x-.5f)*ratio,O1.y-.5f,0};
              float r=rnd(id),s=rnd(id+271),l=rnd(id+711);
              float emerge=ramp(48.514f+.114f*l,49.396f+.295f*s,t);
              float settle=inout(ramp(49.063f+.245f*r,50.116f+.451f*l,t));
              float travel=1-powf(1-emerge,3.f),air=1-settle;
              float theta=tau*r+.48f*travel;
              V start={.287f*cosf(theta),-.121f+.119f*sinf(theta),.146f};
              V aim=axis*(.72f+.624f*r)+V{cosf(theta)*.133f,-.11f+.223f*sinf(theta),.65f-.92f*l};
              V pos=mix(mix(start,aim,travel)-Y*.215f*(4*travel*(1-travel)),axis,settle);
              pos.y+=.058f*air*sm(49.45f,50.21f,t)*sinf(s*21+t*4);
              float size=mix((.049f+.941f*ease(emerge))*(.826f+.527f*s),1.f,settle);
              T rot=RZ(air*((r-.5f)*4.3f+(travel-.5f)*1.34f))*RY(air*(.31f+4.f*s+.53f*travel))*RX(air*(3.f*l+.9f));
              auto change=[&](V p){return rot.v(V{ratio*p.x,p.y,0})*size;};
              // 雪花带从上方扫到下方。每片在波前短暂转动，带着同一块坐标的颜色翻成相片。
              float pass=ramp(50.418f+.776f*O1.y+.17f*s,50.901f+.776f*O1.y+.17f*s,t);
              float fold=sin(piF*pass);
              pos.z-=.098f*fold;pos.x+=(r-.5f)*.106f*fold;
              rot=rot*RY(fold*(1.09f+.481f*s))*RX(.381f*fold);
              V L=change(B-A),M=change(C-A);
              leaf(pos+change(A-O1),L,M,A,B-A,C-A,float(id),sm(.0f,.12f,emerge),settle,air,true);
           }
        }
        void scatter(float t,V crop){
           // 原图缩放到 640×720 的坐标里描边。凸榫与凹槽在相邻格之间共用一个圆心。
           const float grid=50.f,units=crop.z/ratio;
           for(int y=0;y<8;y++)for(int x=0;x<12;x++){
              float sx=x*grid+13.f,sy=y*grid+11.f;
              int id=9131+x+y*31;
              float r=rnd(id),a=rnd(id+1318),b=rnd(id+1958);
              float face=expf(-sq((sx-257.f)/83.f)-sq((sy-111.f)/67.f));
              float first=52.428f+.92f*sat(sx/329.f)+.537f*(1-sat(sy/282.f))+.34f*r+.504f*face;
              float k=ramp(first,first+1.275f+.669f*a,t);
              float drift=k*(.16f+.84f*k),roll=sin(piF*k);
              V pos={(sx-crop.x)/units-.5f*ratio,(sy-crop.y)/units-.5f,0};
              pos+=V{-(.31f+.922f*r)*drift+.13f*(a-.4f)*roll,
                    -(.25f+.68f*b)*drift+.291f*(r-.41f)*roll,
                    (-.729f+1.16f*a)*drift-.114f*roll};
              float size=grid/units*(1-.612f*sm(.18f,1.f,k));
              T rot=RZ((r-.65f)*3.27f*drift)*RY((a-.48f)*6.493f*k)*RX((b-.57f)*4.11f*k);
              leaf(pos,rot.x*size,rot.y*size,V{sx/640,sy/720,0},V{grid/640,0,0},V{0,grid/720,0},
                   float(id),1-sm(.573f,1.f,k),k,(x+y)%2,false);
           }
        }
        void bind(id<MTLComputeCommandEncoder> enc,id<MTLDevice> gpu){
            vector<int> ranges(nx*ny+1,0);
            for(int i=0;i<nx*ny;i++){
               auto& ids=bins[i];
               std::stable_sort(ids.begin(),ids.end(),[&](int a,int b){return list[a].step.w>list[b].step.w;});
               ranges[i]=(int)ranges.size();ranges.insert(ranges.end(),ids.begin(),ids.end());
            }
            ranges[nx*ny]=(int)ranges.size();
            if(list.empty())list.push_back({});
            Buffer index=[gpu newBufferWithBytes:ranges.data() length:ranges.size()*sizeof(int) options:MTLResourceStorageModeShared];
            Buffer planes=[gpu newBufferWithBytes:list.data() length:list.size()*sizeof(Leaf05i) options:MTLResourceStorageModeShared];
            [enc setBuffer:index offset:0 atIndex:1];[enc setBuffer:planes offset:0 atIndex:2];
        }
    };
    void dream(const longplay::ExposureCue& m,int frame){
        if(!dreamPS)dreamPS=compute(@"dream05i");
        float t=frame/60.f,p=sm(51.266f,56.862f,t);
        V crop={19.f+16.f*p,1.f+13.f*p,559.f-43.f*p};
        Leaves05i pieces;
        if(m.kind==5){
            if(t>=48.57f&&t<51.844f)pieces.burst(t);
            if(t>=51.844f)pieces.scatter(t,crop);
        }
        const char* picture=m.kind==9?"BG11E3":m.kind==5?"SG0_EV023A":m.kind==6?"ev_k018b":m.kind==8?"SG0_EV048A":"CRS_JLE_06_0";
        Tex art=m.kind==10?exitPlate:original("~cel#"+string(picture)),alpha=m.kind==6?passMasks05j():m.kind>=9?art:silhouette05i(0);
        Tex sky=m.kind==9?original("~cel#BG11E7"):m.kind==10?exitPlate:m.kind==6?original("~cel#ev_k018a"):original("~cel#BG11A5");
        if(m.kind==12||(m.kind==7&&frame>=5564)){
           bool inside=(m.kind==7&&frame>=5599)||(m.kind==12&&frame>=13665);
           sky=inside?exitPlate:enterPlate;
        }
        Tex walk=m.kind==6?original("~cel#ev_k018c"):sky;
        // #71 眩晕、#72 屏幕中的她、#73 紧接着的问候。图号只表示借用的细节。
        if(m.kind==11){
           art=original("~cel#OKA_CME");alpha=original("~cel#SG0_EV005B");
           sky=original("~cel#CRS_JLD_01_1");
           walk=frame>=11250?original("~cel#CRS_JLD_01_0"):original("~cel#BG01A");
        }
        Cmd cmd=[queue commandBuffer];
        bool current=m.kind==6&&passVersion05j()==2.f&&t>67.15f&&t<70.36f;
        Tex glow=m.kind==11?original("~cel#Amadeus_原标记"):(current?ignite05j(cmd,t,art,alpha):sky);
        auto c=[cmd computeCommandEncoder];
        // 只读从原声标过的拨弦起音，让它们改变隧道纵深和两侧光纹。
        float energy=m.kind==6?passVersion05j():0;
        if(m.kind==7){
            constexpr float pick[]={91.72f,92.035f,92.395f,92.715f,93.215f,93.41f,93.57f,93.835f,
                    93.915f,94.075f,94.405f,94.58f,94.92f,95.43f,95.6f,96.105f,96.32f,96.615f};
            for(float hit:pick)if(t>=hit-.05f)energy+=sm(hit-.05f,hit+.032f,t)*expf(-std::max(0.f,t-hit)*9.3f);
        }
        Q params[2]={{t,float(frame),float(m.kind),m.progress},to4(crop,energy)};
        if(m.kind==11)params[1]=sourceGlass.ages;
        if(m.kind==7||m.kind==12){
           params[1].x=sourceGlass.ages.x;params[1].y=sourceGlass.ages.y;
        }
        [c setComputePipelineState:dreamPS];[c setBytes:params length:sizeof(params) atIndex:0];
        pieces.bind(c,dev);
        [c setTexture:exitPlate atIndex:0];[c setTexture:art atIndex:1];[c setTexture:alpha atIndex:2];
        [c setTexture:finished atIndex:3];[c setTexture:sky atIndex:4];[c setTexture:walk atIndex:5];[c setTexture:glow atIndex:6];
        dispatch(c,finished);transferOut(cmd);
    }
