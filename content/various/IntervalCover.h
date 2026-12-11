/**
 * Author: Johan Sannemo
 * License: CC0
 * Description: cover(G, I) = indices into I of a minimum set of intervals covering G,
 *  left to right. Intervals half-open [l, r), any T. Empty if impossible or G empty. For
 *  closed intervals add \texttt{|| R.empty()} at (A).
 * Time: O(N \log N)
 * Status: Tested on kattis:intervalcover
 */
#pragma once

template<class T>
vi cover(pair<T, T> G, vector<pair<T, T>> I){
  vi S(sz(I)), R;
  iota(all(S), 0);
  sort(all(S), [&](int a, int b){ return I[a] < I[b]; });
  T cur = G.first;
  int at = 0;
  while(cur < G.second){ // (A)
    pair<T, int> mx = make_pair(cur, -1);
    while(at < sz(I) && I[S[at]].first <= cur){
      mx = max(mx, make_pair(I[S[at]].second, S[at]));
      at++;
    }
    if(mx.second == -1) return {};
    cur = mx.first;
    R.push_back(mx.second);
  }
  return R;
}
