#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <mutex>
#include <thread>
#include <vector>
#include "../ThreadQ/ThreadQ.hpp"

// Basic FIFO
TEST(ThreadQTest, PushPopFIFO) {
  ThreadQ<int> queue(10);

  EXPECT_TRUE(queue.push(1));
  EXPECT_TRUE(queue.push(2)); 
  EXPECT_TRUE(queue.push(3));

  auto item1 = queue.pop();
  ASSERT_TRUE(item1.has_value());
  EXPECT_EQ(item1.value(), 1);

  auto item2 = queue.pop();
  ASSERT_TRUE(item2.has_value());
  EXPECT_EQ(item2.value(), 2);

  auto item3 = queue.pop();
  ASSERT_TRUE(item3.has_value());
  EXPECT_EQ(item3.value(), 3);

  // Test shutdown behavior
  queue.shutdown();
  ASSERT_FALSE(queue.pop().has_value());
}

// Circular Buffer Behavior
TEST(ThreadQTest, CircularBufferBehavior) {
  ThreadQ<int> queue(3); // Set max size to 3

  EXPECT_TRUE(queue.push(1));
  EXPECT_TRUE(queue.push(2));
  EXPECT_TRUE(queue.push(3));
  EXPECT_TRUE(queue.push(4)); // This should remove the oldest item (1)

  auto item1 = queue.pop();
  ASSERT_TRUE(item1.has_value());
  ASSERT_EQ(item1.value(), 2); // 1 should be removed, so next item is 2

  auto item2 = queue.pop();
  ASSERT_TRUE(item2.has_value());
  EXPECT_EQ(item2.value(), 3);

  auto item3 = queue.pop();
  ASSERT_TRUE(item3.has_value());
  EXPECT_EQ(item3.value(), 4);

  // Test shutdown behavior
  queue.shutdown();
  ASSERT_FALSE(queue.pop().has_value());
}

// Push after shutdown
TEST(ThreadQTest, PushAfterShutdown) {
  ThreadQ<int> queue(3); // Set max size to 3

  EXPECT_TRUE(queue.push(1));
  EXPECT_TRUE(queue.push(2));

  auto item1 = queue.pop();
  ASSERT_TRUE(item1.has_value());
  ASSERT_EQ(item1.value(), 1); // 1 should be removed, so next item is 2

  // Test shutdown behavior
  queue.shutdown();
  ASSERT_FALSE(queue.pop().has_value());

  auto item2 = queue.push(2); // Should not be able to push after shutdown
  ASSERT_FALSE(item2);
}


// Restart after shutdown
TEST(ThreadQTest, RestartAfterShutdown) {
  ThreadQ<int> queue(3); // Set max size to 3

  EXPECT_TRUE(queue.push(1));
  EXPECT_TRUE(queue.push(2));

  auto item1 = queue.pop();
  ASSERT_TRUE(item1.has_value());
  ASSERT_EQ(item1.value(), 1); // 1 should be removed, so next item is 2

  // Test shutdown behavior
  queue.shutdown();
  ASSERT_FALSE(queue.pop().has_value());

  auto item2 = queue.push(2); // Should not be able to push after shutdown
  ASSERT_FALSE(item2);

  // Restart the queue
  EXPECT_TRUE(queue.open()); // Should be able to open after shutdown
  EXPECT_TRUE(queue.push(3)); // Should be able to push after restart

  // Existing item 3 must still be drained
  auto item3 = queue.pop();
  ASSERT_TRUE(item3.has_value());
  EXPECT_EQ(item3.value(), 3);
}