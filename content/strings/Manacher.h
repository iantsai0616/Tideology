/**
 * Author: User adamant on CodeForces
 * Source: http://codeforces.com/blog/entry/12143
 * Description: p[0][i] = max k with s[i-k, i+k) a palindrome (even), p[1][i] = max k
 *  with s[i-k, i+k] one (odd). Longest = max of $2p[0][i]$, $2p[1][i]+1$.
 * Time: O(N)
 * Status: Stress-tested
 */
#pragma once

array<vi, 2> manacher(const string& s){
  int n = sz(s);
  array<vi, 2> p = {vi(n+1), vi(n)};
  rep(z, 0, 2) for(int i=0, l=0, r=0; i < n; i++){
    int t = r-i+!z;
    if(i<r) p[z][i] = min(t, p[z][l+t]);
    int L = i-p[z][i], R = i+p[z][i]-!z;
    while(L>=1 && R+1<n && s[L-1] == s[R+1])
      p[z][i]++, L--, R++;
    if(R>r) l=L, r=R;
  }
  return p;
}
