# Build Instructions — Bluetooth + Wi‑Fi Stack Integration (C++17)

This guide explains how to build and run the **Wireless Stack Manager** reference implementation contained in this repo.

## 1) Prerequisites

### Supported platforms
- **Linux** (recommended for the shell and wpa control backends)
- macOS / Windows: **Mock backends** build, but shell/wpactrl features may be unavailable.

### Toolchain
- CMake **3.16+**
- C++ compiler with **C++17** support (GCC 9+, Clang 10+ recommended)
- Make / Ninja (either is fine)

### Optional runtime tools (Linux only)
These are only required if you enable and use the corresponding backends:
- **Bluetooth shell backend**: `bluetoothctl` (BlueZ tools)
- **Wi‑Fi shell backend**: `iw`, `wpa_cli`
- **WPA control backend**: `wpa_supplicant` running with a control socket at:
  - `/var/run/wpa_supplicant/wlan0`

> By default, the config uses **mock** backends, so you can build and run without these tools.

---

## 2) Build (Release)

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Outputs:
- `build/wirelessd` — demo daemon/CLI
- `build/wsm_tests` — unit tests

---

## 3) Build (Debug)

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug -j
ctest --test-dir build-debug --output-on-failure
```

---

## 4) Build Options

You can toggle optional backends at configure time:

### Enable/Disable WPA control backend
```bash
cmake -S . -B build -DWSM_ENABLE_WPA_CTRL=ON
# or
cmake -S . -B build -DWSM_ENABLE_WPA_CTRL=OFF
```

### Enable/Disable shell backends
```bash
cmake -S . -B build -DWSM_ENABLE_SHELL_BACKENDS=ON
# or
cmake -S . -B build -DWSM_ENABLE_SHELL_BACKENDS=OFF
```

---

## 5) Run

### Using the default config (mock backends)
```bash
./build/wirelessd --config ./config/wireless.conf
```

The demo will:
- trigger a Wi‑Fi scan
- connect to a mock SSID (`CorpWiFi`)
- start Bluetooth scan
- pair/connect to a mock headset device

### Selecting backends in config
Edit `config/wireless.conf`:

```ini
[bluetooth]
backend=mock          # mock | shell

[wifi]
backend=mock          # mock | shell | wpactrl
```

> If you use `shell`, ensure required tools are installed and that `wlan0` exists.

---

## 6) Linux Notes for Real Integration

### A) Bluetooth (BlueZ)
A real production implementation usually uses **D‑Bus** to interact with BlueZ (adapter control, discovery, pairing, profile selection).
This repo includes a **shell backend** as a pragmatic stepping stone.

Recommended next step:
- implement `IBluetoothBackend` using a D‑Bus library (e.g., sd-bus / sdbus-c++ / GDBus).

### B) Wi‑Fi (wpa_supplicant)
For production builds:
- use the wpa control socket backend (`wpactrl`) or a direct integration with `wpa_supplicant`.
- implement robust event subscription and state parsing (CONNECTED/DISCONNECTED/EAP failures).

### C) HAL (J100 Wireless Module)
`hal/` currently provides a **mock** HAL. Replace it with:
- platform power sequencing (GPIO/regulator)
- RFKill integration
- transport init (SDIO/UART/USB)

---

## 7) Troubleshooting

### Build fails: “CMake version too old”
Upgrade CMake to 3.16+.

### Running shell Wi‑Fi backend fails (Linux)
- Ensure `wlan0` exists: `ip link show`
- Ensure tools exist: `which iw wpa_cli`
- Ensure wpa_supplicant is running (if needed)

### WPA control backend cannot connect
- Verify control socket path exists:
  - `ls -l /var/run/wpa_supplicant/wlan0`
- Ensure wpa_supplicant is launched with ctrl interface enabled.

---

## 8) Clean Rebuild

```bash
rm -rf build build-debug
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```
