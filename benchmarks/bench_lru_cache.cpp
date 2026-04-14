#include <chrono>
#include <iostream>

#include "lru_cache.hpp"

int main() {
  constexpr int n = 200000;
  libstructs::LRUCache<int, int> cache(10000);
  using clock = std::chrono::high_resolution_clock;
  auto t0 = clock::now();
  for (int i = 0; i < n; ++i) {
    cache.put(i, i);
    if (i > 0) {
      static_cast<void>(cache.get(i - 1));
    }
  }
  auto t1 = clock::now();
  std::cout << "LRU put/get " << n << " ops: " << std::chrono::duration<double>(t1 - t0).count()
            << " s\n";
  return 0;
}
