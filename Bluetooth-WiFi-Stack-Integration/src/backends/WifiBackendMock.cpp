#include "wsm/backends/WifiBackendMock.hpp"
#include <chrono>
#include <thread>

namespace wsm::backends {

util::Result<void> WifiBackendMock::start(EventCb cb) {
  cb_ = std::move(cb);
  running_ = true;
  t_ = std::thread([this]{ sim_loop(); });
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendMock::stop() {
  running_ = false;
  if (t_.joinable()) t_.join();
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendMock::scan() {
  if (!cb_) return util::Result<void>::ok();
  WifiEvent ev;
  ev.type = WifiEvent::Type::SCAN_RESULTS;
  ev.scan = {
    {"CorpWiFi", "11:22:33:44:55:66", -52, true},
    {"GuestWiFi", "aa:bb:cc:dd:ee:ff", -75, true},
    {"LabOpen", "12:34:56:78:9a:bc", -67, false},
  };
  cb_(ev);
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendMock::connect(const WifiCredentials& cred) {
  ssid_ = cred.ssid;
  connected_ = true;
  if (cb_) {
    WifiEvent ev;
    ev.type = WifiEvent::Type::CONNECTED;
    ev.ssid = ssid_;
    ev.rssi_dbm = rssi_;
    cb_(ev);

    WifiEvent ip;
    ip.type = WifiEvent::Type::IP_ACQUIRED;
    ip.ip = IpInfo{"192.168.1.120", "192.168.1.1", "8.8.8.8"};
    cb_(ip);
  }
  return util::Result<void>::ok();
}

util::Result<void> WifiBackendMock::disconnect() {
  connected_ = false;
  ssid_.clear();
  if (cb_) cb_({WifiEvent::Type::DISCONNECTED, {}, "", -100, std::nullopt, 0, ""});
  return util::Result<void>::ok();
}

util::Result<int> WifiBackendMock::rssi_dbm() { return util::Result<int>::ok(rssi_); }
util::Result<std::string> WifiBackendMock::current_ssid() { return util::Result<std::string>::ok(ssid_); }

void WifiBackendMock::sim_loop() {
  using namespace std::chrono_literals;
  int drift = 0;
  while (running_) {
    if (connected_ && cb_) {
      drift = (drift + 1) % 20;
      rssi_ = -58 - (drift / 5) * 5;
      WifiEvent ev;
      ev.type = WifiEvent::Type::CONNECTED;
      ev.ssid = ssid_;
      ev.rssi_dbm = rssi_;
      cb_(ev);
    }
    std::this_thread::sleep_for(3s);
  }
}

} // namespace wsm::backends
