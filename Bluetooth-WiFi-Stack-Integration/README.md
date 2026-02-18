# Bluetooth + Wi‑Fi Stack Integration (Production-Grade Skeleton) — Avaya J189 Style

This repository provides a **production-grade, buildable C++17 codebase** that mirrors the architecture described in
`Bluetooth-Wi-Fi-Stack-Integration.md`:

- **Wireless Middleware Stack Manager** (threaded, event-driven)
- **Bluetooth Manager** (BlueZ backend interface)
- **Wi‑Fi Manager** (wpa_supplicant backend interface)
- **HAL** for the J100 wireless module (power/transport abstraction)
- **Unified APIs** for SIP firmware + UI layers
- **Structured logging**, **configuration**, **health/metrics hooks**
- **Mock backends** for CI and developer machines

> Note: Real BlueZ integration is typically done via D-Bus and a library such as sdbus-c++ / GDBus.
> This repo keeps third-party dependencies **optional** and provides **Mock** and **Shell** backends that compile
> everywhere. You can later plug in a real D‑Bus backend behind the same interface.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

## Run (demo CLI)

```bash
./build/wirelessd --config ./config/wireless.conf
```

## Configuration

See `config/wireless.conf`.

## Repository Layout

- `include/` public headers
- `src/` implementation
- `src/backends/` BlueZ and WPA backends (mock/shell)
- `src/hal/` J100 HAL abstraction + mock
- `tests/` unit tests (minimal, no external deps)

## Extending to Real Hardware

1. Implement `IBluetoothBackend` with a D‑Bus BlueZ adapter.
2. Implement `IWifiBackend` using the real wpa_supplicant control socket.
3. Replace `J100HalMock` with platform transport (SDIO/UART/SDIO/USB) + power sequencing.
4. Wire platform watchdog + supervisor signals into `HealthMonitor`.

## Security & Reliability Notes

- Event-driven architecture avoids blocking SIP threads.
- All long operations are asynchronous; UI calls are non-blocking.
- Sensitive secrets (WPA PSK/EAP creds) should be loaded from secure storage (TPM/TEE), not plaintext config.
