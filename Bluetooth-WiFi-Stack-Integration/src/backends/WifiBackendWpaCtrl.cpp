#include "wsm/backends/WifiBackendWpaCtrl.hpp"
#include "wsm/util/Net.hpp"
#include <unistd.h>

namespace wsm::backends {

util::Result<void> WifiBackendWpaCtrl::start(EventCb cb) {
  cb_ = std::move(cb);
  running_ = true;
  auto r = wsm::util::connect_unix_stream(ctrl_path_);
  if (r.is_err()) return util::Result<void>::err(r.error().code, r.error().message);
  fd_ = r.value();
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendWpaCtrl::stop() {
  running_ = false;
  if (fd_ >= 0) { ::close(fd_); fd_ = -1; }
  return util::Result<void>::ok();
}

util::Result<std::string> WifiBackendWpaCtrl::cmd(const std::string& c) {
  if (fd_ < 0) return util::Result<std::string>::err(-1, "not connected");
  std::string req = c + "\n";
  auto s = wsm::util::send_all(fd_, req.data(), req.size());
  if (s.is_err()) return util::Result<std::string>::err(s.error().code, s.error().message);
  auto r = wsm::util::recv_some(fd_, 4096);
  if (r.is_err()) return util::Result<std::string>::err(r.error().code, r.error().message);
  return r;
}

util::Result<void> WifiBackendWpaCtrl::scan() {
  (void)cmd("SCAN");
  if (cb_) cb_({WifiEvent::Type::SCAN_RESULTS, {}, "", 0, std::nullopt, 0, ""});
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendWpaCtrl::connect(const WifiCredentials& cred) {
  ssid_ = cred.ssid;
  (void)cmd("REASSOCIATE");
  if (cb_) cb_({WifiEvent::Type::CONNECTED, {}, ssid_, -60, std::nullopt, 0, ""});
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendWpaCtrl::disconnect() {
  (void)cmd("DISCONNECT");
  if (cb_) cb_({WifiEvent::Type::DISCONNECTED, {}, "", -100, std::nullopt, 0, ""});
  ssid_.clear();
  return util::Result<void>::ok();
}

util::Result<int> WifiBackendWpaCtrl::rssi_dbm() { return util::Result<int>::ok(-60); }
util::Result<std::string> WifiBackendWpaCtrl::current_ssid() { return util::Result<std::string>::ok(ssid_); }

} // namespace wsm::backends
