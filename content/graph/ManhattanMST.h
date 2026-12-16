/**
 * Author: Tideology
 * Source: https://cp-algorithms.com/geometry/manhattan-distance.html
 * Description: 2D Manhattan MST, duplicates OK. Returns (weight,u,v) edges, 0-based.
 *  Needs UF(n).join(u,v). Coordinates, transforms and distances must fit ll.
 * Time: O(n \log n)
 * Status: stress-tested against Prim
 */
#pragma once
#include "../data-structures/UnionFind.h"

struct ManhattanMST{
  using E = array<ll, 3>;
  vector<E> build(vector<pair<ll,ll>> p){
    int n = sz(p); vi id(n); iota(all(id), 0);
    vector<E> e, ans;
    rep(k, 0, 4){
      auto sum = [&](int i){ return p[i].F + p[i].S; };
      sort(all(id), [&](int i, int j){ return sum(i)<sum(j); });
      map<ll,int> q;
      for(int i : id){
        auto [x,y] = p[i];
        auto it = q.lower_bound(-y);
        while(it != q.end()){
          int j = it->S;
          if(x-p[j].F < y-p[j].S) break;
          e.pb({sum(i)-sum(j), i, j});
          it = q.erase(it);
        }
        q[-y] = i;
      }
      for(auto& [x,y] : p) if(k&1) x=-x; else swap(x,y);
    }
    sort(all(e)); UF uf(n);
    for(auto [w,u,v] : e) if(uf.join(u,v)) ans.pb({w,u,v});
    return ans;
  }
};
