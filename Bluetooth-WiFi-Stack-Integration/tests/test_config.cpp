#include "wsm/util/Config.hpp"
#include <cassert>

int main() {
  wsm::util::Config c;
  assert(c.get_or("general","log_level","INFO") == "INFO");
  assert(c.get_int_or("wifi","scan_interval_ms",15000) == 15000);
  assert(c.get_bool_or("general","metrics_enabled",true) == true);
  return 0;
}
