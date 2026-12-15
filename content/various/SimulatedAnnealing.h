/**
 * Author: Simon Lindholm
 * Date: 2015-05-12
 * License: CC0
 * Source: own work
 * Description: Minimizing; accepts neighbor value nw w.p. $e^{(ans-nw)/factor}$;
 *  ans = current (not best) value.
 * Status: tested
 */
#pragma once

double factor = 100000;
const int base = 1e9; // remember to run ~ 10 times
for (int it = 1; it <= 1000000; ++it) {
  // ans: answer, nw: current value, rnd(): mt19937 rnd()
  if (exp(-(nw - ans) / factor) >= (double)(rnd() % base) / base)
    ans = nw;
  factor *= 0.99995;
}
