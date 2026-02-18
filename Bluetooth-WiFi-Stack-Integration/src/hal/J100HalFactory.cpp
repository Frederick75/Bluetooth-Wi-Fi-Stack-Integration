#include "wsm/hal/J100HalFactory.hpp"
#include "wsm/util/Logger.hpp"
#include <memory>

namespace wsm::hal { std::unique_ptr<IJ100Hal> make_j100_hal_mock(); }

namespace wsm::hal {

std::unique_ptr<IJ100Hal> make_from_config(const std::string& impl) {
  if (impl == "mock") return make_j100_hal_mock();
  WSM_LOGW("HAL", "Unknown HAL impl '", impl, "', using mock");
  return make_j100_hal_mock();
}

} // namespace wsm::hal
