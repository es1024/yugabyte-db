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

#include <utility>

#include "yb/docdb/object_lock_shared_fwd.h"

namespace yb::docdb {

class [[nodiscard]] ObjectLockSharedStateHolder {
 public:
  ObjectLockSharedStateHolder(ObjectLockSharedStateManager& manager, ObjectLockSharedState& state)
      : manager_{&manager}, state_{&state} {}

  ObjectLockSharedStateHolder(ObjectLockSharedStateHolder&& other)
      : manager_{std::exchange(other.manager_, nullptr)},
        state_{std::exchange(other.state_, nullptr)} {}

  ~ObjectLockSharedStateHolder();

  [[nodiscard]] constexpr ObjectLockSharedState* get() const { return state_; }
  constexpr ObjectLockSharedState* operator->() const { return state_; }
  constexpr ObjectLockSharedState& operator*() const { return *state_; }

 private:
  ObjectLockSharedStateManager* manager_;
  ObjectLockSharedState* state_;
};

} // namespace yb::docdb
