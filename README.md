# No Reward Timer - Take Your Time Mod

![No Reward Timer Preview](assets/preview.jpg)

A standalone **Forge** plugin (`no_reward_timer.nro`) for **Monster Hunter Generations Ultimate** (v1.4.0, Title ID `0100770008DD8000`) that freezes the post-quest reward & talisman appraisal countdown timer (**180s / 120s**), giving you unlimited time to inspect, send to the Item Box, or sell rewards.

Compatible with **MHGU Recomp** (PC/Android, Forge 2.0.0 built-in) and **Switch / Emulators** (Ryujinx / Eden with MHGU Forge).

---

## Features

- **No Time Limit on Rewards & Appraisal**: Holds `uUIResult` countdown (`+0x154`) across timed post-quest states (`2..6` rewards & talisman appraisal, and `8..15, 17` post-reward summary screens).
- **Isolated**: Does **not** affect the 50-minute quest timer or the 60s/20s end-of-hunt carving countdown.
- **Live Toggle in Forge Menu**: Press **`Insert`** (or open Forge menu from `F1 -> Mods`), go to **Plugin UI -> Sin tiempo limite en recompensas**, and toggle the checkbox at any time—even mid-rewards screen (disabling resumes the countdown from the current second).
- **Persistent Settings**: Saves your preference in `savedata:/no_reward_timer.ini` (`save_0/no_reward_timer.ini` on PC).
- **100% Standalone**: No external library dependencies (`KatLib` or `Purple-lib` are not required).

---

## Installation

### MHGU Recomp (PC / Android)
1. Download the latest `.zip` from **Releases**.
2. Extract the **`No Reward Timer`** folder into your `mods/` directory (or import the `.zip` directly in **DreamSort Mod Manager**).
3. If you use `mods/load_order.txt`, open the game -> `F1` -> **Mods** tab -> enable **No Reward Timer** -> Save & restart.
4. *(MHGU Recomp already includes Forge 2.0.0; no extra `subsdk` is needed.)*

### Emulators (Ryujinx / Eden)
1. Install [MHGU Forge](https://github.com/Fexty12573/forge) (`>= 1.0.0`).
2. Copy `No Reward Timer/romfs/nativeNX/plugins/no_reward_timer.nro` into your emulator's mod directory under `romfs/nativeNX/plugins/`.

---

## Building from Source

Requires **Clang + LLD** (with `armv7a-none-eabihf` target, e.g. MSYS2 UCRT64 `mingw-w64-ucrt-x86_64-clang` & `mingw-w64-ucrt-x86_64-lld`), **CMake >= 3.20**, **Ninja**, and **Python 3**.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm32-nro-toolchain.cmake
cmake --build build
```

Output: `dist/No Reward Timer/romfs/nativeNX/plugins/no_reward_timer.nro` (`12,288` bytes).

---

## Credits

- **`khorne-hub/gu-native`** (`runtime/hle/rewards.c`) — Reference for `uUIResult::update` (`0x00584848`) and timed state layout.
- **`Fexty12573/forge`** — MHGU Forge plugin architecture & ABI.
- **`morerokk/MHGURecomp`** — Native PC/Android port with built-in Forge 2.0.0.
