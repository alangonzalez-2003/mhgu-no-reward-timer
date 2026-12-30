# No Reward Timer - Take Your Time

![No Reward Timer Preview](assets/preview.jpg)

**Download:** [GitHub Releases](https://github.com/alangonzalez-2003/mhgu-no-reward-timer/releases) · [GameBanana](https://gamebanana.com/mods/766437)

A standalone **Forge** plugin (`no_reward_timer.nro`, **v1.1.0**) for **Monster Hunter Generations Ultimate** (v1.4.0, Title ID `0100770008DD8000`) that freezes the post-quest reward & talisman appraisal countdown timer (**180s**) and optionally the post-quest summary screens (**120s**), giving you unlimited time to inspect, send to the Item Box, or sell rewards.

Compatible with **MHGU Recomp** (PC/Android, Forge 2.0.0 built-in) and **Switch / Emulators** (Ryujinx / Eden with MHGU Forge).

---

## Features

- **Freeze Reward & Appraisal Timer (180s)**: Holds `uUIResult` countdown (`+0x154`) during quest/subquest reward lists and talisman appraisal (`states 2..6`).
- **Optional Post-Quest Summary Freeze (120s)**: Independently toggle freezing for the subsequent summary pages (`states 8..15, 17`).
- **Isolated**: Does **not** affect the 50-minute quest timer or the 60s/20s end-of-hunt carving countdown.
- **Live Forge Menu & Status Diagnostic**: Press **`Insert`** (or open Forge from `F1 -> Mods`), expand **Plugin UI -> No Reward Timer - Take Your Time**, and toggle either checkbox at any time—plus a live status line (`Hook active (idle)` / `Hook active (holding timer)` / `Hook failed (check log.txt)`). Disabling resumes the countdown from the current second.
- **Persistent Dual-Key Settings**: Saves `enabled` and `freeze_summaries` to `savedata:/no_reward_timer.ini` (`save_0/no_reward_timer.ini` on PC; backward-compatible with older single-key `.ini` files).
- **100% Standalone**: No external library dependencies (`KatLib` or `Purple-lib` are not required).

---

## Installation

### MHGU Recomp (PC / Android)
1. Download `No_Reward_Timer_v1.1.0.zip` from **Releases**.
2. Extract the **`No Reward Timer`** folder into your `mods\` directory (or import the `.zip` directly in **DreamSort Mod Manager**).
3. If you use `mods\load_order.txt`, open the game -> `F1` -> **Mods** tab -> enable **No Reward Timer** -> Save & restart.
4. *(MHGU Recomp already includes Forge 2.0.0; no extra `subsdk` is needed.)*

### Emulators (Ryujinx / Eden)
1. Install [MHGU Forge](https://github.com/Fexty12573/forge) (`>= 1.0.0`).
2. Copy `No Reward Timer\romfs\nativeNX\plugins\no_reward_timer.nro` into your emulator's mod directory under `romfs\nativeNX\plugins\`.

---

## Online Etiquette

This plugin only affects your local post-quest results screen (`uUIResult`). However, when playing in multiplayer hubs with others, be considerate and avoid keeping the party waiting unnecessarily if everyone is ready for the next hunt.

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

- **[khorne-hub/gu-native](https://github.com/khorne-hub/gu-native)** (`runtime/hle/rewards.c`) — Reference for `uUIResult::update` (`0x00584848`) and timed state layout.
- **[Fexty12573/forge](https://github.com/Fexty12573/forge)** — MHGU Forge plugin framework & AArch32 ABI.
- **[morerokk/MHGURecomp](https://github.com/morerokk/MHGURecomp)** — Native PC/Android port with built-in Forge 2.0.0 and `modmaker-guidance`.
