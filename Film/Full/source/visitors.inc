// 原画中两位听众各自占一层，独立于显示器、键盘和摄像机。
// 按 EV005A 的轮廓给网格设 UV，不取图中已经画好的机身，原文件保持不变。
// 曲线在所有采样顶点的高度上切分，发梢与肩外侧允许出现不连续区间。
struct BackView {
 struct Point {float x,y;};
 vector<Point> path;
 void line(float x,float y){path.push_back({x,y});}
 void curve(float x1,float y1,float x2,float y2,float x3,float y3){
    auto [x,y]=path.back();
    int n=std::clamp(int((hypotf(x1-x,y1-y)+hypotf(x2-x1,y2-y1)+hypotf(x3-x2,y3-y2))*.117f),5,34);
    for(int i=1;i<=n;++i){
       float u=i/float(n),w=1-u;
       auto v=[&](float a,float b,float c,float d){return w*w*(w*a+3*u*b)+u*u*(3*w*c+u*d);};
       line(v(x,x1,x2,x3),v(y,y1,y2,y3));
    }
 }
 Geo figure(float axis){
    Geo g;
    vector<float> ys;for(auto p:path)ys.push_back(p.y);
    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
    struct Edge{float l,r;};
    vector<Edge> spans;
    for(size_t j=1;j<ys.size();j++){
       spans.clear();float top=ys[j-1],bottom=ys[j];
       if(bottom-top<.0001f)continue;
       for(size_t k=0;k<path.size();k++){
          Point a=path[k],b=path[(k+1)%path.size()];
          if(b.y<a.y)std::swap(a,b);
          if(a.y>top||b.y<bottom)continue;
          auto x=[&](float y){return mix(a.x,b.x,(y-a.y)/(b.y-a.y));};
          spans.push_back({x(top),x(bottom)});
       }
       std::sort(spans.begin(),spans.end(),[](Edge a,Edge b){return a.l+a.r<b.l+b.r;});
       if(spans.size()%2)throw std::runtime_error("来访者轮廓未闭合");
       for(int i=1;i<spans.size();i+=2){
          auto vert=[&](float x,float y){
             return g.vert({(x-axis)*.00259f,(1080.f-y)*.00259f,0},Z,{W,.42f,0,1,45},x/1920.f,1-y/1080.f);
          };
          auto a=spans[i-1],b=spans[i];
          auto k=vert(a.r,bottom);vert(b.r,bottom);vert(b.l,top);vert(a.l,top);
          g.quad(k,k+1,k+2,k+3);
       }
    }
    return g;
 }
};
inline void observers(Cast& c){
 BackView o;
 o.line(0,1080);o.line(0,674);o.curve(72,623,82,602,107,591);o.curve(126,581,121,568,166,555);
 o.curve(168,523,150,491,144,481);o.curve(116,462,125,418,121,415);
 o.curve(116,442,111,468,120,484);o.curve(89,458,99,417,108,396);
 o.curve(92,409,78,409,74,403);o.curve(98,410,107,376,95,340);
 o.curve(80,309,70,303,91,239);o.curve(72,252,48,250,54,230);
 o.curve(54,248,87,242,100,218);o.curve(113,170,121,176,131,157);
 o.line(86,194);o.curve(103,152,124,132,173,119);
 o.curve(143,120,133,111,131,101);o.curve(142,120,193,102,210,86);
 o.curve(236,72,309,56,366,91);o.curve(337,66,289,54,265,60);
 o.curve(312,22,387,62,404,77);o.line(426,82);o.curve(398,62,377,29,382,6);
 o.curve(395,45,448,78,485,94);o.curve(463,68,475,35,490,25);
 o.curve(464,52,489,139,619,127);o.line(628,135);o.line(611,198);o.line(598,177);o.line(615,132);
 o.line(561,140);o.curve(602,171,608,196,618,230);
 o.curve(640,156,691,168,673,277);o.curve(673,246,670,211,658,195);
 o.curve(638,200,639,219,625,233);o.line(625,264);
 o.curve(654,257,684,347,665,388);o.curve(676,339,646,276,622,269);
 o.curve(619,277,628,295,618,322);o.curve(637,357,631,395,619,416);
 o.curve(627,397,623,363,611,339);o.curve(607,391,559,427,563,452);
 o.line(559,459);o.line(546,451);o.curve(532,470,543,507,523,536);
 o.curve(485,607,470,663,463,683);o.line(446,694);o.line(482,722);
 o.curve(558,743,732,745,778,787);o.curve(793,812,788,842,791,867);
 o.curve(804,932,800,989,802,1012);o.line(815,1055);o.line(815,1080);
 c.make("~cel#SG0_EV005A!visitor",o.figure(814));
 BackView m;
 m.line(1920,1080);m.line(1328,1080);m.curve(1331,1031,1347,1020,1359,1008);
 m.curve(1336,958,1342,882,1349,870);m.curve(1333,814,1355,763,1368,740);
 m.curve(1334,758,1326,786,1328,811);m.curve(1312,771,1338,731,1369,709);
 m.curve(1335,728,1301,704,1302,683);m.curve(1327,706,1396,692,1376,569);
 m.curve(1365,518,1384,488,1403,443);m.curve(1395,448,1371,450,1367,443);
 m.curve(1404,440,1407,416,1415,377);m.curve(1434,323,1497,241,1576,241);
 m.line(1598,245);m.curve(1576,232,1572,226,1572,194);
 m.curve(1576,214,1588,229,1599,235);m.curve(1576,205,1598,164,1615,147);
 m.curve(1594,181,1620,232,1658,232);m.curve(1718,227,1752,254,1767,257);
 m.curve(1759,243,1762,231,1770,222);m.curve(1762,237,1775,258,1792,266);
 m.curve(1875,315,1895,401,1905,461);m.line(1920,554);
 c.make("~cel#SG0_EV005A!host",m.figure(1320));
}
