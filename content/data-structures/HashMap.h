/**
 * Author: Simon Lindholm, chilli, Tideology
 * License: CC0
 * Source: http://codeforces.com/blog/entry/60737
 * Description: GNU hash map for ll keys. Initial capacity must be a power of two.
 * Usage: h[x]++; h.find(x) != h.end(); h.erase(x);
 * Time: O(1) expected
 */
#pragma once

struct chash {
  size_t operator()(uint64_t x) const {
    static const auto seed = chrono::steady_clock::now()
      .time_since_epoch().count();
    return __builtin_bswap64((x^seed)*11995408973635179863ULL);
  }
};
__gnu_pbds::gp_hash_table<ll, int, chash> h({}, {}, {}, {}, {1<<16});
