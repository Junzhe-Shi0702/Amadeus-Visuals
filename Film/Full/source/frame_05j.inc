    // 用原画坐标描出错身的两个人。两个独立通道保留前后景的遮挡和空隙。
    Tex passMasks=nil;
    static float passVersion05j(){
        static const int mode=[](){
            auto option=getenv("AMADEUS_PASS");
            // 三选页可复现其他两个版本。全曲以最后确认的 B 版为准。
            return option?std::clamp(atoi(option),1,3):2;
        }();
        return float(mode);
    }
    Tex passMasks05j(){
        if(passMasks)return passMasks;
        int W=2556,H=1438;
        vector<unsigned char> pix(W*H*2,0);
        auto gray=CGColorSpaceCreateDeviceGray();
        auto g=CGBitmapContextCreate(pix.data(),W*2,H,8,W*2,gray,kCGImageAlphaNone);
        CGColorSpaceRelease(gray);
        if(!g)throw std::runtime_error("擦肩轮廓初始化失败");
        CGContextTranslateCTM(g,0,H);CGContextScaleCTM(g,W/852.,-H/479.);
        CGContextSetGrayFillColor(g,1.,1.);
        auto m=[&](float x,float y){CGContextMoveToPoint(g,x,y);};
        auto l=[&](float x,float y){CGContextAddLineToPoint(g,x,y);};
        auto b=[&](float x,float y,float j,float k,float a,float d){CGContextAddCurveToPoint(g,x,y,j,k,a,d);};
        auto cut=[&](){CGContextClosePath(g);CGContextFillPath(g);};
        // 冈部的额发、嘴角、翻领与后肩。红莉栖的发梢在肩的前方。
        m(33,-2);b(41,16,57,28,78,49);b(59,25,58,18,59,13);
        l(65,26);b(51,40,60,61,70,83);b(66,96,72,106,71,115);
        b(67,145,56,164,50,172);l(54,177);l(81,182);l(84,197);l(92,203);
        l(101,207);l(95,214);b(107,222,109,239,117,255);b(121,270,136,258,170,246);
        l(186,276);l(201,286);l(218,316);l(202,341);
        b(157,389,157,422,134,482);l(315,482);b(343,442,392,395,438,337);
        b(407,278,371,252,345,224);l(329,198);l(315,206);l(300,179);l(299,165);
        b(311,173,314,169,323,167);l(314,162);l(331,156);l(318,146);
        b(310,117,299,117,306,90);l(328,101);l(312,84);b(326,85,327,73,326,63);
        l(310,70);b(327,47,311,43,318,25);l(335,26);l(321,17);l(322,-2);cut();
        CGContextTranslateCTM(g,852,0);
        // 红莉栖的轮廓按 K018B 头发、鼻梁和颈部重画，左下长发遮过白衣。
        m(316,483);b(354,452,412,425,448,353);b(476,300,481,249,499,198);
        b(519,80,602,52,687,81);b(743,100,777,151,783,201);
        b(787,232,774,261,759,282);l(769,294);l(759,303);l(750,309);l(748,320);
        l(736,328);l(739,337);l(729,351);l(721,375);l(716,378);l(705,376);
        b(695,396,695,413,665,430);l(678,481);cut();
        m(318,477);b(375,384,480,270,504,175);b(470,316,361,397,330,476);cut();
        CGContextRelease(g);
        // A、C 的完整肩线单独保存在绿色通道。迎面接近时 A 不应提前出现 B 中被头发遮住的缺口。
        vector<unsigned char> approach(pix.size()),planes(2*pix.size());
        gray=CGColorSpaceCreateDeviceGray();
        g=CGBitmapContextCreate(approach.data(),W*2,H,8,W*2,gray,kCGImageAlphaNone);
        CGColorSpaceRelease(gray);
        if(!g)throw std::runtime_error("错身分层失败");
        CGContextTranslateCTM(g,0,H);CGContextScaleCTM(g,W/620.,-H/348.75);
        CGContextSetGrayFillColor(g,1.,1.);
        // K018A 白大褂。头部坐标实测与 B 的水平偏移约 0.302 画幅。
        m(208,-3);l(216,8);b(208,18,208,38,217,55);b(212,38,211,23,218,15);
        l(221,17);l(225,40);l(223,19);l(242,34);l(227,12);b(222,31,227,47,228,60);
        b(242,76,229,107,222,126);l(226,130);l(244,134);l(247,144);l(255,148);l(258,151);l(254,155);
        l(265,167);b(268,176,268,190,276,190);b(286,189,302,179,309,178);
        l(321,201);l(327,203);l(337,224);l(309,273);l(281,353);l(542,353);
        b(535,302,523,241,498,221);l(472,204);l(445,174);l(440,172);l(426,143);l(414,151);
        l(406,132);l(405,117);l(415,123);l(426,119);l(415,117);l(409,110);l(408,90);
        l(413,68);l(421,73);l(429,65);l(416,66);l(411,59);l(421,59);l(415,52);l(423,37);
        l(431,37);l(417,32);l(422,18);l(432,17);l(418,15);l(414,-3);cut();
        CGContextTranslateCTM(g,620,0);
        // K018C 右行，前景发束和颈下的白领一直保留到出画。
        m(173,353);b(200,305,262,251,293,138);b(310,75,356,38,426,56);
        b(477,67,503,104,503,158);b(503,176,493,192,485,207);
        l(493,217);l(488,222);l(478,229);l(477,235);l(469,241);l(471,247);l(463,256);
        l(457,274);l(451,276);l(439,274);l(431,301);l(422,318);l(429,290);
        l(420,312);l(420,332);l(429,353);cut();
        m(166,350);b(213,255,266,225,294,142);b(270,232,204,267,172,350);cut();
        CGContextRelease(g);
        for(size_t j=0;j<pix.size();j++){planes[j*2]=pix[j];planes[j*2+1]=approach[j];}
        passMasks=texture(MTLPixelFormatRG8Unorm,W*2,H,MTLTextureUsageShaderRead,true);
        [passMasks replaceRegion:MTLRegionMake2D(0,0,W*2,H) mipmapLevel:0 withBytes:planes.data() bytesPerRow:W*4];
        return passMasks;
    }
