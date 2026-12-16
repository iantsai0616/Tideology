#include "../utilities/template.h"

#include "../../content/data-structures/FenwickTree2d.h"

int main(){
  rep(it, 0, 1000000){
    vector<tuple<int, int, int>> upd;
    vector<pii> points;
    int c = rand() % 20;
    rep(i, 0, c){
      upd.emplace_back(rand() % 12, rand() % 12, rand() % 10 - 5);
      points.pb({get<0>(upd.back()), get<1>(upd.back())});
    }
    FT2 ft(12, points);
    vector<vi> grid(12, vi(12)), sumto(13, vi(13));
    for(auto &pa: upd){
      grid[get<0>(pa)][get<1>(pa)] += get<2>(pa);
      ft.update(get<0>(pa), get<1>(pa), get<2>(pa));
    }

    rep(i, 0, 13){
      rep(j, 0, 13){
        ll v = ft.query(i, j);
        if(i == 0 || j == 0) assert(v == 0);
        else {
          sumto[i][j] = grid[i-1][j-1] + sumto[i-1][j] + sumto[i][j-1] - sumto[i-1][j-1];
          assert(v == sumto[i][j]);
        }
      }
    }
  }
  vector<pii> pts{{0,-8},{0,-8},{2,1000000000},{1,4}};
  FT2 ft(3,pts);
  ft.update(0,-8,1LL<<40);
  ft.update(0,-8,-7);
  ft.update(1,4,-11);
  ft.update(2,1000000000,20);
  assert(ft.query(1,-8)==0);
  assert(ft.query(1,-7)==(1LL<<40)-7);
  assert(ft.query(3,1000000000)==(1LL<<40)-18);
  assert(ft.query(3,1000000001)==(1LL<<40)+2);
  cout<<"Tests passed!"<<endl;
}
