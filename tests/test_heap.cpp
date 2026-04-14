#include <gtest/gtest.h>

#include <vector>

#include "heap.hpp"

TEST(MinHeap, PushPop) {
  libstructs::MinHeap<int> h;
  h.push(3);
  h.push(1);
  h.push(2);
  EXPECT_EQ(h.pop(), 1);
  EXPECT_EQ(h.pop(), 2);
  EXPECT_EQ(h.pop(), 3);
}

TEST(MinHeap, Heapify) {
  std::vector<int> v{9, 1, 8, 2, 7};
  auto h = libstructs::MinHeap<int>::heapify(std::move(v));
  EXPECT_EQ(h.pop(), 1);
  EXPECT_EQ(h.pop(), 2);
}

TEST(MinHeap, DecreaseKey) {
  libstructs::MinHeap<int> h;
  h.push(5);
  h.push(3);
  h.push(7);
  h.decrease_key(2, 1);
  EXPECT_EQ(h.peek(), 1);
}
