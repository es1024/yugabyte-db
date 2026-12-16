// Copyright (c) YugabyteDB, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except
// in compliance with the License.  You may obtain a copy of the License at
//
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software distributed under the License
// is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express
// or implied.  See the License for the specific language governing permissions and limitations
// under the License.
//

#include "yb/util/interval_set.h"
#include "yb/util/test_util.h"

namespace yb {

namespace {

void CheckIntervals(
    const IntervalSet<int>& s, std::initializer_list<std::pair<int, int>> expected) {
  const auto& intervals = s.TEST_intervals();
  ASSERT_TRUE(std::ranges::equal(intervals, expected))
      << "Expected: " << CollectionToString(expected)
      << ", actual: " << CollectionToString(intervals);
}

} // namespace

TEST(IntervalSetTest, TestBasic) {
  IntervalSet<int> s;

  s.Add(5, 10);
  ASSERT_NO_FATALS(CheckIntervals(s, {{5, 10}}));
  ASSERT_FALSE(s.Contains(0, 4));
  ASSERT_FALSE(s.Contains(4, 5));
  ASSERT_FALSE(s.Contains(4, 6));
  ASSERT_TRUE(s.Contains(5, 9));
  ASSERT_TRUE(s.Contains(5));
  ASSERT_TRUE(s.Contains(8));
  ASSERT_TRUE(s.Contains(10));
  ASSERT_FALSE(s.Contains(9, 11));
  ASSERT_FALSE(s.Contains(10, 11));
  ASSERT_FALSE(s.Contains(12, 16));
  ASSERT_FALSE(s.Contains(4, 11));

  s.Add(0, 3);
  ASSERT_NO_FATALS(CheckIntervals(s, {{0, 3}, {5, 10}}));
  ASSERT_FALSE(s.Contains(0, 4));
  ASSERT_FALSE(s.Contains(4, 5));
  ASSERT_FALSE(s.Contains(4, 6));
  ASSERT_TRUE(s.Contains(0, 2));
  ASSERT_TRUE(s.Contains(3));
  ASSERT_FALSE(s.Contains(3, 5));
  ASSERT_FALSE(s.Contains(4));
  ASSERT_TRUE(s.Contains(5, 9));
  ASSERT_TRUE(s.Contains(5));
  ASSERT_TRUE(s.Contains(8));
  ASSERT_TRUE(s.Contains(10));
  ASSERT_FALSE(s.Contains(9, 11));
  ASSERT_FALSE(s.Contains(10, 11));
  ASSERT_FALSE(s.Contains(12, 16));
  ASSERT_FALSE(s.Contains(-1, 4));
  ASSERT_FALSE(s.Contains(4, 11));
  ASSERT_FALSE(s.Contains(-1, 11));

  s.Add(17, 20);
  ASSERT_NO_FATALS(CheckIntervals(s, {{0, 3}, {5, 10}, {17, 20}}));
  s.Add(12, 15);
  ASSERT_NO_FATALS(CheckIntervals(s, {{0, 3}, {5, 10}, {12, 15}, {17, 20}}));
}

TEST(IntervalSetTest, TestAddOverlap) {
  IntervalSet<int> s;
  s.Add(1, 4);
  s.Add(6, 9);
  s.Add(11, 15);
  ASSERT_NO_FATALS(CheckIntervals(s, {{1, 4}, {6, 9}, {11, 15}}));
  s.Add(2, 3);
  ASSERT_NO_FATALS(CheckIntervals(s, {{1, 4}, {6, 9}, {11, 15}}));
  s.Add(0, 1);
  ASSERT_NO_FATALS(CheckIntervals(s, {{0, 4}, {6, 9}, {11, 15}}));
  s.Add(-2, 1);
  ASSERT_NO_FATALS(CheckIntervals(s, {{-2, 4}, {6, 9}, {11, 15}}));
  s.Add(4, 7);
  ASSERT_NO_FATALS(CheckIntervals(s, {{-2, 9}, {11, 15}}));
  s.Add(15, 16);
  ASSERT_NO_FATALS(CheckIntervals(s, {{-2, 9}, {11, 16}}));
  s.Add(15, 18);
  ASSERT_NO_FATALS(CheckIntervals(s, {{-2, 9}, {11, 18}}));
}

TEST(IntervalSetTest, TestMergeAdjacent) {
  IntervalSet<int> s;
  s.Add(6, 10);
  s.Add(1, 5);
  s.Add(11, 15);
  ASSERT_NO_FATALS(CheckIntervals(s, {{1, 15}}));
}

TEST(IntervalSetTest, TestMergeMultiple) {
  IntervalSet<int> s;
  s.Add(2, 2);
  s.Add(4, 4);
  s.Add(6, 6);
  s.Add(8, 8);
  s.Add(10, 10);
  s.Add(6, 10);
  ASSERT_NO_FATALS(CheckIntervals(s, {{2, 2}, {4, 4}, {6, 10}}));
  s.Add(0, 7);
  ASSERT_NO_FATALS(CheckIntervals(s, {{0, 10}}));
  s.Add(-1, 11);
  ASSERT_NO_FATALS(CheckIntervals(s, {{-1, 11}}));
}

TEST(IntervalSetTest, TestBoundary) {
  IntervalSet<int> s;
  s.Add(2, 2);
  ASSERT_NO_FATALS(CheckIntervals(s, {{2, 2}}));
  s.Add(std::numeric_limits<int>::min(), 5);
  ASSERT_NO_FATALS(CheckIntervals(s, {{std::numeric_limits<int>::min(), 5}}));
  s.Add(3, std::numeric_limits<int>::max());
  ASSERT_NO_FATALS(CheckIntervals(
      s, {{std::numeric_limits<int>::min(), std::numeric_limits<int>::max()}}));
  s.Add(std::numeric_limits<int>::min(), 5);
  s.Add(3, std::numeric_limits<int>::max());
  ASSERT_NO_FATALS(CheckIntervals(
      s, {{std::numeric_limits<int>::min(), std::numeric_limits<int>::max()}}));
}

} // namespace yb
