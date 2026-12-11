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
  double cosB = dot(pb,pb-pa) / a / c, B = acos(clamp(cosB, -1.0, 1.0));
  double cosC = dot(pa,pb) / a / b, C = acos(clamp(cosC, -1.0, 1.0));
  if(a > r){
    S = (C/2)*r*r;
    h = a*b*sin(C)/c;
    if (h < r && B < PI/2) S -= (acos(h/r)*r*r - h*sqrt(r*r-h*h));
  }
  else if(b > r){
    theta = PI - B - asin(sin(B)/r*a);
    S = .5*a*r*sin(theta) + (C-theta)/2*r*r;
  }
  else S = .5*sin(C)*a*b;
  return S;
}
double areaPolyCircle(const vector<pdd> poly,const pdd &O,const double r){
  double S=0;
  for(int i=0;i<sz(poly);++i)
    S+=_area(poly[i]-O,poly[(i+1)%sz(poly)]-O,r)*ori(O,poly[i],poly[(i+1)%sz(poly)]);
  return fabs(S);
}
