#include "../utilities/template.h"
#include "../../content/data-structures/MoQueries.h"

int main(){
  mt19937 rng(1);
  rep(it, 0, 1000){
    int n=rng()%100+1, q=rng()%200; vi a(n); for(int &x:a)x=rng()%100;
    vector<pii> ask(q); for(auto &[l, r]:ask) l=rng()%n, r=rng()%(n+1), l=min(l, r);
    ll sum=0;
    auto ans=mo(ask, [&](int i, int){sum+=a[i];}, [&](int i, int){sum-=a[i];}, [&]{return sum;}, max(1, (int)(n/sqrt(max(q, 1)))));
    rep(i, 0, q) assert(ans[i]==accumulate(a.begin()+ask[i].F, a.begin()+ask[i].S, 0LL));
  }
  rep(it, 0, 1000){
    int n=rng()%30+1, q=rng()%100; vi p(n), a(n); vector<vi> g(n);
    rep(i, 1, n) p[i]=rng()%i, g[i].pb(p[i]), g[p[i]].pb(i);
    for(int &x:a)x=rng()%100;
    vector<array<int, 2>> ask(q); for(auto &z:ask) z={(int)(rng()%n), (int)(rng()%n)};
    // technique from the description: Euler tour, toggle vertices, lca separately
    vi st(n), en(n), tour, dep(n); int tm=0;
    auto dfs=[&](auto self, int u, int f)->void { st[u]=tm++; tour.pb(u);
      for(int v:g[u]) if(v!=f) dep[v]=dep[u]+1, self(self, v, u);
      en[u]=tm++; tour.pb(u); };
    dfs(dfs, 0, -1);
    auto lca=[&](int u, int v){ while(u!=v){ if(dep[u]<dep[v]) swap(u, v); u=p[u]; } return u; };
    ll sum=0; vi cnt(n); vector<pii> Q(q); vi extra(q, -1);
    rep(i, 0, q){
      int u=ask[i][0], v=ask[i][1]; if(st[u]>st[v]) swap(u, v);
      int w=lca(u, v);
      if(w==u) Q[i]={st[u], st[v]+1}; else Q[i]={en[u], st[v]+1}, extra[i]=w;
    }
    auto tog=[&](int i, int){ int u=tour[i]; sum+=(cnt[u]^=1) ? a[u] : -a[u]; };
    auto res=mo(Q, tog, tog, [&]{return sum;}, max(1, (int)(2*n/sqrt(max(q, 1)))));
    vector<ll> ans(q); rep(i, 0, q) ans[i]=res[i]+(extra[i]>=0 ? a[extra[i]] : 0);
    rep(i, 0, q){
      int u=ask[i][0], v=ask[i][1]; vi seen(n); ll want=0;
      for(int x=u;;x=p[x]){seen[x]=1;if(!x)break;}
      while(!seen[v]) want+=a[v], v=p[v];
      while(u!=v) want+=a[u], u=p[u];
      want+=a[u]; assert(ans[i]==want);
    }
  }
  cout<<"Tests passed!\n";
}
