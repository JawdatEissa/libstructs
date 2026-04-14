#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "trie.hpp"

TEST(StringTrie, InsertSearch) {
  libstructs::StringTrie t;
  t.insert("hello");
  t.insert("help");
  EXPECT_TRUE(t.search("hello"));
  EXPECT_FALSE(t.search("hel"));
  EXPECT_TRUE(t.search("help"));
}

TEST(StringTrie, StartsWith) {
  libstructs::StringTrie t;
  t.insert("hello");
  t.insert("help");
  t.insert("foo");
  auto v = t.starts_with("hel");
  ASSERT_EQ(v.size(), 2u);
  std::sort(v.begin(), v.end());
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "help");
}

TEST(StringTrie, Remove) {
  libstructs::StringTrie t;
  t.insert("abc");
  t.insert("abcd");
  EXPECT_TRUE(t.remove("abc"));
  EXPECT_FALSE(t.search("abc"));
  EXPECT_TRUE(t.search("abcd"));
}

TEST(IPTrie, Lpm) {
  libstructs::IPTrie t;
  t.add_route(0x0A000000, 8, "gw_default");
  t.add_route(0x0A010000, 16, "gw_16");
  t.add_route(0x0A010200, 24, "gw_24");
  EXPECT_EQ(t.lookup(0x0A010203), "gw_24");
  EXPECT_EQ(t.lookup(0x0A010001), "gw_16");
  EXPECT_EQ(t.lookup(0x0A020001), "gw_default");
}
