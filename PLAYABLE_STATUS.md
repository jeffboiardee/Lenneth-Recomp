# Roadmap to "playable"

**Last updated:** 2026-12-19

**Run it:** `./play.sh` builds the game and opens it in a window (`./play.sh --help` lists the options).

## Size of the build

- **Converted code:** the build has 2,833 automatically converted functions plus about 306 hand-written replacements ("hand ports").
- **Left out:** 76 converted functions don't compile yet and aren't in the build.
- **Missing:** about 135 functions not converted yet are placeholders that stop the game, naming the function, if they are ever called.
- **Temporary stand-ins:** 13 files still hold placeholders (marked TEMP) that stand in for a whole part of the game.

## Status by step

| # | Step | Status | Notes / remaining |
|---|---|---|---|
| 1 | Startup, graphics and the title screen | **Done** | The title screen (logo, CRIWARE, copyright) draws correctly, and the game runs for 1,500 frames without problems. The code that draws sprites and runs the SpriteStudio animations is fully ported. |
| 2 | Game window and frame loop | **Done (macOS)** | Opens in a window on macOS and runs at 60 frames per second. `./play.sh` or `--window` opens it. The Windows and Linux window code is written but hasn't been tried. |
| 3 | Input reaching the game engine | **Done** | Keyboard, mouse, touch and gamepad reach the game engine (cocos2d-x 3.13.1), whose event dispatcher is now a full port. `VALKYRIE_INPUT` replays taps and key presses without a window. |
| 4 | Input reaching the game's own code | **Done** | The game's input handler is always on. Taps reach its touch handler. BACK (Escape) shows the game's own "You cannot use the back button at this time." banner. The engine's callback objects (C++ `std::function`) are now handled by generated code plus a few hand ports. |
| 5 | Title menu responds to input | **In progress** | A tap at frame 700 reaches the game but changes nothing on screen. Next: find what the title screen checks for a tap, and whether it accepts taps yet at that point. The single-touch input handler isn't hooked up yet. |
| 6 | Text on screen | **Partial** | The text-drawing code is ported, but the title's text calls in `load_logo_text_port.cpp` are still placeholders that do nothing, so the menu text is missing. |
| 7 | Parts of startup that are skipped | **Partial** | Scene-manager setup still skips the debug tools, controller input, the effects buffer and on-screen virtual pad setup. Done: the back-button banner and engine event listeners. A few engine listeners for restoring graphics after the GPU context is lost get no callback; that never happens on desktop. |
| 8 | Other placeholders | Not started | The menu manager update, virtual pad update, number-sprite drawing, movie update, sound manager, window manager and the game database setup are still placeholders. Each one silently turns off part of the game. |
| 9 | Global setup the game does at launch | Not started | Global objects are set up by hand as each one comes up. The game's own launch-time setup is not run as a whole yet. |
| 10 | The game itself | Sized only | The game's first scene sets up correctly. The PlayStation emulation layer is about 440 small functions, partly done. The game logic itself is about 6,600 functions, ported in the usual "find the missing function, convert it" loop. |
| 11 | Audio | **In progress (audio worker)** | Only placeholder sound code exists. The game's audio library (CRIWARE) is proprietary and won't be converted, so the host needs its own decoder or a replacement. |
| 12 | Movies | **In progress (movie worker)** | Movie playback is a placeholder. Like audio, it needs a replacement on the host side. |
| 13 | Saves | Partial | The save location and save-data setup are ported. Writing and reading saves, and the GameCenter load (a placeholder), are not. |
| 14 | Controller and keyboard menu navigation | Not started | Gamepad buttons are currently sent as keyboard keys. Menus built for touch still need a way to move between items with a controller; this depends on steps 5 and 10. |
| 15 | Windows and Linux builds | Not started | Only macOS (Apple Silicon) has been built and run. The Windows (x64/ARM64) and Linux (x64/ARM64) setups haven't been tried. |
| — | Cleanup | Partial | Done: functions registered twice, debug probes, debug prints in the input code, and the `VALKYRIE_MULTI_INPUT` switch. Remaining: the temporary crash handler in `game_main.cpp`. |

**Order of work:** 5 → 6 → 7/8 → 10. Steps 11–13 can run alongside once the game gets past the title screen.

## Workers

Each worker has its own git worktree and branch, and the main worker merges the branches into `main`.

| Worker | Steps | Notes |
|---|---|---|
| Main | 5 → 6 → 7/8 → 10 | Only this worker runs the conversion loop (`go.sh` and Ghidra). |
| Audio | 11 | Writing its own sound decoder plus SDL audio output to replace the sound-manager placeholder. CRIWARE code is not converted. |
| Movies | 12 | Reading the game's movie files and decoding the video on the host so the game's movie playback works. The movie audio is handed to the audio worker's output. |

## Change log

- **2026-12-19:**
  - The project is now in git (branch `main`). The audio and movie workers started on their own branches.
  - Step 4 is done: input reaches the game's own code.
  - The back-button banner is ported.
  - `play.sh` was added.
  - Step 5 has started.
- **2026-12-18:** first version of this table. Steps 1–3 were done, and step 4 was blocked on the engine's callback objects.
