#include "wsm/UnifiedWirelessApi.hpp"
#include "wsm/BluetoothManager.hpp"
#include "wsm/WifiManager.hpp"

namespace wsm {

UnifiedWirelessApi::UnifiedWirelessApi(BluetoothManager& bt, WifiManager& wifi)
  : bt_(bt), wifi_(wifi) {}

void UnifiedWirelessApi::bt_scan_start() { bt_.begin_scan(); publish_status(); }
void UnifiedWirelessApi::bt_scan_stop()  { bt_.end_scan();   publish_status(); }
void UnifiedWirelessApi::bt_pair_and_connect(const std::string& addr) { bt_.pair_and_connect(addr); publish_status(); }

void UnifiedWirelessApi::wifi_scan() { wifi_.request_scan(); publish_status(); }
void UnifiedWirelessApi::wifi_connect(const WifiCredentials& cred) { wifi_.connect(cred); publish_status(); }
void UnifiedWirelessApi::wifi_disconnect() { wifi_.disconnect(); publish_status(); }

StatusSnapshot UnifiedWirelessApi::get_status() const {
  StatusSnapshot s;
  s.bt_state = bt_.state();
  s.wifi_state = wifi_.state();
  s.bt_active = bt_.active_device();
  s.wifi_ip = wifi_.ip_info();
  s.wifi_ssid = wifi_.current_ssid();
  s.wifi_rssi_dbm = wifi_.rssi_dbm();
  return s;
}

void UnifiedWirelessApi::subscribe(StatusCb cb) {
  std::lock_guard<std::mutex> lk(m_);
  cb_ = std::move(cb);
}

void UnifiedWirelessApi::publish_status() {
  StatusCb cb;
  {
    std::lock_guard<std::mutex> lk(m_);
    cb = cb_;
  }
  if (cb) cb(get_status());
}

} // namespace wsm
