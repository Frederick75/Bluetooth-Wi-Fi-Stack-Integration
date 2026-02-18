#pragma once
#include "wsm/backends/IWifiBackend.hpp"
#include <string>

namespace wsm::backends {

class WifiBackendShell final : public IWifiBackend {
public:
  util::Result<void> start(EventCb cb) override;
  util::Result<void> stop() override;

  util::Result<void> scan() override;
  util::Result<void> connect(const WifiCredentials& cred) override;
  util::Result<void> disconnect() override;

  util::Result<int> rssi_dbm() override;
  util::Result<std::string> current_ssid() override;

private:
  EventCb cb_;
  std::string ssid_;
};

} // namespace wsm::backends
