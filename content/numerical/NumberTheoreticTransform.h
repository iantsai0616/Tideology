/**
 * Author: David Rydh, Per Austrin
 * Date: 2003-03-16
 * Description: In-place NTT mod 998244353, helpers mul/add/sub/Pow. sz(a): power of 2, $\le$ N (max $2^{23}$);
 *  entries in [0, mod). ntt(a, true) inverts, incl. $1/n$. Product: Mul in Operation.h.
 *  Other NTT primes: NTT<P, root> f; f(a) (FastFourierTransformMod.h uses this).
 * Time: O(N \log N)
 * Status: stress-tested and benchmarked
 * //(2^16)+1, 65537, 3
 * 7*17*(2^23)+1, 998244353, 3
 * 1255*(2^20)+1, 1315962881, 3
 * 51*(2^25)+1, 1711276033, 29
 * only works when sz(A) + sz(B) - 1 <= N
 */
#pragma once
const int N = (1<<20); // change if necessary, has to be 2^k
const ll mod = 998244353, G = 3;
ll mul(ll a, ll b){ return a * b % mod; }
ll add(ll a, ll b){ return a + b < mod ? a + b : a + b - mod; }
ll sub(ll a, ll b){ return a < b ? a - b + mod : a - b; }
ll Pow(ll a, ll e){ ll r = 1; for(; e; e >>= 1, a = mul(a, a)) if(e & 1) r = mul(r, a); return r; }

template<ll P = mod, ll R = G> struct NTT {
  ll w[N];
  static ll pw(ll a, ll e){ ll r = 1; for(; e; e >>= 1, a = a * a % P) if(e & 1) r = r * a % P; return r; }
  NTT() { // w[k + j] = (2k-th root)^j
    for (int k = 1; k < N; k <<= 1) {
      ll dw = pw(R, (P - 1) / (2 * k)); w[k] = 1;
      for (int j = 1; j < k; ++j) w[k + j] = w[k + j - 1] * dw % P;
    }
  } // 0 <= a[i] < P
  void operator()(vector<ll>& a, bool inv = false) {
    int n = sz(a);
    for (int j = 1, x = 0; j < n - 1; ++j) {
      for (int k = n >> 1; (x ^= k) < k; k >>= 1);
      if (j < x) swap(a[x], a[j]);
    } // 5d9266
    for (int L = 2; L <= n; L <<= 1) {
      int dl = L >> 1;
      for (int i = 0; i < n; i += L) {
        for (int j = i, x = dl; j < i + dl; ++j, ++x) {
          ll tmp = a[j + dl] * w[x] % P;
          a[j + dl] = a[j] < tmp ? a[j] - tmp + P : a[j] - tmp;
          a[j] = a[j] + tmp < P ? a[j] + tmp : a[j] + tmp - P;
        }
      }
    }
    if (inv) {
      reverse(1 + all(a));
      ll invn = pw(n, P - 2);
      for (int i = 0; i < n; ++i)
        a[i] = a[i] * invn % P;
    }
  }
};
NTT<> ntt; // a080ef
