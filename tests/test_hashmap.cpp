#include <gtest/gtest.h>

#include <string>
#include <unordered_map>

#include "hashmap.hpp"

struct BadHash {
  std::size_t operator()(int x) const { return static_cast<std::size_t>(x % 4); }
};

TEST(HashMap, InsertGetTenThousand) {
  libstructs::HashMap<int, int> m;
  for (int i = 0; i < 10000; ++i) {
    m.insert(i, i * 2);
  }
  EXPECT_EQ(m.size(), 10000u);
  for (int i = 0; i < 10000; ++i) {
    auto v = m.get(i);
    ASSERT_TRUE(v.has_value());
    EXPECT_EQ(*v, i * 2);
  }
}

TEST(HashMap, BadHashCollisions) {
  libstructs::HashMap<int, std::string, BadHash> m;
  for (int i = 0; i < 500; ++i) {
    m.insert(i, std::to_string(i));
  }
  for (int i = 0; i < 500; ++i) {
    auto v = m.get(i);
    ASSERT_TRUE(v.has_value());
    EXPECT_EQ(*v, std::to_string(i));
  }
}

TEST(HashMap, DeleteReinsertTombstones) {
  libstructs::HashMap<int, int> m;
  for (int i = 0; i < 200; ++i) {
    m.insert(i, i);
  }
  for (int i = 0; i < 200; i += 2) {
    EXPECT_TRUE(m.remove(i));
  }
  for (int i = 0; i < 200; i += 2) {
    m.insert(i, i + 1000);
  }
  for (int i = 0; i < 200; ++i) {
    auto v = m.get(i);
    ASSERT_TRUE(v.has_value());
    if (i % 2 == 0) {
      EXPECT_EQ(*v, i + 1000);
    } else {
      EXPECT_EQ(*v, i);
    }
  }
}

TEST(HashMap, ResizeTriggers) {
  libstructs::HashMap<int, int> m;
  for (int i = 0; i < 1000; ++i) {
    m.insert(i, i);
  }
  EXPECT_GE(m.size(), 1000u);
  for (int i = 0; i < 1000; ++i) {
    ASSERT_EQ(*m.get(i), i);
  }
}

TEST(HashMap, IteratorTraversal) {
  libstructs::HashMap<int, int> m;
  m.insert(1, 10);
  m.insert(2, 20);
  m.insert(3, 30);
  int sum = 0;
  for (const auto& p : m) {
    sum += p.first + p.second;
  }
  EXPECT_EQ(sum, (1 + 10) + (2 + 20) + (3 + 30));
}

TEST(HashMap, EdgeEmpty) {
  libstructs::HashMap<int, int> m;
  EXPECT_TRUE(m.empty());
  EXPECT_FALSE(m.contains(0));
  EXPECT_FALSE(m.remove(0));
  int count = 0;
  for (const auto& entry : m) {
    (void)entry;
    ++count;
  }
  EXPECT_EQ(count, 0);
}

TEST(HashMap, DuplicateKey) {
  libstructs::HashMap<int, int> m;
  m.insert(1, 1);
  m.insert(1, 2);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_EQ(*m.get(1), 2);
}

TEST(HashMap, OperatorBracket) {
  libstructs::HashMap<std::string, int> m;
  m["a"] = 1;
  m["b"] = 2;
  EXPECT_EQ(m["a"], 1);
  m[std::string("c")] = 3;
  EXPECT_EQ(m.get(std::string("c")).value(), 3);
}

TEST(HashMap, StringKeys) {
  libstructs::HashMap<std::string, int> m;
  std::string long_key(500, 'x');
  m.insert(long_key, 42);
  EXPECT_EQ(*m.get(long_key), 42);
}
