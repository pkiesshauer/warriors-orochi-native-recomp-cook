# Warriors Orochi, native recomp (experimental)

A [Recomp Cook](https://github.com/pkiesshauer/recomp-cook) recipe that turns your own copy of **Warriors Orochi** (PlayStation 2, USA, SLUS-21662) into a Windows program with exoteric33's [ps2-native-recomp](https://github.com/exoteric33/ps2-native-recomp) (MIT), a recompiler for any PS2 game. It's a different route from the main [Warriors Orochi recipe](https://github.com/pkiesshauer/warriors-orochi-recomp-cook), which builds the Brazilian PC port; the two don't share anything and can be installed side by side.

- Battles run at 60 frames per second (tested up to the first battle, Ueda Castle).
- Widescreen comes from PCSX2's community patch for this game (by ElHecht), downloaded during the build. The 3D is right in 16:9; menus and the HUD are stretched.
- Experimental: tested from power-on to the first battle, not played through.

**No game files are included or downloaded.** You need your own disc as an `.iso`. The game's code is translated on your PC, and the result stays there. Don't share the finished game folder: it contains a translation of the game's program code.

## What you need

- Windows 10 or 11, 64-bit, a graphics card with DirectX 12 or Vulkan
- Your Warriors Orochi disc (USA) as an `.iso`, about 2.5 GB
- About 6 GB of free space on drive C: while building, and an internet connection. Recomp Cook downloads its portable build tools (about 330 MB) and shows you the list first. The build also downloads wgpu-native, SDL2 and DXC from their own release pages.
- About 500 MB for the finished game folder.

## How to use it

1. From [Releases](../../releases), download either
   - `warriors-orochi-native-<version>-windows-x64.zip`: the recipe with Recomp Cook. Unzip it into a folder of its own (not in Program Files) and open `RecompCook.exe`; the recipe next to it is added on its own. Windows SmartScreen may warn about an unknown app: click **More info**, then **Run anyway**.
   - or only `warriors-orochi-native-<version>.recipe`, if you have Recomp Cook 0.11.0 or newer: drag it onto Recomp Cook's window.
2. Choose your `.iso` and an output folder, and click **Run**. The first build takes 5 to 20 minutes.
3. Start **Warriors Orochi.exe** in the `Warriors Orochi (native)` folder. Keep the `.iso` where it is: the game reads it while you play.

In the game: **F1** shows the keys and the quick menu (keys can be changed there), **F5**/**F8** quick save and load, **F11** full screen. **Triangle** is Back in this game's menus: the right mouse button, or a key you choose in F1. A controller works too. Saves are in `game\memory-card.ps2`.

**Warriors Orochi Settings.exe** in the game folder sets the resolution (1× to 4×), how sharp text and menus are, window or full screen, the graphics API and a speed-up for scenes that slow down. **Save and play** starts the game.

The first time the game reaches a new part, it can pause for a few seconds while that part is translated (the folder has its own copy of the compiler for that). It's kept for the next start.

Updates: Recomp Cook shows **Update available** when there's a new version of the recipe.

## What's in this repository

`recipe/` is the recipe. `build.sh`, `launcher.c` and `launcher.manifest` are the same as in the [PS2: try any game](https://github.com/pkiesshauer/ps2-any-game-recomp-cook) recipe; `game.sh` holds what Warriors Orochi needs beyond the defaults: five startup routines the build's test runs don't reach on their own, and the widescreen patch's name.

## Licence

MIT, see [LICENSE](LICENSE). ps2-native-recomp is MIT too. The tools and libraries downloaded during the build keep their own licences.
