# Console variables

This file lists the console variables of the modern build: what each one
does and its default. Commands, the cheat codes and the command line are
in [`CONSOLE.md`](CONSOLE.md). [`MODERN.md`](MODERN.md), "Console
variables", gives more detail and the item that added each variable.

## How variables work

- **Setting one.** Type `Name value` in the console, put the same line in
  `autoexec.cfg` (beside the executable), or give `+Name value` on the
  command line.
- **Names are not case-sensitive.** `MaxFPS` and `maxfps` are the same
  variable.
- **The menus.** Options > Display, Performance and Controls set many of
  these variables. The table names the menu item where there is one.

## Modern build

| Variable | Default | What it does |
|---|---|---|
| `MaxFPS` | 240 | Retail's variable, now used: the maximum frames each second; 0 is no limit, 1000 at most. Also in multiplayer. Options > Display > "Frame Rate Limit" (60, 120, 144, 240, None). |
| `FovX`, `FovY` | 90, 78 | The field of view in play, in degrees, for a 4:3 screen. The engine makes it wider on a wider screen. Options > Display > "Field of view" sets `FovX` (60 to 120). |
| `Windowed` | (engine) | 0 full screen, 1 a window. Options > Display > "Window mode". |
| `WindowMode` | 0 | With `Windowed 1`: 1 a window with a frame, 2 a borderless window over the desktop at the desktop's resolution. |
| `AntiAliasFSOverSample` | 0 | The antialiasing samples: 0, 2, 4, 8. Options > Display > "Antialiasing". |
| `Anisotropic` | 0 | The anisotropic filtering: 0 (off), 2, 4, 8, 16. Options > Performance. |
| `RestrictCinematicsTo4x3` | 0 | 1: on a screen wider than 4:3, black sides during cut-scenes. The old name, `Cinematics43`, is read when this variable is not set. |
| `ScreenGlowAspect` | 1 | The shape of the screen glow on a wide screen: 1 as on a 4:3 screen; 0 as retail (stretched); 2 as 1 with a square texture. |
| `MusicPlayer` | 0 | 0 DirectMusic, and the modern music player when DirectMusic does not start (Wine, Proton); 1 always the modern player; 2 only DirectMusic. |
| `MasterDomain` | `333networks.com` | The domain of the master server and the Internet server list. |
| `RawMouse` | 1 | 0: the mouse from DirectInput, not from raw input. |
| `JoystickDisable` | 0 | 1 disables the controller. |
| `PadLookSpeed` | 1 | The right stick's turn rate (Options > Controls > Controller: "Look speed"). |
| `PadLookCurve` | 2 | The right stick's response curve (1 is linear). |
| `PadInvertY` | 0 | 1: the right stick's up looks down. |
| `PadLookDeadZone` | 0.15 | The right stick's dead zone (0 to 0.9). |
| `PadMoveDeadZone` | 0.2 | The left stick's dead zone (0 to 0.9). |
| `FrameTimeLog` | 0 | Writes each frame of this many milliseconds or more, with its parts, and a summary each ten seconds, to `frametime.log`. 0 is off. |
| `PosLog` | 0 | 1: writes your position each frame to `poslog.txt` (and the light cycles' positions to `lcpos.txt`). For tests. |
| `ConsoleEnable` | 1 | 0 keeps the console closed. |
| `ConsoleFont` | (empty) | A font file of the game for the console. Empty: `Interface\Fonts\TRON_CONSOLE11.ffb`. |
| `ConsoleFontSize` | 0 | The console's letter height in pixels (10 to 96). 0: a 45th of the screen's height, a whole multiple of 12. |
| `ConsoleLeft`, `ConsoleTop`, `ConsoleRight`, `ConsoleBottom` | -1, -1, -1, -2 | The console's rectangle. A negative value -n puts the edge at a nth of the screen. The default is the top half. |

## All builds

Some variables of all builds that you can give on the command line:
`DisableSound 1`, `DisableMusic 1`, `DisableMovies 1` (no logo movies at
the start), `DisableJoystick 1`, `ScreenWidth`, `ScreenHeight`,
`ErrorLog 1`.
