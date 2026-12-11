/**
 * Author: Håkan Terelius
 * Date: 2009-09-25
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Euler's_totient_function
 * Description: calculatePhi() fills phi[i] $= \phi(i)$ for $i <$ LIM. $\phi(n) = n\prod_{p|n}(1-1/p)$,
 *  multiplicative; $\sum_{d|n}\phi(d) = n$; $\sum_{k \le n, \gcd(k, n)=1} k = n\phi(n)/2$ for $n > 1$.
 *  \textbf{Euler}: $\gcd(a, n) = 1 \Rightarrow a^{\phi(n)} \equiv 1 \pmod n$; for any a,
 *  $a^e \equiv a^{e \bmod \phi(n) + \phi(n)}$ if $e \ge \phi(n)$.
 *  \textbf{Fermat}: $a^{p-1} \equiv 1 \pmod p$ for prime $p \nmid a$.
 * Status: Tested
 */
#pragma once

const int LIM = 5000000;
int32_t phi[LIM]; // not ll: 20 MB

void calculatePhi(){
  rep(i, 0, LIM) phi[i] = i&1 ? i : i/2;
  for(int i = 3; i < LIM; i += 2) if(phi[i] == i)
    for(int j = i; j < LIM; j += i) phi[j] -= phi[j] / i;
}
