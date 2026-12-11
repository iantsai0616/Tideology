/**
 * Author: chilli
 * License: CC0
 * Description: z[i] = length of the longest common prefix of s[i..] and s,
 *  z[0] = 0 (abacaba $\to$ 0010301).
 * Usage: Z(p+'\#'+s)[i] == sz(p) iff p occurs at i-sz(p)-1
 * Time: O(n)
 * Status: stress-tested
 */
#pragma once

vi Z(const string& S){
  vi z(sz(S));
  int l = -1, r = -1;
  rep(i, 1, sz(S)){
    z[i] = i >= r ? 0 : min(r - i, z[i - l]);
    while(i + z[i] < sz(S) && S[i + z[i]] == S[z[i]])
      z[i]++;
    if(i + z[i] > r)
      l = i, r = i + z[i];
  }
  return z;
}
