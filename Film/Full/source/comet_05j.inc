    // 在独立的线性光缓冲上画星点。端点和快门尾点均按当前时间求原光纤的世界坐标。
    id<MTLRenderPipelineState> plumesPS=nil;
    Tex plumes=nil;
    static V2 spineUV(float t,float u){
        auto v=cortex::glide(t);
        auto b=face(unit(v.eye-v.look),Y)*RZ(v.roll*deg);
        V d=cortex::inlet(cortex::travel(t)+u)-v.eye;
        float half=tanf(v.fov*deg*.5f)*std::max(.062f,-dot(d,b.z));
        return V2{dot(b.x,d)*.5f/half,-dot(b.y,d)*.5f/half};
    }
    Tex ignite05j(Cmd cmd,float t,Tex portrait,Tex alpha){
        if(!plumes){
            plumes=texture(MTLPixelFormatRGBA16Float,w,h,MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead);
            auto desc=[MTLRenderPipelineDescriptor new];
            desc.vertexFunction=[lib newFunctionWithName:@"cometVertex"];
            desc.fragmentFunction=[lib newFunctionWithName:@"cometColor"];
            auto color=desc.colorAttachments[0];color.pixelFormat=MTLPixelFormatRGBA16Float;
            color.blendingEnabled=YES;color.rgbBlendOperation=MTLBlendOperationAdd;
            color.sourceRGBBlendFactor=MTLBlendFactorOne;color.destinationRGBBlendFactor=MTLBlendFactorOne;
            NSError* err=nil;plumesPS=[dev newRenderPipelineStateWithDescriptor:desc error:&err];
            if(!plumesPS)metalError(err);
        }
        Q trail[130];trail[0]={t,1.f/h,.0133333333f,0};
        for(int j=0;j<=128;++j){
            float u=(j*.0078125f-.581f)*.155f;
            V2 p=spineUV(t,u),q=spineUV(t-trail[0].z,u);
            trail[j+1]={p.x,p.y,q.x,q.y};
        }
        auto pass=[MTLRenderPassDescriptor renderPassDescriptor];
        auto a=pass.colorAttachments[0];a.texture=plumes;a.loadAction=MTLLoadActionClear;
        a.clearColor=MTLClearColorMake(0,0,0,0);a.storeAction=MTLStoreActionStore;
        auto enc=[cmd renderCommandEncoderWithDescriptor:pass];
        [enc setRenderPipelineState:plumesPS];
        [enc setVertexBytes:trail length:sizeof(trail) atIndex:0];
        [enc setVertexTexture:portrait atIndex:0];[enc setVertexTexture:alpha atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4 instanceCount:4*84*82];
        [enc endEncoding];
        return plumes;
    }
