# Mirror's Edge research dossier

Facts about the disc and the engine (method: the kit's docs/preparation.md). Facts only, each with its source and a date.
Mark what is unverified. No game data: hashes, names, sizes and addresses, never bytes of the executable.
Last updated: 2026-12-27.

## 1. Identity

| Item | Value | How found |
|---|---|---|
| Game, studio, year | Mirror's Edge, DICE (Electronic Arts), 2008 | public pages |
| Platform (Xbox 360), CPU, GPU | PowerPC with VMX128, 6 hardware threads; Xenos | |
| Region, disc revision, title id | USA (English, French, Spanish), 45410850 | the program's header |
| Executable (name, format) | `default.xex`, base 0x82000000, size 0x1170000, entry 0x829FAB98; SHA-256 begins a4e0b77e | the header |
| SDK / XDK / module versions | Direct3D of the June 2008 XDK | a source path in the program |
| Title updates | none found (public title lists) | |

## 2. Disc facts

- 1,127 files, 5,835,026,927 bytes; image SHA-1 begins ae16d773; the game's partition starts at 0xFD90000.
- 1,076 cooked packages (`.xxx`, 2.3 GB), 17 texture caches (`.tfc`, 2.3 GB), 16 Bink movies (957 MB, 1280x720, 29.97 pictures a
  second), `Coalesced.*` (the ini and text files in one), a table of contents.
- Packages: big-endian, version 536, licensee 41, LZO1X in blocks of 128 KB. Read by [packages.cpp](../games/mirrors/packages.cpp).
- 697 packages carry a shader cache: 424,405 entries, 23,614 different ids, 28,940 pairs of vertex and pixel shader by material and
  kind of mesh. All 1,076 packages were read without a fault.

## 3. Engine evidence

- Unreal Engine 3, engine version 3716: the packages' heads and the class names in the program. Middleware by source paths and
  sections of the program: PhysX, FaceFX, Bink, XAudio with XMA. Baked light by Beast: a public source only.
- The program takes command-line words (`BENCHMARK`, `FIXEDSEED`, `DEMOPLAY`, `?LoadCheckpoint=`); only a map name was tried.
- Licensed or leaked engine source was not searched, opened or used.

## 4. References

| Link | What it gives | Licence | Region / build | Last updated | Verified how |
|---|---|---|---|---|---|
| https://github.com/hedge-dev/XenonRecomp | platform recompiler | MIT | any | vendored | used, with the kit's patches |
| https://github.com/EliotVU/Unreal-Library | package versions by game | MIT | PC | read 2026-12-24 | README only; its licensee number differs from the disc |
| https://github.com/gildor2/UEViewer | package versions by game | MIT | several | read 2026-12-24 | one table only |
| https://github.com/softsoundd/MirrorsEdgeTweaks | what players change on PC, frame rate facts | GPL-3.0 | PC | read 2026-12-24 | README only, no code |

### Searches run

| Query | Where | Date | Result |
|---|---|---|---|
| 1. Recomp, decomp or port of this exact game | GitHub, web | 2026-12-24 | a recompilation of this disc for another console (GPL-3.0): not opened, nothing used |
| 2. The same game on another console or on PC | web | 2026-12-24 | PC: widely played at 62 pictures a second; faults above that |
| 3. The same engine or the same SDK build | web, GitHub | 2026-12-24 | tools for packages; no open runtime |
| 4. Symbols: demos, prototypes, debug builds, PDB/MAP/STABS, SDK signatures | web | 2026-12-24 | none used |
| 5. Platform tooling: recompilers, emulator source, wikis, emulator issue tracker | web | 2026-12-24 | compatibility reports as a list of faults to look for |

## 5. Symbols found

None. Names come from the packages (script classes, shader types) and from texts in the program.

## 6. Risks

| Risk | Evidence | Mitigation |
|---|---|---|
| CPU recompiler availability | 53,972 functions, 0 unknown instructions | done |
| Runtime and GPU coverage | the training, the prologue and the first chapter's office play | the rest of the story is not played |
| Amount of shaders | 28,940 pairs; one pipeline took 34 ms on average on a busy Mac | the installer prepares only what the game can draw: 29,780 |
| Legal: own disc only; reference licences | | no code from the ports or tools above |

## 7. Decision

Go, 2026-12-24: the porting kit's own Xbox 360 runtime, without code of another port of this game.

- GPU approach: the console's GPU commands drawn with Metal; shaders translated from the player's disc
- Disc check: whole program by hash
