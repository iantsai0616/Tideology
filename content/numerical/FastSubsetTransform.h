/**
 * Author: Lucian Bicsi
 * Date: 2015-06-25
 * License: GNU Free Documentation License 1.2
 * Source: csacademy
 * Description: Bitwise convolution $c_z = \sum_{x\ {\rm op}\ y = z} a_x b_y$ for AND (default), OR, XOR.
 *  Equal power-of-two lengths. For $0 < mod < 2^{31}$ use entries in [0, mod), odd mod for XOR.
 *  With mod = 0 intermediates must fit int.
 * Usage: conv(a, b); conv(a, b, 0, '|'); conv(a, b, mod, '^');
 * Time: O(N \log N)
 * Status: stress-tested
 */
#pragma once

void FST(vi& a, bool inv, int mod = 0, char op = '&'){
  auto norm = [&](ll x){
    if(mod && x < 0) x += mod;
    if(mod && x >= mod) x -= mod;
    if(inv && op == '^') x = (x + (x&1)*mod)/2;
    return x;
  };
  for(int s = 1; s < sz(a); s *= 2)
    for(int i = 0; i < sz(a); i += 2*s) rep(j, i, i+s){
      int &x = a[j], &y = a[j+s];
      ll u = x, v = y;
      if(op == '^') x = norm(u+v), y = norm(u-v);
      else if(op == '|') y = norm(inv ? v-u : v+u);
      else x = norm(inv ? u-v : u+v);
    }
}
vi conv(vi a, vi b, int mod = 0, char op = '&'){
  FST(a, 0, mod, op); FST(b, 0, mod, op);
  rep(i, 0, sz(a)) a[i] = mod ? (ll)a[i]*b[i]%mod : a[i]*b[i];
  FST(a, 1, mod, op); return a;
}
