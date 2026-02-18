#include "wsm/util/Logger.hpp"

namespace wsm::util {

static const char* to_str(LogLevel l) {
  switch (l) {
    case LogLevel::TRACE: return "TRACE";
    case LogLevel::DEBUG: return "DEBUG";
    case LogLevel::INFO:  return "INFO";
    case LogLevel::WARN:  return "WARN";
    case LogLevel::ERROR: return "ERROR";
  }
  return "INFO";
}

Logger& Logger::instance() {
  static Logger g;
  return g;
}

void Logger::log(LogLevel lvl, const std::string& tag, const std::string& msg) {
  if (lvl < level_) return;

  auto now = std::chrono::system_clock::now();
  std::time_t t = std::chrono::system_clock::to_time_t(now);
  std::tm tm{};
#if defined(_WIN32)
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif

  std::lock_guard<std::mutex> lk(m_);
  std::cerr
    << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
    << " [" << to_str(lvl) << "]"
    << " [" << tag << "] "
    << msg << "\n";
}

} // namespace wsm::util
