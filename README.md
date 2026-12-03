<p align="center">
  <img src="assets/citrowaker-header.svg" alt="CitroWaker — The Great Sea. Two screens." width="100%">
</p>

<p align="center">
  <strong>A familiar sea. A new handheld home.</strong><br>
  An experimental native port of <em>The Legend of Zelda: The Wind Waker</em> for the New Nintendo 3DS family.
</p>

<p align="center">
  <a href="#install-in-three-steps"><b>Install</b></a> &nbsp; · &nbsp;
  <a href="#the-bottom-screen">Bottom screen</a> &nbsp; · &nbsp;
  <a href="#development-status">Status</a> &nbsp; · &nbsp;
  <a href="docs/PERFORMANCE.md">Performance</a> &nbsp; · &nbsp;
  <a href="docs/DEVELOPMENT.md">Development guide</a>
</p>

<p align="center">
  <img alt="New 3DS family" src="https://img.shields.io/badge/console-New%203DS%20%C2%B7%20New%202DS%20XL-1d4f5c">
  <img alt="Installer for Windows and Linux" src="https://img.shields.io/badge/installer-Windows%20%C2%B7%20Linux-c9b673">
  <img alt="Bring your own USA disc" src="https://img.shields.io/badge/disc-your%20own%20GZLE01-30535d">
  <img alt="MIT licence for project code" src="https://img.shields.io/badge/licence-MIT-0e2530">
  <a href="https://github.com/AureoLightz/CitroWaker/releases"><img alt="Latest release" src="https://img.shields.io/github/v/release/AureoLightz/CitroWaker?include_prereleases&label=release&color=3a7d8c"></a>
</p>

> **Playable preview for New Nintendo 3DS.** Download the [1.0.2 stable release](https://github.com/AureoLightz/CitroWaker/releases/tag/v1.0.2) or try [1.0.3 Beta 1](https://github.com/AureoLightz/CitroWaker/releases/tag/v1.0.3-beta1). In the newest New 3DS test sessions (December 2026), sailing the Great Sea ran at **about 18–21 FPS** (14–30) and the Tower of the Gods at **about 20–28 FPS** (14–30), at **93–101% game speed** with clean audio. 30 FPS at full speed everywhere is the goal and not reached yet. Full-game completion remains unverified. Keep backups of `/3ds/ww3ds/user/`.

## The project
*AI DISCLAIMER* Codex and Claude Code were used for a solid chunk of this, as a college student i literally do not have the time to do it all alone.

CitroWaker brings Wind Waker's native game code to the **New Nintendo 3DS, New 3DS XL and New 2DS XL**. Built on the community decompilation, SwitchWaker and Aurora, it translates the game's GameCube graphics commands for the handheld's PICA GPU.

The goal is the original adventure with controls and presentation that belong on two screens. Previously known as **Project Windfall**.

<table>
<tr>
<td width="50%" align="center">
<img src="assets/outset-lookout-current.png" alt="Link overlooking Outset Island in CitroWaker, captured in Azahar" width="100%"><br>
<strong>Back to Outset</strong><br>
<sub>A wide view of Outset Island.</sub>
</td>
<td width="50%" align="center">
<img src="assets/great-sea-current.png" alt="The King of Red Lions at sea in CitroWaker, captured in Azahar" width="100%"><br>
<strong>A sea worth exploring</strong><br>
<sub>The King of Red Lions under cruise.</sub>
</td>
</tr>
<tr>
<td width="50%" align="center">
<img src="assets/tower-of-the-gods.png" alt="Link swimming in the flooded hall of the Tower of the Gods in CitroWaker, captured in Azahar" width="100%"><br>
<strong>Into the Tower of the Gods</strong><br>
<sub>The flooded first floor.</sub>
</td>
<td width="50%" align="center">
<img src="assets/dungeon-map.png" alt="The Tower of the Gods dungeon map in CitroWaker, showing the current room on the first floor" width="100%"><br>
<strong>Dungeon maps</strong><br>
<sub>Room layouts on the pause-menu map (fixed in development builds after 1.0.3 Beta 1).</sub>
</td>
</tr>
</table>

<sub>400 × 240 Azahar development captures, December 2, 2026. Link's hair renders as a solid shape in Azahar only; it draws correctly on a New 3DS. See the console measurements below for hardware results.</sub>

## Install in three steps

**You need:** a **New** 3DS / 3DS XL / 2DS XL with custom firmware and [FBI](https://github.com/Steveice10/FBI), and **your own** USA disc image of *The Wind Waker* (`GZLE01`, plain `.iso`). Nothing from the game is downloaded or included.

<table>
<tr>
<td width="55%">

1. **Download one file** for your PC from [**Releases**](https://github.com/AureoLightz/CitroWaker/releases):
   **Windows** `CitroWaker-Installer.exe` · **Linux** `CitroWaker-Installer-linux-x86_64`
2. **Run it**, choose your disc image, plug in your SD card and press **Install**. The installer includes the CitroWaker CIA and prepares the SD files from your disc image.
3. **On the 3DS**, open **FBI › SD › cia › `CitroWaker.cia` › Install CIA**, then start **CitroWaker** from the HOME Menu.

**macOS?** There is no Mac app yet, but the installer runs from Python (preinstalled with Xcode's command line tools, or from python.org). Download `citrowaker_installer.py` from the [installer folder](installer/citrowaker_installer.py) and `CitroWaker.cia` from the release into the same folder, then in Terminal: `python3 citrowaker_installer.py --iso ~/Downloads/GZLE01.iso --sd /Volumes/YOUR_SD_CARD`. Run `python3 citrowaker_installer.py` with no options to open the window instead (needs Python with Tk, e.g. the python.org build). Then do step 3.

**Updating?** Download the new installer and run it again. Your saves are kept and the disc image is not copied twice.

<sub>[Installer details & command line →](installer/README.md)</sub>

</td>
<td width="45%" align="center">
<img src="assets/installer.png" alt="The CitroWaker Installer window: disc image and SD card steps with an Install button" width="100%"><br>
<sub>The installer (Linux shown; Windows looks the same).</sub>
</td>
</tr>
</table>

The original 3DS and 2DS are not supported. Wrong-region, later-revision, trimmed or compressed (RVZ/CISO) images are rejected with instructions to fix them.

## The bottom screen

<table>
<tr>
<td width="50%" align="center">
<img src="assets/bottom-panel.png" alt="CitroWaker bottom screen at sea: a parchment-framed live map, and parchment buttons for the Sail on X, the Wind Waker on Y, ZR, item slots I and II, Menu, Map, settings and an FPS counter" width="100%"><br>
<strong>Touch panel</strong><br>
<sub>Touch X, Y or ZR to use the assigned item, I / II for two extra item slots, Menu for the pause menu and the gear for CitroWaker's settings. Styled after the game's sea chart; key badges match the top-screen HUD. The optional FPS counter sits beside the gear (emulator timing here).</sub>
</td>
<td width="50%" align="center">
<img src="assets/bottom-livemap.png" alt="CitroWaker bottom screen in the Tower of the Gods: the dungeon's live map in a parchment frame next to the touch buttons" width="100%"><br>
<strong>Live map</strong><br>
<sub>The game's minimap on the bottom screen: islands at sea, rooms in dungeons. It fades to black in cutscenes. (New bottom-screen design in development builds after 1.0.3 Beta 1.)</sub>
</td>
</tr>
</table>

Buttons follow the game's own HUD: usable when the game allows the action, greyed out in cutscenes and conversations. **START + SELECT** opens the settings menu anywhere; changes are saved to the SD card. [Controls →](docs/DEVELOPMENT.md#controls) &nbsp; · &nbsp; [QoL & gyro →](QOL.md) &nbsp; · &nbsp; [Touch shortcuts →](SHORTCUTS.md)

## Development status

| Area | Current state |
| :--- | :--- |
| **Game & audio** | Boots and reaches gameplay on real New 3DS; sound and physical controls run. |
| **Graphics** | Custom GX-to-PICA renderer. Effects the 3DS GPU cannot draw in one pass (Jabun's cave walls, dungeon-map rooms) are rebuilt in several passes. A few console-only faults are still under investigation, including textures briefly vanishing in the Tower of the Gods on one recent test build. |
| **Performance** | About 18–28 FPS on a New 3DS in the areas measured in December, at or near 100% game speed. The game, the GameCube command decoder and the renderer each run on their own CPU core; in busy scenes each of them still needs more than the 33.3 ms a 30 FPS frame allows. See the [console measurements](docs/PERFORMANCE.md). |
| **Saving** | SD-backed memory cards; the settings menu now saves on hardware. Keep backups of `/3ds/ww3ds/user/`. |
| **Touch & QoL** | Bottom-screen item buttons with icons, two touch item slots (I / II) and the live map; 3DS button prompts (ZR in place of Z); gyro aiming (on by default) and a Gameplay settings tab for sailing speed and QoL options. |
| **Updates** | *Settings › Advanced*: press X to check GitHub for a newer release (pre-releases included); press X again to download it to `ww3ds/updates`, checksum-verified, ready to install with FBI. Development builds after 1.0.3 Beta 1 only; earlier builds compare against the stable release only. |
| **Release** | [1.0.2](https://github.com/AureoLightz/CitroWaker/releases/tag/v1.0.2) includes both installers, a CIA, checksums and a source archive. |

### Current development

- **Target:** 30 presented FPS at 100% game speed on a New 3DS, every frame rendered and every effect kept. No frame skipping.
- **Game speed and audio:** cutscenes and gameplay now hold 93–101% game speed in the measured areas, with no audio underruns.
- **Renderer:** draws whose geometry changes every frame (water, effects, animated meshes) now reuse their prepared GPU state, rather than being rebuilt for each frame. The GPU command queue keeps more work in flight so the GPU waits less.
- **Next:** the decoder and renderer cores in the Great Sea and dungeon halls, where frames still take 40–80 ms on the busiest core.

## Source and tools

| Component | Start here |
| :--- | :--- |
| **Installer** | [Windows/Linux GUI and command line](installer) |
| **Port source** | [3DS game layer, renderer and citro3d changes](port) |
| **3DS platform code** | [NDSP audio, touch/lifecycle logic and configuration](platform/n3ds) |
| **PC texture converter** | [Buildable extractor and converter](tools/texture-pack): process your own ISO locally. |
| **Console log reports** | [Summarize and compare timings](tools/console-report) |
| **Host tests** | `python3 tests/run.py` with Python 3.10+ and a C++17 compiler (`--python-only` for the Python tests). |

[Source scope, dependencies & licence →](docs/SOURCE.md) &nbsp; · &nbsp; [Player-release notes →](docs/PLAYER_RELEASE.md)

## Beyond Outset

The ending cutscene also boots and renders in the port. This development capture includes a measured frame-time graph beneath the game picture.

<p align="center">
  <img src="assets/ending-timing.png" alt="The ending cutscene with Link and Tetra, captured in Azahar with an emulator frame-time graph below" width="86%">
</p>

<sub>Azahar capture · The displayed timing is emulator/virtual timing, not console FPS. The Ganondorf battle has not been captured.</sub>

The [Python + FFmpeg showcase tool](tools/showcase/README.md) adds timing graphs to existing footage. It distinguishes emulator, console and host measurements and does not invent timings from the video's frame rate.

## Follow the work

| For players | For developers |
| :--- | :--- |
| [Install with the installer](#install-in-three-steps) | [Development arrangement](docs/DEVELOPMENT.md#building-from-source) |
| [QoL & gyro settings](QOL.md) | [Performance measurements](docs/PERFORMANCE.md) |
| [Touch shortcut status](SHORTCUTS.md) | [Hardware findings](docs/CONSOLE_FINDINGS.md) |
| [Report an issue](https://github.com/AureoLightz/CitroWaker/issues) | [Timing-overlay tool](tools/showcase/README.md) |

Bug reports are most useful with the build identifier, console/emulator details, scene and reproduction steps. Review diagnostics for personal information; never attach an ISO or extracted game-data pack.

---

<p align="center"><strong>Built on the community's work</strong></p>
<p align="center">
  <a href="https://github.com/zeldaret/tww">zeldaret/tww</a> &nbsp; · &nbsp;
  <a href="https://github.com/centollOS/SwitchWaker">SwitchWaker</a> &nbsp; · &nbsp;
  <a href="https://github.com/encounter/aurora">Aurora</a> &nbsp; · &nbsp;
  <a href="https://devkitpro.org/">devkitPro</a> &nbsp; · &nbsp;
  <a href="https://github.com/azahar-emu/azahar">Azahar</a>
</p>

<sub>The Legend of Zelda and The Wind Waker belong to Nintendo. CitroWaker is an independent community project, not affiliated with or endorsed by Nintendo. Screenshots contain game imagery; original project code is MIT-licensed, with no licence over Nintendo assets granted. See [repository scope and rights](RIGHTS.md).</sub>
