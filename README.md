<h1 align="center">
    Posture Reminder
</h1>

<p align="center">
    A tiny tray app that flashes a short text on your screen every few minutes, so you sit up straight.
</p>

<p align="right">
    <img alt="Version" src="https://img.shields.io/badge/Version-0.11.1-06b4ba" />
    <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-243746" />
    <img alt="Qt 6" src="https://img.shields.io/badge/Qt-6.5%2B-41cd52" />
</p>

------------------------------------------------------------------------------------------

## Features

- outlined text at the position you choose, on every screen or only the primary one
- never interrupts: it doesn't take the keyboard focus, and clicks go through it
- light: no measurable CPU use between reminders, 20-35 MB of memory (Windows 10)
- lives in the tray; the settings window opens from there

------------------------------------------------------------------------------------------

## Usage

Start the app. The settings open until you save them once; after that only the tray icon shows. If Windows hides it, look behind the `^` next to the clock.

| Tray | |
|---|---|
| hover | time of the next reminder |
| double-click | open the settings |
| right-click > **Active** | turn reminders off (grey icon) and on, until you quit |
| **Show now** | flash the text right away |
| **Settings** | text, timer, position, font, colors |
| **Start at login** | start the app when you log in; also in the settings |
| **Quit** | stop the app |

In the settings, **Preview** shows the text with the values you see, without saving them. **Save** applies them and restarts the timer.

### Settings

| Setting | Default | Meaning |
|---|---|---|
| text | `Dik dur!` | may have several lines; empty shows nothing |
| every | 8 min | time between reminders |
| for | 1 s | how long the text stays; at most half the time between reminders |
| position | bottom | corner, edge or center of the screen |
| right / up | 0 / 160 px | distance from that position; negative goes left / down |
| every screen | on | off: primary screen only |
| font | Linux Libertine G, 72 pt, bold | if the font isn't installed, the system picks another one |
| color, outline | white, 2 px black | the outline keeps the text readable on any background |
| start at login | off | start the app when you log in |
| start reminders automatically | on | off: the app opens with a grey icon, and reminders wait until you tick **Active** in the tray |

They are saved in `settings.ini`, except **start at login**, which the system keeps:

| System | Folder |
|---|---|
| Windows | `%LOCALAPPDATA%\posture-reminder` |
| macOS | `~/Library/Preferences/posture-reminder` |
| Linux | `~/.config/posture-reminder` |

------------------------------------------------------------------------------------------

## Systems

| System | Status |
|---|---|
| Windows 10 | tested |
| Linux | not tested yet; on Wayland it runs through XWayland, because Wayland doesn't let an app place its windows. GNOME shows tray icons only with an extension such as AppIndicator |
| macOS | not tested yet |

Without a tray, the app opens its settings window; closing that window quits.

------------------------------------------------------------------------------------------

## Build

```bash
python scripts/tasks.py --test        # build and test
python scripts/tasks.py --run         # build and start
python scripts/tasks.py --installer   # portable copy and installer in dist/
```

What to install first, releases and the website: [docs/building.md](docs/building.md).

## License

See [LICENSE](LICENSE).
