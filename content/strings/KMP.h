/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi(s)[i] = longest proper prefix of s that is a suffix of s[0..i] (abacaba
 *  $\to$ 0010123). match(s, pat): start indices of pat in s. Neither string may contain NUL.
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
  vi p = pi(pat + '\0' + s), res;
  rep(i, sz(pat), sz(p))
    if(p[i] == sz(pat)) res.push_back(i - 2 * sz(pat));
  return res;
}
