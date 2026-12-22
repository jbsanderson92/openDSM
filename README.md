# openDSM — 2003–2011 Saab 9-3 (9440) Driver & Passenger Power Seat Modules Specification

<p>
  <a href="https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD"><img src="https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white" alt="Donate via PayPal" /></a>
  <a href="#table-of-contents"><img src="https://img.shields.io/badge/Docs-Table_of_Contents-1f6feb?style=for-the-badge" alt="Table of Contents" /></a>
  <a href="include/open_dsm.h"><img src="https://img.shields.io/badge/C99_Header-open__dsm.h-238636?style=for-the-badge" alt="C99 Reference Header" /></a>
  <a href="images/ng93_bus_architecture.jpg"><img src="https://img.shields.io/badge/Bus_Diagram-Click_to_Zoom-8957e5?style=for-the-badge" alt="Zoomable Bus Architecture Diagram" /></a>
  <a href="https://github.com/jbsanderson92/openLAN93ng"><img src="https://img.shields.io/badge/Suite-27_Open_Specs-30363d?style=for-the-badge" alt="openLAN93ng 27-Repo Suite" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-d29922?style=for-the-badge" alt="MIT License" /></a>
</p>

> ### A Quick Note From My Workbench
>
> Hey everyone — if you've ever chased a weird electrical gremlin on a 2003–2011 Saab 9-3, stared at a dead module wishing these networks weren't locked inside a black box, or wanted to build your own hardware for this platform, you already know why I started mapping all of this out. Every bitfield, memory table, pinout, and C99 header across these 27 `open*` repositories came out of hundreds of late nights and 3 AM sessions in the garage and at the bench—probing harnesses, logging CAN frames one switch press at a time, and buying spare modules from salvage yards so the Saab community never loses these cars to undocumented electronics.
>
> Everything here is 100% free and open-source—no paywalls, no gatekeeping, just the real numbers. If these specs saved your weekend, helped you rescue a car, or gave your own build a head start, please consider tossing a few bucks into the tip jar below. It goes straight toward coffee, spare bench modules, test leads, and keeping more 3 AM Saab projects coming. Seriously—thank you for reading, tinkering, and helping keep these cars on the road.
>
> [![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

---

Open-source, clean-room technical specification for the **Driver Seat Module (`DSM`, I-Bus `0x244`)** and **Passenger Seat Module (`PSM`, I-Bus `0x25A`)** on the **2003–2011 Saab 9-3 (`9440`)** (`SW Rev. 12802128 AA` & `12765984 CA`, Freescale `HCS12`). Defines Hall-effect 4-axis seat positioning, `M1`/`M2`/`M3` + remote-fob memory recall, mirror preset coordination (`0x480` ↔ `DDM`/`PDM`), the HCS12 `12802128 AA` SPS flash layout (`0x000A00` loader, `0x000E00` & `0x00E580` app, **`AC3 = 0x20` 2-byte Big-Endian `$34` size quirk**, `128 B` chunks), `15` `$1A` DIDs per seat module, and all `10` verified `$AE` motor/calibration CPIDs (`CPID 0x1F` `$27`-gated).

> [!CAUTION]
> **Safety & Hardware Note:** This specification is provided "as is" without warranty of any kind; use at your own risk. Power seat motors generate high mechanical force and can cause pinch or crush injuries if driven blindly over GMLAN `$AE`. Always ensure the cabin footwells and rear passenger legroom are clear before actuating seat tracks, and never command seat travel while driving.

---

## Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)

<p align="center">
  <a href="images/ng93_bus_architecture.jpg">
    <img src="images/ng93_bus_architecture.jpg" alt="Saab 9-3 (9440) Complete P-Bus, I-Bus, and O-Bus Vehicle Network Architecture Diagram" width="100%" />
  </a>
  <br />
  <sub><b>Saab 9-3 (9440) Master Vehicle Bus Architecture (<code>P-BUS</code> · <code>I-BUS</code> · <code>O-BUS</code>)</b> — <a href="images/ng93_bus_architecture.jpg"><b>Click the diagram (or click here) to open the full-resolution zoomable view</b></a></sub>
</p>

---

## Table of Contents

- [Vehicle Network Architecture Diagram (Click to Blow Up / Zoom)](#vehicle-network-architecture-diagram-click-to-blow-up--zoom)
- [1. System Architecture & Dual-Node Topology](#1-system-architecture--dual-node-topology)
- [2. HCS12 SPS Flash Memory Map & 2-Byte `$34` Size Quirk (`12802128 AA` / `12765984 CA`)](#2-hcs12-sps-flash-memory-map--2-byte-34-size-quirk-12802128-aa--12765984-ca)
  - [2.1 `12802128 AA` Segment Map & `AC3 = 0x20` (`rd34_size_bytes = 2`) Protocol Quirk](#21-12802128-aa-segment-map--ac3--0x20-rd34_size_bytes--2-protocol-quirk)
- [3. I-Bus Coordination & Memory Seat Broadcast (`0x480`)](#3-i-bus-coordination--memory-seat-broadcast-0x480)
- [4. Driver Seat Module (`DSM` `0x244`) GMLAN Diagnostics](#4-driver-seat-module-dsm-0x244-gmlan-diagnostics)
  - [4.1 `DSM` Verified `$1A` Live-Data DIDs (`15` Entries)](#41-dsm-verified-1a-live-data-dids-15-entries)
  - [4.2 `DSM` Verified `$AE` (`DeviceControl`) Motor & Calibration CPIDs (`10` Entries)](#42-dsm-verified-ae-devicecontrol-motor--calibration-cpids-10-entries)
- [5. Passenger Seat Module (`PSM` `0x25A`) GMLAN Diagnostics](#5-passenger-seat-module-psm-0x25a-gmlan-diagnostics)
  - [5.1 `PSM` Verified `$1A` Live-Data DIDs (`15` Entries)](#51-psm-verified-1a-live-data-dids-15-entries)
  - [5.2 `PSM` Verified `$AE` (`DeviceControl`) Motor & Calibration CPIDs (`10` Entries)](#52-psm-verified-ae-devicecontrol-motor--calibration-cpids-10-entries)
- [6. Platform-Agnostic C99 Reference Implementation](#6-platform-agnostic-c99-reference-implementation)
- [7. Saab 9-3 (9440) Open-Source Ecosystem](#7-saab-9-3-9440-open-source-ecosystem)
- [8. Support, Legal Notice & Disclaimer](#8-support-legal-notice--disclaimer)

---

## 1. System Architecture & Dual-Node Topology

| Parameter | Driver Memory Seat (`DSM`) | Passenger Power Seat (`PSM`) |
| :--- | :--- | :--- |
| **GMLAN Physical CAN IDs** | RX **`0x244`** → USDT **`0x644`**, UUDT **`0x544`** | RX **`0x25A`** → USDT **`0x65A`**, UUDT **`0x55A`** |
| **Functional Broadcast ID** | `0x101` (`0xFE`) | `0x101` (`0xFE`) |
| **SPS Diagnostic Address** | `0xB0` (`23_DSM`) | Companion I-Bus seat node |
| **Physical Bus** | **I-Bus** (`33.333 kbps` GMLAN SWCAN + HVWU) | **I-Bus** (`33.333 kbps` GMLAN SWCAN + HVWU) |
| **MCU / Verified SW PNs** | Freescale `HCS12` — **`12802128 AA`**, **`12765984 CA`** | Freescale `HCS12` power-seat controller |
| **Motor Axes & Feedback** | Fore/Aft, Front Height, Rear Height, Recline (`4` Hall sensors) + `M1..M3` memory & mirror sync (`0x480`) | Fore/Aft, Front Height, Rear Height, Recline (`4` axes) |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 2. HCS12 SPS Flash Memory Map & 2-Byte `$34` Size Quirk (`12802128 AA` / `12765984 CA`)

| SPS Package | Part Number | Bus & CAN IDs (`TX` / `RX`) | Diag Addr | Protocol | Chunk (B) | `$27` Algo ID | Segments (Order: Role @ Base, Size) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| `DSM_12802128AA_SPS` | **`12802128AA`** | `I-BUS` (`0x244` / `0x644`) | `0xB0` | `HCS12_GBF_STREAM` | `128` | **`0xFF00`** | `M0` utility (`558 B`); `M2` driver @ `0x000A00` (`889 B`); `M1` app @ `0x000E00` (`54670 B`); `M1` app @ `0x00E580` (`206 B`) |
| `DSM_12765984CA_SPS` | **`12765984CA`** | `I-BUS` (`0x244` / `0x644`) | `0xB0` | `HCS12_GBF_STREAM` | `248` | **`0x0374`** | `M0` utility (`558 B`); `M2` driver @ `0x002000` (`1444 B`); `M1` app @ `0x00C000` (`6505 B`); `M1` app @ `0x00DF00` (`192 B`); `M1` app @ `0x3C8000` (`16255 B`); `M1` app @ `0x3D8000` (`14139 B`); `M1` app @ `0x3E8000` (`16326 B`) |

### 2.1 `12802128 AA` Segment Map & `AC3 = 0x20` (`rd34_size_bytes = 2`) Protocol Quirk
- **Module 2 (`loader.bin`, `12798794`):** `889 B` (`0x0379`) HCS12 RAM flash driver at **`0x000A00`–`0x000D78`** (`20 B` GBF header `csum = 0xFA8F`).
- **Module 1 (`app`, 2 regions, `28 B` GBF header):**
  - Region 0: **`0x000E00`** (`54,670 B` = `0xD58E`) — main memory-seat & Hall-ripple positioning firmware.
  - Region 1: **`0x00E580`** (`206 B` = `0x00CE`) — upper configuration/vector table.
- **2-Byte Big-Endian `$34` Size Quirk (`AC3 = 0x20`):** Unlike 4-byte GMLAN HCS12 scripts (`34 00 <4B size>`), `00_MOD1183_12802129.bin` (`33` steps, `max_msg_bytes = 134` → **`128 B` chunks**, `$36 80` 4-byte address) sets `rd34_size_bytes = 2` (`AC3 = 0x20`), transmitting a **4-byte `$34` PDU** `[0x34, 0x00, sz_hi, sz_lo]`:
  - Loader `$34`: `04 34 00 03 79 00 00 00` (`0x0379 = 889 B`, `xfer_base = 0x000A00`).
  - App `$34`: `04 34 00 D6 36 00 00 00` (`0xD636 = 54,838 B` combined span, `xfer_base = 0x000E00`).
- **Security Algorithm Variants:** `12802128 AA` uses opaque algorithm ID **`0xFF00`** (`utility_sec_byte = 0x00`), whereas `12765984 CA` (`248 B` chunks) uses opaque algorithm ID **`0x0374`** (`utility_sec_byte = 0x74`).

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 3. I-Bus Coordination & Memory Seat Broadcast (`0x480`)

- **`0x480` (`DSM` → `DDM` / `PDM` / `MIU`):** Broadcasts active memory slot store/recall commands (`M1`, `M2`, `M3`) and remote-fob unlock driver profile selection (`0x320`) so `DDM` (`0x243`) and `PDM` (`0x248`) slew the exterior mirror X/Y potentiometers in lockstep with the seat Hall-sensor targets.
- **Safety Motion Interlocks:** Automatic memory recall (`M1..M3`) requires vehicle stationary (`0x108` speed `== 0`) or door open (`0x490`); moving any local seat switch immediately aborts active recall or `$AE` travel.

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 4. Driver Seat Module (`DSM` `0x244`) GMLAN Diagnostics

### 4.1 `DSM` Verified `$1A` Live-Data DIDs (`15` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 4.2 `DSM` Verified `$AE` (`DeviceControl`) Motor & Calibration CPIDs (`10` Entries)

> [!IMPORTANT]
> **`$27`-Gated Calibration CPID `0x1F`:** `CPID 0x1F` (soft-stop / Hall limit calibration reset) requires an unlocked GMLAN `$27` SecurityAccess session in addition to diagnostic session `0x10 0x02`. Standard directional motor slews (`CPIDs 0x02..0x17`) require session `0x10 0x02` and `< 2000 ms` `0x3E` keep-alive.

| CPID | Actuator / Control Function | `param_len` | Activate Bytes | Release Bytes | Session | `$27` Gate | `0x3E` Keep-Alive |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`0x1F`** | DSM Seat Fore/Aft Slide Forward | `2` | `0x4000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Fore/Aft Slide Rearward | `2` | `0x8000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Rear Height Raise | `2` | `0x1000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Rear Height Lower | `2` | `0x2000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Front Cushion Tilt Up | `2` | `0x0800` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Front Cushion Tilt Down | `2` | `0x0400` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Backrest Recline Forward | `2` | `0x0100` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Seat Backrest Recline Rearward | `2` | `0x0200` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Easy-Entry Slide Forward | `2` | `0x0040` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | DSM Easy-Entry Slide Rearward | `2` | `0x0080` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 5. Passenger Seat Module (`PSM` `0x25A`) GMLAN Diagnostics

### 5.1 `PSM` Verified `$1A` Live-Data DIDs (`15` Entries)

| Service | DID / PID | Parameter Name | Byte.Bit | Width (b) | Sign | Scaling / Decode | Unit |
| :---: | :---: | :--- | :---: | :---: | :---: | :--- | :---: |
| `0x1A` | **`0x90`** | Vehicle Identification Number (VIN) | `0.0` | `136` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x97`** | System Name / Engine Type | `0.0` | `128` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xC1`** | Hardware Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCB`** | End Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xC2`** | Software Module Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xCC`** | Base Model Part Number | `0.0` | `32` | `U` | `part_num` | — |
| `0x1A` | **`0xDB`** | Calibration Alpha Code | `0.0` | `16` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x99`** | Programming Date | `0.0` | `32` | `U` | `bcd_date` | — |
| `0x1A` | **`0x98`** | Repair Shop / Tester Serial | `0.0` | `80` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0x9A`** | Diagnostic Data / State | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xB0`** | ECU GMLAN Diagnostic Address | `0.0` | `8` | `U` | `hex` | — |
| `0x1A` | **`0x92`** | ECU Supplier Code ($92) | `0.0` | `72` | `U` | ASCII / Hex string | — |
| `0x1A` | **`0xB2`** | ECU Manufacturing Data ($B2) | `0.0` | `40` | `U` | `hex` | — |
| `0x1A` | **`0xD1`** | ECU Software Version ($D1) | `0.0` | `16` | `U` | `hex` | — |
| `0x1A` | **`0xDC`** | Base Calibration Alpha Code ($DC) | `0.0` | `16` | `U` | ASCII / Hex string | — |

### 5.2 `PSM` Verified `$AE` (`DeviceControl`) Motor & Calibration CPIDs (`10` Entries)

| CPID | Actuator / Control Function | `param_len` | Activate Bytes | Release Bytes | Session | `$27` Gate | `0x3E` Keep-Alive |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`0x1F`** | PSM Seat Fore/Aft Slide Forward | `2` | `0x4000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Fore/Aft Slide Rearward | `2` | `0x8000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Rear Height Raise | `2` | `0x1000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Rear Height Lower | `2` | `0x2000` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Front Cushion Tilt Up | `2` | `0x0800` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Front Cushion Tilt Down | `2` | `0x0400` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Backrest Recline Forward | `2` | `0x0100` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Seat Backrest Recline Rearward | `2` | `0x0200` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Easy-Entry Slide Forward | `2` | `0x0040` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |
| **`0x1F`** | PSM Easy-Entry Slide Rearward | `2` | `0x0080` | `0x0000` | `0x10:0x02` | **Yes** | `2000 ms` |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 6. Platform-Agnostic C99 Reference Implementation

See [`include/open_dsm.h`](include/open_dsm.h) for the standalone C99 header.

```c
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define DSM_DIAG_RX_ID        0x244u
#define DSM_DIAG_TX_ID        0x644u
#define PSM_DIAG_RX_ID        0x25Au
#define PSM_DIAG_TX_ID        0x65Au
#define DSM_IBUS_MEMORY_ID    0x480u

static inline void dsm_build_rd34_be16(uint8_t can_sf[8], uint16_t size_bytes) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x04u; /* ISO-TP SF length = 4 bytes (AC3=0x20 2-byte BE size quirk) */
    can_sf[1] = 0x34u;
    can_sf[2] = 0x00u;
    can_sf[3] = (uint8_t)(size_bytes >> 8);
    can_sf[4] = (uint8_t)(size_bytes & 0xFFu);
}

static inline void seat_build_ae_cmd(uint8_t can_sf[8], uint8_t cpid, uint8_t ctrl_byte) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x03u;
    can_sf[1] = 0xAEu;
    can_sf[2] = cpid;
    can_sf[3] = ctrl_byte;
}
```

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 7. Saab 9-3 (9440) Open-Source Ecosystem

This specification is part of the **openLAN93ng** clean-room vehicle network documentation suite (27 public repositories):

| Repository | Target Module / Specification | Bus(es) | Focus |
| :--- | :--- | :---: | :--- |
| **[`openLAN93ng`](https://github.com/jbsanderson92/openLAN93ng)** | Master Vehicle Network & Diagnostic Guide | P + I + O + HPD | Topology, Tech 2 / CANdi architecture, GMLAN timing, `$27` flow & full CAN signal matrix |
| **[`openICM2`](https://github.com/jbsanderson92/openICM2)** | Infotainment Control Module 2 (`12782531 AA`) | P + I + O + HPD | Dual-bus gateway, `0x310` customization, `0x535` fuel & Virtual O-Bus coexistence |
| **[`openSID`](https://github.com/jbsanderson92/openSID)** | Saab Information Display (`SID` / `SID-HPD`) | I-Bus + HPD | Pre-MOST `0x241` I-Bus SID & `115.2 kbps` differential UART `SID-HPD` display protocol |
| **[`openCIM`](https://github.com/jbsanderson92/openCIM)** | Column Integration Module (`12842079 AA`) | P + I | P/I gateway, `M16C` 3-bank CRC, `93LC66A` NVM architecture, SAS `0x130` & stalks |
| **[`openECU`](https://github.com/jbsanderson92/openECU)** | Trionic 8 Engine Control Module (`55569581`) | P-Bus | Dual-`MC68332` T8 telemetry, `0x301` boost, `$23` SRAM / Mode `$01` polling & `$AE` CPIDs |
| **[`openTCM`](https://github.com/jbsanderson92/openTCM)** | Aisin `AW55-50SN` / `AF40` TCM (`55560822 AA`) | P-Bus | `SH7055` 512 KB map, `0x070000` shift/TCC calibration spec, `0x020B60` checksum & Module-03 flash |
| **[`openTCS`](https://github.com/jbsanderson92/openTCS)** | ABS / TCS / ESP Stability Module (`0x243`) | P-Bus | `0x280` wheel speeds, `0x380`/`0x091` brake/ESP telemetry & `0x210`/`0x310` ESP-OFF handshake |
| **[`openEHPS`](https://github.com/jbsanderson92/openEHPS)** | Electro-Hydraulic Power Steering (`0x244`) | P-Bus | Vehicle-speed & steering-angle pump current/RPM regulation & 15 `$1A` DIDs |
| **[`openAHL`](https://github.com/jbsanderson92/openAHL)** | Automatic Headlamp Leveling / AFL (`0x249`) | P-Bus | Bi-Xenon axle height & steering swivel telemetry, `CPID 0x01` (`0x0102` release) & `$3B` coding |
| **[`openRDCM`](https://github.com/jbsanderson92/openRDCM)** | Haldex XWD Rear Diff & `SCM` (`0x24F` / `0x7E3`) | P-Bus | XWD clutch / eLSD hydraulic pressure telemetry, 17+17 `$1A` DIDs & `$3B` coding |
| **[`openBCM`](https://github.com/jbsanderson92/openBCM)** | Body Control Module (`12779988 AA`) | I + P | Exterior lamps `0x300`, blink master `0x211`, RTC `0x520`, active-low `0xFF` `$AE` release & 20 `$3B` |
| **[`openMIU`](https://github.com/jbsanderson92/openMIU)** | Main Instrument Unit (`12763132 AA`) | I-Bus | Cluster gauges, odometer `0x450`, `0x535` `2.6 mL/tick` fuel integration, 8 `$AE` & 67 `$3B` |
| **[`openUEC`](https://github.com/jbsanderson92/openEUC)** | Underhood Electrical Center (`12783250 BE`) | I-Bus | Front lamps `0x370`, 4-stage `78K0` output pipeline, 20 `$AE` (`$AE F0` reset) & 13 `$3B` |
| **[`openREC`](https://github.com/jbsanderson92/openREC)** | Rear Electrical Center (`12772126 AE`) | I-Bus | Rear lamps/brake `0x380`, `PROFET` PWM banks, 22 `$AE` (`$AE F0` reset) & 4 `$3B` |
| **[`openACC`](https://github.com/jbsanderson92/openACC)** | Automatic Climate Control (`12758248 CA`) | I-Bus | `0x310` `DLC=7` getters, auto heated-seat engine (`0x070` SRS), `0x400`/`0x545` & 63-entry `$AE` table |
| **[`openDDM`](https://github.com/jbsanderson92/openDDM)** | Driver Door Module (`12772005 BA`) | I-Bus | Master window/mirror/lock arbitration `0x320`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openPDM`](https://github.com/jbsanderson92/openPDM)** | Passenger Door Module (`12772004 BA`) | I-Bus | Passenger window/curb-mirror/lock status `0x330`, 30 `$1A` DIDs, 15 `$AE` CPIDs & SPS map |
| **[`openRDM`](https://github.com/jbsanderson92/openRDM)** | Rear Left & Right Door Modules (`0x24A` / `0x24B`) | I-Bus | `RLDM` (`0x340`) & `RRDM` (`0x350`) anti-pinch window/lock nodes, 31/30 DIDs & 6 `$AE` CPIDs |
| **[`openDSM`](https://github.com/jbsanderson92/openDSM)** | Driver & Passenger Seat Modules (`0x244` / `0x25A`) | I-Bus | *(This repository)* Memory/power seat hall positioning, `AC3=0x20` 2-byte `$34` SPS quirk & 10 `$AE` motor CPIDs |
| **[`openSPA`](https://github.com/jbsanderson92/openSPA)** | Saab Parking Assistance (`12782474 AA`) | I-Bus | HCS12 `rd34_size=0`/`td36_sub=0x00` GBF stream, `0x500`/`0x183` distance/chime & `$AE` actuators |
| **[`openACM`](https://github.com/jbsanderson92/openACM)** | Airbag / Sensing & Diagnostic Module (`0x257`) | I-Bus | `0x070` SRS telltale & `b0[5]` passenger occupancy, 36 squib/sensor DIDs & 52 `$3B` `THALIS` configs |
| **[`openSRM`](https://github.com/jbsanderson92/openSRM)** | Sunroof Module (`12755983 EA`, `0x24D`) | I-Bus | `0x470` roof position/comfort-close broadcast, 28 `$1A` DIDs, 5 `$AE` CPIDs & HCS12 SPS map |
| **[`openSTC`](https://github.com/jbsanderson92/openSTC)** | Convertible Soft-Top Controller (`0x24E`) | I-Bus | Hydraulic pump/tonneau/bow latch state machine, 20 `$1A` DIDs, 2 `$AE` CPIDs & 7 `$3B` configs |
| **[`openTPMM`](https://github.com/jbsanderson92/openTPMM)** | Tire Pressure Monitoring Module (`0x25F`) | I-Bus | `0x530` 4-corner RF sensor ID/pressure/temp/battery telemetry, 24 `$1A` DIDs & 9 `$3B` placard configs |
| **[`openSLM`](https://github.com/jbsanderson92/openSLM)** | Shift Lock / Selector Lever Module (`0x25C`) | I-Bus | `0x230` PRNDM & Sentronic `M`/`+`/`-` gate broadcast, key/shift-lock solenoids & 2 `$AE` CPIDs |
| **[`openEHU`](https://github.com/jbsanderson92/openEHU)** | Entertainment Head Unit & Telematics (`0x258`+) | I-Bus + O-Bus | MY07+ `EHU` (`0x258`), `UHP` (`0x259`), `SDAR` (`0x253`), `OnStar` (`0x24D`/`0x25D`) & MOST coexistence |
| **[`openAHM`](https://github.com/jbsanderson92/openAHM)** | Additional / Parking Heater Module (`0x25E`) | I-Bus | Fuel-fired combustion fan/glow-pin/metering-pump/coolant-pump telemetry, ACC wake & 15 `$1A` DIDs |

<p align="right"><sub><a href="#table-of-contents">↑ Back to Table of Contents</a></sub></p>

---

## 8. Support, Legal Notice & Disclaimer

If you find this specification useful and want to fuel more 3AM clean-room builds, consider donating via PayPal:

[![Donate via PayPal](https://img.shields.io/badge/Donate-PayPal-00457C?style=for-the-badge&logo=paypal&logoColor=white)](https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD)

### Legal Notice & Trademark Disclaimer
- **License:** Released under the **[MIT License](LICENSE)** — free to use, study, modify, and redistribute with attribution.
- **Independent Clean-Room Interoperability Specification:** Created solely for vehicle diagnostics, repair, education, bench testing, and aftermarket hardware interoperability (consistent with lawful interoperability analysis principles such as 17 U.S.C. § 1201(f) and right-to-repair).
- **No OEM Assets Distributed:** No OEM firmware images, calibration archives, copyrighted code, or proprietary diagnostic software tools are hosted, distributed, or linked in this repository.
- **Security Exclusion:** Anti-theft, vehicle security, key-authentication, seed-to-key algorithms, and immobilizer access-control secrets are intentionally excluded from this documentation.
- **Trademarks:** `Saab`, `General Motors`, `GMLAN`, `Tech 2`, `TIS2000`, `GlobalTIS`, `Trionic`, `Aisin`, `Haldex`, `Valeo`, `Delphi`, `Bosch`, `Lear`, `Continental`, `Hella`, `Webasto`, `Eberspächer`, `Freescale`/`NXP`, `Renesas`, `NEC`, `Motorola`, and all referenced part numbers are trademarks or property of their respective owners and are used nominatively solely for compatibility identification. This project is independent and not affiliated with or endorsed by any manufacturer.
- **Warranty & Safety Disclaimer:** Provided strictly **"AS IS"** without warranty of any kind, express or implied. Users are solely responsible for verifying vehicle wiring, bus termination, fusing, safety interlocks, emissions compliance, lighting/restraint/brake regulations, and off-road or bench validation before operation. Keep hands and objects clear of seat tracks during actuation.
