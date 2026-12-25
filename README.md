# tron20src

*Tron 2.0* (Monolith, 2003), built from source.

Monolith never released Tron 2.0's source as it shipped, as it did for *No
One Lives Forever 2*. This project reconstructs it: the game code from
NOLF2's source release (Tron 2.0 was built from the same TO2 tree) and the
Tron game code merged into the 2006 LithTech Jupiter distribution
(`Game/*/TRON`), and the engine from nolf2src's reconstruction of NOLF2's
engine and the Jupiter engine source, each brought to what the retail
binaries are, function by function. As for
[nolfsrc](https://github.com/nolffan/nolfsrc),
[nolf2src](https://github.com/nolffan/nolf2src) and
[cjacksrc](https://github.com/nolffan/cjacksrc), the aim is two builds:

- **legacy**: Tron 2.0 (USA) at its last update, Update 2 (v1.030), rebuilt
  so that it compiles back to the retail binaries byte for byte, as far as
  that can be done -- with the compiler Monolith used, Visual C++ 6.0
  (12.00.8168), under Wine;
- **modern**: the same source with fixes and new features (`TRON20SRC_MODERN`).

Compiling back to the retail bytes means compiling the retail game's bugs as
well; their fixes go behind `TRON20SRC_MODERN`, into the modern build only, so
the legacy build keeps matching the retail one.

<p align="center">
  <img src="screenshots/00-main-menu.jpg" alt="The main menu" width="49%">
  <img src="screenshots/01-title-sequence.jpg" alt="The title sequence: the TRON 2.0 logo in a blue grid" width="49%">
  <img src="screenshots/02-email-script.jpg" alt="A cut-scene: green-lit programs seize a program: &quot;I'm just a simple email script! I ...&quot;" width="49%">
  <img src="screenshots/03-digitizing.jpg" alt="A cut-scene: Jet is digitized in the ENCOM laboratory" width="49%">
  <img src="screenshots/04-spawn.jpg" alt="The first level: a round chamber with doorways, after Jet's arrival: &quot;So you are a User ... Fascinating.&quot;" width="49%">
  <img src="screenshots/05-lightcycle-foyer.jpg" alt="A red-lit hall in front of the light cycle arena" width="49%">
  <img src="screenshots/06-lightcycles.jpg" alt="A light cycle race on a glowing grid, with the trails of the cycles" width="49%">
  <img src="screenshots/07-combat.jpg" alt="Combat: two red programs hit by the energy claw" width="49%">
</p>

<p align="center"><sub>The modern build at 3840x2160.</sub></p>

## Progress

How much of each binary compiles to exactly the bytes of the retail game,
function by function: the table, and how the scoring works and what it
leaves out, are in [`progress/README.md`](progress/README.md). Which
compiler built each binary, and the evidence, is `progress/COMPILERS.md`.

## Build

You need Linux with Docker, the submodules (`git submodule update
--init`), and your own images of the two discs of Tron 2.0 (USA) and its
Update 2 (v1.030) in `isos/`. See [`docs/BUILDING.md`](docs/BUILDING.md),
"What you need".

```sh
make            # the game, from our binaries and the retail data, in out/tron20-legacy-release/
make test       # optional: run it under Xvfb and Wine to the main menu
make debug      # optional: the same with symbols (.pdb, .map), in out/tron20-legacy-debug/
make modern     # optional: the modern build (TRON20SRC_MODERN), in out/tron20-modern-release/
make progress   # optional: how much of it matches the retail binaries
```

`make help` lists the other targets. [`docs/BUILDING.md`](docs/BUILDING.md)
explains the build in detail.

## Play

See [`docs/INSTALL.md`](docs/INSTALL.md). What the modern build changes is
listed in [`CHANGELOG.md`](CHANGELOG.md), and each change in detail in
[`docs/MODERN.md`](docs/MODERN.md). The retail bugs that it fixes are in
[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md). The console, its commands,
the cheat codes and the command line are in
[`docs/CONSOLE.md`](docs/CONSOLE.md), and the console variables in
[`docs/VARIABLES.md`](docs/VARIABLES.md). To play a build of your own,
see [`docs/BUILDING.md`](docs/BUILDING.md#playing-your-build).

## Contributing

The remaining work is functions that are written but not yet
byte-identical, and functions that are not written yet.
[`docs/PLAN.md`](docs/PLAN.md) gives the plan and the sources.
`ext/tools/guides/` explains the method, from reading the retail machine
code to the compiler quirks that decide the last few bytes. `make
progress` (after `make`) shows where things stand, and it fails when a
change breaks a function that matched before. The CI has no retail game:
it builds the four variants and their public archives without it, and
checks the build against the hashes that `make progress-update` records
(`make ci`; see `progress/README.md` and `docs/BUILDING.md`, "Without the
retail game: the CI build"). It cannot find new matches, so run `make
progress-update` with your disc images before you send a change.

## Credits

This project builds on the work of others:

- **Monolith Productions**, for _Tron 2.0_, and for the _No One Lives
  Forever 2_ source release, from which the shared game code, the
  launcher and the dedicated server come.
- The **LithTech Jupiter** source tree of 2006 ("Build 69"), which has the
  Tron 2.0 game code and the Jupiter engine that the reconstruction starts
  from.
- **FFmpeg** (<https://ffmpeg.org>), on which the modern build's Bink
  player is built, and **minimp3** (<https://github.com/lieff/minimp3>),
  the modern build's MP3 decoder.
- **Wine** and **Proton**, which run the game on Linux, and **333networks**
  (<https://333networks.com>), whose master server replaces GameSpy's.
- **redump.org**, for the verified disc images that the build and the
  install scripts recognise.

[`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md) tells which code is
whose, and its terms.
