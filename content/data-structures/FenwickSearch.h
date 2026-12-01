/**
 * Author: Tideology
 * Description: Fenwick tree with binary search on prefix sums.
 *  lower\_bound(k): smallest i with a[0] + ... + a[i] >= k (all a >= 0),
 *  n if none. With counts of values, the k-th smallest (1-indexed) is lower\_bound(k).
 * Usage: BIT b(n); b.add(i, x); b.sum(r); // a[0, r)
 * Time: O(\log N)
 * Status: stress-tested
 */
#pragma once

struct BIT {
  int n; vector<ll> t;
  BIT(int N) : n(N), t(N + 1){}
  void add(int i, ll x){ for(i++; i <= n; i += i & -i) t[i] += x; }
  ll sum(int r){ ll s = 0; for(; r; r -= r & -r) s += t[r]; return s; }
  int lower_bound(ll k){
    int pos = 0;
    for(int pw = n ? 1LL << __lg(n) : 0; pw; pw >>= 1)
      if(pos + pw <= n && t[pos + pw] < k) pos += pw, k -= t[pos];
    return pos;
  }
};
