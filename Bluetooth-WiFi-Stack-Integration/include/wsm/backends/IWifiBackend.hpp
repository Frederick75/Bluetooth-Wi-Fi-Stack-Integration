#pragma once
#include <functional>
#include <vector>
#include <string>
#include <optional>
#include "wsm/Types.hpp"
#include "wsm/util/Result.hpp"

namespace wsm::backends {

struct WifiEvent {
  enum class Type {
    IFACE_UP,
    IFACE_DOWN,
    SCAN_RESULTS,
    CONNECTED,
    DISCONNECTED,
    IP_ACQUIRED,
    ROAMED,
    ERROR
  } type;

  std::vector<WifiNetwork> scan;
  std::string ssid;
  int rssi_dbm = 0;
  std::optional<IpInfo> ip;
  int code = 0;
  std::string message;
};

class IWifiBackend {
public:
  using EventCb = std::function<void(const WifiEvent&)>;
  virtual ~IWifiBackend() = default;
  virtual util::Result<void> start(EventCb cb) = 0;
  virtual util::Result<void> stop() = 0;
  virtual util::Result<void> scan() = 0;
  virtual util::Result<void> connect(const WifiCredentials& cred) = 0;
  virtual util::Result<void> disconnect() = 0;
  virtual util::Result<int> rssi_dbm() = 0;
  virtual util::Result<std::string> current_ssid() = 0;
};

} // namespace wsm::backends
