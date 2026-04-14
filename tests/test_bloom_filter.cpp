#include <gtest/gtest.h>

#include <string>

#include "bloom_filter.hpp"

TEST(BloomFilter, NoFalseNegatives) {
  libstructs::BloomFilter bf(1000, 0.01);
  for (int i = 0; i < 500; ++i) {
    bf.insert(i);
  }
  for (int i = 0; i < 500; ++i) {
    EXPECT_TRUE(bf.maybe_contains(i));
  }
}

TEST(BloomFilter, UnknownMayMiss) {
  libstructs::BloomFilter bf(100, 0.001);
  bf.insert(std::string("a"));
  EXPECT_TRUE(bf.maybe_contains(std::string("a")));
}
