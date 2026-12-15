/**
 * Author: Simon Lindholm
 * Date: 2015-03-15
 * License: CC0
 * Source: own work
 * Description: Polynomial hash mod $2^{64}-1$. hashInterval(a, b) hashes s[a, b), like
 *  hashString; getHashes(s, L)[i] hashes s[i, i+L).
 * Usage: HashInterval hi(s); H x = hi.hashInterval(a, b);
 * Status: stress-tested
 */
#pragma once

// Arithmetic mod 2^64-1. 2x slower than mod 2^64 and more
// code, but works on evil test data (e.g. Thue-Morse, where
// ABBA... and BAAB... of length 2^10 hash the same mod 2^64).
// "typedef ull H;" instead if you think test data is random,
// or work mod 10^9+7 if the Birthday paradox is not a problem.
typedef uint64_t ull;
struct H {
  ull x; H(ull x_=0) : x(x_){}
  H operator+(H o) const { return x + o.x + (x + o.x < x); }
  H operator-(H o) const { return *this + ~o.x; }
  H operator*(H o) const { auto m = (__uint128_t)x * o.x;
    return H((ull)m) + (ull)(m >> 64); }
  ull get() const { return x + !~x; }
  bool operator==(H o) const { return get() == o.get(); }
  bool operator<(H o) const { return get() < o.get(); }
}; // e45d8f
static const H C = (ll)1e11+3; // (order ~ 3e9; random also ok)

H sym(char c){ return 1 + (unsigned char)c; }
struct HashInterval {
  vector<H> ha, pw;
  HashInterval(const string& str) : ha(sz(str)+1), pw(ha){
    pw[0] = 1;
    rep(i, 0, sz(str))
      ha[i+1] = ha[i] * C + sym(str[i]),
      pw[i+1] = pw[i] * C;
  }
  H hashInterval(int a, int b) const { // hash [a, b)
    return ha[b] - ha[a] * pw[b - a];
  }
}; // 9c8afe

H hashString(const string& s){
  H h{}; for(char c:s) h=h*C+sym(c); return h;
}

vector<H> getHashes(const string& str, int length){
  if(sz(str) < length) return {};
  H h = 0, pw = 1;
  rep(i, 0, length)
    h = h * C + sym(str[i]), pw = pw * C;
  vector<H> ret = {h};
  rep(i, length, sz(str)){
    ret.pb(h = h*C + sym(str[i]) - pw*sym(str[i-length]));
  }
  return ret;
} // 5ed728
