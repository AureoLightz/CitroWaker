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
  <img alt="Installer for Windows, Mac and Linux" src="https://img.shields.io/badge/installer-Windows%20%C2%B7%20Mac%20%C2%B7%20Linux-c9b673">
  <img alt="Bring your own USA disc" src="https://img.shields.io/badge/disc-your%20own%20GZLE01-30535d">
  <img alt="MIT licence for project code" src="https://img.shields.io/badge/licence-MIT-0e2530">
  <a href="https://github.com/AureoLightz/CitroWaker/releases"><img alt="Latest release" src="https://img.shields.io/github/v/release/AureoLightz/CitroWaker?include_prereleases&label=release&color=3a7d8c"></a>
</p>

> **CitroWaker 2.0 is out.** Download the [latest release](https://github.com/AureoLightz/CitroWaker/releases/latest). Two 2.0 test builds measured **23–30 FPS** in tested areas at 400 px with Hold 30 FPS enabled, with dips to around **17 FPS** while moving the camera at Dragon Roost Island. This is not a locked 30 FPS. Full-game completion remains unverified. Keep backups of `/3ds/ww3ds/user/`.

## What's new in 2.0

- Live bottom-screen map and touch item controls.
- Photo mode and boss rush.
- Swift Sail and over 90 optional mods.
- Experimental stereoscopic 3D, with a substantial performance cost.
- Improved performance compared with 1.0.

## The project
*AI DISCLAIMER* Most of the code was written with AI tools, including Codex and Claude Code. I test on real hardware, but I haven't tested the entire game yet.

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
<sub>Room layouts on the pause-menu map.</sub>
</td>
</tr>
</table>

<sub>400 × 240 Azahar development captures, December 2, 2026. Link's hair renders as a solid shape in Azahar only; it draws correctly on a New 3DS. See the console measurements below for hardware results.</sub>

## Install in three steps

**You need:** a **New** 3DS / 3DS XL / 2DS XL with custom firmware and FBI (both are part of the [3DS Hacks Guide](https://3ds.hacks.guide/finalizing-setup.html)), and **your own** USA disc image of *The Wind Waker* (`GZLE01`, a full `.iso` of 1.4 GB). Nothing from the game is downloaded or included.

<table>
<tr>
<td width="55%">

1. **Download the installer** for your computer from the [**latest release**](https://github.com/AureoLightz/CitroWaker/releases/latest):
   **Windows** `CitroWaker-Installer-windows.zip` · **Mac** `CitroWaker-Installer-mac.zip` · **Linux** `CitroWaker-Installer-linux-x86_64`
2. **Put the SD card in your computer and run it.** Choose your disc image, check the SD card, press **Install**. When it is done, eject the card safely and put it back in the 3DS.
3. **On the 3DS**, open **FBI › SD › cia › `CitroWaker.cia` › Install CIA**, then start **CitroWaker** from the HOME Menu.

<details>
<summary><b>Phone only, or no installer</b></summary>

Put two files on the SD card (a card reader on your phone works):

| File | Where |
| :--- | :--- |
| `CitroWaker.cia` from the [latest release](https://github.com/AureoLightz/CitroWaker/releases/latest) | `/cia/CitroWaker.cia` |
| your disc image | `/3ds/ww3ds/GZLE01.iso` (exactly this name) |

Eject the card safely, then do step 3.
</details>

<details>
<summary><b>Windows or Mac will not open the installer</b></summary>

- **Windows:** unzip it first. If a blue "Windows protected your PC" window appears, choose **More info › Run anyway** (the installer is not signed).
- **Mac:** unzip it and double-click `Install CitroWaker.command`. If macOS blocks it, open **System Settings › Privacy & Security**, scroll down and choose **Open Anyway** (macOS 14 and older: right-click the file and choose **Open**). If Python 3 is missing, get it from [python.org](https://www.python.org/downloads/).
- **Linux:** make it executable first: `chmod +x CitroWaker-Installer-linux-x86_64`.
</details>

<details>
<summary><b>"Not a full disc", RVZ, CISO, NKit</b></summary>

Open the image in [Dolphin](https://dolphin-emu.org/) on a computer, right-click the game, choose **Convert File** and the format **ISO**. European and Japanese discs do not work.

Dolphin cannot turn an **NKit** image back into a full one: use the NKit tool, or copy your disc again.
</details>

<details>
<summary><b>No sound, or it still fails after installing again</b></summary>

- **No sound at all:** on the 3DS press **L + Down + SELECT**, choose **Miscellaneous options › Dump DSP firmware**, then start CitroWaker again.
- **Still fails:** delete `/3ds/ww3ds/GZLE01.iso` from the card and run the installer again. It does not replace a disc image that is already there. Your saves are in another folder.
</details>

**Updating?** Run the new installer and do step 3 again, or use the updater in Settings and install the file it saves (**FBI › SD › 3ds › ww3ds › updates**). Your saves are kept.

<sub>[Installer details & command line →](installer/README.md)</sub>

</td>
<td width="45%" align="center">
<img src="assets/installer.png" alt="The CitroWaker Installer window: disc image and SD card steps with an Install button" width="100%"><br>
<sub>The installer (Linux shown; the others look much the same).</sub>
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
<sub>The game's minimap on the bottom screen: islands at sea, rooms in dungeons. It fades to black in cutscenes.</sub>
</td>
</tr>
</table>

Buttons follow the game's own HUD: usable when the game allows the action, greyed out in cutscenes and conversations. **START + SELECT** opens the settings menu anywhere; changes are saved to the SD card. [Controls →](docs/DEVELOPMENT.md#controls) &nbsp; · &nbsp; [QoL & gyro →](QOL.md) &nbsp; · &nbsp; [Touch shortcuts →](SHORTCUTS.md)

## Development status

| Area | Current state |
| :--- | :--- |
| **Game & audio** | Boots and reaches gameplay on real New 3DS; sound and physical controls run. |
| **Graphics** | Custom GX-to-PICA renderer. Effects the 3DS GPU cannot draw in one pass (Jabun's cave walls, dungeon-map rooms) are rebuilt in several passes. A few console-only faults are still under investigation, including textures briefly vanishing in the Tower of the Gods on one recent test build. |
| **Performance** | 23–30 FPS in measured 2.0 test scenes (400 px, Hold 30 FPS enabled), with dips to around 17 FPS at Dragon Roost Island during camera movement. Performance varies by scene. [Performance documentation](docs/PERFORMANCE.md). |
| **Saving** | SD-backed memory cards; the settings menu now saves on hardware. Keep backups of `/3ds/ww3ds/user/`. |
| **Touch & QoL** | Bottom-screen item buttons with icons, two touch item slots (I / II) and the live map; 3DS button prompts (ZR in place of Z); gyro aiming (on by default) and a Gameplay settings tab for sailing speed and QoL options. |
| **Updates** | *Settings › Advanced*: press X to check GitHub for a newer release (pre-releases included); press X again to download it to `ww3ds/updates`, checksum-verified, ready to install with FBI. |
| **Release** | [CitroWaker 2.0 / latest release](https://github.com/AureoLightz/CitroWaker/releases/latest). |

### Current development

- **Target:** 30 presented FPS at 100% game speed on a New 3DS, every frame rendered and every effect kept. No frame skipping.
- **Performance:** continue reducing slowdowns in demanding scenes.
- **Compatibility:** test more of the adventure on real hardware and address remaining rendering and gameplay issues.

## Source and tools

| Component | Start here |
| :--- | :--- |
| **Installer** | [Windows/Linux GUI and command line](installer) |
| **Port source** | [3DS game layer, renderer and citro3d changes](port) |
| **3DS platform code** | [NDSP audio, touch/lifecycle logic and configuration](platform/n3ds) |
| **PC texture converter** | [Buildable extractor and converter](tools/texture-pack): process your own ISO locally. |
| **Console log reports** | [Summarize and compare timings](tools/console-report) |
| **Host tests** | `python3 tests/run.py` with Python 3.10+ and a C++17 compiler (`--python-only` for the Python tests). |

[Source scope, dependencies & licence →](docs/SOURCE.md) &nbsp; · &nbsp; [Release notes →](https://github.com/AureoLightz/CitroWaker/releases/latest)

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
