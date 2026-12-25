# Changelog

What the modern build changes from the retail game: _Tron 2.0_ (USA),
Update 2, version 1.030.

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
covers each change in detail, under its item id (APPS-1, EN-44 and so
on). [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) describes the retail
bugs.

There is no tagged release yet. The pre-release `nightly` has the modern
build of the latest `master`.

## The modern build, compared with retail

### Launcher and settings

- **`Tron.exe` starts the game at once.** The launcher is
  `TronLauncher.exe`. (APPS-1)
- **The launcher stays open until the game stops**, so that Steam's
  overlay and Remote Play continue to work. (APPS-2)
- **No registry and no APPDATA.** The launcher, the game and the
  dedicated server keep their settings in `tron20.ini` in the game
  directory. The game directory is the install: no disc check and no
  setup values are necessary. (APPS-3)
- **32-bit colour by default.** (CL-35)

### Display

- **Widescreen.** The view gets wider on a wide screen (Hor+), and the
  menus and the HUD keep their shape at all screen shapes. (EN-30, CL-30)
- **Window modes**: full screen, a window, or a borderless window at the
  desktop's resolution. (EN-31, EN-32, CL-31)
- **Field of view**, 60 to 120 degrees. (CL-33)
- **4:3 cinematics**: an option puts black sides beside the cut-scenes on
  a wide screen. (CL-32)
- **Antialiasing up to 8x and anisotropic filtering up to 16x.** Retail
  never switched anisotropic filtering on. (EN-33, EN-34, CL-34)
- **The screen glow keeps its shape** on a wide screen. (CL-36)

### Frame rate

- **Frame rates above 60**, with a limit of 60, 120, 144, 240 (the
  default) or none, in single player and multiplayer. (EN-40, EN-44)
- **Physics and animation do not change with the frame rate**: the
  player's speed, the light cycles, pushes, water and particles.
  (EN-45)

### Input

- **Raw mouse input**, with no pointer acceleration. (EN-24)
- **Controller support through XInput**: the sticks, a default layout,
  the menus, the cut-scenes, the light cycle and the subroutine screen
  with the controller, and a Controller screen in the options. (CL-20 to
  CL-26)

### Console

- **The developer console**: the key to the left of `1`, or Shift+Esc.
  (EN-70)
- **New commands**: `Map` loads a world by its name, and `UnlockCycles`
  unlocks the light-cycle colours, maps and power-ups. (CL-50, CL-51)
- **The cheat codes after `mpskillz` work.** (GAME-150)

### Sound, music and movies

- **Open-source middleware.** The movies play with our Bink player on
  FFmpeg, and `SndDrv.dll` decodes MP3 itself. (X-1, X-2)
- **Music under Wine and Proton**, with a music player of our own where
  DirectMusic does not start. (X-3)

### Multiplayer

- **Internet play through 333networks**, with no version check and no
  CD-key check. (GS-1 to GS-4)
- **Player names and chat are not format strings** (CVE-2004-1500), and a
  long chat line or console line no longer overruns a buffer. (EN-84,
  GAME-151, GAME-152, APPS-5)

### Bug fixes

- **160 retail bugs are fixed**: crashes, wrong results and leaks in the
  engine, the game DLLs, the launcher and the dedicated server.
  [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) lists each one.
