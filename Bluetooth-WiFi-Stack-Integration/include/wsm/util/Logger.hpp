#pragma once
#include <mutex>
#include <string>
#include <sstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include "wsm/Types.hpp"

namespace wsm::util {

class Logger {
public:
  static Logger& instance();

  void set_level(LogLevel lvl) { level_ = lvl; }
  LogLevel level() const { return level_; }

  void log(LogLevel lvl, const std::string& tag, const std::string& msg);

  template<typename... Args>
  void info(const std::string& tag, Args&&... args) { log_stream(LogLevel::INFO, tag, std::forward<Args>(args)...); }
  template<typename... Args>
  void warn(const std::string& tag, Args&&... args) { log_stream(LogLevel::WARN, tag, std::forward<Args>(args)...); }
  template<typename... Args>
  void error(const std::string& tag, Args&&... args) { log_stream(LogLevel::ERROR, tag, std::forward<Args>(args)...); }
  template<typename... Args>
  void debug(const std::string& tag, Args&&... args) { log_stream(LogLevel::DEBUG, tag, std::forward<Args>(args)...); }
  template<typename... Args>
  void trace(const std::string& tag, Args&&... args) { log_stream(LogLevel::TRACE, tag, std::forward<Args>(args)...); }

private:
  Logger() = default;

  template<typename... Args>
  void log_stream(LogLevel lvl, const std::string& tag, Args&&... args) {
    if (lvl < level_) return;
    std::ostringstream oss;
    (oss << ... << args);
    log(lvl, tag, oss.str());
  }

  std::mutex m_;
  LogLevel level_ = LogLevel::INFO;
};

} // namespace wsm::util

#define WSM_LOGI(TAG, ...) ::wsm::util::Logger::instance().info(TAG, __VA_ARGS__)
#define WSM_LOGW(TAG, ...) ::wsm::util::Logger::instance().warn(TAG, __VA_ARGS__)
#define WSM_LOGE(TAG, ...) ::wsm::util::Logger::instance().error(TAG, __VA_ARGS__)
#define WSM_LOGD(TAG, ...) ::wsm::util::Logger::instance().debug(TAG, __VA_ARGS__)
#define WSM_LOGT(TAG, ...) ::wsm::util::Logger::instance().trace(TAG, __VA_ARGS__)
