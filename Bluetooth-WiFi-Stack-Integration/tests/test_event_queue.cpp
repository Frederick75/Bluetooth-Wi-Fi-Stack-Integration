#include "wsm/util/EventQueue.hpp"
#include <cassert>
#include <chrono>
#include <thread>

int main() {
  wsm::util::EventQueue<int> q;
  std::thread t([&]{ std::this_thread::sleep_for(std::chrono::milliseconds(50)); q.push(42); });
  auto v = q.pop_for(std::chrono::milliseconds(500));
  assert(v && *v == 42);
  t.join();
  return 0;
}
