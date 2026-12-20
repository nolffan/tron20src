# Building

`make` is the whole build. This file tells what it needs, what it does,
and what the other targets do. `make help` lists every target and
variable.

## What you need

* **Linux with Docker.** The compilers are Win32 programs. They run under
  Wine in a container. The host needs nothing else.
* **The submodules**: `git submodule update --init` (or clone with
  `--recurse-submodules`).
  * `ext/toolchains/`, the compilers (`ext/toolchains/README.md`).
  * `ext/tools/`, the build's helpers and the reconstruction tools and
    guides.
  * `ext/lithtools/`, our LithTech tools. Its `lithrez` packs Update 2's
    data (`assets/`) into the game directory's `tron20src.rez`.
  * `ext/ffmpeg`, FFmpeg n8.1.3, for `make modern` only: the modern
    build's Bink player uses it (`build/ext.sh`,
    [`LICENSE_NOTES.md`](LICENSE_NOTES.md)).
* **Your own copy of the game**, as follows.

Bring your own discs. The build takes the retail game's binaries and data
from your own copy of Tron 2.0 (USA) and its Update 2 (v1.030). Put these
three files in `isos/` at the root of the repository (a hard link is good:
`ln <file> isos/`), or set `TRON20SRC_ISOS=<directory>`:

| What | Redump name of the image | Recognised by |
|---|---|---|
| disc 1 | `Tron 2.0 (USA) (Disc 1)` | volume label `TRON`, 333178 blocks |
| disc 2 | `Tron 2.0 (USA) (Disc 2)` | volume label `TRON`, 139556 blocks |
| Update 2, v1.030, the "complete" update | `tron-update_v1x2_complete.exe` | 32479660 bytes, its SHA-256 |

A disc image can be a `.iso`, a `.bin` with its `.cue`, or a `.zip` that
holds one of them. The update can be the `.exe` or a `.zip` that holds it.
`make retail` (every build does it first) installs the game from these
files once, into `out/retail/tron2-usa-1.030/` (`build/discs.py`), and
checks each file against `build/retail-files.txt`. This list holds only
the path, size, SHA-256 and place of each file, and no game data. Any
correct copy of the discs works. Without the files, `make` stops and tells
you what to supply.

The game directory takes only the discs' files from that install. Update
2's data is in this repository (`assets/rez/`, `assets/game/`: see
`assets/README.md`), and the build packs it into `tron20src.rez`, which
the game loads where the update's own archives were. The update's binaries
are built from source. The build needs the update only as the reference
that `make progress` and `make art-check` compare with. So a public
archive installs from the two discs alone ("The archives", below).

## Targets

```sh
make            # the game, from our binaries and the retail data, in out/tron20-legacy-release/
make debug      # the same with symbols (.pdb, .map), in out/tron20-legacy-debug/
make modern     # the modern build (TRON20SRC_MODERN, docs/MODERN.md), in out/tron20-modern-release/
make modern-debug  # both, in out/tron20-modern-debug/
make test       # run it under Xvfb and Wine to the main menu (out/play/test/shot.png); TEST_SCRIPT=<script>: its world and input
make tests      # the scripted tests: menus, a level, saving and loading, a quick load with the weapon chooser open, a race, the intro (the models are lit), the disc thrown and recalled
make launchertest  # the launcher, Tron.exe: its dialogs, then Play to the main menu
make portabletest  # the modern build: no registry or APPDATA use, the launcher waits for the game
make mp3acmtest # the modern SndDrv.dll's MP3 codec on every MP3 file of Sound.rez
make mptest     # multiplayer: the dedicated server and two clients (some minutes)
make scripttest SCRIPTTEST_GAME=<dir>  # linux-run.sh and linux-server.sh in an installed public archive
make sweep      # every single-player world for a minute each (slow); out/play/sweep-summary.txt
make package    # the archives of a game directory again (PACKAGE_GAME=<dir>): below
make reference  # the retail binaries and their function tables, in out/reference/
make progress   # score the build against them
make help       # everything else
```

## What `make` does

`make` (`build/all.sh`) puts every binary that we build into the game
directory: the engine (`Lithtech.exe`, `server.dll`, `SndDrv.dll`,
`ltmsg.dll`), the launcher (`Tron.exe`), the dedicated server
(`TRONSrv.exe`), and the game DLLs (`CShell.dll`, `Object.lto`,
`ClientFx.fxd`, `CRes.dll`, `SRes.dll`) in `custom/`, last in the rez stack
(`tron20cmds.txt`). The data is the retail game's: hard links to its
`.rez` archives and movies, and copies of the three archives that hold the
retail game DLLs, with those DLLs set to zeros and their names changed
(`build/rezhide.py`), so that the retail launcher's rez order also gives
the engine our DLLs. The only retail binaries
are the third-party runtime that we have no source for: Bink
(`binkw32.dll`) and the Microsoft C, C++ and MFC runtime. The modern build
has our own `binkw32.dll` (a Bink player on FFmpeg) in place of RAD's, and
its `SndDrv.dll` decodes MP3 itself, and its engine plays the music
itself where DirectMusic does not start, as under Wine and Proton
([`MODERN.md`](MODERN.md), X-1 to X-3). The last step
lists every executable file with its origin, and stops the build if one is
not ours or third-party. On Linux, start the game with `./linux-run.sh` in
that directory ([`INSTALL.md`](INSTALL.md), "Linux"). Or start it with
`wine Lithtech.exe -cmdfile tron20cmds.txt` in that directory, or with the
launcher, `Tron.exe`, which reads the registry values of the game's setup
(`HKLM\SOFTWARE\Monolith Productions\Tron 2.0\1.0`: `InstallDir`,
`UpdateNum 1` and `UpdateCommandLine0 -rez tron20src.rez`, as
`build/launchertest.sh` writes them) and wants disc 1 in a drive, as retail's does. The modern build's
launcher (`TronLauncher.exe`, and `Tron.exe`, which starts the game at
once) needs neither: the game directory is the install, and the launcher,
the game and the dedicated server keep their settings in `tron20.ini`
beside the executables ([`MODERN.md`](MODERN.md) APPS-3).

## Variant builds: debug and modern

`build/variant.sh` makes `make debug`, `make modern` and `make
modern-debug`, each in a tree of its own. [`MODERN.md`](MODERN.md), "The
builds", gives the defines, the game directories and the disk space of
each. [`RETAIL_BUGS.md`](RETAIL_BUGS.md) lists the retail bugs that the
modern build fixes.

## The multiplayer test

`make mptest` (`build/mptest.sh`) runs a multiplayer game on the loopback:
`MPTEST_MODE=dedicated` (the default: `TRONSrv.exe` hosts, two clients
join) or `listen` (client 1 hosts from the multiplayer menu, client 2
joins), and `MPTEST_TYPE=arena` (Disc Arena, the default), `tourn` (Disc
Tournament) or `lc` (Light Cycles). Each program has its own Xvfb display
and Wine prefix. The results are in `out/play/<game>-mp-<mode>-<type>/`.
With the modern build, `MPTEST_MASTER=local` runs a local stand-in for
the master server (`build/gamespy.py`), and client 2 joins through the
Internet server list ([`MODERN.md`](MODERN.md) GS-1 to GS-4).
It is slow, so `make tests` does not run it.

## The archives: private and public

Each build (`make`, `make debug`, `make modern`, `make modern-debug`)
packages its game directory last (`build/package.sh`; `make package
PACKAGE_GAME=<dir>` does it again):

| Archive | What it holds | For |
|---|---|---|
| `out/<name>-private.tar.gz` | the game directory as it was built (`MANIFEST.txt`), with the retail game's data | your own machines only. Do not give it to other persons |
| `out/<name>-public.tar.gz` | only what this project builds (and the `.pdb` and `.map` files of a debug build), Update 2's data (`tron20src.rez` and the update's readme: `assets/README.md`), `LICENSE_NOTES.md` and `licenses/` (FFmpeg's LGPL-2.1, minimp3's CC0, the GameSpy SDK's licence), `MANIFEST.txt`, `SHA256SUMS`, the run scripts `linux-run.sh` and `linux-server.sh`, and the install scripts `linux-install.sh`, `windows-install.bat` and `mac-install.command` | other persons |

An archive holds only the files that the game directory's `MANIFEST.txt`
names: never the files that the game, the server, the launcher or a test
wrote into the directory when it ran (saves, profiles, settings, server
data, the ban list `bl.dat`, logs). So you can package a directory that
you played in, and each archive is a fresh install. (The tests do not
write into a game directory: each run has a directory of its own,
`build/rundir.py`.)

The install scripts and the run scripts are described in
[`INSTALL.md`](INSTALL.md).

The archives are reproducible. The files are in name order, every time is
2000-01-01 00:00 UTC (`TRON20SRC_EPOCH`), the owner is 0:0 without names,
and gzip stores no name or time. The link time in each binary (and the
signature of its `.pdb`, and the time in its `.map`) is set to the same
time (`build/pestamp.py`). Thus a build without the retail game makes the
same public archive, byte for byte. `build/pubcheck.py` checks each public
archive before it is written: no file may be a file of the retail game, or
an entry of one of its `.rez` archives (by SHA-256), each file must be one
that the build makes, and no file may contain a home directory, or the
user or host name of the machine that built it.

## Without the retail game: the CI build

`make NODISCS=1 compile` compiles and links every binary without the
retail game. The binaries are the same as with it: the only retail data
that they contain is the art of the launcher, the dedicated server and
`CRes.dll`, which is committed in `assets/art/` (`assets/README.md`).
`make progress-ci` then checks the build against `progress/hashes/`
without the retail binaries (`progress/README.md`). `make ci` does both.
`make NODISCS=1` (or `debug`, `modern`, `modern-debug`) also makes the
game directory `out/<name>-nodiscs/`, which does not play, and its public
archive, `out/<name>-public.tar.gz`, which is the same as with the retail
game.

The CI (`.github/workflows/ci.yml`) runs on each push and pull request:

| Job | What it does |
|---|---|
| `tron20-legacy-release` | `make NODISCS=1 game`, then `make progress-ci` (the byte check) |
| `tron20-legacy-debug` | `make NODISCS=1 debug` |
| `tron20-modern-release` | `make NODISCS=1 modern` (with FFmpeg, `ext/ffmpeg`) |
| `tron20-modern-debug` | `make NODISCS=1 modern-debug` |

Each job uploads its public archive as an artifact. The submodules
(`ext/tools`, `ext/toolchains`, and for the modern builds `ext/ffmpeg`)
are fetched over HTTPS at depth 1, at the commits that this repository
records: each of those commits must be on GitHub before the CI can pass.

## Releases

- A push to `master` whose four builds pass updates the pre-release
  `nightly`: its tag moves to the commit, and its files are the modern
  build's two public archives, `tron20src-nightly-<commit>.tar.gz` and
  `tron20src-debug-nightly-<commit>.tar.gz`.
- A tag `v*` (for example `v0.1.0-alpha`) makes a GitHub release with the
  modern build's public archives, `tron20src-<tag>.tar.gz` and
  `tron20src-debug-<tag>.tar.gz`. A tag with a hyphen is a pre-release.

The text of a release is `.github/release_notes.md` (and, for the
nightly, `.github/nightly_notes.md` first). The legacy archives are only
artifacts of the CI runs.

## Playing your build

On Linux, start the game with `./linux-run.sh` in the game directory, for
example `out/tron20-modern-release/`. [`INSTALL.md`](INSTALL.md) tells how
to install a public archive and how to play on Linux, Windows and a Mac.
