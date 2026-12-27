#include "translator.h"

#include <gtest.h>

#include <cstddef>
#include <stdexcept>
#include <string>

TEST(Stack, creates_empty_stack)
{
  Stack<int> s;

  EXPECT_TRUE(s.empty());
  EXPECT_EQ(0u, s.size());
}

TEST(Stack, throws_on_operations_with_empty_stack)
{
  Stack<int> s;

  EXPECT_THROW(s.pop(), std::out_of_range);
  EXPECT_THROW(s.top(), std::out_of_range);
  EXPECT_THROW(s.peek(), std::out_of_range);
}

TEST(Stack, pushes_and_reads_top)
{
  Stack<int> s;

  s.push(1);
  EXPECT_EQ(1u, s.size());
  EXPECT_FALSE(s.empty());
  EXPECT_EQ(1, s.top());
  EXPECT_EQ(1, s.peek());

  s.push(2);
  s.push(3);
  EXPECT_EQ(3u, s.size());
  EXPECT_EQ(3, s.top());

  s.top() = 10;
  EXPECT_EQ(10, s.peek());
}

TEST(Stack, pops_elements_in_lifo_order)
{
  Stack<int> s;
  for (int i = 1; i <= 5; ++i)
  {
    s.push(i);
  }

  for (int expected = 5; expected >= 1; --expected)
  {
    EXPECT_EQ(expected, s.top());
    s.pop();
  }
  EXPECT_TRUE(s.empty());
}

TEST(Stack, stores_strings)
{
  Stack<std::string> s;
  s.push(std::string("first"));
  s.push("second");
  s.push(std::string("third"));

  EXPECT_EQ(3u, s.size());
  EXPECT_EQ("third", s.top());

  s.pop();
  EXPECT_EQ("second", s.peek());
  s.pop();
  EXPECT_EQ("first", s.top());
  s.pop();
  EXPECT_TRUE(s.empty());
}

TEST(Stack, copies_stack_with_own_memory)
{
  Stack<int> original;
  original.push(1);
  original.push(2);

  Stack<int> copy(original);
  EXPECT_EQ(2u, copy.size());
  EXPECT_EQ(2, copy.top());

  copy.push(3);
  EXPECT_EQ(3u, copy.size());
  EXPECT_EQ(2u, original.size());
  EXPECT_EQ(2, original.top());
}
