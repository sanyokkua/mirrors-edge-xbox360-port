# AGENTS.md: Mirror's Edge (Xbox 360) for Mac

Instructions for AI agents and developers. Players: see [README.md](README.md).

## This port

| | |
|---|---|
| Game ids | the folders in `games/` |
| Platform, engine | Xbox 360, Unreal Engine 3 (3716) |
| Version, state | see `VERSION`; partly tested: part of the training, the prologue, the first chapter's office |
| Default branch | `main` |
| Variables | `MIRRORS_*`; the runtime's `X360_*` |
| Sibling ports | the other Xbox 360 ports on the kit's runtime (`engine/x360`) |
| GitHub description | Mirror's Edge (Xbox 360) as a native Apple Silicon Mac app. Unofficial, no game files. |
| GitHub topics | `macos` `apple-silicon` `static-recompilation` `recompilation` `game-port` `xbox-360` `mirrors-edge` `metal` |

## Read before you work

1. [docs/README.md](docs/README.md): all documents. Always read [the game notes](docs/games/mirrors.md): disc, traps, addresses.
2. [docs/troubleshooting.md](docs/troubleshooting.md): what is known to be broken.
3. [docs/development.md](docs/development.md): build, test, diagnostics. [docs/architecture.md](docs/architecture.md): how it works.
4. For the cause and evidence of an old fix: [docs/PORTING-mirrors.md](docs/PORTING-mirrors.md). For a setting:
   [docs/settings-audit-mirrors.md](docs/settings-audit-mirrors.md).
5. The porting kit (https://github.com/sanyokkua/porting-kit): `docs/shared-code.md`, `docs/documentation-standard.md`,
   the files for this platform, engine and game in `docs/platforms/`, `docs/engines/` and `docs/games/`; when something fails,
   `docs/top-issues.md` and `docs/pitfalls.md`.

## Rules

- No game code or data in any commit or release (discs, executables, game files, recompiler output).
- No physics or gameplay change in the default. A setting may only make the game better; what cannot be proven is off by
  default and marked experimental. Choices rise from left to right, the original first.
- There is no replay of the whole game. A change to graphics: record pictures (`X360_GPU_CAPTURE`), draw them with `gpu_play` before
  and after, and compare; explain each difference. A change to logic, clock or input: compare the world steps (`X360_MOTION_LOG=1`,
  `tools/motion_report.py`), and Faith's speed and jump at 30 and 60 as in the [settings audit](docs/settings-audit-mirrors.md).
- Throwaway `HOME` for every run of a built game or the installer. Never touch real saves. Never run Windows
  executables. Stop only your own processes, by id, never by name pattern.
- Own code only: no code from other ports; ideas and facts may be used. Draw with Metal directly.
- Never open or use licensed or leaked Unreal Engine source.
- Small commits on a feature branch. No push, tag, release or repository change without explicit approval, each time. No
  attribution lines in commits.
- Licence: see LICENSE, NOTICE and THIRD_PARTY_NOTICES.md; keep every licence and credit.

## Shared code

- The files listed in `kit.lock` are the porting kit's and are **never edited here**.
- A shared fix goes into the kit first, with its test, then to all ports in batches (the kit's `tools/kit_sync.py pull`).
  `tools/kit_check.py` stops a push or a DMG while a shared file differs.
- This repo owns: `games/<id>/`, `installer/installer.json`, `docs/`, README, CHANGELOG, VERSION, licences and notices.

## Commands

From the repo root; disc files go to an ignored folder. More: [docs/development.md](docs/development.md).

```sh
/usr/bin/python3 -IB mac/copy_disc.py --game mirrors <disc image> game/mirrors
tools/build.sh mirrors                                   # translate and build; TRANSLATE=1: translate again
tools/play.sh mirrors                                    # play this build, player folder in the build folder
tests/host_test.py build/host-test                       # window, menu, pad and quit with a stand-in for the console
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
tools/make_dmg.sh <disc image> build/release/mirrors     # installer DMG, checked for game code
python3 tools/kit_check.py .
tools/publish_check.sh                                   # before every push
```

## Traps

- A kernel function the runtime lacks answers 0 and logs its name once ("is not there yet"): read the log of a first run.
- `kit_sync.py pull` refuses while shared files are uncommitted: check its exit code, and do not hide it behind a pipe.
- `sample` and lldb are no use on the running game; `kill -USR1 <pid>` writes what every thread does into the log.
- Copy sources by content, not with their times: old objects stay otherwise.
- Traps of the game: [the game notes](docs/games/mirrors.md#traps).

## Done means

Go through this list before you say that a piece of work is done:

- [ ] **Proven:** the problem was reproduced before the fix and is gone after it, at the reported place, in several runs. The evidence
      is in `docs/PORTING-mirrors.md`.
- [ ] **Checked:** tests, `tools/kit_check.py` and `tools/publish_check.sh` pass.
- [ ] **This repo's docs are right:** changelog, player guide, troubleshooting, game notes, settings audit, `.recomp*.json`; the
      README only when a player notices the change. Which file for what: the kit's `docs/documentation-standard.md`, section 10.
- [ ] **The porting kit has what you learned:** each finding and fix another port can use, in the kit's `docs/games/`,
      `docs/engines/`, `docs/platforms/`, `docs/top-issues.md` or `docs/lessons-learned.md`. Do it now, not at the end of the project.
- [ ] **Cleaned up:** your build folders, logs, captures, copies of game files, worktrees and merged branches are gone, and
      `git status` is empty. Not yours, or not sure: leave it and say so. Never delete disc images, saves or recordings.
- [ ] **Reported:** what was not checked, and which branches are not pushed.
