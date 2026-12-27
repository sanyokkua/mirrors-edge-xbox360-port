# Settings audit

Status (2026-12-26, version 0.1.0).

One line per row of the settings menu (`engine/x360/host/rows.cpp`, `games/mirrors/game.cpp`). A row is `proven` when its effect was seen in this
game: a picture, a log line, a measurement. `host`: seen with the stand-in console of `tests/host_test.py` only. `open`: not tried.

| Page | Row | How proven | Status (2026-12-26) |
|---|---|---|---|
| Graphics | Display mode | not tried in this game | host |
| Graphics | VSync | the choice reaches the window's layer; tearing not looked at | host |
| Graphics | Aspect Ratio | the chapter Subway at 21:9: more of the street at the sides, nothing stretched. Menus use the same shape. Movies in other shapes not looked at | partly |
| Graphics | Resolution Scale | Subway drawn at 1x, 2x and 3x (up to 3840x2160); one recorded picture of it also at 5x | proven to 3x |
| Graphics | Anti-Aliasing | not tried | open |
| Graphics | Anisotropic Filtering | not tried | open |
| Graphics | Sharpening | not tried in this game | open |
| Graphics | Ambient Occlusion | one recorded picture of Subway, Off against Strong: the foot of the walls, crates and kerbs get darker, sky and open walls stay | proven |
| Graphics | Bloom | Subway, same place: at Off walls are deeper and keep their detail, at 200% white walls wash out | proven |
| Graphics | Picture Look, Brightness, Contrast, Gamma, Saturation, Warmth | the shared code's test | host |
| Graphics | Frame Rate | Subway, one run each: Faith's speed after 0.4, 0.8, 1.2 and 1.6 s is 439, 518, 567, 591 cm/s at 30 and 432, 514, 565, 590 at 60; a jump starts at 710 and 708 cm/s and tops at 5653 and 5656 | proven, to be repeated |
| Graphics | Show FPS, FPS Corner, FPS Size | not tried in this game | host |
| Sound | Master Volume | the value reaches the runtime | host |
| Sound | Mute | not tried in this game | open |
| Sound | Mute in Background | needs a real switch between apps with sound | open |
| Controls | Vibration | On: felt with a PS4 controller over Bluetooth; Off: the kit's tests, not seen in the game | partly |
| Controls | Stick Dead Zone, Trigger Dead Zone, Keyboard as Controller | the kit's tests; not seen in the game | open |

## Resolution Scale

The game's own picture is 1280x720. 1x is the default. Measured on an M1 Pro, full screen in front, Frame Rate 60, Anisotropic Filtering 16x, Ambient
Occlusion Strong, the start of Subway for 40 seconds without input (2026-12-26):

| Scale | Pictures a second | Pictures at 16.7 ms | World steps of one sixtieth | Graphics time, median and 90 of 100 |
|---|---|---|---|---|
| 1x | 60 | 1,221 of 1,228 | all 1,227 | 9.0 and 9.9 ms |
| 2x | 60 | 1,147 of 1,226; 76 more came 4 ms early or late | all 1,224 | 11.2 and 11.9 ms |
| 3x | 51 | 419 of 1,044 | 899 of 1,049 | 18.3 and 19.3 ms |

Walking through the office of chapter 1 at 2x, same settings, 90 seconds: 56 pictures a second, 264 of 4,127 world steps doubled, 49 a second in the
worst seconds. Graphics time 12.7 ms, 14.4 at most. In a slow second the graphics thread waits 9.7 ms a picture for the game's commands, in a smooth one 0: the
game's own work on the processor is the limit there, not the scale. 1x was not measured there.

In 16 minutes of the training and the prologue at 2x, same settings (2026-12-26), it showed 57.5 to 60 pictures a second from the fourth minute on; 2 pipelines compiled, 3 gaps in the sound.

The first roof of the prologue, Frame Rate 60, Anisotropic Filtering 16x, Ambient Occlusion Strong, no other work on the Mac (2026-12-25):

| Scale | World steps of exactly one sixtieth | Typical time a picture |
|---|---|---|
| 2x | 4,369 of 4,372 (the window was not visible: times on the screen not measured) | 16.2 ms |
| 3x | about 3 of 4; 47 pictures a second | 19.8 ms |

One recorded picture of Subway drawn again and again, Anisotropic Filtering 16x, no other work on the Mac (2026-12-25). 60 a second leaves 16.7 ms:

| Scale | Graphics time, Ambient Occlusion Off | Strong |
|---|---|---|
| 2x | 10.8 ms | 13.2 ms |
| 3x | 25.2 ms | 29.0 ms |

3x at 30 is smooth; 3x at 60 needs a faster Mac. 4x and 5x were not measured in play.

## Rows left out

| Row | Why |
|---|---|
| Motion Blur | the disc's own settings switch the engine's blur off; the smear while running is another effect |
| Frame Rate above 60 | the engine limits itself to 62, and its steps above 60 are not checked |
| Shadows | the engine's shadow map sizes were raised for a test: no visible change |
| Detail Distance, Reflections, Particles | no single value found that only makes them better |
| HDR | not looked at |
