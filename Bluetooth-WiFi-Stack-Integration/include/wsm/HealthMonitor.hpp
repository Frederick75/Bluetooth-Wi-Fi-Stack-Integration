#pragma once
#include <thread>
#include "wsm/util/StopToken.hpp"
#include "wsm/UnifiedWirelessApi.hpp"

namespace wsm {

class HealthMonitor {
public:
  explicit HealthMonitor(UnifiedWirelessApi& api);
  void start();
  void stop();

private:
  void loop();
  UnifiedWirelessApi& api_;
  util::StopToken stop_;
  std::thread t_;
};

} // namespace wsm
