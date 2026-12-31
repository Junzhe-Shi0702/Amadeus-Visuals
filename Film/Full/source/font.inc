    Tex glyphAtlas,titleAtlas;
    void buildSongName(){
      constexpr int tile=512,n=letter::songLength+letter::latinLength,width=n*tile;
      vector<uint8_t> data(width*tile);
      auto gray=CGColorSpaceCreateDeviceGray();
      auto draw=CGBitmapContextCreate(data.data(),width,tile,8,width,gray,kCGImageAlphaNone);
      CGColorSpaceRelease(gray);
      if(!draw)throw std::runtime_error("无法创建片尾字面");
      CGContextSetGrayFillColor(draw,1.,1.);CGContextSetShouldAntialias(draw,true);
      CTFontRef font=CTFontCreateWithName(CFSTR("HiraMinProN-W6"),428,nullptr);
      for(int j=0;j<n;j++){
        if(j==letter::songLength){
           CFRelease(font);
           font=CTFontCreateWithName(CFSTR("Baskerville"),405,nullptr);
        }
        UniChar ch=UniChar(j<letter::songLength?letter::songName[j]:letter::songLatin[j-letter::songLength]);CGGlyph g=0;
        if(!CTFontGetGlyphsForCharacters(font,&ch,&g,1))throw std::runtime_error("缺少片尾曲名字形");
        auto rect=CTFontGetBoundingRectsForGlyphs(font,kCTFontOrientationHorizontal,&g,nullptr,1);
        auto move=CGAffineTransformMakeTranslation((j+.5)*tile-CGRectGetMidX(rect),.5*tile-CGRectGetMidY(rect));
        auto shape=CTFontCreatePathForGlyph(font,g,&move);
        if(!shape)throw std::runtime_error("曲名轮廓读取失败");
        CGContextAddPath(draw,shape);CGContextFillPath(draw);CGPathRelease(shape);
      }
      CFRelease(font);CGContextRelease(draw);
      auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:width height:tile mipmapped:YES];
      desc.storageMode=MTLStorageModeShared;desc.usage=MTLTextureUsageShaderRead;
      titleAtlas=[dev newTextureWithDescriptor:desc];
      [titleAtlas replaceRegion:MTLRegionMake2D(0,0,width,tile) mipmapLevel:0 withBytes:data.data() bytesPerRow:width];
      auto cmd=[queue commandBuffer];auto blit=[cmd blitCommandEncoder];
      [blit generateMipmapsForTexture:titleAtlas];[blit endEncoding];[cmd commit];[cmd waitUntilCompleted];
      if(cmd.status==MTLCommandBufferStatusError)metalError(cmd.error);
    }
    void buildFont(){
      buildSongName();
      constexpr int tile=128,cols=32;
      int glyphs=letter::table.size(),width=tile*cols,height=tile*((glyphs+cols-1)/cols);
      vector<uint8_t> pixels(size_t(width)*height);
      auto space=CGColorSpaceCreateDeviceGray();
      auto raster=CGBitmapContextCreate(pixels.data(),width,height,8,width,space,kCGImageAlphaNone);
      CGContextSetGrayFillColor(raster,1.,1.);CGContextSetShouldAntialias(raster,true);
      CTFontRef font=CTFontCreateWithName(CFSTR("HiraginoSans-W5"),110,nullptr);
      CTFontRef latin=CTFontCreateWithName(CFSTR("HelveticaNeue-Medium"),107,nullptr);
      int missing=0;
      for(int i=0;i<glyphs;i++){
        UniChar uni=(UniChar)letter::codes[i];if(uni==32||uni==0x3000)continue;
        CGGlyph g;bool western=uni<128||uni==0xfc;CTFontRef f=western?latin:font;
        if(!CTFontGetGlyphsForCharacters(f,&uni,&g,1)){
           CFStringRef x=CFStringCreateWithCharacters(nullptr,&uni,1);
           CTFontRef extra=CTFontCreateForString(font,x,CFRangeMake(0,1));
           CFRelease(x);if(!extra||!CTFontGetGlyphsForCharacters(extra,&uni,&g,1)){missing++;if(extra)CFRelease(extra);continue;}f=extra;
        }
        double x=(i%cols)*tile+tile*.5, y=height-(i/cols+.5)*tile;
        CGRect r=CTFontGetBoundingRectsForGlyphs(f,kCTFontOrientationHorizontal,&g,nullptr,1);
        CGAffineTransform tr=CGAffineTransformMakeTranslation(x-CGRectGetMidX(r),y-(western?37.:39.5));
        CGPathRef path=CTFontCreatePathForGlyph(f,g,&tr);
        if(path){CGContextAddPath(raster,path);CGContextFillPath(raster);CGPathRelease(path);}else ++missing;
        if(f!=font&&f!=latin)CFRelease(f);
      }
      CFRelease(font);CFRelease(latin);CGContextRelease(raster);CGColorSpaceRelease(space);
      if(missing)throw std::runtime_error("缺少 "+std::to_string(missing)+" 个日文字形");
      MTLTextureDescriptor* d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:width height:height mipmapped:YES];
      d.storageMode=MTLStorageModeShared;d.usage=MTLTextureUsageShaderRead;
      glyphAtlas=[dev newTextureWithDescriptor:d];
      [glyphAtlas replaceRegion:MTLRegionMake2D(0,0,width,height) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:width];
      auto cmd=[queue commandBuffer];auto blit=[cmd blitCommandEncoder];
      [blit generateMipmapsForTexture:glyphAtlas];[blit endEncoding];[cmd commit];[cmd waitUntilCompleted];if(cmd.status==MTLCommandBufferStatusError)metalError(cmd.error);
    }
