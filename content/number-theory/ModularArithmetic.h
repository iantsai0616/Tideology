/**
 * Author: Lukas Polacek, Joshua Andersson
 * Date: 2009-09-28
 * License: CC0
 * Source: folklore
 * Description: Ops mod global mod (mod$^2$ fits ll); / needs gcd(b, mod) = 1.
 * Usage: Mod a = -5, b = (a ^ 10) / a; // b.x; parenthesize ^
 */
#pragma once

#include "euclid.h"

const ll mod = 17; // change to something else
struct Mod {
  ll x;
  Mod(ll y = 0) : Mod(y % mod + mod, 0){}
  Mod(ll y, int) : x(y < mod ? y : y - mod){}
  Mod operator+(Mod b){ return {x + b.x, 0}; }
  Mod operator-(Mod b){ return {x - b.x + mod, 0}; }
  Mod operator*(Mod b){ return {x * b.x % mod, 0}; }
  Mod operator/(Mod b){ return *this * invert(b); }
  bool operator==(Mod b){ return x == b.x; }
  Mod invert(Mod a){
    ll u, v, g = euclid(a.x, mod, u, v);
    assert(g == 1); return u;
  }
  Mod operator^(ll e){
    if(!e) return 1;
    Mod r = *this ^ (e / 2); r = r * r;
    return e&1 ? *this * r : r;
  }
};
