#pragma once
#include "gallery.inc"
#include "cels.hpp"
#import <CoreText/CoreText.h>
#include <bit>
#include <limits>

// 小端：每个网格依次写 Vertex[n]、uint32_t[3*f]、Item[k]。
// 位姿按列保留，含原始剪切、负尺度和额外着色参数。清单只列出本次放入镜头的网格。
namespace album {
// 同一张图可被多个物件、不同 UV 窗口共用。文件名只认用户附件清单中的编号。
inline bool picture(const Object& ob){return ob.name.starts_with("~cel#");}
inline const cel::Stock& checkPicture(const Object& ob){
    const auto& source=cel::stock(ob.name.substr(5));
    if(std::filesystem::path(source.id).filename()!=source.id||source.width<=0||source.height<=0)
        throw std::runtime_error("原图编号或尺寸异常 "+ob.name);
    for(auto& v:ob.geo.v)if(v.c.w!=45||!std::isfinite(v.p.w)||!std::isfinite(v.n.w))
        throw std::runtime_error("图层顶点或材质异常 "+ob.name);
    for(auto& item:ob.inst){
        auto uv=item.extra,ink=item.tint;
        if(!(0<=uv.x&&uv.x<uv.z&&uv.z<=1&&0<=uv.y&&uv.y<uv.w&&uv.w<=1
             &&std::isfinite(ink.x)&&ink.x>=0&&ink.y>=0&&ink.y<=4&&ink.y==floorf(ink.y)
             &&ink.z>0&&ink.z<=1))
            throw std::runtime_error("图层裁切、亮度、模式或透明度异常 "+ob.name);
    }
    return source;
}
// 在保存网格时把 Metal 字库的方片转换成实体笔画。字形来自影片使用的本机系统字体，
// 轮廓只保留字形本身和孔洞，无须字体文件。影像另按使用情况随中间包保存。
struct Outlines{
 struct Edge{V a,b;};
 vector<Edge> edges;
 V last=O,first=O;
 static V point(CGPoint a){return V{float(a.x)/128.f,float(a.y)/128.f,0};}
 void line(V b){
   if(fabsf(last.y-b.y)>1.e-7f)edges.push_back({last,b});
   last=b;
 }
 static void path(void* ctx,const CGPathElement* e){
  auto& v=*static_cast<Outlines*>(ctx);auto p=e->points;
  V a=v.last;
  if(e->type==kCGPathElementMoveToPoint)v.first=v.last=point(p[0]);
  else if(e->type==kCGPathElementCloseSubpath)v.line(v.first);
  else if(e->type==kCGPathElementAddLineToPoint)v.line(point(p[0]));
  else{
   bool cubic=e->type==kCGPathElementAddCurveToPoint;
   V b=point(p[0]),c=point(p[1]),d=cubic?point(p[2]):c;
   int n=std::clamp(int(ceilf(24*(len(a-b)+len(b-c)+len(c-d)))),3,12);
   for(int i=1;i<=n;i++){
    float u=float(i)/n;
    V bc=mix(b,c,u),lo=mix(mix(a,b,u),bc,u);
    v.line(cubic?mix(lo,mix(bc,mix(c,d,u),u),u):lo);
   }
  }
 }
 Geo type(char32_t text){
  UniChar ch=UniChar(text);CGGlyph glyph=0;
  const bool latin=(text<128||text==U'ü');
  CTFontRef font=CTFontCreateWithName(latin?CFSTR("HelveticaNeue-Medium"):CFSTR("HiraginoSans-W5"),latin?107:110,nullptr);
  if(!CTFontGetGlyphsForCharacters(font,&ch,&glyph,1)){
   auto s=CFStringCreateWithCharacters(nullptr,&ch,1);
   auto fallback=CTFontCreateForString(font,s,CFRangeMake(0,1));CFRelease(s);CFRelease(font);font=fallback;
   if(!CTFontGetGlyphsForCharacters(font,&ch,&glyph,1)){CFRelease(font);throw std::runtime_error("铭牌字形缺失");}
  }
  CGRect bounds=CTFontGetBoundingRectsForGlyphs(font,kCTFontOrientationHorizontal,&glyph,nullptr,1);
  CGAffineTransform move=CGAffineTransformMakeTranslation(-CGRectGetMidX(bounds),latin?-37:-39.5);
  CGPathRef form=CTFontCreatePathForGlyph(font,glyph,&move);CFRelease(font);
  if(!form)throw std::runtime_error("铭牌轮廓缺失");
  CGPathApply(form,this,path);CGPathRelease(form);
  vector<float> rows;Geo g;
  for(auto& e:edges){rows.push_back(e.a.y);rows.push_back(e.b.y);}
  std::sort(rows.begin(),rows.end());rows.erase(std::unique(rows.begin(),rows.end()),rows.end());
  auto at=[](const Edge& e,float y){return V{mix(e.a.x,e.b.x,ramp(e.a.y,e.b.y,y)),y,0};};
  Paint ink{W,.653f,.012f,.53f};
  for(size_t j=1;j<rows.size();j++){
   auto a=rows[j-1],b=rows[j],h=(a+b)*.5f;if(b-a<.000001f)continue;
   vector<const Edge*> active;
   for(auto& e:edges)if(std::min(e.a.y,e.b.y)<h&&h<std::max(e.a.y,e.b.y))active.push_back(&e);
   std::sort(active.begin(),active.end(),[&](auto p,auto q){return at(*p,h).x<at(*q,h).x;});
   int winding=0;const Edge* left=nullptr;
   for(auto e:active){
    if(!winding)left=e;
    winding+=(e->b.y>e->a.y?1:-1);
    if(!winding){
     V p=at(*left,a),q=at(*e,a),r=at(*e,b),s=at(*left,b);
     auto n=g.v.size();
     if(q.x-p.x>.0000001f&&r.x-s.x>.0000001f)g.plane(p,q,r,s,Z,ink);
     else if(q.x-p.x>.0000001f)g.facet(p,q,r,ink,Z);
     else if(r.x-s.x>.0000001f)g.facet(p,r,s,ink,Z);
     for(size_t i=n;i<g.v.size();i++)g.v[i].n.xyz=Z;
    }
   }
   if(winding)throw std::runtime_error("铭牌轮廓未闭合 "+std::to_string(text));
  }
  return g;
 }
};
inline Cast inscriptions(const Cast& c){
 Cast clean;
 for(auto item:c.all.at(c.names.at("~jp_type")).inst){
  auto i=int(item.extra.x+.5f);
  if(i<0||i>=int(std::size(letter::codes))-1)throw std::runtime_error("铭牌索引超出字库");
  auto ch=letter::codes[i];if(ch==' '||ch==0x3000)continue;
  auto u=UniChar(ch);NSString* text=[NSString stringWithCharacters:&u length:1];
  string key="刻字 "+string(text.UTF8String);
  if(!clean.names.contains(key))clean.make(key,Outlines{}.type(ch));
  int mode=int(item.extra.y+.5f);
  item.tint.w=mode==letter::Paper||mode==letter::Oxide?.23f:mode==letter::Etch?.63f:1.57f;
  clean.all[clean.names.at(key)].inst.push_back(item);
 }
 return clean;
}
struct Export {
    std::filesystem::path folder;
    std::ofstream stream,manifest;
    std::map<int,string> seen;
    std::map<string,std::uintmax_t> images;
    bool ended=false;
    static string quote(const string& src){
        string r="\"";
        for(unsigned char ch:src){
            if(ch<32){char buf[8];std::snprintf(buf,sizeof(buf),"\\u%04x",unsigned(ch));r+=buf;}
            else{if(ch=='"'||ch=='\\')r+='\\';r+=char(ch);}
        }
        return r+'"';
    }
    explicit Export(string directory):folder(directory){
        static_assert(std::endian::native==std::endian::little);
        static_assert(sizeof(Vertex)==64 && sizeof(Item)==96 && sizeof(uint32_t)==4);
        std::filesystem::create_directories(folder);
        stream.exceptions(std::ios::badbit|std::ios::failbit);
        manifest.exceptions(std::ios::badbit|std::ios::failbit);
        stream.open(folder/"geometry.bin.tmp",std::ios::binary|std::ios::trunc);
        manifest.open(folder/"manifest.json.tmp",std::ios::trunc);
        stream.write("AMCAST01",8);
        manifest << R"({"format":"AMCAST01","binary":"geometry.bin","units":"studio","axis":"+Y up, +Z front","vertex":"4f position_u, 4f normal_v, 4f color_surface, 4f rough_metal_emit_custom","instance":"4f x, 4f y, 4f z, 4f translation, 4f tint_emit, 4f extra","assets":[)" << '\n';
    }
    template<class D> void put(const vector<D>& a){
        stream.write(reinterpret_cast<const char*>(a.data()),std::streamsize(sizeof(D)*a.size()));
    }
    void copyPicture(const Object& ob){
        const auto& src=checkPicture(ob);
        if(images.contains(src.id))return;
        const string name=string(src.id)+".png";
        const auto from=std::filesystem::path("footage/received")/name;
        const auto to=folder/"images"/name;
        if(!std::filesystem::is_regular_file(from)||std::filesystem::is_symlink(from))
            throw std::runtime_error("附件 PNG 缺失或不是本地原图 "+name);
        std::filesystem::create_directories(to.parent_path());
        std::filesystem::copy_file(from,to);
        images.emplace(src.id,std::filesystem::file_size(to));
    }
    void save(const Cast& c,int id,string name){
        if(ended||id<1||id>collection::count||name.empty()||seen.count(id))throw std::runtime_error("物件编号、名称或导出状态错误");
        if(!seen.empty())manifest << ",\n";
        manifest<<"{\"id\":"<<id<<",\"name\":"<<quote(name)<<",\"meshes\":[";
        size_t count=0;
        auto append=[&](const Object& ob){
            if(ob.inst.empty()||ob.name=="~jp_type")return;
            if(picture(ob))return;
            const auto& g=ob.geo;
            if(g.v.empty()||g.idx.empty()||g.idx.size()%3||*std::max_element(g.idx.begin(),g.idx.end())>=g.v.size())
                throw std::runtime_error("导出网格无效 "+ob.name);
            if(count++)manifest<<',';
            manifest<<"{\"name\":"<<quote(ob.name)<<",\"offset\":"<<stream.tellp()
                    <<",\"vertices\":"<<g.v.size()<<",\"faces\":"<<g.idx.size()/3<<",\"instances\":"<<ob.inst.size()<<'}';
            put(g.v);put(g.idx);put(ob.inst);
        };
        for(const auto& ob:c.all)append(ob);
        auto tags=inscriptions(c);
        for(const auto& ob:tags.all)append(ob);
        if(!count)throw std::runtime_error("物件没有可见实例 "+name);
        seen.emplace(id,std::move(name));
        manifest<<"]}";
    }
    void close(){
        if(ended)return;
        manifest<<"\n],\"bytes\":"<<stream.tellp()<<",\"images\":[";
        bool first=true;
        for(auto& [id,bytes]:images){
            const auto& spec=cel::stock(id);
            if(!first)manifest<<',';
            manifest<<"{\"id\":"<<quote(id)<<",\"path\":"<<quote("images/"+id+".png")
                    <<",\"width\":"<<spec.width<<",\"height\":"<<spec.height<<",\"bytes\":"<<bytes<<'}';
            first=false;
        }
        manifest<<"]}\n";
        stream.close();manifest.close();
        std::filesystem::rename(folder/"geometry.bin.tmp",folder/"geometry.bin");
        std::filesystem::rename(folder/"manifest.json.tmp",folder/"manifest.json");
        ended=true;
    }
};
} // namespace album
