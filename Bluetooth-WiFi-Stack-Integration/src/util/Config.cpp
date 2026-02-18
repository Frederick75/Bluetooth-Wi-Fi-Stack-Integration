#include "wsm/util/Config.hpp"
#include <fstream>
#include <algorithm>
#include <cctype>

namespace wsm::util {

static inline std::string trim(std::string s) {
  auto not_space = [](int ch){ return !std::isspace(ch); };
  s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
  s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
  return s;
}

Config Config::load_from_file(const std::string& path) {
  Config c;
  std::ifstream in(path);
  if (!in.is_open()) return c;

  std::string line;
  std::string section = "default";
  while (std::getline(in, line)) {
    line = trim(line);
    if (line.empty() || line[0] == '#') continue;
    if (line.front() == '[' && line.back() == ']') {
      section = trim(line.substr(1, line.size()-2));
      continue;
    }
    auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    std::string key = trim(line.substr(0, eq));
    std::string val = trim(line.substr(eq+1));
    c.kv_[section][key] = val;
  }
  return c;
}

std::optional<std::string> Config::get(const std::string& section, const std::string& key) const {
  auto s = kv_.find(section);
  if (s == kv_.end()) return std::nullopt;
  auto k = s->second.find(key);
  if (k == s->second.end()) return std::nullopt;
  return k->second;
}

std::string Config::get_or(const std::string& section, const std::string& key, const std::string& def) const {
  auto v = get(section, key);
  return v ? *v : def;
}

int Config::get_int_or(const std::string& section, const std::string& key, int def) const {
  auto v = get(section, key);
  if (!v) return def;
  try { return std::stoi(*v); } catch(...) { return def; }
}

bool Config::get_bool_or(const std::string& section, const std::string& key, bool def) const {
  auto v = get(section, key);
  if (!v) return def;
  std::string s = *v;
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
  if (s=="1" || s=="true" || s=="yes" || s=="on") return true;
  if (s=="0" || s=="false" || s=="no" || s=="off") return false;
  return def;
}

} // namespace wsm::util
