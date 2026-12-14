# Warriors Orochi, native recomp: what changed

Each section is one release; the newest is at the top. A release's text on GitHub is its section here.

## 0.2.1

- The download with Recomp Cook now includes Recomp Cook 0.11.1, which has its new icon. The recipe itself is unchanged.

## 0.2.0

- **Settings window.** `Warriors Orochi Settings.exe` next to the game sets the resolution (1× to 4×), how sharp text and menus are, window or full screen at the start, the graphics API (automatic, DirectX 12 or Vulkan) and a speed-up for scenes that slow down. **Save and play** starts the game. Recomp Cook offers to open it after a build.
- The settings are kept in `settings.ini`, which a rebuild leaves as it is.

## 0.1.0

- First version: Warriors Orochi (USA) built with ps2-native-recomp (commit 595ba32) on your PC, instead of the PC port. No code written for this game, apart from five startup routines named in `game.sh`.
- Battles at 60 fps; widescreen from PCSX2's patch by ElHecht (menus and HUD stretched).
- The game folder has `Warriors Orochi.exe` to start it, `settings.ini` for the resolution (1× to 4×), its own copy of the compiler for code translated while playing, and its memory card.
- Needs Recomp Cook 0.11.0 or newer. The release has the recipe on its own and a zip with Recomp Cook.
