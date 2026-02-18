#include "wsm/util/Net.hpp"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

namespace wsm::util {

util::Result<int> connect_unix_stream(const std::string& path) {
  int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
  if (fd < 0) return util::Result<int>::err(errno, "socket() failed");

  sockaddr_un addr{};
  addr.sun_family = AF_UNIX;
  if (path.size() >= sizeof(addr.sun_path)) {
    ::close(fd);
    return util::Result<int>::err(-1, "unix path too long");
  }
  std::snprintf(addr.sun_path, sizeof(addr.sun_path), "%s", path.c_str());

  if (::connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0) {
    int e = errno;
    ::close(fd);
    return util::Result<int>::err(e, "connect() failed");
  }
  return util::Result<int>::ok(fd);
}

util::Result<void> send_all(int fd, const void* buf, size_t len) {
  const char* p = static_cast<const char*>(buf);
  size_t off = 0;
  while (off < len) {
    ssize_t n = ::send(fd, p + off, len - off, 0);
    if (n < 0) return util::Result<void>::err(errno, "send() failed");
    off += static_cast<size_t>(n);
  }
  return util::Result<void>::ok();
}

util::Result<std::string> recv_some(int fd, size_t max_bytes) {
  std::string out;
  out.resize(max_bytes);
  ssize_t n = ::recv(fd, out.data(), out.size(), 0);
  if (n < 0) return util::Result<std::string>::err(errno, "recv() failed");
  out.resize(static_cast<size_t>(n));
  return util::Result<std::string>::ok(out);
}

} // namespace wsm::util
