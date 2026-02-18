#include "wsm/WifiManager.hpp"
#include "wsm/util/Logger.hpp"
#include "wsm/util/Threading.hpp"
#include <chrono>

namespace wsm {

WifiManager::WifiManager(std::unique_ptr<backends::IWifiBackend> backend)
  : backend_(std::move(backend)) {}

void WifiManager::start() {
  stop_ = util::StopToken{};
  backend_->start([this](const backends::WifiEvent& ev){ q_.push(ev); });
  worker_ = std::thread([this]{ worker_loop(); });
}

void WifiManager::stop() {
  stop_.request_stop();
  if (worker_.joinable()) worker_.join();
  backend_->stop();
}

void WifiManager::request_scan() {
  std::lock_guard<std::mutex> lk(m_);
  state_ = WifiState::SCANNING;
  (void)backend_->scan();
}

void WifiManager::connect(const WifiCredentials& cred) {
  {
    std::lock_guard<std::mutex> lk(m_);
    state_ = WifiState::ASSOCIATING;
  }
  (void)backend_->connect(cred);
}

void WifiManager::disconnect() {
  (void)backend_->disconnect();
  std::lock_guard<std::mutex> lk(m_);
  state_ = WifiState::DISCONNECTED;
  ssid_.clear();
  ip_.reset();
  rssi_dbm_ = -100;
}

WifiState WifiManager::state() const {
  std::lock_guard<std::mutex> lk(m_);
  return state_;
}

std::string WifiManager::current_ssid() const {
  std::lock_guard<std::mutex> lk(m_);
  return ssid_;
}

std::optional<IpInfo> WifiManager::ip_info() const {
  std::lock_guard<std::mutex> lk(m_);
  return ip_;
}

int WifiManager::rssi_dbm() const {
  std::lock_guard<std::mutex> lk(m_);
  return rssi_dbm_;
}

void WifiManager::maybe_trigger_roam(int rssi_dbm) {
  if (rssi_dbm < roam_threshold_dbm_ && state_ == WifiState::CONNECTED) {
    WSM_LOGW("WIFI", "RSSI low (", rssi_dbm, " dBm). Roam policy hook.");
    state_ = WifiState::ROAMING;
    (void)backend_->scan();
  }
}

void WifiManager::on_backend_event(const backends::WifiEvent& ev) {
  std::lock_guard<std::mutex> lk(m_);
  switch (ev.type) {
    case backends::WifiEvent::Type::SCAN_RESULTS:
      WSM_LOGI("WIFI", "Scan results: ", ev.scan.size(), " networks");
      state_ = WifiState::IDLE;
      break;
    case backends::WifiEvent::Type::CONNECTED:
      ssid_ = ev.ssid;
      rssi_dbm_ = ev.rssi_dbm;
      state_ = WifiState::CONNECTED;
      WSM_LOGI("WIFI", "Connected SSID=", ssid_, " rssi=", rssi_dbm_);
      break;
    case backends::WifiEvent::Type::IP_ACQUIRED:
      ip_ = ev.ip;
      WSM_LOGI("WIFI", "IP acquired: ", ip_ ? ip_->ip : "(none)");
      break;
    case backends::WifiEvent::Type::DISCONNECTED:
      WSM_LOGW("WIFI", "Disconnected");
      state_ = WifiState::DISCONNECTED;
      ssid_.clear();
      ip_.reset();
      rssi_dbm_ = -100;
      break;
    case backends::WifiEvent::Type::ROAMED:
      WSM_LOGI("WIFI", "Roamed to SSID=", ev.ssid);
      ssid_ = ev.ssid;
      rssi_dbm_ = ev.rssi_dbm;
      state_ = WifiState::CONNECTED;
      break;
    case backends::WifiEvent::Type::ERROR:
      WSM_LOGE("WIFI", "Error: ", ev.code, " ", ev.message);
      state_ = WifiState::ERROR;
      break;
    default:
      break;
  }
}

void WifiManager::worker_loop() {
  util::set_thread_name("wsm-wifi");
  while (!stop_.stop_requested()) {
    auto ev = q_.pop_for(std::chrono::milliseconds(250));
    if (!ev) continue;
    on_backend_event(*ev);
    if (state_ == WifiState::CONNECTED) maybe_trigger_roam(rssi_dbm_);
  }
}

} // namespace wsm
