/**
 * Author: Tideology
 * Description: Set on [0,n). set(x,1) inserts, set(x,0) erases. For x in [0,n),
 *  next(x) returns the smallest element $\ge x$ or n, prev(x) the largest $\le x$ or -1.
 * Usage: FastSet s(n); s.set(x,1); s.has(x); s.next(x);
 * Time: $O(\log_{64} n)$ per operation, $O(1)$ has, $O(n/64)$ words
 * Status: stress-tested
 */
#pragma once

struct FastSet {
  using U = uint64_t;
  int n; vector<vector<U>> t;
  FastSet(int n) : n(n){
    do t.emplace_back(n=(n+63)/64); while(n>1);
  }
  bool has(int x){ return t[0][x/64]>>(x%64)&1; }
  void set(int x, bool on){
    for(auto& a:t){
      U& w=a[x/64], b=U(1)<<(x%64);
      if(on) w|=b; else w&=~b;
      if(!on && w) break;
      x/=64;
    }
  }
  int next(int x, int h=0){ // >= x or n
    if(h==sz(t) || x/64>=sz(t[h])) return n;
    U w=t[h][x/64]>>(x%64);
    if(w) return x+__builtin_ctzll(w);
    int j=next(x/64+1,h+1);
    return j==n ? n : 64*j+__builtin_ctzll(t[h][j]);
  }
  int prev(int x, int h=0){ // <= x or -1
    if(h==sz(t) || x<0) return -1;
    U w=t[h][x/64]<<(63-x%64);
    if(w) return x-__builtin_clzll(w);
    int j=prev(x/64-1,h+1);
    return j<0 ? -1 : 64*j+63-__builtin_clzll(t[h][j]);
  }
};
