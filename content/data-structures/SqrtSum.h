/**
 * Description: Point add, range sum on [0, n); suits Mo. kth(k) = min p with
 *  $a_0+\dots+a_p > k$, else n (k-th smallest of counts, 0-indexed; $a \ge 0$).
 * Usage: SqrtSum s(n); s.add(i, v); s.query(l, r); // [l, r)
 * Time: O(1) add, O(\sqrt N) query/kth
 * Status: stress-tested
 */
#pragma once

struct SqrtSum {
  int n, B; vector<ll> a, blk;
  SqrtSum(int n_) : n(n_), B((int)sqrt(n_)+1), a(n_), blk(n_/B+1){}
  void add(int i, ll v){ a[i]+=v, blk[i/B]+=v; } // a[i] += v
  ll query(int l, int r){
    ll s=0;
    for(; l<r and l%B; l++) s+=a[l];
    for(; l+B<=r; l+=B) s+=blk[l/B];
    for(; l<r; l++) s+=a[l];
    return s;
  }
  int kth(ll k){
    int b=0, i;
    for(; b<sz(blk) and blk[b]<=k; b++) k-=blk[b];
    for(i=b*B; i<n and a[i]<=k; i++) k-=a[i];
    return min(i, n);
  }
};
