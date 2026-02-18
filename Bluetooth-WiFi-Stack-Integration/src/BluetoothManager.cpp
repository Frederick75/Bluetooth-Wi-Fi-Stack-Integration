#include "wsm/BluetoothManager.hpp"
#include "wsm/util/Logger.hpp"
#include "wsm/util/Threading.hpp"
#include <chrono>

namespace wsm {

BluetoothManager::BluetoothManager(std::unique_ptr<backends::IBluetoothBackend> backend)
  : backend_(std::move(backend)) {}

void BluetoothManager::start() {
  stop_ = util::StopToken{};
  backend_->start([this](const backends::BluetoothEvent& ev){ q_.push(ev); });
  worker_ = std::thread([this]{ worker_loop(); });
}

void BluetoothManager::stop() {
  stop_.request_stop();
  if (worker_.joinable()) worker_.join();
  backend_->stop();
}

void BluetoothManager::begin_scan() {
  std::lock_guard<std::mutex> lk(m_);
  state_ = BluetoothState::SCANNING;
  (void)backend_->scan_start();
}

void BluetoothManager::end_scan() {
  std::lock_guard<std::mutex> lk(m_);
  (void)backend_->scan_stop();
  if (state_ == BluetoothState::SCANNING) state_ = BluetoothState::IDLE;
}

void BluetoothManager::pair_and_connect(const std::string& addr) {
  {
    std::lock_guard<std::mutex> lk(m_);
    state_ = BluetoothState::PAIRING;
  }
  (void)backend_->pair(addr);
  (void)backend_->connect(addr);
}

BluetoothState BluetoothManager::state() const {
  std::lock_guard<std::mutex> lk(m_);
  return state_;
}

std::optional<BluetoothDevice> BluetoothManager::active_device() const {
  std::lock_guard<std::mutex> lk(m_);
  return active_;
}

void BluetoothManager::on_backend_event(const backends::BluetoothEvent& ev) {
  std::lock_guard<std::mutex> lk(m_);
  switch (ev.type) {
    case backends::BluetoothEvent::Type::DEVICE_FOUND:
      WSM_LOGD("BT", "Found device ", ev.device.addr, " (", ev.device.name, ") rssi=", ev.device.rssi_dbm);
      break;
    case backends::BluetoothEvent::Type::DEVICE_PAIRED:
      WSM_LOGI("BT", "Paired ", ev.device.addr);
      state_ = BluetoothState::CONNECTING;
      break;
    case backends::BluetoothEvent::Type::DEVICE_CONNECTED:
      WSM_LOGI("BT", "Connected ", ev.device.addr);
      active_ = ev.device;
      state_ = BluetoothState::CONNECTED;
      break;
    case backends::BluetoothEvent::Type::DEVICE_DISCONNECTED:
      WSM_LOGW("BT", "Disconnected ", ev.device.addr);
      if (active_ && active_->addr == ev.device.addr) active_.reset();
      state_ = BluetoothState::DISCONNECTED;
      break;
    case backends::BluetoothEvent::Type::ERROR:
      WSM_LOGE("BT", "Error: ", ev.code, " ", ev.message);
      state_ = BluetoothState::ERROR;
      break;
    default:
      break;
  }
}

void BluetoothManager::worker_loop() {
  util::set_thread_name("wsm-bt");
  while (!stop_.stop_requested()) {
    auto ev = q_.pop_for(std::chrono::milliseconds(250));
    if (!ev) continue;
    on_backend_event(*ev);
  }
}

} // namespace wsm
