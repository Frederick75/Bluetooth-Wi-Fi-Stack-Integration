#pragma once
#include "wsm/backends/IBluetoothBackend.hpp"

namespace wsm::backends {

class BluetoothBackendShell final : public IBluetoothBackend {
public:
  util::Result<void> start(EventCb cb) override;
  util::Result<void> stop() override;

  util::Result<void> scan_start() override;
  util::Result<void> scan_stop() override;

  util::Result<void> pair(const std::string& addr) override;
  util::Result<void> connect(const std::string& addr) override;
  util::Result<void> disconnect(const std::string& addr) override;

  util::Result<std::vector<BluetoothDevice>> list_known_devices() override;

private:
  EventCb cb_;
};

} // namespace wsm::backends
