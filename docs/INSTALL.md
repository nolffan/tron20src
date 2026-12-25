# Installing and playing

This file tells how to install the game from an archive of this project,
and how to play it. To build the game yourself, see
[`BUILDING.md`](BUILDING.md).

## What to download

The releases on GitHub have the modern build's public archives:

| File | What it is |
|---|---|
| `tron20src-<version>.tar.gz` | **Use this file**: Tron 2.0 (USA, Update 2, v1.030) built from source, the modern build. |
| `tron20src-debug-<version>.tar.gz` | The same build with debug information (`.pdb` and `.map` files). Use it to report bugs. |

The pre-release `nightly` has the same two archives of the latest
`master`. It has no tests other than the automatic builds.

**These files contain no game data from the discs.** They contain the
binaries that this project builds from source, the data of the free
Update 2 (v1.030: `tron20src.rez` and the update's readme), the licences
of the open-source code in them, and the install scripts. The install
scripts copy the rest of the game's data from your own copies of the two
discs.

## What you need

Your own images of the two discs of Tron 2.0 (USA): redump's `Tron 2.0
(USA) (Disc 1)` and `Tron 2.0 (USA) (Disc 2)`, as a plain `.iso`, a raw
`.bin` with its `.cue`, or a `.zip` of one. You do not need the update:
its data is in the archive.

## Install

**This is the whole game, not a patch.** Unpack the archive into a new,
empty directory and run the install script in that directory. To
upgrade, unpack a new release over your installed game (`tar xzf
<archive> --strip-components=1 -C <game directory>`). You do not have to
run the install script again. `sha256sum -c SHA256SUMS` in the game
directory checks the install.

Each archive has the run scripts ("Linux", below) and the install
scripts. The install scripts copy the game's data and the third-party runtime
(Bink, the Microsoft C, C++ and MFC runtime) out of the player's own
images of the two discs. They need no update: Update 2's data is in the
archive. They read only
byte ranges of those files, which three committed lists give
(`build/retail-files.txt`; `build/retail-ways.txt`, from
`build/retailways.py`; `build/retail-ranges.txt`). They do not run
anything from the discs. They check the SHA-256 of each file that they
write. Then the directory is the game directory as it was built, byte for
byte. The scripts need:

- Linux: bash, python3 and GNU coreutils;
- Windows: Windows PowerShell 5.1 (Windows 10 and 11 have it);
- macOS: the Perl that macOS has (`/usr/bin/perl`), for CrossOver or
  another Wine.

To install an archive on Linux:

```sh
mkdir tron20 && tar -C tron20 --strip-components=1 -xzf <archive>.tar.gz
cd tron20 && ./linux-install.sh <disc 1 image> <disc 2 image>
sha256sum -c SHA256SUMS
```

(Without arguments, the script looks for the files in its directory and
the directory above it.) On Windows, drop the two files onto
`windows-install.bat`. The legacy build's script also writes the registry
values that the retail launcher reads. On a Mac, double-click
`mac-install.command` with the two files in its folder (or give them to
it in Terminal). Then play the game with CrossOver or another Wine: the
modern build's `Tron.exe`, or, for the legacy build, `Lithtech.exe
-cmdfile tron20cmds.txt` (its `Tron.exe` is the retail launcher, which
wants the retail setup's registry values and disc 1 in a drive).
`mac-install.command` is tested with Perl on Linux (the same files as
`linux-install.sh`), but not yet on a Mac.

## Linux

There is no native Linux build. The game is a Windows program: use Wine
or Proton.

The run scripts are in the game directory and in both archives
(`build/game-scripts/`; `build/all.sh` puts them there). Each prints its
usage with `--help`. They need Wine (with 32-bit support).

- `./linux-run.sh [arguments]` starts the game through `Tron.exe`. In the
  modern build, `Tron.exe` starts the game at once and stays until the
  game stops (Steam's overlay and Remote Play need that:
  [`MODERN.md`](MODERN.md) APPS-1, APPS-2); `./linux-run.sh --launcher` opens
  `TronLauncher.exe`. In the legacy build, `Tron.exe` is the retail
  launcher: click Play. The first run asks for the detail setting. The
  arguments go to the engine, for example `++windowed 0` (full screen),
  `+DisableSound 1`, `+join <address>:27888 +gametype DiscArena`
  ([`CONSOLE.md`](CONSOLE.md), "The command line").
- `./linux-server.sh [--config <name>] [--headless] [arguments]` runs the
  dedicated server, `TRONSrv.exe`, on a server configuration
  (`ServerData/<name>.txt`, which the game's Host screens write). The
  default is `ServerData/server.txt`, which it writes if it is not there
  (Disc Arena, five worlds, port 27888; LAN only in the legacy build, an
  Internet game on 333networks in the modern build). With no display it runs under
  `xvfb-run`. Its console is in `tronsrv.log`.

The scripts use their own Wine prefix, `~/.wine-tron20` (headless
server: `~/.wine-tron20-server`; `WINEPREFIX` changes it), so your own
prefix is left alone. The modern build needs nothing in the prefix: its
settings are in `tron20.ini` in the game directory. For the legacy build,
the scripts write the registry values of the retail setup and Update 2
(with `tron20src.rez` in the place of the update's archives),
and `linux-run.sh` also gives the retail launcher a CD-ROM drive with an
empty `TRON.EXE` (the launcher only looks for that file; the data is in
the game directory). On a fresh install of the modern build (no
`display.cfg`), `linux-run.sh` starts the game in a borderless window at
the desktop's resolution, and on a Steam Deck (`SteamDeck=1`) full screen
at 1280x800; later runs keep what Options > Display sets. The legacy
build starts in a window (`++windowed 1`; its Display has no window
mode). Under Wine and Proton the modern build plays the music with its
own player ([`MODERN.md`](MODERN.md) X-3); the legacy build has no music
there. `make scripttest` tests the scripts in the build
container: the game from a fresh prefix to its main menu, the headless
server, and a client that joins it. Not tested there: a real Linux
desktop (a window manager, XRandR modes, sound), a Steam Deck, and Steam
or Proton (with Proton, add `Tron.exe` to Steam: the script is not used).


## Windows

Unpack the archive. Drop the two disc images onto `windows-install.bat`,
or put them in the game folder and double-click `windows-install.bat`.
Then start `Tron.exe` (or the launcher, `TronLauncher.exe`). Windows has
had less testing than Wine.

## Where things are

The modern build writes nothing to the registry or to APPDATA. All of
its files are in the game directory
([`MODERN.md`](MODERN.md) APPS-3):

| File | What it holds |
|---|---|
| `tron20.ini` | the settings of the launcher, the game and the dedicated server |
| `autoexec.cfg` | the console variables that are saved |
| `display.cfg` | the display settings |
| `Save/` | the saved games |
| `Profiles/` | the player profiles |
| `ServerData/` | the dedicated server's configurations (the Host screens write them) |

## Console and cheats

The modern build opens the console with the key to the left of `1`, or
with Shift+Esc. [`CONSOLE.md`](CONSOLE.md) lists its commands, the cheat
codes and the command line. [`VARIABLES.md`](VARIABLES.md) lists the
console variables.

## Multiplayer

The modern build finds Internet games through 333networks (333networks.com), a
community replacement of GameSpy's servers. It does not check for
updates or a CD key ([`MODERN.md`](MODERN.md) GS-1 to GS-4). `MasterDomain`
changes the master server ([`VARIABLES.md`](VARIABLES.md)). LAN games work
as in retail.
