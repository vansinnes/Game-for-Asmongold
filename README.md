# Game-for-Asmongold
Game Jam

# GoGo Ninja Blast!

Run across Moonlit Roofs, ride the lifts at Jade Falls and clear the crumbling ledges of Ember Keep. Defeat the guard at each exit gate. The fourth stage is a two-phase duel with the Oni King at Eclipse Shrine.

## Downloads

- [Windows 10 or 11, 64-bit](https://github.com/vansinnes/Game-for-Asmongold/raw/refs/heads/main/Downloads/GoGoNinjaBlast-Windows.zip) — Extract the ZIP and open `GoGoNinjaBlast.exe`. The executable is unsigned.
- [Offline browser edition](https://github.com/vansinnes/Game-for-Asmongold/raw/refs/heads/main/Downloads/GoGoNinjaBlast-Browser.zip) — Extract the ZIP and open `index.html` in your desktop browser.

Both editions use the same C++ gameplay as the Unreal project. Neither download requires Unreal Engine.

## Play in Unreal Engine 5.5

1. Extract the project and install Unreal Engine 5.5 with its C++ development toolchain. On Windows use Visual Studio 2022 with Game development with C++ and the Windows SDK.
2. Generate project files from GoGoNinjaBlast.uproject, then build GoGoNinjaBlastEditor in Development Editor for your platform.
3. Open GoGoNinjaBlast.uproject and select Play in Standalone Game. The project uses the engine Entry map. BlastMode creates the game through an Unreal HUD, so no additional map setup is needed.
4. For a packaged game, use Unreal's Platforms menu. Keep the Arcade directory in the project's additional non-asset directories to package.

## Play in a browser

Open the extracted `index.html` from the browser download or build `Web/index.html` using `Web/build.sh`. This standalone WebAssembly build uses the same C++ gameplay, graphics commands, sprites and sounds as the Unreal project. It needs no server or network connection.

| Input | Action |
| --- | --- |
| A / D or horizontal arrows | Move |
| Space or W | Jump, release early for a short jump, press again in the air |
| Mouse | Aim in any direction |
| Left click | Strike, hold for a chain of slashes |
| Shift | Dash in the direction of movement or facing |
| P or Escape | Pause or resume. Use P in the editor |
| H | Controls |
| M / F | Sound / fullscreen |
| Enter | Select, retry or continue |

Cut projectiles with the blade. Aim down and slash a foe in midair to bounce and regain an air jump. On the widest gaps, double jump and dash near the second apex. Blue lanterns restore your health and mark checkpoints for the current run. Collect eight gems for a heart or bonus points at full health.

## Project layout

- Source/GoGoNinjaBlast/BlastMode.cpp integrates Unreal input, rendering and audio.
- Run.h contains the fixed-step simulation, stage layouts, enemy patterns and combat. Paint.h builds the sprite commands.
- Content/Arcade holds the runtime PNG and mono 32 kHz signed 16-bit PCM resources.
- Tools/art.py and Tools/effects.py regenerate the sprite sheet and short effects with Pillow and NumPy. The illustrated title, scenery and original music are bundled.
- Web/build.sh rebuilds the offline edition using Zig 0.13 and Python 3. Set ZIG to the Zig executable if it is outside PATH.

## Standalone Windows edition

On 64-bit Windows 10 or 11, double-click GoGoNinjaBlast.exe. The executable contains its artwork, music and sound effects. It requires no installation or Unreal Editor. Press F for borderless fullscreen, P to pause and Alt+F4 to exit.

This edition runs the shared C++ simulation and sprite commands through Windows/Native.cpp with Direct3D 9, Windows Imaging Component and waveOut. It is built independently of Unreal. To cross-compile from Linux with Zig 0.13 on PATH, run Windows/build.sh. The output is Binaries/Win64/GoGoNinjaBlast.exe. Set ZIG to the absolute path of the Zig executable if needed.
