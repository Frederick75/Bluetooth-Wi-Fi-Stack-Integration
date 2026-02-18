#include "wsm/backends/BluetoothBackendMock.hpp"
#include <chrono>
#include <thread>

namespace wsm::backends {

util::Result<void> BluetoothBackendMock::start(EventCb cb) {
  cb_ = std::move(cb);
  running_ = true;
  known_ = {
    {"AA:BB:CC:DD:EE:01", "Jabra Evolve2", -55, false, false},
    {"AA:BB:CC:DD:EE:02", "Plantronics Voyager", -62, false, false}
  };
  t_ = std::thread([this]{ sim_loop(); });
  return util::Result<void>::ok();
}

util::Result<void> BluetoothBackendMock::stop() {
  running_ = false;
  if (t_.joinable()) t_.join();
  return util::Result<void>::ok();
}

util::Result<void> BluetoothBackendMock::scan_start() { scanning_ = true; return util::Result<void>::ok(); }
util::Result<void> BluetoothBackendMock::scan_stop()  { scanning_ = false; return util::Result<void>::ok(); }

util::Result<void> BluetoothBackendMock::pair(const std::string& addr) {
  for (auto& d : known_) {
    if (d.addr == addr) {
      d.paired = true;
      if (cb_) cb_({BluetoothEvent::Type::DEVICE_PAIRED, d, 0, ""});
      return util::Result<void>::ok();
    }
  }
  return util::Result<void>::err(404, "device not found");
}

util::Result<void> BluetoothBackendMock::connect(const std::string& addr) {
  for (auto& d : known_) {
    if (d.addr == addr) {
      d.connected = true;
      if (cb_) cb_({BluetoothEvent::Type::DEVICE_CONNECTED, d, 0, ""});
      return util::Result<void>::ok();
    }
  }
  return util::Result<void>::err(404, "device not found");
}

util::Result<void> BluetoothBackendMock::disconnect(const std::string& addr) {
  for (auto& d : known_) {
    if (d.addr == addr) {
      d.connected = false;
      if (cb_) cb_({BluetoothEvent::Type::DEVICE_DISCONNECTED, d, 0, ""});
      return util::Result<void>::ok();
    }
  }
  return util::Result<void>::err(404, "device not found");
}

util::Result<std::vector<BluetoothDevice>> BluetoothBackendMock::list_known_devices() {
  return util::Result<std::vector<BluetoothDevice>>::ok(known_);
}

void BluetoothBackendMock::sim_loop() {
  using namespace std::chrono_literals;
  while (running_) {
    if (scanning_ && cb_) {
      for (const auto& d : known_) {
        cb_({BluetoothEvent::Type::DEVICE_FOUND, d, 0, ""});
        std::this_thread::sleep_for(250ms);
      }
    }
    std::this_thread::sleep_for(1s);
  }
}

} // namespace wsm::backends
