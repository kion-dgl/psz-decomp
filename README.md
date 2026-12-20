# Phantasy Star Zero Recompiled

<p align="left">
  <a href="https://recomplauncher.com/game/psz-decomp"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>
</p>

<p align="left">
  <a href="https://github.com/kion-dgl/psz-decomp/releases/latest"><img alt="Latest Release" src="https://img.shields.io/github/v/release/kion-dgl/psz-decomp?style=for-the-badge&color=2b7de9"></a>
  <a href="https://kion-dgl.github.io/psz-decomp/"><img alt="Play in Browser" src="https://img.shields.io/badge/Play%20in%20Browser-WebAssembly-16a34a?style=for-the-badge"></a>
  <a href="LICENSE"><img alt="License: MIT" src="https://img.shields.io/badge/License-MIT-64748b?style=for-the-badge"></a>
</p>

A native, cross-platform recompiled port of SEGA's 2009 Nintendo DS action-RPG **Phantasy Star Zero** (`NTR-C24E-USA`), built directly from a **99.88% byte-matching clean-room C/C++ decompilation**.

Play natively on **Windows**, **macOS**, **Linux**, **Android**, **PlayStation Vita**, and **Web browsers** with HD widescreen rendering, smooth 60 FPS interpolation, modern twin-stick controls, redesigned Single-Screen UI, and cross-platform online co-op — **no emulator and no DS BIOS required**.

> **Bring Your Own Legal ROM:** This repository contains **zero** copyrighted ROMs, extracted game assets, DS BIOS dumps, or proprietary compiler binaries. Supply your own legally obtained *Phantasy Star 0 (USA)* ROM (`C24E`, `134,217,728` bytes, CRC32 `affb07cf`, MD5 `0ef2ab31b0068c0832bd6a5ef901dd0c`) on first launch.

![Dairon City Hub — 2× HD Widescreen Single-Screen](docs/screenshots/city_hd.png)

---

## Features & Enhancements

- **Single-Screen HD Widescreen & 60 FPS**
  - Redesigned single-screen action-RPG presentation with adaptive aspect ratio (**Fit to Device**, **4:3**, **16:10**, **16:9**, and **21:9 Ultrawide**).
  - Internal 3D rendering up to **4× resolution** (`1024×768`) with crisp UI compositing.
  - **60 FPS frame interpolation** for camera, character models, and animations at authentic `1.0×` game speed (toggleable back to classic 30 FPS at any time).
  - Instant live toggle (`F2` / `Tab`) back to classic **Vertical** or **Side-by-Side Dual-Screen** layouts.
- **3D story scenes on Mac**
  - Choose your US ROM once. The app builds [in-world dialogue, Dairon’s office and animated encounters](port/office/README.md) locally and reuses about 170 MiB of cached data. Play in single-screen mode. No account, separate asset pack or development tools are required.
- **Modern Controls & Quality of Life**
  - True **360° analog movement** and smooth **right-stick camera rotation**.
  - Dynamic controller button prompts that automatically adapt to **Xbox**, **PlayStation**, **Nintendo Switch**, and **Keyboard** inputs.
  - **Live Field Map Overlay (`SELECT`)**: Toggle the area grid map directly over gameplay without pausing, making field exploration and backtracking effortless.
  - **Redesigned Single-Screen Menus & HUD**: Clean two-column menus for Character Creation, Quest Counter, Shop, Storage, and Equipment, plus a dynamic bottom-left **Enemy Target Info HUD** that appears automatically when locking onto enemies or interactive objects.
- **Cross-Platform Online Co-op & Visual Chat**
  - Host and join 4-player online multiplayer rooms across **Windows, macOS, Linux, Android, PS Vita, and Web**.
  - Includes *Phantasy Star Zero*'s signature **Visual Chat** drawing pad, party emotes, and co-op quests.
- **RetroAchievements & Portable Saves**
  - Built-in **RetroAchievements** integration.
  - Standard **64 KiB raw `.sav` files** portable across Desktop, Web, Android, PlayStation Vita, and original Nintendo DS hardware.
- **Authentic Audio**
  - Full 48 kHz stereo SDAT music (`SSEQ`), sound effects (`SSAR`), and streaming audio (`STRM`) playback.

---

## Screenshots

| Title Screen | Character Creation |
| :---: | :---: |
| ![Title Screen](docs/screenshots/title.png) | ![Character Creation — Race Select](docs/screenshots/char_create.png) |
| **Quest Counter & Area Select** | **Field Combat & Enemy Target HUD** |
| ![Quest Counter — Gurhacia Valley](docs/screenshots/quest_counter.png) | ![Field Gameplay — Bottom-Left Target HUD](docs/screenshots/field_hud.png) |
| **Live Field Map Overlay (`SELECT`)** | **Dairon City (2× HD Widescreen)** |
| ![Live Field Area Map Overlay](docs/screenshots/area_map.png) | ![Dairon City Widescreen](docs/screenshots/city_hd.png) |

---

## Downloads & Quick Start

### Recommended: RecompLauncher (Windows / macOS / Linux)

Install via **[RecompLauncher](https://recomplauncher.com/game/psz-decomp)** for automatic updates, Easy Setup ROM verification, cloud saves, in-launcher graphics settings, and controller-friendly Big Picture mode:

1. Open **RecompLauncher** and install **Phantasy Star Zero**.
2. Select your legally obtained *Phantasy Star 0 (USA)* `.nds` ROM during Easy Setup.
3. Press **Play**.

### Play Instantly in Your Browser (WebAssembly)

Launch **[kion-dgl.github.io/psz-decomp](https://kion-dgl.github.io/psz-decomp/)** in Chrome, Safari, or Firefox and drag-and-drop your legal *Phantasy Star 0 (USA)* `.nds` ROM onto the page. Everything executes 100% locally in WebAssembly with optional IndexedDB ROM caching, persistent saves, `.sav` export/import, Gamepad API support, and touch controls.

### Standalone Downloads ([GitHub Releases](https://github.com/kion-dgl/psz-decomp/releases/latest))

| Platform | Package | Setup & Save Location |
|---|---|---|
| **Windows (x64)** | `psz-decomp-v*-windows-x64.zip` | Unzip and run `psz-win.exe`; pick your `.nds` ROM on first launch. |
| **macOS (Apple Silicon)** | `psz-decomp-v*-macos-arm64.zip` | Unzip and open `Phantasy Star Zero.app`; picks and caches your ROM under `~/Library/Application Support/DashGL/PhantasyStarZero/`. |
| **Linux (x64)** | `psz-decomp-v*-linux-x64.tar.gz` | Extract and run `./psz-linux` (or pass `--rom /path/to/rom.nds`). |
| **Android** | `psz-decomp-v*-android.apk` | Install the APK and choose your legal `.nds` ROM via the system file picker; supports both touch controls and Bluetooth/USB controllers. |
| **PlayStation Vita** | `psz-decomp-v*-vita.vpk` | Install via **VitaShell** (`PSZD00001`), copy your `C24E` `.nds` ROM to `ux0:data/psz/psz-us.nds` (saves stored at `ux0:data/psz/psz_save.sav`). Hardware `SceGxm` 960×544 rendering; zero `libshacccg.suprx` needed. |

---

## Controls & Hotkeys

| Action | Gamepad | Keyboard |
|---|---|---|
| **Move (360° Analog)** | Left Stick / D-Pad | `W` `A` `S` `D` / Arrow Keys |
| **Rotate Camera** | Right Stick / `L1` (Recenter) | `Q` / `E` (`L` to recenter) |
| **Normal / Heavy / Dodge (Action Palette)** | Face Buttons (`A` / `B` / `X` / `Y`) | `Z` / `X` / `C` / `V` |
| **Palette Page Swap (Back Palette)** | `R1` / `R2` | `Shift` |
| **Toggle Live Field Map** | `Select` / `Back` / `View` | `BackSpace` / `M` (in field) |
| **Menu / Pause** | `Start` / `Menu` | `Enter` |
| **Settings Overlay** | — | `F1` |
| **Cycle Screen Layout** (`Single` / `Vertical` / `Side-by-Side`) | — | `F2` (`Tab` swaps screens) |
| **Cycle 3D Resolution** (`1×` / `2×` / `3×` / `4×`) | — | `F6` (or `F3`) |
| **Toggle 60 FPS / 30 FPS** | — | `F7` |
| **Cycle Aspect Ratio** (`Fit` / `4:3` / `16:10` / `16:9` / `21:9`) | — | `F8` |
| **Toggle Fullscreen** | — | `F11` / `Cmd+F` |

---

## Building from Source (Zero ROM Required at Build Time)

All native ports compile directly from the clean-room C/C++ sources in `src/` and `port/` with **zero ROM bytes needed to build**.

### Desktop & Web

```sh
# macOS (requires Homebrew: brew install llvm lld wabt sdl2)
python3 tools/port/build_mac.py
./port/build/psz-mac --rom "/path/to/Phantasy Star 0 (USA).nds"

# Linux (x64)
python3 tools/port/build_linux.py

# Windows (x64)
python3 tools/port/build_win.py

# WebAssembly (serve locally on http://localhost:8420)
python3 tools/port/build_web.py
python3 tools/port/serve_web.py --port 8420
```

### Android & PlayStation Vita

```sh
# Android APK (requires Android SDK / NDK)
python3 tools/port/build_android.py

# PlayStation Vita VPK (requires VitaSDK)
python3 tools/port/build_mac.py --w2c-only
python3 tools/port/build_vita.py
```

---

## Decompilation Status & Matching Verification

This port is powered by a clean-room, byte-matching decompilation of *Phantasy Star Zero (USA)* (`NTR-C24E-USA`) compiled against pinned CodeWarrior ARM `2.0/sp2p3` (NitroSDK 4.2 `0x04027531`). Progress is computed directly from `src/` via [`tools/status.py`](tools/status.py) and [`tools/progress_map.py`](tools/progress_map.py):

| Scope | Functions Matched | Byte Coverage |
|---|---:|---:|
| **C-Origin Functions (Pure C/C++)** | **13,600 / 13,616 (99.88%)** | **1,310,899 / 1,327,753 B (98.73%)** |
| **Total Live Functions** | **13,600 / 13,750 (98.91%)** | **1,310,899 / 1,348,953 B (97.18%)** |
| **ARM9 Main** | 7,916 / 8,057 (98.25%) | 827,284 / 862,150 B (95.96%) |
| **Overlays (`ov000`–`ov031`)** | 5,684 / 5,693 (99.84%) | 483,615 / 486,803 B (99.35%) |
| **Game Logic (Census)** | 5,144 / 5,197 (98.98%) | 682,948 / 705,864 B (96.75%) |

- **0 inline assembly** across `src/`, `drafts/near/`, and `port/` (`tools/probes/audit_asm_policy.py`)
- **0 disassembled `.s` / `.S` files** in git (`config/orig_asm.txt` holds metadata only for 134 hand-written NitroSDK/CRT/codec/DS-Protect assembly routines)
- **Whole-ROM byte-identical rebuild** (`PSZ_BUILD_ROM=1 python tools/build_all.py`) verified across all 35 modules (`arm9`, `itcm`, `dtcm`, `ov000`–`ov031`)

<details>
<summary><strong>Matching Toolchain Setup & Verification Gates (for Decomp Contributors)</strong></summary>

1. Install Python dependencies (`pyelftools`, `capstone`, `pyyaml`), [`dsd`](https://github.com/AetiasHax/ds-decomp) v0.12.0+, and your CodeWarrior ARM toolchain (`2.0/sp2p3` `mwccarm` + `dsi/1.1` `mwldarm`, via [wibo](https://github.com/decompals/wibo) or 32-bit Wine on macOS/Linux). See [`notes/project-setup.md`](notes/project-setup.md) and [`notes/matching-style.md`](notes/matching-style.md).
2. Place your legally obtained ROM at `assets/psz-us.nds` and DS ARM7 BIOS at `assets/bios7.bin`, then extract with `dsd rom extract`.
3. Run the verification gates:

| Command | Proves |
|---|---|
| `python tools/probes/audit_all_src.py` | Every banked file in `src/` recompiles and byte-matches with verified relocations |
| `python tools/linkcheck.py` | Every relocation slot resolves to the exact ROM target (`0 WRONG`) |
| `PSZ_BUILD_ROM=1 python tools/build_all.py` | All 35 modules delink + relink identically and reproduce the retail ROM (`0` differing bytes) |
| `python tools/probes/verify_c_link.py --all` | Every compiled ARM9 C/C++ object swapped into the delinked link reproduces `arm9.bin` byte-identically |
| `python tools/probes/audit_asm_policy.py` | Zero inline assembly in `src/` |
| `python tools/status.py` | Live banked-vs-inventory coverage summary |

</details>

### Repository Layout

```text
src/arm9/          Matched C/C++ for ARM9 (`FUN_<addr8>.c`)
src/ov000..ov031/  Matched C/C++ for overlays (`FUN_overlay_<N>__<addr8>.c`)
port/              Native hosts (host_mac, host_win, host_linux, host_android, host_vita, host_web),
                   pure-C NitroSDK/gameplay shims (shim/), and RecompLauncher manifest (port/recomplauncher.json)
tools/             Matching, verification, whole-ROM build, and cross-platform port build scripts (tools/port/)
docs/screenshots/  README showcase screenshots
config/            Ghidra function inventories (`config/arm9/`) and reachability sets (`config/reachability/`)
notes/             Matching conventions, compiler pin evidence, codegen levers, and port docs
```

---

## Credits & Legal

- **Special thanks to rozaline** for the `pszm-decomp` repository structure, tooling foundation, and matching work that this project was built upon.
- **MIT License** ([`LICENSE`](LICENSE)) for all original decompilation code in `src/`, port code in `port/`, documentation in `notes/`, and tooling in `tools/`.
- Framework and verification architecture adapted from [tangOS-decomps/pictochat-decomp](https://github.com/tangOS-decomps/pictochat-decomp) (MIT, `sm64ds-decomp` lineage); ROM extraction/delinking/rebuilding uses [AetiasHax/ds-decomp (`dsd`)](https://github.com/AetiasHax/ds-decomp) (MIT).
- *Phantasy Star Zero* is copyright SEGA. No retail assets, binaries, or proprietary SDK/compiler files are included in this repository.
