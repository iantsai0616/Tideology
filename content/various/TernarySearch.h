/**
 * Author: Simon Lindholm
 * Date: 2015-05-12
 * License: CC0
 * Source: own work
 * Description: Smallest i in [a, b] maximizing f, if $f(a) < \dots < f(i) \ge \dots \ge f(b)$.
 *  For min: < to > at (A), (B). Non-strict left side instead: (A) to <=, use <= at (B).
 * Usage: ternSearch(0, n-1, [\&](int i){return a[i];});
 * Time: O(\log(b-a))
 * Status: tested
 */
#pragma once

template<class F>
int ternSearch(int a, int b, F f){
  assert(a <= b);
  while((unsigned long long)b - a >= 5){
    int mid = a + ((unsigned long long)b - a) / 2;
    if(f(mid) < f(mid+1)) a = mid; // (A)
    else b = mid+1;
  }
  for(int i = a; i < b; ) if(f(a) < f(++i)) a = i; // (B)
  return a;
}
