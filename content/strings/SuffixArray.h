/**
 * Author: 罗穗骞, chilli
 * Date: 2019-04-11
 * License: Unknown
 * Source: Suffix array - a powerful tool for dealing with strings
 * (Chinese IOI National team training paper, 2009)
 * Description: Includes the empty suffix: sa, lcp have size n+1, sa[0] = n; sa[i] =
 *  start of the i-th smallest suffix, lcp[i] = LCP(sa[i-1], sa[i]), lcp[0] = 0. No nul
 *  chars. For vi input: values in [1, lim), drop the (unsigned char) cast.
 * Usage: LCP(sa[i],sa[j]) = min(lcp[i+1..j]) for i < j
 * Time: O(n \log n)
 * Status: stress-tested, yosupo
 */
#pragma once

struct SuffixArray {
  vi sa, lcp;
  SuffixArray(string s, int lim=256){ // or vector<int>
    s.push_back(0); int n = sz(s), k = 0, a, b;
    vi x(n), y(n), ws(max(n, lim));
    rep(i, 0, n) x[i] = (unsigned char)s[i];
    sa = lcp = y, iota(all(sa), 0);
    for(int j=0, p=0; p<n; j=max<int>(1, j*2), lim=p){
      p = j, iota(y.begin(), y.begin()+j, n-j);
      rep(i, 0, n) if(sa[i] >= j) y[p++] = sa[i] - j;
      fill_n(ws.begin(), lim, 0);
      rep(i, 0, n) ws[x[i]]++;
      rep(i, 1, lim) ws[i] += ws[i - 1];
      for(int i = n; i--;) sa[--ws[x[y[i]]]] = y[i];
      swap(x, y), p = 1, x[sa[0]] = 0;
      rep(i, 1, n) a = sa[i - 1], b = sa[i], x[b] =
        (y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
    }
    for(int i = 0, j; i < n - 1; i++){
      if(k) k--;
      j = sa[x[i] - 1];
      while(s[i + k] == s[j + k]) k++;
      lcp[x[i]] = k;
    }
  }
};
