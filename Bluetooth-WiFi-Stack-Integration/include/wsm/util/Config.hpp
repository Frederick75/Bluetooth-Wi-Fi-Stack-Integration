#pragma once
#include <string>
#include <unordered_map>
#include <optional>

namespace wsm::util {

class Config {
public:
  static Config load_from_file(const std::string& path);

  std::optional<std::string> get(const std::string& section, const std::string& key) const;
  std::string get_or(const std::string& section, const std::string& key, const std::string& def) const;
  int get_int_or(const std::string& section, const std::string& key, int def) const;
  bool get_bool_or(const std::string& section, const std::string& key, bool def) const;

private:
  std::unordered_map<std::string, std::unordered_map<std::string, std::string>> kv_;
};

} // namespace wsm::util
