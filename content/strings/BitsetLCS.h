/**
 * Author: Tideology
 * Source: Hyyro, Bit-parallel LCS-length computation revisited (2004)
 * License: CC0
 * Description: lcs(a, b) = LCS length (no reconstruction); any bytes.
 * Time: $O(|a| |b| / 64)$, $O(256 |b| / 64)$ memory
 * Status: stress-tested
 */
#pragma once

typedef uint64_t ull;
int lcs(const string& a, const string& b){
  int W = (sz(b)+63) / 64, res = 0;
  vector<vector<ull>> M(256, vector<ull>(W));
  rep(j, 0, sz(b)) M[(unsigned char)b[j]][j/64] |= 1ULL<<(j%64);
  vector<ull> V(W, ~0ULL); // V = (V + (V & M[c])) | (V & ~M[c])
  for(unsigned char c : a){
    __uint128_t carry = 0;
    rep(w, 0, W){
      ull u = V[w] & M[c][w];
      carry += (__uint128_t)V[w] + u;
      V[w] = (ull)carry | (V[w] - u), carry >>= 64;
    }
  }
  for(ull v : V) res += __builtin_popcountll(~v);
  return res;
}
