#include "../utilities/template.h"
#include "../../content/data-structures/FastSet.h"

int main(){
  mt19937_64 rng(78);
  for(int n : {1,2,63,64,65,4095,4096,4097,262145,1000000}){
    FastSet s(n);
    set<int> ref;
    rep(i,0,50000){
      int x=rng()%n, y=rng()%n;
      bool on=rng()%2;
      s.set(x,on);
      if(on) ref.insert(x); else ref.erase(x);
      assert(s.has(x)==on && s.has(y)==ref.count(y));
      auto a=ref.lower_bound(y), b=ref.upper_bound(y);
      assert(s.next(y)==(a==ref.end() ? n : *a));
      assert(s.prev(y)==(b==ref.begin() ? -1 : *prev(b)));
    }
    for(int x:ref) s.set(x,0);
    assert(s.next(0)==n && s.prev(n-1)==-1);
    rep(i,0,n) s.set(i,1);
    rep(i,0,n){
      assert(s.prev(i)==i && s.next(i)==i);
      s.set(i,0);
      assert(s.prev(i)==-1 && s.next(i)==i+1);
    }
  }
  cout << "Tests passed!\n";
}
