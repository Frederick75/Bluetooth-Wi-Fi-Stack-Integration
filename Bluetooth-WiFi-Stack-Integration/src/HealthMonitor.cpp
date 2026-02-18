#include "wsm/HealthMonitor.hpp"
#include "wsm/util/Logger.hpp"
#include "wsm/util/Threading.hpp"
#include <chrono>

namespace wsm {

HealthMonitor::HealthMonitor(UnifiedWirelessApi& api) : api_(api) {}

void HealthMonitor::start() {
  stop_ = util::StopToken{};
  t_ = std::thread([this]{ loop(); });
}

void HealthMonitor::stop() {
  stop_.request_stop();
  if (t_.joinable()) t_.join();
}

void HealthMonitor::loop() {
  util::set_thread_name("wsm-health");
  while (!stop_.stop_requested()) {
    auto s = api_.get_status();
    WSM_LOGD("HLTH", "bt=", (int)s.bt_state, " wifi=", (int)s.wifi_state, " ssid=", s.wifi_ssid);
    std::this_thread::sleep_for(std::chrono::seconds(5));
  }
}

} // namespace wsm
