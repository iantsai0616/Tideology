/**
 * Author: Tideology
 * Source: Astra, https://qoj.ac/blog/milmon/blog/9836
 * Description: Static minimum on nonempty [l,r). Bit j of s[i] marks i-j on the
 *  monotone stack. Sparse table over blocks of 16.
 * Usage: RMQ rmq(a); rmq.query(l, r);
 * Time: $O(n+b\log(b+1))$ build and space ($b=\lfloor n/16\rfloor$), $O(1)$ query
 * Status: stress-tested
 */
#pragma once

template<class T> struct RMQ {
  vector<T> a; vector<unsigned> s; vector<vector<T>> t;
  T small(int l, int r) const {
    return a[r-1-__lg(s[r-1] & (~0U >> (32-(r-l))))];
  }
  T query(int l, int r) const {
    if(r-l <= 32) return small(l,r);
    int i=(l+15)/16, j=r/16, k=__lg(j-i);
    return min({small(l,l+16), small(r-16,r),
                t[k][i], t[k][j-(1<<k)]});
  }
  RMQ(const vector<T>& v) : a(v), s(sz(v)){
    int b=sz(a)/16; t.emplace_back(b);
    unsigned x=0;
    rep(i, 0, sz(a)){
      while(x && a[i] < a[i-1-__builtin_ctz(x)]) x &= x-1;
      s[i] = x = 2*x+1;
      if(i%16==15) t[0][i/16] = small(i-15,i+1);
    }
    for(int w=1; 2*w<=b; w*=2){
      auto& p=t.back(); vector<T> q(b-2*w+1);
      rep(i, 0, sz(q)) q[i]=min(p[i], p[i+w]);
      t.pb(move(q));
    }
  }
};
