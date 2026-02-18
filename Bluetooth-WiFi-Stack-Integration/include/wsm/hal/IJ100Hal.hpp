#pragma once
#include "wsm/Types.hpp"
#include "wsm/util/Result.hpp"

namespace wsm::hal {

class IJ100Hal {
public:
  virtual ~IJ100Hal() = default;
  virtual util::Result<void> power_on() = 0;
  virtual util::Result<void> power_off() = 0;
  virtual util::Result<void> reset() = 0;
  virtual util::Result<void> set_rf_kill(bool blocked) = 0;
  virtual RadioState radio_state() const = 0;
};

} // namespace wsm::hal
