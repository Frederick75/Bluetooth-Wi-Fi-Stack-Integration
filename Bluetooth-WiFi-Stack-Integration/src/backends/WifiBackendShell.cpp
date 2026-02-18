#include "wsm/backends/WifiBackendShell.hpp"
#include <cstdlib>

namespace wsm::backends {
static int sh(const std::string& cmd) { return std::system(cmd.c_str()); }

util::Result<void> WifiBackendShell::start(EventCb cb) { cb_ = std::move(cb); return util::Result<void>::ok(); }
util::Result<void> WifiBackendShell::stop() { return util::Result<void>::ok(); }

util::Result<void> WifiBackendShell::scan() {
  (void)sh("iw dev wlan0 scan >/dev/null 2>&1");
  if (cb_) cb_({WifiEvent::Type::SCAN_RESULTS, {}, "", 0, std::nullopt, 0, ""});
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendShell::connect(const WifiCredentials& cred) {
  ssid_ = cred.ssid;
  (void)sh("wpa_cli -i wlan0 reconfigure >/dev/null 2>&1");
  if (cb_) cb_({WifiEvent::Type::CONNECTED, {}, ssid_, -60, std::nullopt, 0, ""});
  if (cb_) cb_({WifiEvent::Type::IP_ACQUIRED, {}, ssid_, -60, IpInfo{"0.0.0.0","0.0.0.0","0.0.0.0"}, 0, ""});
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendShell::disconnect() {
  (void)sh("wpa_cli -i wlan0 disconnect >/dev/null 2>&1");
  if (cb_) cb_({WifiEvent::Type::DISCONNECTED, {}, "", -100, std::nullopt, 0, ""});
  ssid_.clear();
  return util::Result<void>::ok();
}

util::Result<int> WifiBackendShell::rssi_dbm() { return util::Result<int>::ok(-60); }
util::Result<std::string> WifiBackendShell::current_ssid() { return util::Result<std::string>::ok(ssid_); }
} // namespace wsm::backends
