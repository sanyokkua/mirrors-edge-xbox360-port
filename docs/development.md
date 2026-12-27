# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/mirrors.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/<id>/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game mirrors <disc image> game/mirrors
tools/build.sh mirrors                                       # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh mirrors                                        # play this build, with a player folder of its own
```

`GAME_DIR`, `BUILD_DIR` and `DEPS_DIR` move the disc's files, the build and the libraries. The disc's files are only read.

## Tests

```sh
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
```

`tests/cpu_test.sh`, `gpu_test.sh`, `shader_test.sh`, `kernel_test.sh`, `audio_test.sh` and `recompiler_test.sh` test one part each.
`gpu_test.sh` stops at a failing test and does not link `gpu_play` again.

## Diagnostics

| Variable | What it does |
|---|---|
| `X360_LOG_STDERR=1` | the log goes to the terminal |
| `X360_NO_DIALOG=1` | no dialog boxes |
| `X360_NO_PREPARE=1` | compile graphics when they come up |
| `X360_FRAME_LOG=1`, `X360_PICTURE_LOG=1` | frame times; pictures on the screen |
| `X360_VIEW_LOG=1` | the player's eyes and view in each picture |
| `X360_MOTION_LOG=1` | world steps in each picture; read with `tools/motion_report.py <log>` |
| `X360_MEASURED_STEPS=1` | the game's own uneven world steps, to compare |
| `X360_ENGINE_SETTINGS=<offset>=<number>,...` | tries engine graphics settings while the game runs |
| `X360_COMMAND_LINE=<words>` | adds words to the game's command line, for example a map to start |
| `X360_PAD="<seconds>:<control>,..."`, `X360_PAD_FILE` | a pad played by a script |
| `X360_AUDIO_LOG=1`, `X360_AUDIO_SPEAKERS=<file>` | the loudest value of each speaker; records the six speakers |
| `X360_GPU_CAPTURE` | records pictures for `gpu_play` |
| `X360_GAME_DIR`, `X360_IMAGE_DIR` | the game's files; where `image.bin` is |
| `X360_BUILD_JOBS=<n>` | compilers at a time |
| `MIRRORS_<setting key>`, for example `MIRRORS_SCALE=2` | sets a settings row at the start |
| `MIRRORS_PLAYER_DIR` | another player folder |
| `MIRRORS_OVERLAY_SCRIPT="<seconds>:<action>,..."`, `MIRRORS_OVERLAY_PAD` | drive the settings menu |
| `MIRRORS_OVERLAY_SHOT=<prefix>` | save pictures of it |
| `MIRRORS_NO_UI=1` | the installer without a window |
| `MIRRORS_IMPORT_ISO`, `MIRRORS_INSTALL_DIR`, `MIRRORS_DATA_DIR` | its disc image, app folder, data folder |
| `MIRRORS_ACTION` | `install`, `rebuild` or `remove` |
| `MIRRORS_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `MIRRORS_STOP_AFTER=<step>` | stop after an install step |

With a throwaway `HOME` the installer refuses `/Applications`: set `MIRRORS_INSTALL_DIR` too.

`kill -USR1 <pid>` writes what every thread of the game waits for into the log.

## Make the installer

```sh
tools/make_dmg.sh <disc image> build/release/mirrors   # into build/dmg/; checks that no game code is inside
```

It needs a clean checkout and a build made by `tools/build.sh`.

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`.
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `MIRRORS_INSTALL_DIR`, play.
5. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
