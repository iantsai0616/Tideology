/**
 * Author: Tideology
 * Source: Duval's algorithm, https://cp-algorithms.com/string/lyndon_factorization.html
 * License: CC0
 * Description: Duval: $s = w_0 w_1 \dots w_{k-1}$, $w_0 \ge w_1 \ge \dots \ge w_{k-1}$,
 *  each $w_i$ strictly smaller than all its proper suffixes.
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

vector <string> duval(const string &s) {
  vector<string> ans;
  auto at = [&](int i){ return (unsigned char)s[i]; };
  for (int n = sz(s), i = 0, j, k; i < n; ) {
    for (j = i + 1, k = i; j < n && at(k) <= at(j); j++)
      k = (at(k) < at(j) ? i : k + 1);
    for (; i <= k; i += j - k)
      ans.pb(s.substr(i, j - k));
  }
  return ans;
}
