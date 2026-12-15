/**
 * Author: Simon Lindholm
 * Date: 2015-05-12
 * License: CC0
 * Source: own work
 * Description: Smallest i in [a, b] maximizing f, if $f(a) < \dots < f(i) \ge \dots \ge f(b)$.
 *  For min use >. For the rightmost max use <= (strict decrease after it).
 * Usage: ternSearch(0, n-1, [\&](int i){return a[i];});
 * Time: O(\log(b-a))
 * Status: tested
 */
#pragma once

template<class F>
int ternSearch(int a, int b, F f){
  while(a < b){
    int m = a + ((unsigned long long)b - a) / 2;
    if(f(m) < f(m+1)) a = m+1;
    else b = m;
  }
  return a;
}
