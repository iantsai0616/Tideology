#include "../utilities/template.h"
#include "../../content/data-structures/SegTree2D.h"

int main(){
  mt19937 rng(3);
  rep(it, 0, 3000){
    int n = rng()%9+1, m = rng()%9+1;
    Seg2D st(n, m); vector<vector<ll>> a(n, vector<ll>(m));
    rep(q, 0, 200){
      if(rng()%2){
        int x = rng()%n, y = rng()%m; ll v = (ll)(rng()%2001)-1000;
        st.set(x, y, v), a[x][y] = v;
      } else {
        int x0 = rng()%(n+1), x1 = rng()%(n+1), y0 = rng()%(m+1), y1 = rng()%(m+1);
        if(x0 > x1) swap(x0, x1); if(y0 > y1) swap(y0, y1);
        ll w = 0; rep(i, x0, x1) rep(j, y0, y1) w += a[i][j];
        assert(st.query(x0, x1, y0, y1) == w);
      }
    }
  }
  cout << "Tests passed!\n";
}
