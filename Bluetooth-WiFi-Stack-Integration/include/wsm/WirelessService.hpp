#pragma once
#include <memory>
#include "wsm/BluetoothManager.hpp"
#include "wsm/WifiManager.hpp"
#include "wsm/UnifiedWirelessApi.hpp"
#include "wsm/HealthMonitor.hpp"
#include "wsm/hal/IJ100Hal.hpp"
#include "wsm/util/Config.hpp"

namespace wsm {

class WirelessService {
public:
  explicit WirelessService(const util::Config& cfg);

  void start();
  void stop();

  UnifiedWirelessApi& api() { return api_; }

private:
  util::Config cfg_;
  std::unique_ptr<hal::IJ100Hal> hal_;

  BluetoothManager bt_;
  WifiManager wifi_;
  UnifiedWirelessApi api_;
  HealthMonitor health_;
};

} // namespace wsm
