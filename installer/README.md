# CitroWaker Installer

A small Windows/Mac/Linux program that puts CitroWaker on your New 3DS SD card in three steps:

1. **Choose your disc image**: your own *The Wind Waker* USA disc (`GZLE01`, plain `.iso`, 1.36 GiB).
2. **Choose your SD card**: found automatically when it is plugged in (it looks for the `Nintendo 3DS` folder).
3. **Press Install.**

It copies `CitroWaker.cia` to `/cia/` and your disc image to `/3ds/ww3ds/GZLE01.iso`.
Afterwards install the CIA with FBI on the console and start CitroWaker from the HOME Menu.

| | |
| :--- | :--- |
| Windows 10/11 (64-bit) | `CitroWaker-Installer-windows.zip` (unzip it, run the `.exe`) |
| macOS (needs Python 3) | `CitroWaker-Installer-mac.zip` (unzip it, double-click `Install CitroWaker.command`; if macOS blocks it: System Settings > Privacy & Security > Open Anyway) |
| Linux x86-64 (glibc 2.35+, e.g. Ubuntu 22.04, Fedora 36+) | `CitroWaker-Installer-linux-x86_64` (`chmod +x` it first) |

The Windows and Linux installers contain `CitroWaker.cia` and always use that one; `--cia` picks another file. The Mac zip has it next to the script.

## What it checks and what it never does

- Rejects the European/Japanese discs, later revisions, trimmed (NKit) and compressed (RVZ/WIA/CISO/GCZ) images,
  with the fix spelled out (Dolphin: right-click the game > *Convert File...* > *ISO*; Dolphin cannot restore NKit images).
- Checks the card is a 3DS card, writable, and has room before writing anything.
- Every file is written as `name.part`, flushed, then renamed: cancelling or pulling the card never leaves a broken file.
- Never touches your saves (`/3ds/ww3ds/user/`) or anything else on the card. A disc image already on the card is not copied again: delete it there first if it is damaged.
- Ships no game data.

## Command line

```
CitroWaker-Installer --iso GZLE01.iso [--sd /path/to/card] [--cia CitroWaker.cia]
CitroWaker-Installer --self-test
```

From source (Python 3.10+ with Tk): `python3 installer/citrowaker_installer.py`. Put `CitroWaker.cia` from the release next to the script. SD cards with a `Nintendo 3DS` folder are found on their own.

## Building the release programs

`bash installer/build_release.sh` builds both programs in containers (rootless podman): the Linux one on Ubuntu 22.04 with
PyInstaller, the Windows one with a static MinGW-w64 build of the texture converter and PyInstaller under Wine. Tests:
`python3 -m unittest discover -s installer` (also part of `python3 tests/run.py`).
