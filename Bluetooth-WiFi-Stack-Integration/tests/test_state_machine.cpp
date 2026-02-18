#include "wsm/Types.hpp"
#include <cassert>

int main() {
  wsm::BluetoothState s = wsm::BluetoothState::IDLE;
  assert(s == wsm::BluetoothState::IDLE);
  return 0;
}
