#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main unused_main
#include "../../content/contest/template.cpp"
#undef main
#pragma GCC diagnostic pop
#include "../../content/geometry/GeometryTemplate.cpp"
#include "../../content/geometry/CycTsearch.cpp"
#include "../../content/geometry/ConvexHull.cpp"
#include "../../content/geometry/HullDiameter.cpp"
#include "../../content/geometry/PolarAngleComp.cpp"
#include "../../content/geometry/MinkowskiSum.cpp"
#include "../../content/geometry/CircleConvexIntersection.cpp"
#include "../../content/geometry/CircleCircleIntersection.cpp"
#include "../../content/geometry/CircleCircleTangent.cpp"
#include "../../content/geometry/ConvexLineIntersection.cpp"
#include "../../content/geometry/CircleLineIntersection.cpp"
#include "../../content/geometry/PointInCircle.cpp"
#include "../../content/geometry/PointInConvex.cpp"
#include "../../content/geometry/HalfPlaneIntersection.cpp"
#include "../../content/geometry/HPIGeneralLine.cpp"
#include "../../content/geometry/MinimumEnclosingCircle.cpp"
#include "../../content/geometry/3DPoint.cpp"
#include "../../content/geometry/ConvexHull3D.cpp"
#include "../../content/geometry/DelaunayTriangulation.cpp"
#include "../../content/geometry/VoronoiDiagram.cpp"
#include "../../content/geometry/PolyUnion.cpp"
#include "../../content/geometry/CircleUnion.cpp"
#include "../../content/geometry/TangentPointToHull.cpp"
#include "../../content/geometry/Heart.cpp"
#include "../../content/geometry/RotatingSweepLine.cpp"
#include "../../content/geometry/VectorInPoly.cpp"
void dp(vector<pll> pts){ int n=sz(pts);
#include "../../content/geometry/ConvexHullDP.cpp"
}
#include "../../content/geometry/CountPointsInTriangle.cpp"
#include "../../content/geometry/ClosestPair.cpp"

using Poly = vector<pll>;
Poly hull(Poly v) {
  Poly h;
  for(int i : getConvexHull(v)) h.pb(v[i]);
  return h;
}
int area2(Poly h) {
  int s=0;
  rep(i,0,sz(h)) s+=cross(h[i], h[(i+1)%sz(h)]);
  return s;
}
mt19937 gen(138);
int rnd(int k){ return gen() % k; }
pll point(){ return {2*rnd(11)-10, 2*rnd(11)-10}; }

void check(Poly p){
  Poly h=hull(p);
  int n=sz(h), mn=LLONG_MAX, mx=0;
  if(sz(p)<2) return;
  rep(i,0,sz(p)) rep(j,0,i){
    mn=min(mn,abs2(p[i]-p[j]));
    mx=max(mx,abs2(p[i]-p[j]));
  }
  auto [i,j]=closestPair(p);
  assert(i!=j && mn==abs2(p[i]-p[j]));
  assert(hullDiameter(h).F==mx);
  auto t=triangulate(p);
  sort(all(p)); p.erase(unique(all(p)),p.end());
  int ar=0;
  assert(sz(t)%3==0);
  for(int k=0;k<sz(t);k+=3){
    auto a=t[k], b=t[k+1], c=t[k+2];
    assert(ori(a,b,c)>0);
    ar+=cross(b-a,c-a);
    for(auto q:p) assert(!in_cc({a,b,c},q));
  }
  assert(ar==area2(h));
  if(n<3) return;
  build_voronoi_line(sz(p),p);
  ll L=p.front().F==-1000000000 ? 1000000000 : 30;
  Poly box={{-L,-L},{L,-L},{L,L},{-L,L}};
  double sum=0;
  rep(k,0,sz(p)){
    auto &v=vec[k];
    rep(l,0,4) v.pb({box[l],box[(l+1)%4]});
    auto lines=halfPlaneInter(v);
    assert(sz(lines)>=3);
    vector<pdd> corners;
    rep(l,0,sz(lines)){
      auto [a,b]=lines[l]; auto [c,d]=lines[(l+1)%sz(lines)];
      auto q=intersect(a,b,c,d);
      for(auto x:p) assert(abs(q-pdd(p[k])) <= abs(q-pdd(x))+1e-7);
      corners.pb(q);
    }
    rep(l,0,sz(corners)) sum+=cross(corners[l],corners[(l+1)%sz(corners)]);
  }
  assert(abs(sum-8.*L*L)<1e-9*L*L);
  rep(r,0,10){
    pll a=point(),b=point();
    int o=1, lo=1,hi=-1;
    rep(k,0,n){
      o=min(o,ori(h[k],h[(k+1)%n],a));
      lo=min(lo,ori(a,b,h[k]));
      hi=max(hi,ori(a,b,h[k]));
    }
    assert(PointInConvex(h,a)==(o>0));
    assert(PointInConvex(h,a,false)==(o>=0));
    if(o<0){
      auto [s,e]=get_tangent(h,a);
      for(auto q:h) assert(ori(a,h[s],q)>=0 && ori(a,h[e],q)<=0);
    }
    if(a==b) continue;
    auto [s,e]=lineHull(a,b,h);
    assert((s<0)==(lo*hi>0));
    if(lo*hi<0){
      assert(s>=0 && e>=0);
      assert(ori(a,b,h[s])>=0 && ori(a,b,h[(s+1)%n])<0);
      assert(ori(a,b,h[e])<=0 && ori(a,b,h[(e+1)%n])>0);
    }
  }
}

void check3D(){
  int n=4+rnd(9);
  vector<Point> p;
  rep(i,0,n) p.emplace_back(rnd(5),rnd(5),rnd(5));
  convex_hull_3D h(p);
  set<vi> planes;
  rep(i,0,n) rep(j,0,i) rep(k,0,j){
    int lo=0,hi=0; vi face;
    rep(l,0,n){
      int d=sgn(volume(p[i],p[j],p[k],p[l]));
      if(!d) face.pb(l);
      lo=min(lo,d); hi=max(hi,d);
    }
    if(hi-lo==1) planes.insert(face);
  }
  assert(h.polygon_face_num()==sz(planes));
  for(auto f:h.res){
    Point a=h.P[f.a],b=h.P[f.b],c=h.P[f.c];
    auto v=cross3(a,b,c);
    assert(abs(v)>0);
    for(auto q:p){
      double d=dot(q-a,v)/abs(v);
      assert(d<=0 && abs(h.get_dis(q,f)+d)<1e-8);
    }
  }
}
void checkArea(){
  double r=rnd(15);
  auto F=[&](double x){
    x=min(r,x);
    if(!r) return 0.;
    return x*sqrt(r*r-x*x)+r*r*asin(x/r);
  };
  double a=rnd(20), b=a+1+rnd(20);
  vector<pdd> rect={{a,-20},{b,-20},{b,20},{a,20}};
  pdd O=point();
  double t=rnd(1000);
  for(auto &q:rect)
    q=O+q*cos(t)+perp(q)*sin(t);
  if(rnd(2)) reverse(all(rect));
  rect.pb(rect.front());
  assert(abs(areaPolyCircle(rect,O,r)-(F(b)-F(a)))<1e-6);
  // Near-parallel radii. acos(dot / lengths) can round to zero.
  assert(abs(areaPolyCircle({{0,0},{1e8,0},{1e8,1}}, {}, 2e8)-5e7)<1e-5);
}
void checkTriangle(Poly p){
  Poly q=p;
  rep(i,0,4) q.pb(point());
  TriCount tc(p,q);
  rep(i,0,10){
    int x=rnd(sz(p)),y=rnd(sz(p)),z=rnd(sz(p));
    auto a=p[x],b=p[y],c=p[z]; int count=0;
    for(auto u:q) count+=abs(ori(a,b,u)+ori(b,c,u)+ori(c,a,u))==3;
    assert(tc.query(x,y,z)==count);
  }
  Poly a=hull(p),b=hull(q),s;
  for(auto x:a) for(auto y:b) s.pb(x+y);
  auto h=hull(s); reorder_poly(h);
  assert(minkowski(a,b)==h);
}
signed main(){
  const ll w=1000000000;
  check({{-w,-w},{w,w},{-w,w},{w,-w},{w,w},{0,0}});
  rep(it,0,10000){
    Poly p(2+rnd(18));
    for(auto &q:p) q=point();
    check(p); check3D(); checkArea(); checkTriangle(p);
  }
  cout<<"Tests passed!\n";
}
