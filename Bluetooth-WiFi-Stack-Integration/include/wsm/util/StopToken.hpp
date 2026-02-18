#pragma once
#include <atomic>

namespace wsm::util {

class StopToken {
public:
  void request_stop() { stop_.store(true, std::memory_order_release); }
  bool stop_requested() const { return stop_.load(std::memory_order_acquire); }
private:
  std::atomic<bool> stop_{false};
};

} // namespace wsm::util
