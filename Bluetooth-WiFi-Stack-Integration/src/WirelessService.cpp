#include "wsm/WirelessService.hpp"
#include "wsm/util/Logger.hpp"
#include "wsm/hal/J100HalFactory.hpp"
#include "wsm/backends/BluetoothBackendMock.hpp"
#include "wsm/backends/WifiBackendMock.hpp"

#if defined(WSM_ENABLE_SHELL_BACKENDS)
  #include "wsm/backends/BluetoothBackendShell.hpp"
  #include "wsm/backends/WifiBackendShell.hpp"
#endif
#if defined(WSM_ENABLE_WPA_CTRL)
  #include "wsm/backends/WifiBackendWpaCtrl.hpp"
#endif

namespace wsm {

static LogLevel parse_level(const std::string& s) {
  if (s=="TRACE") return LogLevel::TRACE;
  if (s=="DEBUG") return LogLevel::DEBUG;
  if (s=="INFO")  return LogLevel::INFO;
  if (s=="WARN")  return LogLevel::WARN;
  if (s=="ERROR") return LogLevel::ERROR;
  return LogLevel::INFO;
}

static std::unique_ptr<backends::IBluetoothBackend> make_bt_backend(const util::Config& cfg) {
  const auto kind = cfg.get_or("bluetooth", "backend", "mock");
  if (kind == "mock") return std::make_unique<backends::BluetoothBackendMock>();
#if defined(WSM_ENABLE_SHELL_BACKENDS)
  if (kind == "shell") return std::make_unique<backends::BluetoothBackendShell>();
#endif
  return std::make_unique<backends::BluetoothBackendMock>();
}

static std::unique_ptr<backends::IWifiBackend> make_wifi_backend(const util::Config& cfg) {
  const auto kind = cfg.get_or("wifi", "backend", "mock");
  if (kind == "mock") return std::make_unique<backends::WifiBackendMock>();
#if defined(WSM_ENABLE_SHELL_BACKENDS)
  if (kind == "shell") return std::make_unique<backends::WifiBackendShell>();
#endif
#if defined(WSM_ENABLE_WPA_CTRL)
  if (kind == "wpactrl") return std::make_unique<backends::WifiBackendWpaCtrl>();
#endif
  return std::make_unique<backends::WifiBackendMock>();
}

WirelessService::WirelessService(const util::Config& cfg)
  : cfg_(cfg)
  , hal_(hal::make_from_config(cfg.get_or("hal", "impl", "mock")))
  , bt_(make_bt_backend(cfg))
  , wifi_(make_wifi_backend(cfg))
  , api_(bt_, wifi_)
  , health_(api_) {

  util::Logger::instance().set_level(parse_level(cfg.get_or("general", "log_level", "INFO")));
  wifi_.set_roam_threshold(cfg.get_int_or("wifi", "roam_rssi_threshold_dbm", -72));
}

void WirelessService::start() {
  WSM_LOGI("SVC", "Starting WirelessService");
  auto r = hal_->power_on();
  if (r.is_err()) WSM_LOGE("SVC", "HAL power_on failed: ", r.error().message);
  bt_.start();
  wifi_.start();
  health_.start();
}

void WirelessService::stop() {
  WSM_LOGI("SVC", "Stopping WirelessService");
  health_.stop();
  wifi_.stop();
  bt_.stop();
  hal_->power_off();
}

} // namespace wsm
