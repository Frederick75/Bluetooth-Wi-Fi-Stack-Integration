cmake_minimum_required(VERSION 3.16)
project(wireless_stack_manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(WSM_ENABLE_WPA_CTRL "Enable wpa_supplicant control socket backend (Unix domain sockets)" ON)
option(WSM_ENABLE_SHELL_BACKENDS "Enable shell-based backends (uses system tools like bluetoothctl/iw)" ON)

add_library(wsm
  src/WirelessService.cpp
  src/BluetoothManager.cpp
  src/WifiManager.cpp
  src/UnifiedWirelessApi.cpp
  src/HealthMonitor.cpp
  src/hal/J100HalMock.cpp
  src/hal/J100HalFactory.cpp
  src/backends/BluetoothBackendMock.cpp
  src/backends/WifiBackendMock.cpp
  src/util/Logger.cpp
  src/util/Config.cpp
  src/util/Threading.cpp
  src/util/Time.cpp
  src/util/Net.cpp
)

target_include_directories(wsm PUBLIC include)

if(WSM_ENABLE_WPA_CTRL)
  target_compile_definitions(wsm PRIVATE WSM_ENABLE_WPA_CTRL=1)
  target_sources(wsm PRIVATE src/backends/WifiBackendWpaCtrl.cpp)
endif()

if(WSM_ENABLE_SHELL_BACKENDS)
  target_compile_definitions(wsm PRIVATE WSM_ENABLE_SHELL_BACKENDS=1)
  target_sources(wsm PRIVATE
    src/backends/BluetoothBackendShell.cpp
    src/backends/WifiBackendShell.cpp
  )
endif()

add_executable(wirelessd src/main.cpp)
target_link_libraries(wirelessd PRIVATE wsm)

enable_testing()
add_executable(wsm_tests
  tests/test_event_queue.cpp
  tests/test_config.cpp
  tests/test_state_machine.cpp
)
target_link_libraries(wsm_tests PRIVATE wsm)
add_test(NAME wsm_tests COMMAND wsm_tests)
