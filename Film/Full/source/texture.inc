    std::map<string,Tex> cels;
    id<MTLRenderPipelineState> platePS;
    Tex original(const string& name){
        // 同一背景拆成数个透视面时只读一次原图。
        auto baked=name.substr(0,name.find(char(33)));
        auto old=cels.find(baked);
        if(old!=cels.end())return old->second;
        auto stem=name.substr(5);stem=stem.substr(0,stem.find(char(33)));
        auto f=cel::stock(stem);
        @autoreleasepool {
          // The public build has no character or location textures.
          int pitch=4*f.width;
          vector<unsigned char> buffer(f.height*pitch,0);
          auto d=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:f.width height:f.height mipmapped:YES];
          d.storageMode=MTLStorageModeShared;d.usage=MTLTextureUsageShaderRead;
          auto plate=[dev newTextureWithDescriptor:d];
          if(!plate)throw std::runtime_error("显存不足 "+name);
          [plate replaceRegion:MTLRegionMake2D(0,0,f.width,f.height) mipmapLevel:0 withBytes:buffer.data() bytesPerRow:pitch];
          Cmd cmd=[queue commandBuffer];
          auto bl=[cmd blitCommandEncoder];[bl generateMipmapsForTexture:plate];[bl endEncoding];
          [cmd commit];[cmd waitUntilCompleted];if(cmd.error)metalError(cmd.error);
          cels.emplace(baked,plate);
          return plate;
        }
    }
    void expose(id<MTLRenderCommandEncoder> enc,const Cast& graph,const Frame& f,Batch& batch){
        struct CelDraw{float z;int model;int instance;};
        vector<CelDraw> shots;
        for(int i=0;i<graph.all.size();++i){
           const auto& ob=graph.all[i];if(!ob.name.starts_with("~cel#"))continue;
           if(ob.inst.size()>72){shots.push_back({dot(ob.inst[0].p.xyz-f.eye.xyz,f.axisZ.xyz),i,-1});continue;}
           for(int j=0;j<ob.inst.size();++j)
             shots.push_back({dot(ob.inst[j].p.xyz-f.eye.xyz,f.axisZ.xyz),i,j});
        }
        if(shots.empty())return;
        std::stable_sort(shots.begin(),shots.end(),[](CelDraw a,CelDraw b){return a.z>b.z;});
        [enc setRenderPipelineState:platePS];
        for(auto p:shots){
           const auto& ob=graph.all[p.model];auto& g=models[p.model];
           [enc setVertexBuffer:g.vertices offset:0 atIndex:0];
           [enc setVertexBuffer:batch.instances offset:batch.offsets[p.model]+std::max(p.instance,0)*sizeof(Item) atIndex:1];
           auto plate=original(ob.name);
           [enc setFragmentTexture:plate atIndex:4];
           bool blink=ob.name=="~cel#MAH_AMB"&&p.instance>=0&&ob.inst[p.instance].tint.y==8.f;
           [enc setFragmentTexture:(blink?original("~cel#MAH_AMB_closed"):plate) atIndex:5];
           [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:g.count indexType:MTLIndexTypeUInt32 indexBuffer:g.indices indexBufferOffset:0 instanceCount:(p.instance<0?ob.inst.size():1)];
        }
    }
