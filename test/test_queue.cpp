#include "translator.h"

#include <gtest.h>

#include <cstddef>
#include <stdexcept>
#include <string>

TEST(Queue, creates_empty_queue)
{
  Queue<int> q;

  EXPECT_TRUE(q.empty());
  EXPECT_EQ(0u, q.size());
}

TEST(Queue, throws_on_operations_with_empty_queue)
{
  Queue<int> q;

  EXPECT_THROW(q.pop(), std::out_of_range);
  EXPECT_THROW(q.dequeue(), std::out_of_range);
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(Queue, pushes_and_reads_front_and_back)
{
  Queue<int> q;

  q.push(1);
  EXPECT_EQ(1u, q.size());
  EXPECT_FALSE(q.empty());
  EXPECT_EQ(1, q.front());
  EXPECT_EQ(1, q.back());

  q.push(2);
  q.push(3);
  EXPECT_EQ(3u, q.size());
  EXPECT_EQ(1, q.front());
  EXPECT_EQ(3, q.back());
}

TEST(Queue, pops_elements_in_fifo_order)
{
  Queue<int> q;
  for (int i = 1; i <= 5; ++i)
  {
    q.push(i);
  }

  for (int expected = 1; expected <= 5; ++expected)
  {
    EXPECT_EQ(expected, q.front());
    q.pop();
  }
  EXPECT_TRUE(q.empty());
}

TEST(Queue, wraps_around_ring_buffer)
{
  Queue<int> q;
  q.push(1);
  q.push(2);
  q.push(3);

  q.pop();
  q.pop();
  q.push(4);
  q.push(5);
  q.push(6);

  EXPECT_EQ(4u, q.size());
  EXPECT_EQ(3, q.front());
  EXPECT_EQ(6, q.back());

  int expected = 3;
  while (!q.empty())
  {
    EXPECT_EQ(expected, q.front());
    q.pop();
    ++expected;
  }
  EXPECT_EQ(7, expected);
}

TEST(Queue, copies_queue_with_own_memory)
{
  Queue<int> original;
  original.push(1);
  original.push(2);
  original.push(3);
  original.pop();
  original.push(4);

  Queue<int> copy(original);
  EXPECT_EQ(3u, copy.size());
  EXPECT_EQ(2, copy.front());
  EXPECT_EQ(4, copy.back());

  copy.push(5);
  EXPECT_EQ(4u, copy.size());
  EXPECT_EQ(3u, original.size());
  EXPECT_EQ(2, original.front());
}
