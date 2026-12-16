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
#pragma once

#include <concepts>
#include <iterator>

#include <boost/container/flat_map.hpp>

#include "yb/util/logging.h"

namespace yb {

template<std::integral T>
class IntervalSet {
 public:
  void Add(T inclusive_min, T inclusive_max) {
    DCHECK_LE(inclusive_min, inclusive_max);
    auto itr = intervals_.upper_bound(inclusive_min);
    if (itr != intervals_.begin()) {
      auto prev_itr = std::prev(itr);
      if (inclusive_max <= prev_itr->second) {
        // Previous interval fully contains new interval, so nothing to do.
        return;
      }

      if (inclusive_min <= prev_itr->second + 1) {
        // Previous interval partially overlaps with new interval, so merge them.
        inclusive_min = prev_itr->first;
        itr = intervals_.erase(prev_itr);
      }
    }

    itr = std::next(intervals_.insert(itr, {inclusive_min, inclusive_max}));

    auto erase_start_itr = itr;
    // Skip past all intervals that are fully contained by the newly added interval.
    while (itr != intervals_.end() && itr->second <= inclusive_max) {
      ++itr;
    }
    if (itr != intervals_.end() && itr->first <= inclusive_max + 1) {
      // Overlaps with next interval, so need to merge next interval into the new interval.
      inclusive_max = itr->second;
      ++itr;
    }
    itr = intervals_.erase(erase_start_itr, itr);
    std::prev(itr)->second = inclusive_max;
  }

  void Add(T value) {
    Add(value, value);
  }

  [[nodiscard]] bool Contains(T inclusive_min, T inclusive_max) const {
    DCHECK_LE(inclusive_min, inclusive_max);
    auto itr = intervals_.upper_bound(inclusive_min);
    if (itr == intervals_.begin()) {
      return false;
    }
    itr = std::prev(itr);
    // We always eliminate connected intervals when inserting, so if the queried interval is
    // contained in the set, it must be contained by this interval.
    return inclusive_max <= itr->second;
  }

  [[nodiscard]] bool Contains(T value) const {
    return Contains(value, value);
  }

  const boost::container::flat_map<T, T>& TEST_intervals() const {
    return intervals_;
  }
 private:
  boost::container::flat_map<T, T> intervals_;
};

} // namespace yb
