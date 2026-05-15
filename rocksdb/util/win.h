//  Copyright (c) 2011-present, Facebook, Inc.  All rights reserved.
//  This source code is licensed under both the GPLv2 (found in the
//  COPYING file in the root directory) and Apache 2.0 License
//  (found in the LICENSE.Apache file in the root directory).

#pragma once

namespace rocksdb {
#ifdef _WIN32
  // On Windows, redefine localtime_r as a wrapper for localtime_s
  // localtime_s is the Microsoft secure version (thread-safe)
  // Returns: pointer to result on success, NULL on failure
#define localtime_r(timer, result) \
((result != NULL && timer != NULL) ? (localtime_s(result, timer) == 0 ? result : NULL) : NULL)
#endif
}  // namespace rocksdb
