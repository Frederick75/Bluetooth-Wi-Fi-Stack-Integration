#pragma once
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include "wsm/Types.hpp"
#include "wsm/util/EventQueue.hpp"
#include "wsm/util/StopToken.hpp"
#include "wsm/backends/IBluetoothBackend.hpp"

namespace wsm {

class BluetoothManager {
public:
  explicit BluetoothManager(std::unique_ptr<backends::IBluetoothBackend> backend);

  void start();
  void stop();

  void begin_scan();
  void end_scan();
  void pair_and_connect(const std::string& addr);

  BluetoothState state() const;
  std::optional<BluetoothDevice> active_device() const;

private:
  void on_backend_event(const backends::BluetoothEvent& ev);
  void worker_loop();

  std::unique_ptr<backends::IBluetoothBackend> backend_;

  mutable std::mutex m_;
  BluetoothState state_{BluetoothState::IDLE};
  std::optional<BluetoothDevice> active_;

  util::EventQueue<backends::BluetoothEvent> q_;
  util::StopToken stop_;
  std::thread worker_;
};

} // namespace wsm
