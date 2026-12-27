# Mirror's Edge port notes

How the Xbox 360 game became a Mac app: each problem, its cause, the fix and the evidence, as they are true in version 0.1.0. Every number is
measured, on an M1 Pro.

## Sources (pinned)

| What | Where | Pin |
|---|---|---|
| Base (runtime) | the porting kit, `shared/xbox360` and `shared/common` | `kit.lock` |
| Recompiler | XenonRecomp (hedge-dev, MIT), with the kit's patches | `tools/recomp/` |
| Disc | Xbox 360, USA (English, French, Spanish), title id 45410850, `default.xex` | see [RESEARCH-mirrors.md](RESEARCH-mirrors.md) |

The port starts from the porting kit's template and shared code, not from another port: [provenance.md](provenance.md).

## 1. The disc

[RESEARCH-mirrors.md](RESEARCH-mirrors.md) holds the disc's facts.

### Packages

Worked out on the disc, 2026-12-24; read by `games/mirrors/packages.cpp`, tested with made-up packages in
`tests/test_mirrors_packages.py`. All numbers are big-endian.

- A readable summary, then chunks of LZO1X blocks (128 KB unpacked). Tables of names, imports and exports. The object
  `SeekFreeShaderCache` holds every shader the package draws with.
- The cache: 13 bytes of head, checksums of the shader types and mesh types (12 bytes each), then the shaders: type name, id, end (from
  the start of the package), platform, stage (0 vertex, 1 pixel), size, container. The film shaders write places of their parameters, 6 bytes
  each, before the platform.
- Then one map for each material: id, its switches (32 bytes each) and masks (44 bytes each), end, and for each kind of mesh the types
  and ids of its shaders. A pixel shader belongs to the vertex shader of the same name; the sky light's ending is the pixel shader's
  alone, the fog's ending the vertex shader's. `FDepthOnlyPixelShader` is the only one without a partner by name.

## 2. Recompile

53,972 functions and 432 jump tables, 0 unknown instructions. Three instructions were new to the recompiler (`blrl`, `frsqrte`, `dcbst`); they are in
the kit's patches.

## 3. Build and boot

- **The game hung after the first picture:** the end of the unpacked program was missing, because its block table is shorter than the size in
  its header. The unpacked program is now as long as its header says; with a test (`tests/test_xexdump.py`).

## 4. Faults and their causes

Fixed in the runtime, unless a file of `games/mirrors/` is named.

| Fault | Cause | Fix, evidence |
|---|---|---|
| The 3D scene far too dark, its sky in coloured bands | a float texture whose constant says "signed" went through the 8-bit signed conversion: values above 0.5 became negative | a float texture is read as it is; with a test |
| Exposure and bloom far too dark or white | copies of 16-bit fixed point targets were scaled by 1/32 and always signed | the copy's number type decides; with a test |
| Clouds, glass and glows drawn through walls | Direct3D clears the stencil alone through a 4x view of the 1x depth; that brought old depth back | a view that clears only the stencil, or only the depth, leaves the other as it was; with a test; seen before and after in Scraper and Factory |
| The same inside a tunnel (Subway) | that view forgot that its depth was borrowed after the picture behind it was drawn | it keeps the loan; with a test |
| Few pictures a second above 1x | the engine copies its scene 12 to 17 times a picture, and each copy was slow | faster copies, recorded scenes bit-identical. Speeds today: [settings-audit-mirrors.md](settings-audit-mirrors.md) |
| A stop (bus error) a second after the start, on a busy Mac | the main thread used the engine's file reader before the reader's thread had made its lock | a hook in `games/mirrors/hooks.cpp` waits for it. With the thread held back by 1.5 s the game stopped without the hook and runs with it |
| Moving things tremble | the engine's measured step varies (30 to 37 ms at 30 pictures a second) | the step is whole sixtieths, the rest is carried (`games/mirrors/even_step.h`, `tests/test_mirrors_even_step.py`). First roof, Frame Rate 60 at 2x: 4,369 of 4,372 steps are one sixtieth. Not measured in play at 30 |
| Spoken lines too quiet | they are in the centre speaker only, and the two-speaker mix took the centre at 0.71 | the centre is taken at full level (`engine/x360/audio/output.cpp`). Clear on the first roof; a recording of the office in chapter 1 has speech all through. Other places not checked |
| Shadows on people like stairs | a picture that the game fills only in part was not read as it should be | `test_partial_copy` in `tests/gpu_metal_test.mm`. Smooth in play on Kate in the office (`escape_p`, `Office`) and on Celeste in the training, at 2x |
| Damaged packages not refused in every case | some damage was not looked for | `games/mirrors/packages.cpp`, `tests/test_mirrors_packages.py` |

No fault: subtitles are off until the game's own switch, Options, Game Settings, is turned on. With it on they show in the opening film and the
flight over the city.

### Holes in people

Cause: the game draws the depth of people into its 2x picture, moved by a quarter pixel, so that the console's first
sample lies where its 1x sample does. It copies that depth, writes it back into a 1x depth buffer and draws their colours where they are
"nearer or equal". Metal's first sample lies elsewhere, so triangles that lean one way failed as a whole, at every Resolution Scale. Fix:
`gpu_options.first_sample_centred`, set in `games/mirrors/game.cpp`: the sample positions are placed as on the console and the quarter pixel
is left out. Evidence: `test_first_sample` in `tests/gpu_metal_test.mm` gets the same depths both ways; recorded frames replayed at 1x, 2x
and 3x show no holes; arms are whole in the running game.

### Graphics made ready ahead

`games/mirrors/shaders.cpp` reads every shader of the 697 packages that hold some and pairs them by material and kind of mesh. Each pair is made
only for the states its pass is drawn in, else there would be far too many. Vertex shaders are made in a form that reads its vertex layout at
draw time, so one serves every layout. Two passes are easy to miss: the shaders that mark what a shadow falls on draw depth only, with alpha test;
people are drawn once more for their depth alone, with the colour shader but colour switched off, in the picture of one sample.

The installer compiles the 29,780 pipelines, in 4 to 7 minutes. The game opens them in 0.5 s, also at the first start, because at most 200 lie in
one file (files of 2,800 took 7 s each). After an update of macOS they no longer fit: the game makes them again before its menu, in 3 minutes, or about 25
with much other work on the Mac.

**Open:** two shaders are in no package. Their three pipelines are compiled once, in the first start. In sixteen minutes of the training and the
prologue two more were compiled.

### Frame time

The engine measures each frame, waits for its own limit (62 a second) and moves everything by the time measured. It shows 30 because it makes
its Direct3D device with a presentation interval of 2. The row Frame Rate changes this interval only (`games/mirrors/hooks.cpp`); no step of
the simulation is touched. Faith's speed and jump at 30 and 60: [settings-audit-mirrors.md](settings-audit-mirrors.md).

## 5. The settings menu (overlay)

The kit's menu. Of this game's own: Aspect Ratio (the engine's perspective for the world, its canvas for menus), Bloom (the strength in its
effect settings), Frame Rate, Ambient Occlusion. Every row and its proof: [settings-audit-mirrors.md](settings-audit-mirrors.md).

## 6. The installer

The installer puts sources on the player's Mac to compile (`tools/pack_kit.sh`), no compiled objects.

Measured from the disk image with a throwaway home (2026-12-27):

| Case | Result |
|---|---|
| A file that is no disc | refused, nothing left behind |
| New install | 426 seconds; 693 in another run |
| First start | 29,780 prepared pipelines opened in 526 ms, 3 compiled during play |
| Rebuild | 392 seconds, saves and settings unchanged byte for byte |
| Start after Rebuild | opened in 507 ms, none compiled during play |
| **Exit Game** in the settings menu | ended cleanly each time, no crash report |
| Remove, saves kept | the app is gone, the saves and settings are still there |
| Remove with saves | nothing left |

Also tried (2026-12-26): Rebuild and Remove are refused while the game runs; an install stopped after the compile step leaves only the installer's log.

The disk image holds no game data (`tools/publish_check.sh`, and a comparison of its files with the game's).

## Pitfalls

- Copy sources by content, not with their times: old objects stay otherwise.
- `sample` and lldb are no use on the running game; `kill -USR1` writes what every thread does into the log.
