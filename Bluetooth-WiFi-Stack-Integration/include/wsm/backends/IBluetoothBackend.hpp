#pragma once
#include <functional>
#include <vector>
#include <string>
#include "wsm/Types.hpp"
#include "wsm/util/Result.hpp"

namespace wsm::backends {

struct BluetoothEvent {
  enum class Type {
    ADAPTER_UP,
    ADAPTER_DOWN,
    DEVICE_FOUND,
    DEVICE_PAIRED,
    DEVICE_CONNECTED,
    DEVICE_DISCONNECTED,
    ERROR
  } type;

  BluetoothDevice device;
  int code = 0;
  std::string message;
};

class IBluetoothBackend {
public:
  using EventCb = std::function<void(const BluetoothEvent&)>;
  virtual ~IBluetoothBackend() = default;
  virtual util::Result<void> start(EventCb cb) = 0;
  virtual util::Result<void> stop() = 0;
  virtual util::Result<void> scan_start() = 0;
  virtual util::Result<void> scan_stop() = 0;
  virtual util::Result<void> pair(const std::string& addr) = 0;
  virtual util::Result<void> connect(const std::string& addr) = 0;
  virtual util::Result<void> disconnect(const std::string& addr) = 0;
  virtual util::Result<std::vector<BluetoothDevice>> list_known_devices() = 0;
};

} // namespace wsm::backends
