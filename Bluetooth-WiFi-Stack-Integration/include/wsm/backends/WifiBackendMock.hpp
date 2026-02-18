#pragma once
#include "wsm/backends/IWifiBackend.hpp"
#include <thread>
#include <atomic>

namespace wsm::backends {

class WifiBackendMock final : public IWifiBackend {
public:
  util::Result<void> start(EventCb cb) override;
  util::Result<void> stop() override;

  util::Result<void> scan() override;
  util::Result<void> connect(const WifiCredentials& cred) override;
  util::Result<void> disconnect() override;

  util::Result<int> rssi_dbm() override;
  util::Result<std::string> current_ssid() override;

private:
  void sim_loop();

  EventCb cb_;
  std::thread t_;
  std::atomic<bool> running_{false};

  std::string ssid_;
  int rssi_ = -58;
  bool connected_ = false;
};

} // namespace wsm::backends
