#include "translator.h"

#include <gtest.h>

#include <cstddef>
#include <stdexcept>

TEST(Vector, creates_empty_vector)
{
  Vector<int> v;

  EXPECT_EQ(0u, v.size());
  EXPECT_EQ(0u, v.capacity());
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.begin(), v.end());
}

TEST(Vector, doubles_capacity_when_push_back_overflows)
{
  Vector<int> v;

  v.push_back(10);
  EXPECT_EQ(1u, v.capacity());
  v.push_back(20);
  EXPECT_EQ(2u, v.capacity());
  v.push_back(30);
  EXPECT_EQ(4u, v.capacity());
  v.push_back(40);
  v.push_back(50);
  EXPECT_EQ(8u, v.capacity());
  EXPECT_EQ(5u, v.size());
  for (std::size_t i = 0; i < v.size(); ++i)
  {
    EXPECT_EQ(static_cast<int>((i + 1) * 10), v[i]);
  }
}

TEST(Vector, pops_elements_from_back)
{
  Vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  EXPECT_EQ(3, v.back());
  EXPECT_EQ(1, v.front());

  v.pop_back();
  EXPECT_EQ(2u, v.size());
  EXPECT_EQ(2, v.back());

  v.pop_back();
  v.pop_back();
  EXPECT_TRUE(v.empty());
  EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(Vector, supports_indexing_and_at)
{
  Vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  EXPECT_EQ(1, v[0]);
  EXPECT_EQ(3, v[2]);

  v[1] = 20;
  EXPECT_EQ(20, v[1]);
  EXPECT_EQ(3, v.at(2));
  EXPECT_THROW(v.at(3), std::out_of_range);
}

TEST(Vector, copies_vector_with_own_memory)
{
  Vector<int> original;
  original.push_back(1);
  original.push_back(2);
  original.push_back(3);

  Vector<int> copy(original);
  EXPECT_EQ(3u, copy.size());
  EXPECT_EQ(1, copy[0]);
  EXPECT_EQ(2, copy[1]);
  EXPECT_EQ(3, copy[2]);

  copy[0] = 100;
  copy.push_back(4);
  EXPECT_EQ(3u, original.size());
  EXPECT_EQ(1, original[0]);
  EXPECT_EQ(4u, copy.size());
}

TEST(Vector, assigns_vector_to_another)
{
  Vector<int> source;
  source.push_back(7);
  source.push_back(8);

  Vector<int> target;
  target.push_back(1);
  target.push_back(2);
  target.push_back(3);

  target = source;
  EXPECT_EQ(2u, target.size());
  EXPECT_EQ(7, target[0]);
  EXPECT_EQ(8, target[1]);

  target[0] = 70;
  EXPECT_EQ(7, source[0]);
}
