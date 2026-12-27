# Game notes: Mirror's Edge (Xbox 360)

Facts about this game for developers and AI agents. How each was found: [the port notes](../PORTING-mirrors.md).

## The game

| | |
|---|---|
| Developer, publisher | DICE; Electronic Arts ([source](https://en.wikipedia.org/wiki/Mirror%27s_Edge)) |
| Year, genre | 2008, first-person action and platforming ([source](https://en.wikipedia.org/wiki/Mirror%27s_Edge)) |
| Engine | Unreal Engine 3, version 3716 (porting kit: `docs/engines/unreal-3.md`); Direct3D of the June 2008 XDK |
| Original picture and speed | 1280x720, 30 pictures a second |
| Files on the disc | `default.xex` (the program); `TdGame/`: cooked packages (`.xxx`), texture caches (`.tfc`), Bink movies (`.bik`), `Coalesced.*` |

## Supported discs

| Version | Works | Program | SHA-256 of the program |
|---|---|---|---|
| USA (English, French, Spanish) | yes | `default.xex` | `a4e0b77ed2fef3635e77211aa288ea32bb1aa7ab4a1a8ef378e4a36100c798d6` |

Title id `45410850`. The installer recognises the disc by the SHA-256 of `default.xex` (`games/mirrors/game.json`,
`installer/probe.py`). It refuses every other program with a message. It copies `default.xex` and `TdGame`.

The disc has 1,127 files, 5,835,026,927 bytes ([research](../RESEARCH-mirrors.md)).

## What is special in this game

- **Frame rate.** The engine measures each frame, waits for its own limit of 62 a second and moves everything by the time
  measured. It shows 30 because it makes its Direct3D device with a presentation interval of 2. **Frame Rate** changes this interval
  only. The port rounds each step to whole sixtieths (`games/mirrors/even_step.h`).
- **Picture shape.** The game always draws 1280x720. A hook changes the projection of the world and of the menus, and the finished
  picture is stretched to its shape. Pictures inside the world are left alone.
- **Shaders.** 697 of the packages hold them, in `SeekFreeShaderCache`, with a map for each material. `games/mirrors/shaders.cpp`
  reads and pairs them; `packages.cpp` reads the packages ([format](../PORTING-mirrors.md#packages)). The installer compiles about
  30,000 pipelines. Two more shaders are in no package; their three pipelines are compiled once, in the first run.
- **People.** The game draws their depth into its 2x picture, moved by a quarter pixel, and their colours into a 1x picture. The
  port places the sample positions as the console has them (`gpu_options.first_sample_centred`).
- **Anti-Aliasing.** The game draws with 2x samples, so 4x gives the same as 2x.

## Traps

| What happens | Why | What to do |
|---|---|---|
| A map started with `X360_COMMAND_LINE=Tutorial_p` is white | The start by name skips what fades the picture in | Start through the menu, or add the game type: `?game=TdGame.TdSpStoryGame` |
| A pad script's presses do nothing | `a~b:START` holds the button | Write repeated presses as `a-b/step:START` |
| A scripted route fails on a busy Mac | Wall-clock times fall into loading | Drive by game time |

## Addresses and hooks

Valid only for the program above. "Code" means the port's code uses the address; "log" means the log or a run shows it.

| What | Address | How we know |
|---|---|---|
| Image base, entry | `0x82000000`, `0x829FAB98` | read from the program ([research](../RESEARCH-mirrors.md)) |
| First call after the file reader's thread starts | `0x82388D58` | code (`hooks.cpp`), seen in runs |
| Frame time step; its value in seconds | `0x8284B4B0`; `0x830964A0` | code (`hooks.cpp`), log |
| Direct3D device (presentation interval at +13596) | `0x830D410C` | code (`hooks.cpp`), log |
| Player's view | `0x823A4600` | code (`hooks.cpp`) |
| Engine graphics settings block | `0x8239C630`; `0x83107F1C` | code (`hooks.cpp`) |
| Projection matrix | `0x823A88B0` | code (`hooks.cpp`), seen in runs |
| Bloom strength | `0x826054B0` | code (`hooks.cpp`), settings audit |

## Fixes

| Problem | Cause | Fix | Log |
|---|---|---|---|
| Hang after the first picture | The end of the unpacked program was missing | Fixed in the runtime's build tool | [3](../PORTING-mirrors.md#3-build-and-boot) |
| 3D scene too dark, sky in bands | Float and 16-bit textures converted wrongly | Fixed in the runtime | [4](../PORTING-mirrors.md#4-faults-and-their-causes) |
| Clouds and glows drawn through walls | A stencil clear brought old depth back | Fixed in the runtime | [4](../PORTING-mirrors.md#4-faults-and-their-causes) |
| Holes in people | Sample positions differ from the console's | `first_sample_centred` | [Holes in people](../PORTING-mirrors.md#holes-in-people) |
| Stop at the start on a busy Mac | The file reader was used before it had started | A hook waits for it | [4](../PORTING-mirrors.md#4-faults-and-their-causes) |
| Moving things tremble | Uneven world steps | Whole sixtieths | [4](../PORTING-mirrors.md#4-faults-and-their-causes) |
