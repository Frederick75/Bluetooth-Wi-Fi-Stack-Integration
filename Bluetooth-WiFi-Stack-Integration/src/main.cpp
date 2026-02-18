#include "wsm/WirelessService.hpp"
#include "wsm/util/Logger.hpp"
#include <csignal>
#include <atomic>
#include <thread>
#include <chrono>

static std::atomic<bool> g_stop{false};
static void on_sig(int) { g_stop = true; }

int main(int argc, char** argv) {
  std::string cfg_path = "./config/wireless.conf";
  for (int i=1; i<argc; ++i) {
    std::string a = argv[i];
    if (a == "--config" && i+1 < argc) cfg_path = argv[++i];
  }

  std::signal(SIGINT, on_sig);
  std::signal(SIGTERM, on_sig);

  auto cfg = wsm::util::Config::load_from_file(cfg_path);
  wsm::WirelessService svc(cfg);

  svc.api().subscribe([](const wsm::StatusSnapshot& s){
    WSM_LOGI("API", "Status: bt_state=", (int)s.bt_state,
             " wifi_state=", (int)s.wifi_state,
             " ssid='", s.wifi_ssid, "' rssi=", s.wifi_rssi_dbm);
  });

  svc.start();

  // Demo actions for mock backends
  svc.api().wifi_scan();
  svc.api().wifi_connect(wsm::WifiCredentials{"CorpWiFi", "demo_psk"});
  svc.api().bt_scan_start();
  svc.api().bt_pair_and_connect("AA:BB:CC:DD:EE:01");

  while (!g_stop) std::this_thread::sleep_for(std::chrono::milliseconds(200));

  svc.stop();
  return 0;
}
