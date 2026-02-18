#pragma once
#include <functional>
#include <mutex>
#include "wsm/Types.hpp"

namespace wsm {

class BluetoothManager;
class WifiManager;

class UnifiedWirelessApi {
public:
  using StatusCb = std::function<void(const StatusSnapshot&)>;

  UnifiedWirelessApi(BluetoothManager& bt, WifiManager& wifi);

  void bt_scan_start();
  void bt_scan_stop();
  void bt_pair_and_connect(const std::string& addr);

  void wifi_scan();
  void wifi_connect(const WifiCredentials& cred);
  void wifi_disconnect();

  StatusSnapshot get_status() const;
  void subscribe(StatusCb cb);
  void publish_status();

private:
  BluetoothManager& bt_;
  WifiManager& wifi_;
  mutable std::mutex m_;
  StatusCb cb_;
};

} // namespace wsm
