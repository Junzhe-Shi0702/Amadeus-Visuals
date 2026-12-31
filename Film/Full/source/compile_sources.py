"""只组合当前动画用到的渲染器与着色器。无外部下载。"""
from pathlib import Path
import sys
lib=Path('../source')
s=Path('source')
def read(n):
 p=s/n
 return p.read_text() if p.exists() else ''
r=(lib/'renderer.hpp').read_text().replace('#include "stage.hpp"','#import <CoreText/CoreText.h>\n#include "letterpress.hpp"').replace('#include "wipe.hpp"','')
r=r.replace('    int w,h,shadowSize,quality,stride;',read('credit_05h.inc')+'\n'+read('font.inc')+'\n    int w,h,shadowSize,quality,stride;')
r=r.replace('        NSError *err=nil;\n        NSString* code=', '        buildFont();score05();\n        NSError *err=nil;\n        NSString* code=')
r=r.replace('[enc setFragmentBytes:&f length:sizeof(Frame) atIndex:2];','[enc setFragmentBytes:&f length:sizeof(Frame) atIndex:2];[enc setFragmentTexture:(f.ages.w==5233.f?titleAtlas:glyphAtlas) atIndex:3];')
r=r.replace('@"source/light.metal"','@"build/scene.metal"').replace('@"source/filter.inc"','@"build/print.inc"').replace('@"source/masks.metal"','@"build/exposure.metal"')
r=r.replace("if(mirror&&obj.name.front()=='~')continue;", 'if(mirror&&obj.name.front()==\'~\'&&obj.name!="~jp_type")continue;')
sh=(lib/'light.metal').read_text().replace('texture2d<float> background[[texture(2)]]','texture2d<float> background[[texture(2)]],texture2d<float> glyphs[[texture(3)]]')
sh=sh.replace('light+=a*emit;',read('glyph.metalinc')+'\n'+read('rain.metalinc')+'\n'+read('surface.metalinc')+'\n'+read('cortex.metalinc')+'\n'+read('capsule.metalinc')+'\n'+'light+=a*emit;')
sh=sh.replace('light=mix(c,light,.083+.30*fres)*(1.-.042*q)+.28*reflection*fres;', '''light=mix(c,light,.083+.30*fres)*(1.-.042*q)+.28*reflection*fres;
        if(f.special.y>.5){light=mix(light,background.sample(clampS,screen).rgb,.068+.162*(1.-nv));}''')
for old,new in [('filter.inc','print.inc')]:
 p=Path('build')/new;p.write_text(read('coda.metalinc')+'\n'+read('grade_05h.metalinc')+'\n'+(read(old) or (lib/old).read_text()).replace('    if(f.grade.z>0){',read('broadcast_05k.metalinc')+'\n'+read('finder_05l.metalinc')+'\n    if(f.grade.z>0){'))

# Attach non-destructive original plates to meshes, with the lens and depth pass intact.
r=r.replace('#include "letterpress.hpp"', '#include "cels.hpp"')
r=r.replace('    Batch& update(',read('texture.inc')+'\n'+read('frame_05j.inc')+'\n'+read('comet_05j.inc')+'\n'+read('fiction_05i.inc')+'\n    Batch& update(')
r=r.replace('        joinPS=compute(@"cutComposite");','        platePS=pipeline(@"mainVertex",@"plateFragment");joinPS=compute(@"sharedExposure");')
r=r.replace('if(!n)continue;','if(!n||obj.name.starts_with("~cel#"))continue;')
r=r.replace('if(!light){[enc setRenderPipelineState:skyPS];[enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];}', 'if(!light){[enc setRenderPipelineState:skyPS];[enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];if(f.special.y> -1.5f)expose(enc,graph,f,b);}')
r=r.replace('#include "cels.hpp"', '#include "cels.hpp"\n#include "clockwork.hpp"\n#include "cortex.hpp"')
r=r.replace('    void preparePlates()', '    Frame sourceGlass{},targetGlass{};\n    id<MTLComputePipelineState> rxGlassPS;\n    void preparePlates()')
r=r.replace('        post(cmd,main,destination);','        if(destination&&destination==exitPlate)sourceGlass=main;\n        if(destination&&destination==enterPlate)targetGlass=main;\n        post(cmd,main,destination);')
a=r.index('    void join(')
b=r.index('    template<typename Fn>void render',a)
r=r[:a]+"""    Tex roofPlate05m=nil;
    Tex roof05m(){
        if(!roofPlate05m)roofPlate05m=texture(MTLPixelFormatBGRA8Unorm,w,h);
        return roofPlate05m;
    }
    void join(const longplay::ExposureCue& m,int frame){
        Cmd cmd=[queue commandBuffer];Q u={m.progress,float(frame),float(m.kind),0};
        auto c=[cmd computeCommandEncoder];
        if(m.enter==longplay::Rain){
            if(sourceGlass.glow.w!=5306.f)throw std::runtime_error("RX 灯罩未对准来源机位");
            if(!rxGlassPS)rxGlassPS=compute(@"rxThrough");
            Q glass[4]={to4(sourceGlass.eye.xyz-sourceGlass.glow.xyz,float(frame)),
                        sourceGlass.axisX,sourceGlass.axisY,sourceGlass.axisZ};
            [c setComputePipelineState:rxGlassPS];[c setBytes:glass length:sizeof(glass) atIndex:0];
        }else{
            Q marks[]={u,sourceGlass.glow,sourceGlass.ages,targetGlass.glow,targetGlass.ages};
            [c setComputePipelineState:joinPS];[c setBytes:marks length:sizeof(marks) atIndex:0];
        }
        [c setTexture:exitPlate atIndex:0];[c setTexture:enterPlate atIndex:1];
        [c setTexture:((m.kind==3&&frame>=10096)?roofPlate05m:exitPlate) atIndex:2];
        [c setTexture:finished atIndex:3];dispatch(c,finished);transferOut(cmd);
    }
"""+r[b:]
r=r.replace('NSString* matte=', 'NSString* exposure=').replace('stringByAppendingString:matte','stringByAppendingString:exposure')
assert 'm.link.' not in r and 'cutComposite' not in r and 'source/masks' not in r
r=r.replace('[c setTexture:(destination?destination:finished) atIndex:7];', '[c setTexture:sheet05 atIndex:8];[c setTexture:(destination?destination:finished) atIndex:7];')
Path('source/renderer.hpp').write_text(r)
Path('build/scene.metal').write_text(sh+'\n'+read('cel.metalinc'))
Path('build/exposure.metal').write_text(read('exposure.metal')+'\n'+read('rx.metalinc')+'\n'+read('echo_05m.metalinc')+'\n'+read('dream_05i.metalinc').replace('// 05j 追加摄影',read('comet_05j.metalinc')+'\n'+read('passing_05j.metalinc')+'\n'+read('negative_05j.metalinc')))
