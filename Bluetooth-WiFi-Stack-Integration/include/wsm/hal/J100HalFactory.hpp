#pragma once
#include <memory>
#include <string>
#include "wsm/hal/IJ100Hal.hpp"

namespace wsm::hal {
std::unique_ptr<IJ100Hal> make_from_config(const std::string& impl);
} // namespace wsm::hal
