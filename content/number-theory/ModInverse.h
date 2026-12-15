/**
 * Author: Simon Lindholm
 * Description: inverses(n, mod)[i] $= i^{-1}$ for $1 \le i < n$; prime mod $<2^{31}$, $n \le$ mod.
 * Time: O(n)
 * Status: stress-tested
 */
#pragma once

vector<ll> inverses(int n, ll mod){
  vector<ll> inv(n);
  if(n > 1) inv[1] = 1;
  rep(i, 2, n) inv[i] = mod - mod / i * inv[mod % i] % mod;
  return inv;
}
