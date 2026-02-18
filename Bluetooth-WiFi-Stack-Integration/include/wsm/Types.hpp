#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <optional>

namespace wsm {

enum class LogLevel { TRACE, DEBUG, INFO, WARN, ERROR };

enum class RadioState { OFF, ON, RESETTING };

enum class BluetoothState { IDLE, SCANNING, PAIRING, CONNECTING, CONNECTED, DISCONNECTED, ERROR };
enum class WifiState { IDLE, SCANNING, ASSOCIATING, AUTHENTICATING, CONNECTED, ROAMING, DISCONNECTED, ERROR };

struct BluetoothDevice {
  std::string addr;     // MAC
  std::string name;
  int rssi_dbm = 0;
  bool paired = false;
  bool connected = false;
};

struct WifiNetwork {
  std::string ssid;
  std::string bssid;
  int rssi_dbm = 0;
  bool secured = true;
};

struct WifiCredentials {
  std::string ssid;
  // For production: store tokens/PSK in secure vault / TEE; avoid plaintext.
  std::string psk; // WPA2-PSK demo
  bool is_enterprise = false;
  std::string eap_identity;
  std::string eap_password;
};

struct IpInfo {
  std::string ip;
  std::string gw;
  std::string dns;
};

struct StatusSnapshot {
  RadioState radio = RadioState::OFF;
  BluetoothState bt_state = BluetoothState::IDLE;
  WifiState wifi_state = WifiState::IDLE;
  std::optional<BluetoothDevice> bt_active;
  std::optional<IpInfo> wifi_ip;
  std::string wifi_ssid;
  int wifi_rssi_dbm = 0;
};

} // namespace wsm
