# Player guide

How to use the port after it is installed. Installing: [README](../README.md#install). Something does not work:
[Troubleshooting](troubleshooting.md).

## Controls

A controller works as on the Xbox 360. Connect it before or while you play.

| Controller (Xbox / PlayStation) | In the game |
|---|---|
| Left stick | run |
| Right stick | look |
| **LB** (L1) | up: jump, climb |
| Left trigger (L2) | down: crouch, slide, roll |
| **RB** (R1) | turn around |
| Right trigger (R2) | attack, fire |
| **A** (Cross) | use, accept |
| **B** (Circle) | look at the goal, back |
| **X** (Square) | reaction time |
| **Y** (Triangle) | disarm, drop the weapon |
| Right stick click | aim closer |
| Left stick click | the game's left stick click |
| D-pad | the game's D-pad |
| **Start** (Options) | pause |
| **Back** (Share) | objectives, skip a scene |

The keyboard works when no controller is connected. You can change this under **Controls** in the settings menu.

| Key | In the game |
|---|---|
| W, A, S, D | run (left stick) |
| I, J, K, L | look (right stick) |
| Space | jump, climb (**LB**) |
| Left Shift | crouch, slide, roll (left trigger) |
| Q | turn around (**RB**) |
| F | attack, fire (right trigger) |
| E, Return, keypad Enter | use, accept (**A**) |
| Escape, Backspace | look at the goal, back (**B**) |
| C | reaction time (**X**) |
| R | disarm, drop the weapon (**Y**) |
| V | aim closer (right stick click) |
| Z | left stick click |
| Arrow keys | D-pad |
| P | pause (**Start**) |
| Tab | objectives, skip a scene (**Back**) |

To change a key, open the settings menu, choose **Controls**, pick the control, then press the new key. There is no mouse look.

## Settings menu

| | Controller | Keyboard and mouse |
|---|---|---|
| Open and close | **Back + Start** (Share + Options) | **F1** (**fn+F1** on a MacBook) or **Cmd+,** |
| Choose a section | up / down, then **A** | arrows, then Return, or the mouse |
| Choose a setting | up / down | arrows, or the mouse |
| Change it | left / right | arrows, or click the arrows |
| Go back | **B** | Esc |
| Jump to the sections | **LB** (L1) | Q |
| Jump to **Exit Game** and **Close Menu** | **RB** (R1) | E |

The game gets no input while the menu is open. The game does not pause: pause it first.

The choices rise from left to right; **Off** or the original stands first. Defaults are in **bold**.

| Section | Setting | Choices | What it does |
|---|---|---|---|
| Graphics | Display mode | Window, **Full Screen** | window or whole screen; Cmd+F switches too |
| Graphics | VSync | Off, **On** | shows a picture only when the screen is ready |
| Graphics | Aspect Ratio | **16:9 (Original)**, Screen, 16:10, 21:9, 32:9 | the shape of the picture; see below |
| Graphics | Resolution Scale | **1x**, 2x, 3x, 4x, 5x | draws the game with more detail; needs a restart |
| Graphics | Anti-Aliasing | **Original**, 2x, 4x | smoother edges; needs a restart. 4x can look the same as 2x |
| Graphics | Anisotropic Filtering | **Original**, 2x, 4x, 8x, 16x | sharper surfaces seen at a slant |
| Graphics | Sharpening | **Off (Original)**, 25%, 50%, 75%, 100% | crisper outlines and small text |
| Graphics | Ambient Occlusion | **Off**, Light, Strong | darkens corners and the foot of walls; the Xbox 360 did not have it |
| Graphics | Bloom | Off, 50%, **100% (Original)**, 150%, 200% | the glow of bright walls and sky |
| Graphics | Picture Look | **Original**, Warm, Cool, Classic, Vivid, Black and White | ready-made colors |
| Graphics | Brightness | -50 to +50, **+0** | lighter or darker |
| Graphics | Contrast | 50% to 150%, **100%** | difference between light and dark |
| Graphics | Gamma | 50% to 200%, **100%** | brightness of the middle tones |
| Graphics | Saturation | 0% to 200%, **100%** | how strong the colors are |
| Graphics | Warmth | -100 to +100, **+0** | towards blue or orange |
| Graphics | Frame Rate | **30 (Original)**, 60 | pictures a second; the game runs at the same speed |
| Graphics | Show FPS | **Off**, On | pictures a second, and the slowest one in milliseconds |
| Graphics | FPS Corner | **Top left**, Top right, Bottom left, Bottom right | where these numbers stand |
| Graphics | FPS Size | Small, **Medium**, Large | how big these numbers are |
| Sound | Master Volume | 0% to **100%** | volume of the whole game |
| Sound | Mute | **Off**, On | no sound; the volume you chose stays |
| Sound | Mute in Background | **Off**, On | silence while another app is in front |
| Controls | Test controller and keys | Start test | shows what the game receives; hold **B** or press Esc to end it |
| Controls | Vibration | Off, **On** | rumble of the controller |
| Controls | Stick Dead Zone | **Original**, 5% to 25% | ignores small stick movements |
| Controls | Trigger Dead Zone | **Original**, 5% to 25% | ignores the first bit of both triggers |
| Controls | Keyboard as Controller | Off, **Without a controller**, With the first controller, As one more controller | when the keyboard plays: only without a controller, together with the first one for player 1, or as the next player |
| Controls | Keyboard keys | Reset to default | puts every key back to its default |
| Other | Game files, Saves, Logs | Open | opens the folder in Finder, behind the game |
| Other | About | - | the port's version, license and credits |
| Other | All settings | Reset to default | puts every setting and key back to its default |

**Subtitles** are a setting of the game itself, off at first: main menu, **Options**, **Game Settings**, **Subtitles**. Choose On,
then save with A.

## Picture and speed

**Resolution Scale** draws the game with more detail than the original. Above the best step for your display you gain little,
and a slower Mac can lose speed.

| Scale | Picture size |
|---|---|
| 1x (original) | 1280×720 |
| 2x | 2560×1440 |
| 3x | 3840×2160 |
| 4x | 5120×2880 |
| 5x | 6400×3600 |

**Aspect Ratio** other than 16:9 shows more of the city instead of stretching it. Menus stay in the middle. A shape other than
your screen's has black bars.

Measured on a Mac with an M1 Pro, full screen, **Frame Rate** 60, 16x filtering, **Ambient Occlusion** Strong, at the start of the chapter Subway:

| Resolution Scale | Result |
|---|---|
| 1x | 60 pictures a second |
| 2x | 60 pictures a second; some come 4 ms early or late |
| 3x | about 51, unevenly |
| 4x, 5x | not measured |

In 16 minutes of the training and the prologue at 2x, it showed 57.5 to 60 pictures a second from the fourth minute on.

At 3x, choose **Frame Rate** 30.

**First start.** The installer has prepared the game's graphics (shaders), so the first start is as quick as every other. After an update of macOS
the game prepares them again, once, before its menu: 3 minutes on an M1 Pro, longer on a busy Mac. A bar shows how far it is.

## Saving and quitting

The game saves by itself at certain points, into the folder `saves/`. To quit, choose **Exit Game** in the settings menu, press
**Cmd+Q** or close the window. Progress after your last save is lost.

## Files and folders

The installer accepts a disc image (`.iso`, `.xiso`) or a folder with the disc's files. Before installing you can change where the
app, the game files, the saves and the logs go. **Stop…** during the installation removes what was written.

Everything is in `~/Library/Application Support/Mirror's Edge/`, unless you chose other places in the installer. In Finder:
**Go > Go to Folder**. The settings menu opens the game files, saves and logs too (**Other**).

| Folder | What is inside |
|---|---|
| `saves/` | your saves. Copy this folder to back them up |
| `player/` | `settings.ini`, the choices of the settings menu |
| `game/` | the files from your disc |
| `logs/` | logs of the game and the installer |
| `cache/` | prepared graphics (shaders); made again at the next start when missing |
| `install.json`, `paths.ini` | where everything was installed. **Rebuild** and **Remove** need them: do not delete them |

## Update and remove

**Update:** download the new installer, open it and choose **Rebuild**. It does not ask for the disc again. Saves and settings
stay. An installer of the same version shows **Reinstall** instead.

**Remove:** open the installer and choose **Remove**. Your saves and settings stay unless you tick
**Also delete my saves and settings**.

After installing you can delete the `.dmg` file and the installer. Keep your disc image: a new installation needs it. Download the installer again to update or remove
the game.
