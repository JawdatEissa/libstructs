#include <gtest/gtest.h>

#include <thread>

#include "ring_buffer.hpp"

TEST(RingBuffer, PushPop) {
  libstructs::RingBuffer<int, 4> rb;
  EXPECT_TRUE(rb.push(1));
  EXPECT_TRUE(rb.push(2));
  auto x = rb.pop();
  ASSERT_TRUE(x.has_value());
  EXPECT_EQ(*x, 1);
}

TEST(SPSCRingBuffer, SingleThreaded) {
  libstructs::SPSCRingBuffer<int, 8> q;
  EXPECT_TRUE(q.push(1));
  EXPECT_TRUE(q.push(2));
  auto a = q.pop();
  ASSERT_TRUE(a.has_value());
  EXPECT_EQ(*a, 1);
  auto b = q.peek();
  ASSERT_TRUE(b.has_value());
  EXPECT_EQ(*b, 2);
}

TEST(SPSCRingBuffer, ProducerConsumer) {
  libstructs::SPSCRingBuffer<int, 256> q;
  std::thread prod([&] {
    for (int i = 0; i < 1000; ++i) {
      while (!q.push(i)) {
      }
    }
  });
  for (int i = 0; i < 1000; ++i) {
    std::optional<int> v;
    do {
      v = q.pop();
    } while (!v.has_value());
    EXPECT_EQ(*v, i);
  }
  prod.join();
}
