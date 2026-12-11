/**
 * Description: Area of disk (O, r) $\cap$ simple polygon (CW or CCW; need not be convex).
 * Usage: double a = areaPolyCircle(poly, O, r); // vector<pdd>
 * Time: O(N)
 */
const double PI = acos(-1);
double _area(pdd pa, pdd pb, double r){	
  if(abs(pa)<abs(pb)) swap(pa, pb);
  if(abs(pb)<eps) return 0;
  double S, h, theta;
  double a=abs(pb),b=abs(pa),c=abs(pb-pa);
  double B = acos(clamp(dot(pb,pb-pa) / a / c, -1.0, 1.0));
  double C = acos(clamp(dot(pa,pb) / a / b, -1.0, 1.0));
  if(a > r){
    S = (C/2)*r*r;
    h = a*b*sin(C)/c;
    if(h < r && B < PI/2) S -= acos(h/r)*r*r - h*sqrt(r*r-h*h);
  }
  else if(b > r){
    theta = PI - B - asin(sin(B)/r*a);
    S = .5*a*r*sin(theta) + (C-theta)/2*r*r;
  }
  else S = .5*sin(C)*a*b;
  return S;
}
double areaPolyCircle(const vector<pdd>& poly, pdd O, double r){
  double S=0; int n=sz(poly);
  rep(i, 0, n){ pdd p = poly[i], q = poly[(i+1)%n];
    S += _area(p-O, q-O, r)*ori(O, p, q); }
  return fabs(S);
}
