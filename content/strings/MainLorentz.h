/**
 * Author: Tideology
 * Date: 2026-12-11
 * License: CC0
 * Source: https://cp-algorithms.com/string/main_lorentz.html
 * Description: All tandem repeats (squares) of s in $O(n \log n)$ groups: \{lo, hi, l\} means s[i, i+2l) is
 *  a square for every i in [lo, hi]. Each square is in exactly one group (total count can be $\Theta(n^2)$).
 *  Divide at the middle; a square crossing it is found from Z-values around its center.
 * Usage: vector<array<int, 3>> res; mainLorentz(s, res);
 * Time: O(n \log n)
 * Status: stress-tested, Library Checker run\_enumerate (via runs)
 */
#pragma once

#include "Zfunc.h"

void mainLorentz(const string& s, vector<array<int, 3>>& res, int sh = 0){
  int n = sz(s), nu = n / 2, nv = n - nu;
  if(n < 2) return;
  string u = s.substr(0, nu), v = s.substr(nu), ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());
  mainLorentz(u, res, sh), mainLorentz(v, res, sh + nu);
  vi z1 = Z(ru), z2 = Z(v + '#' + u), z3 = Z(ru + '#' + rv), z4 = Z(v);
  auto g = [](const vi& z, int i){ return i < sz(z) ? z[i] : 0; };
  rep(c, 0, n){
    bool left = c < nu;
    int l = left ? nu - c : c - nu + 1;
    int k1 = left ? g(z1, nu - c) : g(z3, n - (c - nu));
    int k2 = left ? g(z2, nv + 1 + c) : g(z4, c - nu + 1);
    int lo = max<int>(1, l - k2), hi = min<int>(l - left, k1); // l1 = length of the part left of c
    if(lo > hi) continue;
    if(left) res.push_back({sh + c - hi, sh + c - lo, l});
    else res.push_back({sh + c - l - hi + 1, sh + c - l - lo + 1, l});
  }
} // 9caa75
