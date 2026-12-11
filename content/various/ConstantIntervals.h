/**
 * Author: Simon Lindholm
 * Date: 2015-03-20
 * License: CC0
 * Source: me
 * Description: For f monotone on [from, to), calls g(lo, hi, val) for each maximal
 *  [lo, hi) with f = val, in order.
 * Usage: auto f = [\&](int x){ return v[x]; };
 *  constantIntervals(0, n, f, [\&](int lo, int hi, T val){...});
 * Time: O(k\log\frac{n}{k})
 * Status: tested
 */
#pragma once

template<class F, class G, class T>
void rec(int from, int to, F& f, G& g, int& i, T& p, T q){
  if(p == q) return;
  if(from == to){
    g(i, to, p);
    i = to; p = q;
  }else{
    int mid = (from + to) >> 1;
    rec(from, mid, f, g, i, p, f(mid));
    rec(mid+1, to, f, g, i, p, q);
  }
}
template<class F, class G>
void constantIntervals(int from, int to, F f, G g){
  if(to <= from) return;
  int i = from; auto p = f(i), q = f(to-1);
  rec(from, to-1, f, g, i, p, q);
  g(i, to, q);
}
