<p align="center"><img src="docs/screenshots/mirrors/logo.webp" alt="Mirror's Edge title art: Faith before the city" width="640"></p>

# Mirror's Edge for Mac

*Mirror's Edge* (Xbox 360, 2008) as a native app for Apple Silicon Macs.

**[Download](https://github.com/sanyokkua/mirrors-edge-xbox360-port/releases/latest)** · [Install](#install) · [Controls and settings](#controls-and-settings) · [Player guide](docs/player-guide.md) · [Problems?](docs/troubleshooting.md)

More games ported to the Mac are on this site: **[Mac Game Ports](https://sanyokkua.github.io/porting-kit/)**

> [!IMPORTANT]
> This is an unofficial fan project, made in free time. No game files are included: you need your own copy of the game.

| | |
|---|---|
| Game | Mirror's Edge |
| Developer, publisher | DICE; Electronic Arts |
| Year, genre | 2008, first-person action and platforming |
| Ported from | Xbox 360, USA disc (English, French, Spanish) |
| Runs on | Macs with Apple Silicon (M1 or newer), macOS 15 or newer |
| Status | **Partly tested**, version 0.1.0. Played: part of the training, the prologue and the first chapter's office |

## About

Mirror's Edge is a first-person game about running. You are Faith, and you run, climb and jump across the roofs of a city,
in a story mode and in time trials.

This port turns the original Xbox 360 program into a Mac program. It is not an emulator. An installer builds it
from your own disc image. The levels, music and movies come from your disc, and the game plays the same as on the Xbox 360.

What is added:

- 60 pictures a second at the game's own speed, or 30 as on the Xbox 360;
- a sharper picture, up to 5 times the original resolution;
- wider screens (16:10, 21:9, 32:9) show more of the city instead of stretching it;
- picture settings: colors, brightness, bloom, sharpening, shading in corners;
- a settings menu over the game;
- any controller that macOS supports, or the keyboard.

The project is worked on when there is free time, so answers and fixes can take a while.

## Screenshots

| | |
|---|---|
| ![The main menu with Continue Game chosen, the white city behind it](docs/screenshots/mirrors/03-menu-main.webp) | ![Running over white roofs with solar panels, the city and the sea ahead](docs/screenshots/mirrors/01-gameplay-roof.webp) |
| Main menu | Running over the roofs |
| ![A police officer in a bright office with green blinds, the city behind the windows](docs/screenshots/mirrors/02-gameplay-office.webp) | ![The settings menu open over the game, on the Graphics section](docs/screenshots/mirrors/04-settings-graphics.webp) |
| Chapter 1, the office | Settings menu |

**The macOS security warning.** It comes once, when you open the installer ([what to do](docs/troubleshooting.md#macos-blocks-the-installer)). The picture is an example: your installer has another name.

<img src="docs/screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

**Resolution Scale**, a part of the same place:

| 1x (original) | 2x | 4x |
|---|---|---|
| ![A building behind a wire fence at 1x](docs/screenshots/mirrors/compare-scale-1x.webp) | ![The same place at 2x](docs/screenshots/mirrors/compare-scale-2x.webp) | ![The same place at 4x](docs/screenshots/mirrors/compare-scale-4x.webp) |

**Aspect Ratio**, the same place:

| 16:9 (original) | 16:10 (MacBook screen) | 21:9 |
|---|---|---|
| ![The start of the training in 16:9](docs/screenshots/mirrors/compare-picture-16x9.webp) | ![The same place in 16:10](docs/screenshots/mirrors/compare-picture-16x10.webp) | ![The same place in 21:9, with more of the city at the sides](docs/screenshots/mirrors/compare-picture-21x9.webp) |

## Install

**You need:**

- a Mac with Apple Silicon and macOS 15 or newer;
- your own disc image (ISO) of the **USA** Xbox 360 version. Other versions do not work;
- 8.5 GB of free disk space;
- Apple's free Command Line Tools. The installer tells you if they are missing and how to get them.

**Steps:**

1. Download [`Mirrors-Edge.dmg`](https://github.com/sanyokkua/mirrors-edge-xbox360-port/releases/latest/download/Mirrors-Edge.dmg), always the newest version, and open it. What is new and the checksum: [Releases](https://github.com/sanyokkua/mirrors-edge-xbox360-port/releases/latest).
2. Open the installer in the window that appears. macOS blocks it the first time, because the app is not checked by Apple. Close the message, open **System Settings > Privacy & Security**, scroll down and click **Open Anyway** ([steps with pictures](docs/troubleshooting.md#macos-blocks-the-installer)).
3. Drop your disc image on the window. The installer shows which game it found. Click **Continue**.
4. Check the folders, click **Install** and wait. It takes 7 to 12 minutes on an M1 Pro, longer on a busy Mac.
5. Play. **Mirror's Edge** is in your Applications folder.

**First start:** the installer has already prepared the graphics (shaders), so the game opens at once. After a macOS update it prepares them again, before its menu: 3 minutes on an M1 Pro, up to 25 on a busy Mac.

To update, download the new installer, open it and choose **Rebuild**. To remove the game, open the installer and choose **Remove**. Your saves are kept unless you choose to delete them. More: [Player guide](docs/player-guide.md#update-and-remove).

## Controls and settings

| Action | Controller (Xbox / PlayStation) | Keyboard |
|---|---|---|
| Run | Left stick | W, A, S, D |
| Look | Right stick | I, J, K, L |
| Up: jump, climb | **LB** (L1) | Space |
| Down: crouch, slide, roll | Left trigger (L2) | Left Shift |
| Turn around | **RB** (R1) | Q |
| Use, accept | **A** (Cross) | E, Return |
| Attack, fire | Right trigger (R2) | F |
| Reaction time | **X** (Square) | C |
| Pause | **Start** (Options) | P |
| **Open the settings menu** | **Back + Start** (Share + Options) | **F1** or **Cmd+,** |

On a MacBook, press **fn+F1**. There is no mouse look, so a controller is the better choice.

The settings menu opens over the game, and most changes work at once. Each setting has a short explanation.

| Section | What you can change |
|---|---|
| Graphics | full screen, picture shape, resolution, anti-aliasing, sharpness, shading, bloom, colors, frame rate, FPS numbers |
| Sound | volume, mute, silence while another app is in front |
| Controls | vibration, dead zones, keyboard, your own keys, a controller test |
| Other | open the folders with game files, saves and logs; reset all settings |

All settings, saves and folders are described in the [Player guide](docs/player-guide.md).

## Known issues

- With **Frame Rate** 60, an M1 Pro shows about 50 pictures a second at 3x, unevenly. Choose 2x, or 30. Busy places, like chapter 1's office, drop to 50 also at 2x.
- The settings menu does not pause the game.
- The whole story and the time trials were not played.
- The first start after a macOS update [takes minutes](#install).

Full list and solutions: [Troubleshooting](docs/troubleshooting.md).

## Build the installer yourself

You need the items from [Install](#install), plus [Homebrew](https://brew.sh).

```sh
git clone https://github.com/sanyokkua/mirrors-edge-xbox360-port.git
cd mirrors-edge-xbox360-port
brew install cmake ninja
/usr/bin/python3 -IB mac/copy_disc.py --game mirrors <your disc image> game/mirrors
tools/build.sh mirrors
tools/make_dmg.sh <your disc image> build/release/mirrors
```

The last command writes the installer (`.dmg`) into `build/dmg/`. Each step, tests and debugging: [Development](docs/development.md).

## What is in this repository

| Folder | What is inside |
|---|---|
| `games/mirrors/` | code and settings made for this game |
| `engine/` | the replacement for the Xbox 360: system, graphics, sound, controllers |
| `overlay/` | the settings menu |
| `installer/`, `mac/` | the installer and the steps it runs on your Mac |
| `tools/`, `tests/` | build tools and checks |
| `third_party/` | the sound decoder |
| `docs/` | documentation |

| Document | For |
|---|---|
| [Player guide](docs/player-guide.md) | all controls and settings, saves, folders, update, remove |
| [Troubleshooting](docs/troubleshooting.md) | known issues, solutions, how to report a problem |
| [Architecture](docs/architecture.md) | how the port works |
| [Development](docs/development.md) | build, run, test, release |
| [Game notes](docs/games/mirrors.md) | supported disc and checksums, facts about the game, fixes |
| [All documents](docs/README.md) | the full list, with the notes about each game |
| [Changelog](CHANGELOG.md) | what changed in each version |

This port is made with the [porting kit](https://github.com/sanyokkua/porting-kit), shared by all ports in this series.

## Credits

| Project | Author | Used for | License |
|---|---|---|---|
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | hedge-dev and contributors | translating the Xbox 360 program | MIT (its disassembler GPL-2.0-or-later) |
| [Xenia](https://github.com/xenia-canary/xenia-canary) | Ben Vanik and contributors | reading the Xbox 360 program | BSD-3-Clause |
| [simde](https://github.com/simd-everywhere/simde) | simde contributors | vector instructions of the translated program | MIT |
| [FFmpeg](https://ffmpeg.org) | FFmpeg team | decoding the game's sound | LGPL-2.1-or-later |
| [SDL3](https://github.com/libsdl-org/SDL) | SDL team | window, sound, controllers | Zlib |
| [Dear ImGui](https://github.com/ocornut/imgui) | Omar Cornut | drawing the settings menu | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | Google | font of the settings menu | Apache-2.0 |

Full list with license texts: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The project is under the [MIT license](LICENSE). The translator, a build tool of its own, holds one GPL part and one LGPL part. Details: [NOTICE](NOTICE). The license covers this project's code only, not the game.

## Legal notice

This project is not affiliated with or endorsed by Electronic Arts, DICE or Microsoft. Mirror's Edge is a trademark of EA Digital Illusions CE AB. Xbox 360 is a trademark of Microsoft. All other trademarks belong to their owners.

This repository and its downloads contain no game code and no game files. You need your own legally obtained copy of the game. Please do not ask for game files.
