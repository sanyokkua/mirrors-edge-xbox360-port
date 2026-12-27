# Where this port's code comes from

This port starts from no other port. Its basis is the porting kit's shared code (`kit.lock` lists the files), the kit's recompiler
(XenonRecomp, MIT), maintained libraries ([THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)) and new code written for this port.

Another recompilation of this disc exists under the GPL-3.0. Its source was not opened, and nothing here comes from it. Licensed or leaked
source of the Unreal Engine was not searched, opened or used.

What the port knows of the game was measured on the player's disc, read in the translated program, or taken from the public pages
listed in [RESEARCH-mirrors.md](RESEARCH-mirrors.md), section 4.

| Code | Written by | From |
|---|---|---|
| `engine/x360/` | the porting kit | [engine/x360/PROVENANCE.md](../engine/x360/PROVENANCE.md) |
| `games/mirrors/` | this project | the disc's packages, the program's own analysis |
| `tools/recomp/xenonrecomp/` | XenonRecomp (MIT) with our changes | its disassembler is GPL-2.0-or-later: a build tool, not in the game |
| `overlay/`, `installer/`, `mac/`, `tools/` | the porting kit | own code; Dear ImGui and Roboto as noted |
| `third_party/ffmpeg/` | FFmpeg (LGPL-2.1-or-later) with a patch | the official release archive |

`kit.lock` names the kit's commit and every file that came from it. Keep this page current: a new file whose facts come from elsewhere
gets a line here.
