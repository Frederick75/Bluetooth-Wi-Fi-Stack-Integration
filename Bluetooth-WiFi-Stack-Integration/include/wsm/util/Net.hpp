#pragma once
#include <string>
#include "wsm/util/Result.hpp"

namespace wsm::util {
util::Result<int> connect_unix_stream(const std::string& path);
util::Result<void> send_all(int fd, const void* buf, size_t len);
util::Result<std::string> recv_some(int fd, size_t max_bytes);
} // namespace wsm::util
