#include "wsm/util/Threading.hpp"

#if defined(__linux__)
  #include <pthread.h>
#endif

namespace wsm::util {
void set_thread_name(const std::string& name) {
#if defined(__linux__)
  pthread_setname_np(pthread_self(), name.substr(0, 15).c_str());
#else
  (void)name;
#endif
}
} // namespace wsm::util
