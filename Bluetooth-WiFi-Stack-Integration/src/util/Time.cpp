#include "wsm/util/Time.hpp"
#include <chrono>

namespace wsm::util {
int64_t now_ms() {
  using namespace std::chrono;
  return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}
} // namespace wsm::util
