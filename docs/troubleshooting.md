# Troubleshooting

## Installing

| Problem | What to do |
|---|---|
| macOS says the installer cannot be opened | Allow it once: see [macOS blocks the installer](#macos-blocks-the-installer) |
| macOS says the file is damaged | Delete it and download it again from [Releases](https://github.com/sanyokkua/mirrors-edge-xbox360-port/releases/latest) |
| Command Line Tools are missing | Open Terminal, type `xcode-select --install`, wait until it finishes, press **Try again** in the installer |
| The installer refuses your disc image | It must be a supported version: see "Supported discs" in the [game notes](games/mirrors.md#supported-discs) |
| Not enough disk space | Free the amount the installer asks for. Part of it is needed only while installing |
| "Preparing the graphics" takes very long | Wait. The installer prepares about 30,000 graphics programs (shaders), so that the game does not have to. It took 4 to 7 minutes on an M1 Pro; a busy Mac takes longer |
| The installation stops with an error | Press **Try again**. If it stops again, report it with the installer's log (below) |

### macOS blocks the installer

The installer is not checked by Apple, so macOS blocks it the first time. Do this only with a file from this project's
[Releases](https://github.com/sanyokkua/mirrors-edge-xbox360-port/releases/latest) page. The pictures are an example: your installer has another name.

1. Open the installer once and close the message with **Done**.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**. Click **Open Anyway** next to the installer's name.

   <img src="screenshots/macos/1-privacy-and-security.webp" width="480" alt="The Security section of Privacy & Security, with Open Anyway next to the blocked installer">

3. macOS asks once more. Click **Open Anyway**.

   <img src="screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

4. Confirm with Touch ID or your Mac password. The installer opens, and macOS does not ask for this copy again.

   <img src="screenshots/macos/3-touch-id-or-password.webp" width="260" alt="macOS asks for Touch ID or an administrator's password">

You do not need to change **Allow applications from**.

## Playing

| Problem | What to do |
|---|---|
| The game runs slowly | Lower **Resolution Scale** in the settings menu |
| The controller does nothing | Check it in the settings menu: **Controls > Test controller and keys** |
| The settings menu does not open with F1 | On a MacBook press **fn+F1**, or use **Cmd+,** |
| A setting made things worse | **Other > All settings > Reset to default** |
| "The game's files are not installed." | Open the installer and choose **Rebuild**, or choose your disc image again |

## Known issues

| What you see | When | What to do |
|---|---|---|
| Spoken lines are hard to hear, or missing | Over wind and music | Clear on the first roof and in the office of chapter 1; other places are not checked. Report the place if you notice it |
| No subtitles | The game has them off at first | Main menu, Options, Game Settings, Subtitles: On, then A to save |
| Fewer than 60 pictures a second | **Frame Rate** 60 at 3x or more, on an M1 Pro | Choose 2x, or **Frame Rate** 30 |
| About 50 pictures a second at times, also at 2x | **Frame Rate** 60 in busy places, such as the office in chapter 1, on an M1 Pro | **Frame Rate** 30; a lower scale is not expected to help |
| A short stop, once | Graphics that the installer did not prepare: three in the first start, few later | Nothing; each is ready at the next start |
| "Preparing the graphics for this Mac" at the start | At the first start after an update of macOS. After an installation only if the installer could not prepare the graphics | Wait; it is done once, before the menu. It took 3 minutes on an M1 Pro, and about 25 on the same Mac with much other work. The bar can stand still for minutes meanwhile. If you quit, it begins again at the next start |
| The game goes on behind the settings menu | Always | Pause the game first |
| Another version of the disc is refused | Only the USA version is supported | Use a USA disc |

**Not tested:**

- playing the story from start to end;
- time trials, speed runs and online boards;
- unplugging the controller while playing;
- movies in other picture shapes;
- 4x and 5x while playing.

## Logs and reports

1. Write down what you did, what you expected and what happened.
2. Open the logs: settings menu, **Other > Logs**. The game's log is `mirrors.log`; earlier runs end in `.1` to `.5`. The
   installer writes a file named `install-` with the date and time.
3. Open an [issue](https://github.com/sanyokkua/mirrors-edge-xbox360-port/issues) with the port's version, your Mac, the macOS
   version, a screenshot and the log.

Read the log before you attach it: it can contain folder names of your Mac. Never attach game files.
