#include <chrono>
#include <cstdint>
#include <iostream>
#include <unordered_map>

#include "hashmap.hpp"

template <typename F>
double seconds(F f) {
  using clock = std::chrono::high_resolution_clock;
  auto t0 = clock::now();
  f();
  auto t1 = clock::now();
  return std::chrono::duration<double>(t1 - t0).count();
}

int main() {
  constexpr int n = 1'000'000;

  double t_ins_ls = seconds([&] {
    libstructs::HashMap<int, int> m;
    for (int i = 0; i < n; ++i) {
      m.insert(i, i);
    }
  });

  double t_ins_std = seconds([&] {
    std::unordered_map<int, int> m;
    for (int i = 0; i < n; ++i) {
      m.insert({i, i});
    }
  });

  libstructs::HashMap<int, int> m_ls;
  std::unordered_map<int, int> m_std;
  for (int i = 0; i < n; ++i) {
    m_ls.insert(i, i);
    m_std.insert({i, i});
  }

  double t_look_ls = seconds([&] {
    std::int64_t s = 0;
    for (int i = 0; i < n; ++i) {
      s += *m_ls.get(i);
    }
    volatile std::int64_t sink = s;
    (void)sink;
  });

  double t_look_std = seconds([&] {
    std::int64_t s = 0;
    for (int i = 0; i < n; ++i) {
      s += m_std[i];
    }
    volatile std::int64_t sink = s;
    (void)sink;
  });

  std::cout << "insert 1M libstructs: " << t_ins_ls << " s\n";
  std::cout << "insert 1M std::unordered_map: " << t_ins_std << " s\n";
  std::cout << "lookup 1M libstructs: " << t_look_ls << " s\n";
  std::cout << "lookup 1M std::unordered_map: " << t_look_std << " s\n";
  return 0;
}
