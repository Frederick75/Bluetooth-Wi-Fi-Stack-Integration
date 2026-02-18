#include "wsm/hal/IJ100Hal.hpp"
#include "wsm/util/Logger.hpp"
#include <thread>
#include <chrono>
#include <memory>

namespace wsm::hal {

class J100HalMock final : public IJ100Hal {
public:
  util::Result<void> power_on() override {
    WSM_LOGI("HAL", "power_on()");
    state_ = RadioState::ON;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return util::Result<void>::ok();
  }
  util::Result<void> power_off() override {
    WSM_LOGI("HAL", "power_off()");
    state_ = RadioState::OFF;
    return util::Result<void>::ok();
  }
  util::Result<void> reset() override {
    WSM_LOGW("HAL", "reset()");
    state_ = RadioState::RESETTING;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    state_ = RadioState::ON;
    return util::Result<void>::ok();
  }
  util::Result<void> set_rf_kill(bool blocked) override {
    WSM_LOGI("HAL", "set_rf_kill(", blocked ? "true" : "false", ")");
    state_ = blocked ? RadioState::OFF : RadioState::ON;
    return util::Result<void>::ok();
  }
  RadioState radio_state() const override { return state_; }

private:
  RadioState state_{RadioState::OFF};
};

std::unique_ptr<IJ100Hal> make_j100_hal_mock() {
  return std::make_unique<J100HalMock>();
}

} // namespace wsm::hal
