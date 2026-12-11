/**
 * Author: Tideology
 * Source: Duval's algorithm, https://cp-algorithms.com/string/lyndon_factorization.html
 * License: CC0
 * Description: Lyndon factorization: splits s into $s = w_0 w_1 \dots w_{k-1}$ with
 * $w_0 \ge w_1 \ge \dots \ge w_{k-1}$, where each $w_i$ is strictly smaller than all its proper suffixes.
 * Time: O(N)
 * Status: stress-tested
 */
#pragma once

vector <string> duval(const string &s) {
  vector <string> ans;
  for (int n = sz(s), i = 0, j, k; i < n; ) {
    for (j = i + 1, k = i; j < n && s[k] <= s[j]; j++)
      k = (s[k] < s[j] ? i : k + 1);
    for (; i <= k; i += j - k)
      ans.pb(s.substr(i, j - k));
  }
  return ans;
}