/**
 * Author: Simon Lindholm
 * Date: 2015-05-12
 * License: CC0
 * Source: own work
 * Description: Minimize. Start $T>0$, cool e.g. $T$ *= 0.99995 each step.
 *  Accept improvements, else with probability $e^{(cur-nw)/T}$. Save best separately.
 * Usage: if(acceptMove(cur, nw, T, rng)) cur = nw; // else undo
 */
#pragma once

template<class RNG>
bool acceptMove(double cur, double nw, double T, RNG& rng){
  return nw <= cur ||
    uniform_real_distribution<>(0, 1)(rng) < exp((cur-nw)/T);
}
