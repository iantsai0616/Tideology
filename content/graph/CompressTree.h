/**
 * Author: Simon Lindholm
 * Date: 2016-01-14
 * License: CC0
 * Description: Virtual tree of node set S: S plus pairwise LCAs, edges compressed.
 *  Returns ret[i] = (index in ret of the parent, original node); ret[0] = (0, root).
 *  Needs preorder time[v] and lca(a, b). With HLD replace LCA by HLD<false> and time by pos.
 * Usage: vector<pii> t = compressTree(lca, S);
 * Time: $O(|S| \log |S|)$ + $O(|S|)$ LCA calls, $O(N)$ first resize
 * Status: Tested at CodeForces
 */
#pragma once

#include "LCA.h"

typedef vector<pair<int, int>> vpi;
vpi compressTree(LCA& lca, const vi& subset){
  if(subset.empty()) return {};
  static vi rev; rev.resize(sz(lca.time));
  vi li = subset, &T = lca.time;
  auto cmp = [&](int a, int b){ return T[a] < T[b]; };
  sort(all(li), cmp);
  int m = sz(li)-1;
  rep(i, 0, m){
    int a = li[i], b = li[i+1];
    li.push_back(lca.lca(a, b));
  }
  sort(all(li), cmp);
  li.erase(unique(all(li)), li.end());
  rep(i, 0, sz(li)) rev[li[i]] = i;
  vpi ret = {pii(0, li[0])};
  rep(i, 0, sz(li)-1){
    int a = li[i], b = li[i+1];
    ret.emplace_back(rev[lca.lca(a, b)], b);
  }
  return ret;
}
