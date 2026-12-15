/**
 * Author: Lucian Bicsi
 * Date: 2015-06-25
 * License: GNU Free Documentation License 1.2
 * Source: csacademy
 * Description: conv(a, b): $c_z = \sum_{x \& y = z} a_x b_y$, sizes equal powers of 2. For OR/XOR use the
 *  commented lines below. With mod: entries in [0, mod), AND/OR only. Else intermediates must fit int.
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

void FST(vi& a, bool inv, int mod = 0){
  for(int n = sz(a), step = 1; step < n; step *= 2){
    for(int i = 0; i < n; i += 2 * step) rep(j, i, i+step){
      int &x = a[j], &y = a[j + step]; // swap for OR
      // tie(x,y) = pii(x+y,x-y); continue; // XOR
      ll z = (ll)x + (inv ? -1LL*y : y);
      if(mod && z < 0) z += mod;
      if(mod && z >= mod) z -= mod;
      x = z;
    }
  }
  // if(inv) for(int& x : a) x /= sz(a); // XOR
}
vi conv(vi a, vi b, int mod = 0){
  FST(a, 0, mod); FST(b, 0, mod);
  rep(i, 0, sz(a)) a[i] = mod ? (ll)a[i]*b[i]%mod : a[i]*b[i];
  FST(a, 1, mod); return a;
}
