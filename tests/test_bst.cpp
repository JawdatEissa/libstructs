#include <gtest/gtest.h>

#include "bst.hpp"

TEST(AVLTree, InsertFind) {
  libstructs::AVLTree<int, std::string> t;
  t.insert(5, "e");
  t.insert(3, "c");
  t.insert(7, "g");
  const std::string* p = t.find(3);
  ASSERT_NE(p, nullptr);
  EXPECT_EQ(*p, "c");
}

TEST(AVLTree, Remove) {
  libstructs::AVLTree<int, int> t;
  for (int i = 0; i < 20; ++i) {
    t.insert(i, i);
  }
  EXPECT_TRUE(t.remove(10));
  EXPECT_EQ(t.find(10), nullptr);
  EXPECT_NE(t.find(9), nullptr);
}

TEST(AVLTree, InOrder) {
  libstructs::AVLTree<int, int> t;
  t.insert(2, 20);
  t.insert(1, 10);
  t.insert(3, 30);
  auto v = t.in_order_traversal();
  ASSERT_EQ(v.size(), 3u);
  EXPECT_EQ(v[0].first, 1);
  EXPECT_EQ(v[2].first, 3);
}
