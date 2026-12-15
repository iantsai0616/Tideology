/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi(s)[i] = longest proper prefix of s that is a suffix of s[0..i] (abacaba
 *  $\to$ 0010123). match(s, pat): start indices in s (empty matches all gaps).
 * Time: O(n)
 * Status: Tested on kattis:stringmatching
 */
#pragma once

vi pi(const string& s){
  vi p(sz(s));
  rep(i, 1, sz(s)){
    int g = p[i-1];
    while(g && s[i] != s[g]) g = p[g-1];
    p[i] = g + (s[i] == s[g]);
  }
  return p;
}

vi match(const string& s, const string& pat){
  vi p = pi(pat), res;
  int j = 0;
  if(pat.empty()) res.pb(0);
  rep(i, 0, sz(s)){
    while(j && pat[j] != s[i]) j = p[j-1];
    j += !pat.empty() && pat[j] == s[i];
    if(j == sz(pat)) res.pb(i+1-j), j = j ? p[j-1] : 0;
  }
  return res;
}
