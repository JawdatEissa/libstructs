#include <gtest/gtest.h>

#include <string>

#include "lru_cache.hpp"

TEST(LRUCache, Eviction) {
  libstructs::LRUCache<int, std::string> cache(2);
  cache.put(1, "a");
  cache.put(2, "b");
  cache.put(3, "c");
  EXPECT_FALSE(cache.get(1).has_value());
  EXPECT_TRUE(cache.get(2).has_value());
  EXPECT_TRUE(cache.get(3).has_value());
}

TEST(LRUCache, GetMovesToFront) {
  libstructs::LRUCache<int, int> cache(2);
  cache.put(1, 10);
  cache.put(2, 20);
  static_cast<void>(cache.get(1));
  cache.put(3, 30);
  EXPECT_TRUE(cache.get(1).has_value());
  EXPECT_FALSE(cache.get(2).has_value());
}
