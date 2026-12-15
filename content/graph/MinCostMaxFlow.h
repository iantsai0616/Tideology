/**
 * Author: Stanford, KACTL
 * Source: Stanford notebook, https://github.com/kth-competitive-programming/kactl
 * Description: Min-cost max-flow, successive shortest paths; fast for few augmentations.
 *  Negative costs: call setpi(s) first; negative cycles: use CostScalingMCMF. Uses GNU PBDS.
 * Usage: MCMF g(n); g.addEdge(u, v, cap, cost);
 *  auto [flow, cost] = g.maxflow(s, t);
 * Time: O(F E \log V), setpi O(VE)
 * Status: Stress-tested by KACTL
 */
#pragma once

const ll MCMF_INF = numeric_limits<ll>::max() / 4;
struct MCMF{
  struct edge{
    int from, to, rev;
    ll cap, cost, flow;
  };
  int N;
  vector<vector<edge>>ed;
  vi seen;
  vector<ll>dist, pi;
  vector<edge*>par;
  MCMF(int n) : N(n), ed(n), seen(n), dist(n), pi(n), par(n){}
  void addEdge(int from, int to, ll cap, ll cost){
    int r = sz(ed[to]) + (from == to);
    ed[from].pb({from, to, r, cap, cost, 0});
    ed[to].push_back({to, from, sz(ed[from])-1, 0, -cost, 0});
  } // 02c478
  void path(int s){
    fill(all(seen), 0); fill(all(par), nullptr);
    fill(all(dist), MCMF_INF); dist[s] = 0;
    using P = pair<ll, int>;
    using PQ = __gnu_pbds::priority_queue<P, greater<P>>;
    PQ pq;
    vector<PQ::point_iterator> its(N);
    pq.push({0, s});
    while(!pq.empty()){
      int v = pq.top().S;
      pq.pop();
      seen[v] = 1;
      ll di = dist[v] + pi[v];
      for(edge &e : ed[v]){
        if(seen[e.to]) continue;
        if(e.cap - e.flow <= 0) continue;
        ll val = di - pi[e.to] + e.cost;
        if(val < dist[e.to]){
          dist[e.to] = val;
          par[e.to] = &e;
          if(its[e.to] == pq.end()){
            its[e.to] = pq.push({dist[e.to], e.to});
          }else{
            pq.modify(its[e.to], {dist[e.to], e.to});
          }
        }
      }
    }
    rep(i, 0, N){
      if(dist[i] != MCMF_INF){
        pi[i] = min(pi[i] + dist[i], MCMF_INF);
      }
    }
  } // d487e4
  pair<ll, ll> maxflow(int s, int t){
    ll totflow = 0; __int128 totcost = 0;
    while(s != t && (path(s), seen[t])){
      ll fl = MCMF_INF;
      for(edge *x = par[t]; x; x = par[x->from]){
        fl = min(fl, x->cap - x->flow);
      }
      totflow += fl;
      for(edge *x = par[t]; x; x = par[x->from]){
        x->flow += fl;
        ed[x->to][x->rev].flow -= fl;
      }
    }
    rep(i, 0, N) for(edge &e : ed[i])
      if(e.cap) totcost += (__int128)e.cost * e.flow;
    return {totflow, (ll)totcost};
  } // 665022
  // Negative edges: run setpi(s); rerun after changing source or flow.
  void setpi(int s){
    fill(all(pi), MCMF_INF);
    pi[s] = 0;
    int it = N, ch = 1;
    ll v;
    while(ch-- && it--){
      rep(i, 0, N){
        if(pi[i] == MCMF_INF) continue;
        for(edge &e : ed[i]){
          if(e.cap - e.flow <= 0) continue;
          if((v = pi[i] + e.cost) < pi[e.to]){
            pi[e.to] = v;
            ch = 1;
          }
        }
      }
    }
    assert(it >= 0); // negative cost cycle
  }
}; // 1b0c71
