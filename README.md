# Real88

Unified macOS **Sequoia 15.8.5** and **Tahoe 26.7+** driver for the Realtek **RTL8822CE** combo card
(PCIe Wi-Fi `10EC:C822` + USB Bluetooth `0BDA:B00C`), distributed as one
ad-hoc signed kernel extension bundle: **`Real88.kext`**.

Real88 is a native OpenCore kext with no helper application or menu-bar
utility. Wi-Fi uses the system Wi-Fi menu and System Settings through
IO80211Family/Skywalk; Bluetooth firmware loading and boot-time radio reset are
handled by the nested Bluetooth plugin, after which macOS provides pairing,
audio, and HID support. Wi-Fi/Bluetooth coexistence is enabled by default.

## Features

- **Native Wi-Fi front end** — IO80211Controller and IO80211InfraProtocol over
  Skywalk/WCL. Scan, WPA2 join, DHCP, and normal data traffic work through the
  stock macOS Wi-Fi interface. An Ethernet fallback (`rtw88ctl`) remains
  available for debugging and unsupported ABI builds.
- **Bluetooth firmware loader** — parses and downloads the embedded Realtek
  firmware over USB, probes LE capabilities, and releases the controller to
  `bluetoothd`.
- **Warm-reboot recovery** — `Real88BluetoothBoot` resets the Bluetooth radio
  through the machine ACPI method early in boot and before restart/power-off,
  preventing the RTL8822CE USB function from wedging across warm reboots.
- **Wi-Fi/Bluetooth coexistence** — hardware coexistence is active by default,
  which is required for Bluetooth Classic discovery and pairing.
- **Reconnect hardening** — failed authentication/association attempts report
  failure immediately to the native front end, and AP deauth/disassoc performs
  full key, BlockAck, and station teardown.
- **Scope** — Wi-Fi station mode and ordinary Bluetooth only. Wi-Fi AP/monitor
  mode, AirDrop, AWDL, and BLE extended-advertising companions are not
  supported.

## Compatibility

| Item | Requirement |
| --- | --- |
| macOS | Sequoia **15.8.5** (`24H350`, Darwin 24) and Tahoe **26.7+** (`25G241`/`25G332`/`25G342`/`25G416`/`25G450`, Darwin 25) |
| Architecture | x86_64 |
| Wi-Fi | RTL8822CE, PCI `10EC:C822` |
| Bluetooth | Realtek USB, `0BDA:B00C` |
| OpenCore | Kernel injection; ad-hoc signed bundle (not Developer ID signed) |
| External kexts | [Lilu](https://github.com/acidanthera/Lilu) 1.7.2+ and a macOS 26-compatible BlueToolFixup |
| Build tools | Xcode Command Line Tools, Python 3, Acidanthera MacKernelSDK |

> **Tested configuration:** HP 240 G8 (Intel Core i3-1115G4) with RTL8822CE,
> macOS Tahoe 26.7.3 (25G342), OpenCore with Lilu 1.7.2 and BlueToolFixup
> 2.8.1. Other hardware, firmware revisions, and macOS builds are untested.

## Prebuilt bundle

A ready-to-use, ad-hoc signed bundle is committed at `dist/Real88.kext`.

| Component | Binary | Size | SHA-256 |
| --- | --- | ---: | --- |
| Core | `Contents/MacOS/Real88` | 1,944,448 B | `c29b8a29008a4d798dd6672b3558e51fd681fc45118bf62974e83b516b7f8316` |
| Wi-Fi front end (Tahoe) | `Contents/PlugIns/Real88WiFiMenu.kext/Contents/MacOS/Real88WiFiMenu` | 176,624 B | `af21e8fe7744a6c9fe71568a44cef0ca68237e123d5d5de12415ca6cb7063076` |
| Wi-Fi front end (Sequoia) | `Contents/PlugIns/Real88WiFiMenuSequoia.kext/Contents/MacOS/Real88WiFiMenuSequoia` | 175,200 B | `bcd2159fa4f38c1f8ee180c87c8177d0290e9f4c9c89046fc9964d6625cbb25c` |
| Bluetooth | `Contents/PlugIns/Real88Bluetooth.kext/Contents/MacOS/Real88Bluetooth` | 1,058,224 B | `e3e78d932175fb71634bac0c02ac4b89897d7cd09e6a2021819719a9dcd866b8` |

The bundle targets x86_64 and macOS Sequoia 15.8.5 / Tahoe 26.7+ and is ad-hoc signed for
OpenCore injection. It is not Developer ID signed for installation into
`/System/Library/Extensions`.

## Installation

1. Back up the EFI partition and keep an alternate boot option available.
2. Copy `dist/Real88.kext` to `EFI/OC/Kexts/Real88.kext`.
3. Add four `Kernel > Add` entries, in this order: the core bundle and nested
   plugins (`Real88WiFiMenuSequoia.kext` with `MinKernel 24.0.0`/`MaxKernel 24.99.99`,
   `Real88WiFiMenu.kext` with `MinKernel 25.6.0`/`MaxKernel 25.99.99`, and
   `Real88Bluetooth.kext`). Keep Lilu and BlueToolFixup enabled before them.
4. Add the required NVRAM keys under `7C436110-AB2A-4BBB-A880-FE41995C9F82`
   and list them in `NVRAM > Delete` so OpenCore refreshes them each boot:
   - `bluetoothExternalDongleFailed` = Data `00`
   - `bluetoothInternalControllerInfo` = Data `0000000000000000000000000000`
     (14 bytes)
5. Disable legacy Real88/rtw88 entries and any other Wi-Fi/Bluetooth injectors
   for the same devices, then reboot.

Step-by-step OpenCore entries, boot-argument reference, verification, and
rollback are in [docs/INSTALL.md](docs/INSTALL.md).

## Building from source

```sh
git clone https://github.com/tsuchinaka/real88.git
cd real88
git clone https://github.com/acidanthera/MacKernelSDK.git MacKernelSDK
make          # build and ad-hoc sign dist/Real88.kext
make test     # build + bundle/import/ABI verification + host tests
make clean    # remove temporary build/ artifacts
```

`make` runs `scripts/build.py`. The Linux rtw88 source is vendored under
`vendor/rtw88/`, and Realtek firmware blobs are vendored under `firmware/`.
The generated firmware table `src/compat/fw_blobs.c` is ignored by Git and
recreated during the build when needed.

### Repository layout

```text
Real88/
├── dist/Real88.kext/          Prebuilt signed bundle for OpenCore
├── docs/                      Installation and component documentation
├── firmware/
│   ├── wifi/                  Wi-Fi firmware blobs (rtw88)
│   └── bluetooth/fw/          Bluetooth source firmware blobs
├── licenses/                  Third-party license texts
├── scripts/                   Build, verification, firmware generation
├── src/
│   ├── core/                  Wi-Fi kext class, 802.11 state machine, user client
│   ├── compat/                Linux rtw88 and IOKit compatibility shims
│   ├── native/                Tahoe IO80211/Skywalk Wi-Fi front end and ABI headers
│   ├── bluetooth/             Bluetooth firmware loader and boot radio reset
│   ├── shared/                Real88CoreApi.h shared C ABI
│   ├── Info.plist             Core bundle metadata
│   └── kmod_info.c            Kernel module metadata
├── tests/                     Host tests
├── tools/                     Diagnostics, EFI staging helper, rtw88ctl source
├── vendor/rtw88/              Vendored Linux rtw88 driver source
├── Makefile
├── LICENSE
├── NOTES.md                   Technical design and test notes
├── README.md
└── THIRD_PARTY_NOTICES.md
```

| Path | Purpose |
| --- | --- |
| `src/core/` | PCIe IOKit driver and Wi-Fi 802.11 state machine |
| `src/compat/` | Linux rtw88 compatibility layer and firmware blob loader |
| `src/native/` | Native macOS Wi-Fi menu/interface plugin source and ABI definitions |
| `src/bluetooth/` | Bluetooth firmware loader, USB transport, and `Real88BluetoothBoot` |
| `src/shared/` | Plain-C core/plugin API shared between Wi-Fi plugins |
| `vendor/rtw88/` | GPL-2.0 Linux rtw88 source compiled into the core |
| `firmware/` | Vendored Realtek firmware inputs |
| `scripts/` | `build.py`, `verify_bundle.py`, and firmware generation scripts |
| `tools/` | `real88_diag.py`, `install_to_efi.py`, and `rtw88ctl` source |
| `tests/` | Standalone host tests run by `make test` |
| `docs/` | [Installation guide](docs/INSTALL.md), [Wi-Fi core notes](docs/wifi-core.md), [Bluetooth notes](docs/bluetooth.md) |

## Boot arguments

All defaults are automatic; no coexistence flag is needed.

| Boot argument | Effect |
| --- | --- |
| `-real88coex` | Legacy no-op. Hardware coexistence is active by default. |
| `-real88wifionly` | Force Wi-Fi-only coexistence (debug/BT-disabled setups only; breaks Bluetooth Classic discovery). |
| `-real88eth` | Force the legacy Ethernet fallback front end. |
| `-real88wifimenu=0` | Disable the native Wi-Fi plugin; the core falls back to Ethernet. |
| `-real88wifimenuif=0` | Native controller bring-up without creating a Wi-Fi interface. |
| `-real88btoff` | Disable the Bluetooth firmware loader and boot radio reset. |
| `-real88btresetoff` | Keep the Bluetooth loader but skip the boot ACPI radio reset (debug only). |
| `real88wificand=0`, `real88wifilqm=0`, `real88wclready=1` | Native front-end debug switches. |

Additional diagnostics and debug switches are documented in
[docs/INSTALL.md](docs/INSTALL.md).

## Diagnostics

```sh
kmutil showloaded | grep -iE 'Real88|BlueToolFixup|Lilu'
ioreg -r -d 1 -l -w0 | grep Real88BT
ioreg -r -c RTW88PCIDevice -l -w0 | grep Real88FrontEnd
python3 tools/real88_diag.py
system_profiler SPAirPortDataType
system_profiler SPBluetoothDataType
```

Expected healthy state includes `Real88FrontEnd = native`,
`Real88BTState = ready`, and `Real88BTReady = Yes` with a Wi-Fi interface
visible in System Settings.

## Status and limitations

- Native Wi-Fi panel, scanning, WPA2 join, DHCP, and internet access verified
  live on macOS Tahoe 26.7.3.
- Warm reboot verified with the Bluetooth boot radio reset and firmware
  `v55650 c11110` loaded; Bluetooth Classic pairing and A2DP audio were
  validated alongside an active Wi-Fi link.
- Bluetooth firmware is loaded on every boot and is volatile; Real88 does not
  write to card flash or NVRAM.
- Only the tested HP 240 G8 / RTL8822CE configuration is validated. Other
  hardware and firmware revisions are untested.
- Driver reconnect handling covers authentication/association failures and AP
  deauth/disassoc. Silent AP disappearance without a deauth frame is left to
  the macOS network stack.

## License and credits

Real88 is an independent project and is not an official release, continuation,
or successor of AirPort_RTW88, Feixiao, RealtekBluetoothFirmware, WTLWireless,
or itlmt7925Native.

Root integration code, the Bluetooth loader, and the native front end are
provided under the GNU GPL v3.0 where applicable. Native front-end files also
adapt ISC-licensed WTLWireless and BSD-3-Clause-Clear itlmt7925Native code with
notices preserved. Linux rtw88 is GPL-2.0. See [LICENSE](LICENSE),
[licenses/wifi-LICENSE.txt](licenses/wifi-LICENSE.txt), and
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details.
