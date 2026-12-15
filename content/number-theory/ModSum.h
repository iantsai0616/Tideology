/**
 * Author: Simon Lindholm
 * Date: 2015-06-23
 * License: CC0
 * Source: own work
 * Description: \texttt{modsum(to, c, k, m)} = $\sum_{i=0}^{\mathrm{to}-1}{(ki+c) \% m}$; \texttt{divsum} is
 *  the same with $\lfloor (ki+c)/m \rfloor$ ($c,k\ge0$). $m>0$, result must fit.
 * Time: $\log(m)$, with a large constant.
 * Status: Tested for all |k|, |c|, to, m <= 50, and on kattis:aladin
 */
#pragma once

typedef unsigned long long ull;
ull sumsq(ull to){ return to / 2 * ((to-1) | 1); }
/// ^ written in a weird way to deal with overflows correctly

ull divsum(ull to, ull c, ull k, ull m){
  ull res = k / m * sumsq(to) + c / m * to;
  k %= m; c %= m;
  if(!k) return res;
  ull to2 = ((__uint128_t)to * k + c) / m;
  return res + (to - 1) * to2 - divsum(to2, m-1 - c, m, k);
}

ll modsum(ull to, ll c, ll k, ll m){
  if((c %= m) < 0) c += m;
  if((k %= m) < 0) k += m;
  return to * c + k * sumsq(to) - m * divsum(to, c, k, m);
}
