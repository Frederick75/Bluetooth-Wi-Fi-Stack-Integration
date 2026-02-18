#pragma once
#include <condition_variable>
#include <mutex>
#include <queue>
#include <chrono>
#include <optional>

namespace wsm::util {

template<typename T>
class EventQueue {
public:
  void push(T v) {
    {
      std::lock_guard<std::mutex> lk(m_);
      q_.push(std::move(v));
    }
    cv_.notify_one();
  }

  std::optional<T> pop_for(std::chrono::milliseconds timeout) {
    std::unique_lock<std::mutex> lk(m_);
    if (!cv_.wait_for(lk, timeout, [&]{ return !q_.empty(); })) return std::nullopt;
    T v = std::move(q_.front());
    q_.pop();
    return v;
  }

  bool try_pop(T& out) {
    std::lock_guard<std::mutex> lk(m_);
    if (q_.empty()) return false;
    out = std::move(q_.front());
    q_.pop();
    return true;
  }

  size_t size() const {
    std::lock_guard<std::mutex> lk(m_);
    return q_.size();
  }

private:
  mutable std::mutex m_;
  std::condition_variable cv_;
  std::queue<T> q_;
};

} // namespace wsm::util
