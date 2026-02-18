#pragma once
#include "wsm/backends/IBluetoothBackend.hpp"
#include <thread>
#include <atomic>

namespace wsm::backends {

class BluetoothBackendMock final : public IBluetoothBackend {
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
  void sim_loop();

  EventCb cb_;
  std::thread t_;
  std::atomic<bool> running_{false};
  std::atomic<bool> scanning_{false};
  std::vector<BluetoothDevice> known_;
};

} // namespace wsm::backends
