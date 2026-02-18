#include "wsm/backends/BluetoothBackendShell.hpp"
#include <cstdlib>

namespace wsm::backends {
static int sh(const std::string& cmd) { return std::system(cmd.c_str()); }

util::Result<void> BluetoothBackendShell::start(EventCb cb) { cb_ = std::move(cb); return util::Result<void>::ok(); }
util::Result<void> BluetoothBackendShell::stop() { return util::Result<void>::ok(); }

util::Result<void> BluetoothBackendShell::scan_start() { (void)sh("bluetoothctl scan on >/dev/null 2>&1"); return util::Result<void>::ok(); }
util::Result<void> BluetoothBackendShell::scan_stop()  { (void)sh("bluetoothctl scan off >/dev/null 2>&1"); return util::Result<void>::ok(); }

util::Result<void> BluetoothBackendShell::pair(const std::string& addr) { (void)sh("bluetoothctl pair " + addr + " >/dev/null 2>&1"); return util::Result<void>::ok(); }
util::Result<void> BluetoothBackendShell::connect(const std::string& addr) { (void)sh("bluetoothctl connect " + addr + " >/dev/null 2>&1"); return util::Result<void>::ok(); }
util::Result<void> BluetoothBackendShell::disconnect(const std::string& addr) { (void)sh("bluetoothctl disconnect " + addr + " >/dev/null 2>&1"); return util::Result<void>::ok(); }

util::Result<std::vector<BluetoothDevice>> BluetoothBackendShell::list_known_devices() {
  return util::Result<std::vector<BluetoothDevice>>::ok({});
}
} // namespace wsm::backends
