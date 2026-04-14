#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>

#include "trie.hpp"

int main() {
  libstructs::IPTrie t;
  for (int i = 0; i < 100000; ++i) {
    std::uint32_t ip = static_cast<std::uint32_t>(i ^ (i << 13));
    t.add_route(ip, 24, "nh");
  }
  using clock = std::chrono::high_resolution_clock;
  auto t0 = clock::now();
  std::uint64_t s = 0;
  for (int i = 0; i < 100000; ++i) {
    std::uint32_t ip = static_cast<std::uint32_t>(i ^ (i << 13));
    s += t.lookup(ip).size();
  }
  auto t1 = clock::now();
  std::cout << "100k IPTrie lookups: "
            << std::chrono::duration<double>(t1 - t0).count() << " s checksum=" << s << "\n";
  return 0;
}
