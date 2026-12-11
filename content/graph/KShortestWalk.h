/**
 * Author: Tideology
 * Source: Eppstein, Finding the k shortest paths (1998)
 * Description: Lengths of the k shortest s-t walks (repeats OK), -1 if fewer.
 *  Directed E[i] = \{u, v, w\}, w >= 0.
 * Time: O((N + M) \log M + K \log K)
 * Status: stress-tested, Library Checker k\_shortest\_walk
 */
#pragma once

vector<ll> kShortest(int n, vector<array<ll, 3>>& E,
    int s, int t, int k){
  const ll INF = LLONG_MAX/4; vector<vector<pii>> R(n), out(n);
  rep(i, 0, sz(E)) R[E[i][1]].pb({E[i][0], i}),
    out[E[i][0]].pb({E[i][1], i});
  vector<ll> d(n, INF); vi par(n, -1), ord;
  typedef pair<ll, int> T;
  priority_queue<T, vector<T>, greater<T>> pq;
  for(pq.push({d[t] = 0, t}); sz(pq);){
    auto [du, u] = pq.top(); pq.pop();
    if(du > d[u]) continue;
    ord.pb(u);
    for(auto [v, i] : R[u]) if(du + E[i][2] < d[v])
      d[v] = du + E[i][2], par[v] = i, pq.push({d[v], v});
  } // 31cc79
  struct Node { ll key; int32_t to, l, r, rk; };
  vector<Node> h(1); vi H(n);
  auto merge = [&](auto&& self, int a, int b) -> int {
    if(!a || !b) return a ^ b;
    if(h[a].key > h[b].key) swap(a, b);
    h.pb(h[a]); int c = sz(h) - 1, r = self(self, h[c].r, b);
    h[c].r = r;
    if(h[h[c].l].rk < h[r].rk) swap(h[c].l, h[c].r);
    h[c].rk = h[h[c].r].rk + 1; return c;
  };
  for(int u : ord){
    if(par[u] >= 0) H[u] = H[E[par[u]][1]];
    for(auto [v, i] : out[u]) if(i != par[u] && d[v] < INF){
      h.pb({E[i][2] + d[v] - d[u], (int32_t)v, 0, 0, 1});
      H[u] = merge(merge, H[u], sz(h) - 1);
    }
  } // 8541c9
  vector<ll> res;
  if(d[s] < INF){ res.pb(d[s]);
    priority_queue<T, vector<T>, greater<T>> q;
    if(H[s]) q.push({d[s] + h[H[s]].key, H[s]});
    while(sz(q) && sz(res) < k){
      auto [c, x] = q.top(); q.pop(); res.pb(c); c -= h[x].key;
      for(int y:{h[x].l, h[x].r}) if(y) q.emplace(c+h[y].key,y);
      if(int y = H[h[x].to]) q.push({c+h[x].key+h[y].key, y});
    }
  }
  res.resize(k, -1); return res;
} // ca35aa
