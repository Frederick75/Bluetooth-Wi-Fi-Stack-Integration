#pragma once
#include "wsm/backends/IWifiBackend.hpp"
#include <atomic>

namespace wsm::backends {

class WifiBackendWpaCtrl final : public IWifiBackend {
public:
  util::Result<void> start(EventCb cb) override;
  util::Result<void> stop() override;

  util::Result<void> scan() override;
  util::Result<void> connect(const WifiCredentials& cred) override;
  util::Result<void> disconnect() override;

  util::Result<int> rssi_dbm() override;
  util::Result<std::string> current_ssid() override;

private:
  util::Result<std::string> cmd(const std::string& c);

  EventCb cb_;
  std::atomic<bool> running_{false};
  int fd_ = -1;
  std::string ctrl_path_ = "/var/run/wpa_supplicant/wlan0";
  std::string ssid_;
};

} // namespace wsm::backends
