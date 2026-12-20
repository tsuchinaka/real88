# Real88 Wi-Fi core

The Wi-Fi core is the macOS port of the rtw88 802.11 driver used by the unified
`Real88.kext` bundle. It is built by `scripts/build.py`.

## Source layout

- `src/core/RTW88PCIDevice.*` — PCIe IOKit driver; native front-end bridge
  (`src/shared/Real88CoreApi.h`) and Ethernet fallback.
- `src/core/RTW88IEEE80211.*` — 802.11 state machine, scan/join, WPA2,
  data path, and firmware/PHY integration.
- `src/core/RTW88UserClient.*` — `rtw88ctl` user client for the Ethernet
  fallback.
- `src/compat/` — Linux rtw88 compatibility shims and embedded firmware
  loader. `fw_blobs.c` is generated from `firmware/wifi/`.
- `src/native/` — native Tahoe IO80211/Skywalk Wi-Fi menu front end and
  ABI-gated headers.
- `vendor/rtw88/` — vendored Linux rtw88 driver source compiled by the build.
- `firmware/wifi/` — Realtek firmware blobs embedded into the core.

The native front end is ABI-gated to the tested Tahoe builds; when it declines
an unsupported build or is disabled, the core falls back to the Ethernet
interface. Build and test from the repository root with `make` and
`make test`.
