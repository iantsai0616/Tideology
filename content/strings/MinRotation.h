/**
 * Author: Stjepan Glavina
 * License: Unlicense
 * Source: https://github.com/stjepang/snippets/blob/master/min_rotation.cpp
 * Description: Start of the lexicographically least rotation.
 * Usage: int i = minRotation(s); // s[i..]+s[..i) is min
 * Time: O(N)
 * Status: Stress-tested
 */
#pragma once

int minRotation(string s){
  int a=0, N=sz(s); s += s;
  rep(b, 0, N) rep(k, 0, N){
    unsigned char x=s[a+k], y=s[b+k];
    if(a+k == b || x < y){ b += max<int>(0, k-1); break; }
    if(x > y){ a = b; break; }
  }
  return a;
}
