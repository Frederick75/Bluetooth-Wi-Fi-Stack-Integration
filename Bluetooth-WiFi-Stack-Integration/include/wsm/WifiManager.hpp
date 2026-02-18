#pragma once
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include "wsm/Types.hpp"
#include "wsm/util/EventQueue.hpp"
#include "wsm/util/StopToken.hpp"
#include "wsm/backends/IWifiBackend.hpp"

namespace wsm {

class WifiManager {
public:
  explicit WifiManager(std::unique_ptr<backends::IWifiBackend> backend);

  void start();
  void stop();

  void request_scan();
  void connect(const WifiCredentials& cred);
  void disconnect();

  WifiState state() const;
  std::string current_ssid() const;
  std::optional<IpInfo> ip_info() const;
  int rssi_dbm() const;

  void set_roam_threshold(int dbm) { roam_threshold_dbm_ = dbm; }

private:
  void on_backend_event(const backends::WifiEvent& ev);
  void worker_loop();
  void maybe_trigger_roam(int rssi_dbm);

  std::unique_ptr<backends::IWifiBackend> backend_;

  mutable std::mutex m_;
  WifiState state_{WifiState::IDLE};
  std::string ssid_;
  std::optional<IpInfo> ip_;
  int rssi_dbm_{-100};

  int roam_threshold_dbm_{-72};

  util::EventQueue<backends::WifiEvent> q_;
  util::StopToken stop_;
  std::thread worker_;
};

} // namespace wsm
