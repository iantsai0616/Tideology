/**
 * Author: Johan Sannemo
 * License: CC0
 * Description: cover(G, I): indices of a min cover of G by intervals in I; half-open, any T;
 *  empty if impossible. Closed: add \texttt{|| R.empty()} at (A).
 * Time: O(N \log N)
 * Status: Tested on kattis:intervalcover
 */
#pragma once

template<class T>
vi cover(pair<T, T> G, const vector<pair<T, T>>& I){
  vi S(sz(I)), R;
  iota(all(S), 0);
  sort(all(S), [&](int a, int b){ return I[a] < I[b]; });
  T cur = G.first;
  int at = 0;
  while(cur < G.second){ // (A)
    pair<T, int> mx = {cur, -1};
    while(at < sz(I) && I[S[at]].first <= cur){
      mx = max(mx, make_pair(I[S[at]].second, S[at]));
      at++;
    }
    if(mx.second == -1) return {};
    cur = mx.first;
    R.pb(mx.second);
  }
  return R;
}
