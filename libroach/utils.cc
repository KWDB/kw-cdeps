// Copyright 2017 The Cockroach Authors.
//
// Use of this software is governed by the Business Source License
// included in the file licenses/BSL.txt.
//
// As of the Change Date specified in that file, in accordance with
// the Business Source License, use of this software will be governed
// by the Apache License, Version 2.0, included in the file
// licenses/APL.txt.

#include "utils.h"

static const std::string kTempFileNameSuffix = ".kwdbtmp";

rocksdb::Status SafeWriteStringToFile(rocksdb::Env* env, rocksdb::Directory* dir,
                                      const std::string& filename, const std::string& contents) {
  std::string tmpname = filename + kTempFileNameSuffix;
  auto status = rocksdb::WriteStringToFile(env, contents, tmpname, true /* should_sync */);
  if (status.ok()) {
    status = env->RenameFile(tmpname, filename);
  }
  if (!status.ok()) {
    env->DeleteFile(tmpname);
    return status;
  }
  return dir->Fsync();
}

std::string PathAppend(const std::string& path1, const std::string& path2) {
  if (path2.size() == 0) {
    return path1;
  }
  if ((path1.size() > 0 && path1[path1.size() - 1] == '/') || path2[0] == '/') {
    // Separator is present at end of path1, or beginning of path2).
    return path1 + path2;
  }
  return path1 + '/' + path2;
}

void TEMP_SStringPrintf(std::string* output, const char* format, ...) {
    if (!output) return;
    
    va_list args;
    va_start(args, format);
    
    va_list args_copy;
    va_copy(args_copy, args);
    int size = vsnprintf(nullptr, 0, format, args_copy);
    va_end(args_copy);
    
    if (size < 0) {
        output->clear();
        va_end(args);
        return;
    }
    
    std::vector<char> buf(size + 1);
    vsnprintf(buf.data(), buf.size(), format, args);
    va_end(args);
    
    *output = std::string(buf.data(), buf.data() + size);
}

std::string TEMP_StringPrintf(const char* format, ...) {
    va_list args;
    va_start(args, format);
    
    // 第一次调用获取所需长度
    va_list args_copy;
    va_copy(args_copy, args);
    const int size_needed = vsnprintf(nullptr, 0, format, args_copy);
    va_end(args_copy);
    
    if (size_needed < 0) {
        va_end(args);
        return "";
    }
    
    // 分配缓冲区
    const size_t buffer_size = static_cast<size_t>(size_needed) + 1;
    std::vector<char> buffer(buffer_size);
    
    // 执行格式化
    const int written = vsnprintf(buffer.data(), buffer_size, format, args);
    va_end(args);
    
    if (written >= 0 && static_cast<size_t>(written) < buffer_size) {
        return std::string(buffer.data(), static_cast<size_t>(written));
    }
    return "";
}
