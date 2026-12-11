/**
 * Author: Simon Lindholm
 * Date: 2016-12-15
 * License: CC0
 * Source: http://en.wikipedia.org/wiki/Floyd–Warshall_algorithm
 * Description: All-pairs shortest paths, directed, negative weights OK.
 *  Set m[i][j] = min weight of an edge $i \to j$, inf if none. Afterwards m[i][j] = distance,
 *  inf if no path, -inf if a negative cycle lies on some i-j walk.
 * Usage: m.assign(n, vector<ll>(n, inf)); floydWarshall(m);
 * Time: O(N^3)
 * Status: slightly tested
 */
#pragma once

const ll inf = 1LL << 62;
void floydWarshall(vector<vector<ll>>& m){
  int n = sz(m);
  rep(i, 0, n) m[i][i] = min(m[i][i], 0LL);
  rep(k, 0, n) rep(i, 0, n) rep(j, 0, n)
    if(m[i][k] != inf && m[k][j] != inf){
      auto newDist = max(m[i][k] + m[k][j], -inf);
      m[i][j] = min(m[i][j], newDist);
    }
  rep(k, 0, n) if(m[k][k] < 0) rep(i, 0, n) rep(j, 0, n)
    if(m[i][k] != inf && m[k][j] != inf) m[i][j] = -inf;
}
// No negative edges, inf = 1e18: branch-free, vectorizes, ~2x faster:
// rep(k, 0, n) rep(i, 0, n) rep(j, 0, n) m[i][j] = min(m[i][j], m[i][k] + m[k][j]);
