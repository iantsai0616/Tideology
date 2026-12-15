/**
 * Description: Area of disk (O, r) $\cap$ simple polygon (CW or CCW; need not be convex).
 * Usage: double a = areaPolyCircle(poly, O, r); // vector<pdd>
 * Time: O(N)
 */
double areaPolyCircle(const vector<pdd>& p, pdd O, double r){
  double S = 0, R = r*r;
  auto arc = [&](pdd a, pdd b){
    return R * atan2(cross(a, b), dot(a, b)); };
  rep(i, 0, sz(p)){
    pdd a = p[i]-O, b = p[(i+1)%sz(p)]-O, d = b-a;
    double h = cross(a, b), l = abs2(d);
    if(!h) continue;
    double t = -dot(a,d)/l, s = sqrt(max(0., R*l-h*h))/l;
    double x = max(0., t-s), y = min(1., t+s);
    if(x >= y) S += arc(a,b);
    else {
      pdd u = a+d*x, v = b-d*(1-y);
      S += arc(a,u) + h*(y-x) + arc(v,b);
    }
  }
  return fabs(S)/2;
}
