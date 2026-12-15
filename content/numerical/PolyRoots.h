/**
 * Author: Per Austrin
 * Description: Distinct real roots in [xmin, xmax], ascending. Approximate; beware clustered roots.
 * Usage: polyRoots({{2, -3, 1}}, -9, 9) // {1, 2}
 * Time: O(n^3 \log(1/\epsilon))
 */
#pragma once

#include "Polynomial.h"

vector<double> polyRoots(Poly p, double xmin, double xmax){
  while(sz(p.a) > 1 && !p.a.back()) p.a.pop_back();
  if(sz(p.a) <= 1) return {};
  if(sz(p.a) == 2){ double x = -p.a[0]/p.a[1];
    return vector<double>(xmin <= x && x <= xmax, x); }
  Poly der = p; der.diff();
  auto at = polyRoots(der, xmin, xmax);
  if(!p.a[0] && xmin < 0 && xmax > 0)
    at.insert(lower_bound(all(at), 0.), 0.);
  at.insert(at.begin(), xmin); at.pb(xmax);
  vector<double> ret;
  Poly scale = p;
  for(double& c : scale.a) c = abs(c);
  auto zero = [&](double x){
    return abs(p(x)) <= 1e-13 * scale(abs(x));
  };
  auto add = [&](double x){
    if(ret.empty() || abs(ret.back()-x) > 1e-7) ret.pb(x);
  };
  rep(i, 0, sz(at)){
    if(zero(at[i])) add(at[i]);
    if(i+1 == sz(at)) break;
    double l = at[i], r = at[i+1], fl = p(l), fr = p(r);
    if((fl > 0) == (fr > 0) || zero(l) || zero(r))
      continue;
    rep(it, 0, 80){
      double m = (l+r)/2, fm = p(m);
      if(!fm){ l = r = m; break; }
      if((fl > 0) == (fm > 0)) l = m, fl = fm; else r = m;
    }
    add((l+r)/2);
  }
  return ret;
}
