No Reward Timer - Take Your Time (v1.1.0)
=========================================
Standalone Forge plugin for MHGU (v1.4.0, Title ID 0100770008DD8000)

What it does:
- Freezes the post-quest reward & talisman appraisal countdown timer (180s) so you
  can inspect items, send rewards to the Item Box, or sell them without a time limit.
- Optionally freezes the 120s post-quest summary screens (Zenny, HR points, etc.).
- Does NOT affect the 50-minute quest timer or the 60s/20s end-of-hunt carving timer.
- Live toggles in Forge's menu (Insert -> Plugin UI -> "No Reward Timer - Take Your Time"):
  * Freeze reward & appraisal timer (180s)
  * Also freeze post-quest summaries (120s)
  * Live status line: Hook active (idle / holding timer) or Hook failed
  Disabling either toggle resumes the countdown cleanly from the current second.
- Saves both preferences automatically to savedata:/no_reward_timer.ini
  (on PC: save_0/no_reward_timer.ini).

Installation on MHGU Recomp (PC / Android):
1. Copy the "No Reward Timer" folder into your "mods\" directory
   (or import the .zip directly with DreamSort Mod Manager).
2. If you use mods\load_order.txt, open the game -> F1 -> Mods tab ->
   enable "No Reward Timer", save, and restart.
3. MHGU Recomp already includes Forge 2.0.0 built-in; no extra subsdk or
   external libraries (KatLib / Purple-lib) are required.

Installation on Emulators (Ryujinx / Eden) with Forge:
1. Requires MHGU Forge (v1.0.0 or newer).
2. Copy "No Reward Timer\romfs\nativeNX\plugins\no_reward_timer.nro" into your
   emulator's mod folder under romfs\nativeNX\plugins\.

Links:
- GitHub: https://github.com/alangonzalez-2003/mhgu-no-reward-timer
- GameBanana: https://gamebanana.com/mods/766437
