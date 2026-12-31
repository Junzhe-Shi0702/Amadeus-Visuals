    // 片内排字用 CoreText 按实际字体和字宽生成覆盖率。前两版曲名图集保持独立。
    Tex sheet05;
    void score05(){
       constexpr int W0=2560,H0=1440,N=4;
       std::vector<unsigned char> mask(W0*H0*N,0);
       auto mono=CGColorSpaceCreateDeviceGray();
       auto g=CGBitmapContextCreate(mask.data(),W0,H0*N,8,W0,mono,kCGImageAlphaNone);
       CGColorSpaceRelease(mono);
       if(!g)throw std::runtime_error("无法创建片尾字卡");
       CGContextSetShouldAntialias(g,true);CGContextSetGrayFillColor(g,1,1);
       CGContextSetTextMatrix(g,CGAffineTransformIdentity);
       auto draw=[&](int row,NSString* content,NSString* family,float size,float px,float py,float spacing,int anchor){
          @autoreleasepool{
             CTFontRef font=CTFontCreateWithName((__bridge CFStringRef)family,size*2,nullptr);
             NSDictionary* style=@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)font,
                 (__bridge NSString*)kCTKernAttributeName:@(spacing*2),
                 (__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES};
             auto line=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)[[NSAttributedString alloc] initWithString:content attributes:style]);
             auto box=CTLineGetBoundsWithOptions(line,kCTLineBoundsUseGlyphPathBounds);
             float x=px*2-(anchor==0?CGRectGetMidX(box):(anchor<0?CGRectGetMinX(box):CGRectGetMaxX(box)));
             float y=(N-row)*H0-py*2-CGRectGetMidY(box);
             if(x+CGRectGetMinX(box)<0||x+CGRectGetMaxX(box)>=W0||CGRectIsEmpty(box))throw std::runtime_error("字卡横向越界");
             CGContextSetTextPosition(g,x,y);CTLineDraw(line,g);
             CFRelease(line);CFRelease(font);
          }
       };
       NSString *jp=@"HiraMinProN-W6",*jpBook=@"HiraMinProN-W3",*neat=@"HiraginoSans-W4",*en=@"Baskerville";
       draw(0,@"AMADEUS",jpBook,47,640,373,11.5,0);
       // 左右两列以相同的基线分组，大号字为署名，小号字为分工。
       draw(1,@"M U S I C",en,19,371,286,3.5,0);
       draw(1,@"V I S U A L",en,19,909,286,3.5,0);
       auto names=[&](int column,int n,NSString* label,NSString* name,NSString* font,float size){
          float xx=column?909.f:371.f,yy=353.f+102.f*n;
          draw(1,label,neat,17.5f,xx,yy,3.1f,0);
          draw(1,name,font,size,xx,yy+40,column?.98f:3.75f,0);
       };
       names(0,0,@"歌",@"いとうかなこ",jp,31);
       names(0,1,@"作詞・作曲",@"志倉千代丸",jp,31);
       names(0,2,@"編曲",@"荒幡亮平",jp,31);
       names(1,0,@"企画・監修",@"AkioSorasaki空崎哲緒",jp,30);
       names(1,1,@"映像制作",@"GPT-6.3 Astra",en,36);
       draw(1,@"原作・CG",neat,17.5f,909,557,3.1f,0);
       draw(1,@"STEINS;GATE 0",en,26,909,595,1.1f,0);
       draw(1,@"STEINS;GATE RE:BOOT",en,26,909,628,1.1f,0);
       // 收件人只在红灯透出画面之后显影，不加画外解说。
       draw(2,@"2011    /    VIDEO  01",en,22,83,83,3.05f,-1);
       draw(2,@"橋田 至   →   鈴羽",jp,34,80,133,2.7f,-1);
       draw(3,@"2010    /    VIDEO  02",en,22,83,83,3.05f,-1);
       draw(3,@"岡部 倫太郎   →   過去の自分",jp,32,80,133,2.5f,-1);
       CGContextRelease(g);
       auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:W0 height:H0*N mipmapped:YES];
       d.storageMode=MTLStorageModeShared;d.usage=MTLTextureUsageShaderRead;
       sheet05=[dev newTextureWithDescriptor:d];
       [sheet05 replaceRegion:MTLRegionMake2D(0,0,W0,H0*N) mipmapLevel:0 withBytes:mask.data() bytesPerRow:W0];
       auto cmd=[queue commandBuffer];auto bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:sheet05];[bl endEncoding];
       [cmd commit];[cmd waitUntilCompleted];if(cmd.status==MTLCommandBufferStatusError)metalError(cmd.error);
    }
