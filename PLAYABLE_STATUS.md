# Roadmap to "playable"

**Last updated:** 2026-12-20

**Run it:** `./play.sh` builds the game and opens it in a window (`./play.sh --help` lists the options).

## Size of the build

- **Converted code:** the build has 2,833 automatically converted functions plus about 308 hand-written replacements ("hand ports").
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
| 5 | Title menu responds to input | **In progress** | **Collection:** all five sub-screens open and work (Sound Mode, Movie Gallery, Voice Collection, Complete Collection, Back). **Options:** Settings, Extras, Tips, Achievements, Cloud Sync and Back work. Licenses opens and no longer crashes, but its text panel is still empty (the text goes through the emulated PS1 graphics path, which the field also uses). **Purchase** opens and shows the store's "Connection failed" dialog, as expected with no store. **Prologue** and **New Game** both start the first field scene (see step 10). Earlier runs that looked complete had really exited, because a few game functions named `exit` were wired to the C library's `exit`; that is fixed. Known: Extras product names are centred on their anchor instead of left-aligned. Menus react to taps, not keys. |
| 6 | Text on screen | **Done** | Menu text set by the game (`StInfoSSAE::SetString`) is real, including text set from machine-code translations (it had shown a lone "C"), and letter shadows and outlines sit in the right place. |
| 7 | Parts of startup that are skipped | **Done (merged)** | The whole scene-manager setup (`Lib_SceneManager::init`) is translated from the machine code and runs every step: debug tools, controller input, the effects buffer, the on-screen virtual pad and the back-key animation. The title renders the same as before and every title-menu path still works with it. |
| 8 | Other placeholders | Partial | Done: the menu manager update, the virtual pad update, the common dialog frame, the in-game window builder (`WINDOW_DATA`) and number-sprite drawing (all translated from the machine code). Still placeholders: the on-screen virtual pad's touch handling and display control (they need step 7) and the game database setup. |
| 9 | Global setup the game does at launch | **Done** | The game's whole launch-time setup now runs, as on Android: the 43 static initialisers (strings, key-code tables, lookup maps, engine constants) and all 151 self-registering game modules. |
| 10 | The game itself | **In progress** | **Prologue opening plays through:** Platina's dialogue text is drawn and types out letter by letter, each line advances on its own, and the scene then moves to the first field map (6,000 frames, no stops). The first field map (Coriander) is now drawn through the emulated PS1 GPU path, with correct colours, and it scrolls. Still open on the field: checks of character sprites, battles and menus. **The whole Prologue now plays through** (village, forest, lily field, back to the title; 30,000 frames, no missing functions), with field characters drawn. **New Game now plays through its opening** (castle, Lenneth's awakening, the credits over the lily field) **to the first scene with player control** on the Valhalla terrace (20,000 frames, no missing functions); the next step there is scripted movement and talk input. Field sprites that were drawn as flat boxes (Platina in the forest, Lenneth in the credits) now draw correctly. **Field pictures now fill the screen** at 16:9, 16:10 and 4:3 (castle opening of New Game, branches at the start of the Prologue, the "Eek!" scene). The cause was asm2c mistranslating a few instruction forms (operand shifts on flag-setting `adds`/`subs`/`tst`, `fmax`, and others), not the picture scaling. All game code is now translated: 3,537 more functions (Field, Camp, battle, world map, Gods' realm, minimap, GTE math, databases) were translated from the disassembly in one parallel batch; 98 use instructions asm2c does not handle yet and stay untranslated. The game's own sound driver now starts at boot, so event music and voice loading complete. Skip leaves the scene and plays a movie. New Game reaches its opening with the Skip button. The game's zlib calls go to the system zlib, and archive file sizes come from a host port of `Lib_CPKManager::getFileSize`. |
| 11 | Audio | **Partial (merged)** | The sound manager, HCA decoder and SDL output work. Menu sound effects named by file now load from the game's assets, so the New Game tap plays its sound. Music needs the PlayStation sound driver layer, which isn't converted. CRIWARE code is not converted. Optional PS1 audio: voices and sound effects imported from the player's discs; 94 system sound effects rendered by running the PS1 sound driver on the disc data play from `custom-sfx/` (the other system effects need banks loaded elsewhere, loop, or differ from the Android versions); custom soundtrack files in `custom-ost/`. **Later:** PS1 music rendered the same way (song sequences and instrument banks from the disc through the PS1 driver). |
| 12 | Movies | **Done (merged)** | Movies play through both of the game's movie paths, using a host decoder (FFmpeg, video only for MPEG-1, plus ADX audio). Tested by forcing a movie: the title screen only plays its opening movie after the ending, so nothing plays at boot. The battle movie path isn't checked on screen yet. Movie sound is handed over through a small interface for the audio worker's mixer. |
| 13 | Saves | **Partial** | Saves are written to `~/Library/Application Support/ValkyrieProfileRecomp/`, or to `VALKYRIE_SAVE_DIR`, and read back. Files are written atomically (a temporary file, then a rename). The system save (`VP_SYSTEMDATA`: settings and collection progress, with the game's checksum) is written at the title and loads on the next launch; an edited value survives the round trip. The save-slot code (save, autosave, ending save, slot headers) is translated but can't be tested until the game itself runs (step 10). The GameCenter load is still a placeholder. |
| 14 | Controller and keyboard menu navigation | **In progress** (merged into main 2026-12-19) | Arrows / left stick, Tab / Shift+Tab and Return / controller A move between and press the touch buttons; Backspace and controller B (the east button; Nintendo pads mapped by position) = Back in the menus; Mac trackpad contacts no longer act as taps. The focused button holds part-way through its press animation, releases from that frame when focus leaves, and plays the select sound; repeated actions within 80 ms are dropped. Settings: Left/Right step the volume bars by 1% (holding repeats, one click per step; the bar is no longer held while focused, which had made the game click nonstop), confirm flips the Auto-battle / Face display switches and Left/Right set them off/on (they now slide fully; navigation had pinned their knob mid-way), while navigating the focused bar or switch is fully opaque and the others fade to half, passing focus over the text speeds no longer leaves them lit, buttons that act on touch-down (text speed) act only on confirm, and focusing a row outside the list scrolls it into view. Menu changes: title shows New Game above Prologue / Collection / Options (Purchase removed); Options drops Extras and Licenses; Collection starts fully unlocked without the Complete Collection button; Settings has a scroll bar, its descriptions sit beside the switches, and the Gamepad row's "Reverse Confirm/Cancel Buttons" text sits right of the Classic button instead of behind it. Scroll lists and dialogs are now clipped to their window (ScissorNode). The first key press focuses the top-left button, not Back. A clicked button is not pressed again, so it is not left lit when its screen comes back. Sound Mode: Left/Right on the track arrows step to the previous/next track. Focus moving off-screen in any scrolling list (Voice Collection, Settings) scrolls the list, and the mouse wheel scrolls the list under the pointer. Movie Gallery: focusing a tile selects it (play overlay and title), confirm plays it; the first tile is selected when it opens. Fullscreen: F11 / Alt+Return / Cmd+Return / Cmd+Ctrl+F (remembered; the picture keeps its aspect). Still to do: a Display Settings button in Options (the Options and title buttons have their names drawn into the button art, so a new button or wider buttons need new art or a text overlay); wire the Tips screen's buttons. **Pad scenes:** in the field (and battles from it), the world map and the minimap, controller and keyboard buttons now go straight to the PS1 pad through the game's own Android controller path, as on the phone; menu navigation (focus, B as Back, page arrows) applies only on the title, camp menu and other non-pad screens. The switch is VirtualPad's pad-control flag (`+0x15d`, `setEnablePadCtrl`). Touch dialogs inside pad scenes (such as "Skip opening?") still need a tap. |
| 15 | Windows and Linux builds | Not started | Only macOS (Apple Silicon) has been built and run. The Windows (x64/ARM64) and Linux (x64/ARM64) setups haven't been tried. |
| — | Cleanup | Partial | Done: functions registered twice, debug probes, debug prints in the input code, and the `VALKYRIE_MULTI_INPUT` switch. Remaining: the temporary crash handler in `game_main.cpp`. |

**Order of work:** 5 → 6 → 7/8 → 10. Steps 11–13 can run alongside once the game gets past the title screen.

## Noted for later

- **Animation speed:** character walk cycles and other field animations run too fast, as if logic made for 30 fps were stepped at 60 fps. Not addressed yet.

## Workers

Each worker has its own git worktree and branch, and the main worker merges the branches into `main`.

| Worker | Steps | Notes |
|---|---|---|
| Main | 5 → 6 → 7/8 → 10 | Only this worker runs the conversion loop (`go.sh` and Ghidra). |
| Audio | 11 | First part finished and merged into `main`. |
| Movies | 12 | Finished and merged into `main`. |

## Change log

- **2026-12-20 (camera, controller, skip):** The Prologue village camera stood still (it panned left to the map edge) instead of following Platina to the water mill. asm2c decides whether a function returns a float by reading its call sites, and missed exported functions that are only called through the PLT (`elf_symbols.txt` has no `@plt` names), so `Field::adjust_ScrollX` and 9 others dropped their float result. The PLT stubs now come from the disassembly, a function only counts as float-returning if it leaves s0 written before `ret`, and four functions reached only through vtables are listed in `FRET_FORCE`. asm2c also took a switch table's address and bound from registers reused after the table load (ActionValkyrieSub reloads x9/x8 from the GOT there), which crashed the game on the first controller input in the field; `CFieldMessage::MessageOut` had the same fault. Controller and keyboard buttons in pad scenes (field, battles, world map, minimap) now go straight to the game's own controller path; menu navigation is kept for the title, camp menu and other screens. Skipping the New Game opening works now. Four crashes were in the way: `LiteDraw::drawFadeSlant` and `Node::updateRotation3D` called a missing NEON placeholder; `Lib_SceneManasger_GetGameTime` read a counter as a pointer; and `CursolMain`, `Camp::CampCharFieldDataRead`, `Camp::CardLoad` and `Field::FieldPolygon` were untranslated. All of these are now asm2c translations. asm2c gained 8/16-bit lane shifts, `usra`/`ssra`, compares with zero, byte/halfword lane moves, `movi .8h`, `orr .8h #imm, lsl` and the fortified libc calls (`__strcat_chk` and others).
- **2026-12-20 (sprites):** Field sprites drawn as flat boxes: the sprite draw helper (a Ghidra decompile) calls `XpTexClutMgr::setTexClut`, an asm2c translation, with nine integer arguments, and the ninth (texture height) never arrived, since asm2c code reads stack arguments from its caller's emulated stack. `lift_call_args` now also writes integer arguments past the eighth to a slot buffer for the callee (`lift_sp_pass`), which fixes every C++-to-asm2c call with stack arguments. asm2c now reads jump tables in the second ELF segment, which translated `Field::ActionValkyrieSub` (New Game stopped there). New debug aids: `VALKYRIE_DUMP_EVERY`/`VALKYRIE_DUMP_DIR` write every Nth frame of a headless run, `VALKYRIE_DUMP_VRAM=1` also writes the emulated PS1 VRAM, and `matching/loop/spritecheck/flatbox.py` flags sprites drawn without their texture in those frames. Checked clean: the Prologue to frame 24,000 and New Game to frame 20,000.
- **2026-12-20 (field layout):** Built an instruction-level differential test for asm2c (`matching/loop/difftest/`). It runs every instruction form in the game code (42,968 forms, including loads and stores) natively on the arm64 host and as its C translation, on the same random registers, flags and memory. It found that asm2c ignored the operand shift or extend on `adds`/`subs`/`tst`/`ands` (for example `subs w8, w8, #0x10, lsl #12` subtracted 0x10), that `fmin`/`fmax` did not return NaN, that 64-bit vector `bic`/`orr #imm` kept the upper half, that `movi ... msl` was wrong, and that `ldr wzr` wrote `v31`. All fixed, and the 13 affected functions were re-translated (GTE lighting, `Field::MoveBaseProc`, `Field::FadeInit`, `Field::scriptControl`, texture conversion and others). The field pictures that were drawn small or broken now fill the screen at every aspect ratio. Calls to unnamed helpers now pass d0-d7.
- **2026-12-20 (Prologue complete):** Fixed asm2c's `asr` on 32-bit register operands (zero-extended instead of sign-extended; broke `Field::AttribSlopeCheck`, so a scripted villager bounced forever; 269 sites patched). Translated 146 data-table handlers, 129 unnamed local helpers and 67 sprintf-style wrappers (new host formatter for AArch64 `va_list`), and taught asm2c that a `br` in a frameless leaf is a tail call. The Prologue now runs to its end.
- **2026-12-20 (Bulk translation):** Every untranslated function in the game code range (3,751, CRIWARE excluded) was run through asm2c in 10 parallel workers. 3,653 translated; 98 use unsupported NEON instructions or libc calls. 115 collided with existing hand ports and were dropped, and one (`VtxCheck::changeToTim`, already hand-ported) did not compile; 3,537 new bodies are kept. Title, Prologue dialogue and the field map are unchanged. Also: asm2c now widens 32-bit registers before `sbfx`/`sbfiz` 64-bit shifts, and 70 game-core Ghidra bodies were re-translated with asm2c.
- **2026-12-20 (Field map drawn):** The Coriander field map now draws. Four fixes: `VtxCheck::changeToTim` moved image headers by 3 bytes instead of 4, so every compressed texture and palette load had a broken rectangle and the palettes stayed empty; `XpPs1VRam::createClutTable` (PS1 colour to RGBA table) is rewritten from the disassembly, since Ghidra's version turned every colour near-white; asm2c now passes the float registers to local helper functions (`FUN_*`), which fixed the texture V coordinate in `subGuDrawArray` sprites and 240 call sites in 88 translated functions; and Ghidra's byte-indexed table reads (`(&DAT_x)[i]`) are fixed by re-translating 16 functions (palette reads, texture binds, touch handlers, sound volume). The decompressor (`CDecompress`) is now translated from the disassembly too.
- **2026-12-20 (Prologue dialogue):** Field message text now draws. Fixed four broken translations (glyph width `MessageAccess::getChWidthF`, `FLabel::setParamString`, `FontManager::addStringOriginal`, and the `remain()` call that cut the sound driver pointer to 32 bits). Replaced the boot stub for `CSoundDriver::HsdInitialize`, so the game's sound driver runs and event music and voice loads finish (they had held every message). About 80 functions newly translated from the disassembly (message drawing, font buffers, music driver, field map change).
- **2026-12-20 (custom sound effects):**
  - `custom-sfx/se-<id>.wav` (or flac / ogg / mp3) plays instead of the game's sound effect with that soundData ID, ahead of an imported PS1 sound and the game's own; `custom-sfx/README.md`. Sounds are matched by content, so the menu sounds from loose asset files are covered too. Covered: the system sound effects (IDs 172-378).
  - PS1 renders of 94 system sound effects, made by running the game's own sound driver on the disc data (`matching/ps1_disc/README.md`), fill the folder on this machine; they are not committed.
- **2026-12-20 (more PS1 sounds, custom soundtrack):**
  - The PS1 import now also finds 329 sounds the file table does not map (mostly voices the game plays by number), by searching the discs for audio that matches each one. Most of those IDs turned out to hold byte-identical copies of sounds already covered, so few are new: 2221 distinct sounds (2647 of the 3241 non-music IDs) now come from the discs. The import stores each distinct sound once (74 MB). Content matches must also agree in spectrum: 29 earlier matches (including all 9 system sound effects) were wrong sounds and are dropped. The system sound effects (button highlight etc.) stay Android: the PS1 builds them in its sound driver from a resident sample bank. Music and most system sound effects stay Android: on the PS1 they are generated live by its sound driver, not stored as recordings. Any sound without a verified PS1 match plays the Android original.
  - Sound effects and voices (mono, below 44.1 kHz) are resampled with the PS1 sound chip's own Gaussian interpolation instead of linear, as on the console and in emulators: about 9 dB less aliasing (the harsh "fizz" on low-rate sounds). `VALKYRIE_LINEAR_RESAMPLE=1` brings back the old resampler.
  - Audio mixer: a peak limiter replaces hard clipping when music, voices and sound effects add up past full scale (a recording showed 100+ clipped samples per few seconds with music playing).
  - Custom soundtrack: mp3 / wav / flac / ogg files in `custom-ost/` play instead of the game's music, by Sound Mode track number (a JSON map, or `bgm-01.flac` ...); `custom-ost/README.md`. Tracks without a file play the game's music.

- **2026-12-20 (Tips, 1080p):**
  - Options > Tips: opening a topic stopped the game because the page class (`CMenuOptionInnerHelp`) was never built in, nor the helper that names its pictures (0x33a244). All 8 topics and 34 pages now open, scroll and go Back.
  - Tips pages scroll with Up / Down: arrow keys, D-pad and left stick (hold to keep going, a tap moves one wheel notch).
  - Voice page: L1 / R1 (PageUp / PageDown) turn exactly one page per press (a normal press turned two: the game repeats while its arrow is touched).
  - Scrolling a picture page threw it off the screen: `FSprite`'s size getters and `Node::getPositionX/Y` left their result in x0, not s0.
  - The game renders at 1080p by default (1920x1080; 1920x1200 for 16:10, 1920x1440 for 4:3, 2520x1080 for 21:9) and still lays itself out as 1280x720. `./play.sh --resolution 1440` (720-2160) sets another height for one run, `resolution=` in `display.cfg` for every run. Headless runs stay at 720. The layout fit of `applicationDidFinishLaunching` (`Lib_Display::calcFitDesignResolutionSize`), left out until now, is ported.
  - On screens taller than 16:9 the picture is vertically centred. The original puts 3/4 of the spare height on top, for the phone's clock and battery strip.

- **2026-12-20 (PS1 sound effects):**
  - Optional: the sound effects and voices can come from the player's own PS1 discs instead of the Android release's low-bitrate HCA re-encodes. Drop the disc images (.cue / .bin / .iso) on the window, or run `valkyrie_game --import-ps1 <images>`; about a minute; F9 switches them on / off. Nothing from the discs is shipped.
  - VALKYRIE.BIN's scrambled file table is decoded (the boot executable's routine); the game's own table maps its sounds to the PS1 file numbers. Each imported sound is checked against the HCA it replaces; 2242 of 2422 come from the discs (both discs), the rest stay HCA. Notes: `matching/ps1_disc/README.md`.
  - Navigation: after the player scrolls a list (wheel, stick, drag), the next arrow key focuses the first button in view.

- **2026-12-19 (crash fixes, menus):**
  - Crashes fixed: Sound Mode play (`changePlayMode`, a hand-ported `%d` formatter), Movie Gallery movies 5, 7, 9, 12 (`FldMovieSubTitle::drawBody`), the Prologue run a second time (`pspAt3*`, `pspAt3SetDecodeBuf` hand-ported), opening a Voice Collection card (`CMenuLibVoicePlay`), and "Close the app?" -> Yes (`AndroidManager::appTerminate` now closes the window).
  - Sound Mode: a track arrow while a song plays switches to the new track from its start.
  - Sound Mode: the title of the song playing in the lower panel, a repeat of the one between the arrows, is kept at opacity 0 (`sound_mode_action_port.cpp`).
  - Movie subtitles advance once per presented frame (they ran at double speed in the gallery).
  - Settings: no click while changing BGM / SE / Voice volume. The New Game jingle follows the BGM setting (the original plays it at SE volume).
  - Navigation: held Up/Down moves through a list (after 0.4 s, every 0.12 s, stopping at the end); the controller's right stick scrolls lists like the mouse wheel.
  - Back (controller B / Escape / Backspace) during a movie is a tap in the middle of the screen (ends a gallery movie).
  - Voice Collection: leaving the voice page no longer crashes (`CMenuLibVoicePlay` destructors). PageUp / PageDown and controller L1 / R1 tap the floating previous / next arrows (outside such screens they stay the pad's L1 / R1).

- **2026-12-19 (aspect ratios):**
  - The picture can take other shapes than 16:9, as in the original: Auto (the screen's shape, the default), 4:3, 16:10, 16:9, 21:9, 32:9. F10 or Cmd+Ctrl+A asks for one (saved in `display.cfg`, used from the next start); `./play.sh --aspect 21:9` sets it for one run. Headless runs stay 16:9 unless told otherwise.
  - The 16:9 game area keeps its size and place; the game fills the rest with a wider menu background or its ornate panels (`FrameWallNode`, whose conversion bugs crashed every other shape at the title). The phone clock/battery strip it adds on tall screens is left out.
  - Checked at all shapes: title, Options, Settings (scrolling, clipping, wheel), New Game, Prologue, Sound Mode, Movie Gallery with a movie playing. Not checked: field and battle pictures (the field is still black).
  - macOS: the picture has its own fixed-size layer, scaled and centred in the window (ANGLE reset the pinned drawable size at every frame).
  - Known, older than this: opening a Voice Collection card stops the game (0x32d7b0 is not converted). Fixed since.

- **2026-12-19 (late night):**
  - Dialog text (New Game confirm, Skip, ...) no longer piles up: asm2c took `atof`'s double result as a float.
  - Movies play at their own rate (the clock had counted two game updates per frame) and with their soundtrack (the mixer never pulled it). Return / controller Start during a movie is a tap (skips the opening movie). Movie Gallery playback no longer crashes (`FldMovieSubTitle::create` / `draw` translated).
  - Navigation: choices in a row (text speed, Gamepad, difficulty) and Movie Gallery tiles are selected as soon as they are focused (one sound); entering a row lands on its current choice. The Movie Gallery opens with its first tile selected. Sound Mode track arrows step once per click and repeat while held (mouse or Left/Right). 
  - Voice Collection: card names line up with "Completion", and the card text sits clear of the left ornament.
  - The window is resizable; on macOS the green button makes it fullscreen (picture letterboxed).

- **2026-12-19 (night):**
  - Navigation: a confirmed button is left unpressed (no highlight left behind after Back); Left/Right press Sound Mode's track arrows and set Settings switches off/on; bars and switches fade (1 focused, 0.5 others) instead of pulsing.
  - Scrolling lists: `ScrollModule::update` and its destructor are wrapped, so keyboard focus scrolls any list to the focused button and the mouse wheel scrolls the list under the pointer (Voice Collection was unscrollable from the keyboard).
  - Movie Gallery tiles fade to half opacity unless focused. Fullscreen toggle with letterboxing, saved in `display.cfg`.
  - Not done: wider title buttons (their names are part of the button art, so widening stretches the text).

- **2026-12-19 (evening):**
  - Navigation only holds/releases buttons with the game's automatic press animation (switch knobs slide fully again); blurred text-speed buttons go back to their state; focus survives frames where the game skips its hit tests; controller B = Back in menus; focused bars and switches pulse.
  - Settings: volume bars step by 1% and repeat while Left/Right is held; the focused bar no longer clicks nonstop; the Gamepad row's text no longer overlaps its buttons.
  - Prologue's Skip button no longer crashes.

- **2026-12-19 (late afternoon):**
  - Fixed the noise drawn over every screen. Converted code called `glTexImage2D` without its 9th (stack) argument, the pixel pointer, so the PS1 screen textures were filled from random memory.
  - Fixed two more converter bugs: a value loaded into a float register just after a call made the call look like it returned a float (it broke `WindowManager::getInstance`), and a load pair whose first register is also the address (fixed earlier today).
  - Merged the virtual pad work: its show/hide control, touch update and on-screen buttons are translated.
  - Prologue reaches its first story scene (portrait, dialogue window, Skip and Log buttons).
  - Started keyboard/controller navigation for the touch menus (branch `padnav`).
  - Removed the merged worktrees (their branches are kept).
- **2026-12-19 (afternoon):**
  - Merged the title-menu branch. Every title-menu path runs without errors on the merged build.
  - Fixed a converter bug in loading two registers at once when the first register is also the address (`ldp x12, x13, [x12]`). The second value was read from the wrong place, so Prologue crashed while drawing characters. Prologue now draws its first effects.
  - Functions now pass their stack arguments (beyond the 8th) to converted code, which fixed a crash in the graphics texture manager.
  - Added a host version of the archive file-size lookup (`Lib_CPKManager::getFileSize`), instead of converting CRIWARE code.
  - Licenses: the text reaches the graphics code (about 600 letters per frame), but nothing shows yet. Set aside for now.
- **2026-12-19 (day):**
  - Found a systemic bug: every unnamed global (`DAT_…`) in the Ghidra-converted code was treated as one byte, so 474 writes and 136 reads of 2-, 4- and 8-byte values lost their upper bytes. All of them now use the width the original machine code uses. One visible effect: the field's scratchpad pointer was cut to one byte and New Game crashed in its collision code.
  - Two modules' reset functions were attached to the wrong objects at start-up (field collision and pause), so the collision module was never reset. Fixed.
  - Options > Licenses no longer crashes (a pointer result read as a float, plus the graphics memory pointer cut to one byte).
  - The converter now handles tail calls placed well after the function's exit code, and floating-point arguments passed on the stack.
- **2026-12-19 (overnight):**
  - Collection: all five sub-screens work. Options: Settings, Extras, Tips and Cloud Sync now work too. Purchase opens.
  - Saves: the system save is written and read back, with the game's checksum checked.
  - Fixed menu text that showed a lone "C".
  - Fixed calls between machine-code translations: two-register results, results returned through memory, and arguments passed on the stack.
  - Found that game functions named `exit`, `free`, `realloc` and `log` had been wired to the C library functions of the same name. This made Prologue and New Game look as if they worked when the game had actually quit. They now run the real game functions.
  - Number-sprite drawing is in.
- **2026-12-19 (late night):**
  - Starting a new game gets past the screen fade and the opening sound, up to the move into the first field scene.
  - Menu sound effects stored as named files now load (the New Game tap plays its sound).
  - Found that a fresh build configuration turned on compiler optimisation, which renders a black screen; the build settings now pin it off.
- **2026-12-19 (night):**
  - Fixed a conversion bug that sent many decimal values (screen positions, sizes) in the wrong form, so they arrived as 0. This fixed the Difficulty screen's background, which had filled only the lower-left quarter, the missing Yes button, the cut-off corner buttons and the misplaced letter shadows.
  - The confirmation dialog draws its frame and text. Yes starts a new game (Title::TitleNewGameDecision), which now stops at the next unported function.
- **2026-12-19 (evening):**
  - Game-set menu text shows (Difficulty Setting description and stats).
  - OK on the Difficulty screen reaches the confirmation dialog, which needs the dialog-window builder.
- **2026-12-19 (later still):**
  - A tap on New Game opens the Difficulty Setting screen.
  - The audio and movie branches are merged into `main`. The macOS build now uses LLVM's `ar`/`ranlib`, because old Intel copies in `/usr/local/bin` crashed when building the audio decoder library.
- **2026-12-19 (later):**
  - The title menu buttons draw. Three conversion bugs were behind it: a cut-off shader text, a screen position read from the wrong place, and 14 engine functions that return decimal numbers but were converted as returning whole numbers.
  - Taps on the title menu work: New Game opens the next menu.
  - The movie worker finished; its branch is waiting to be merged.
- **2026-12-19:**
  - The project is now in git (branch `main`). The audio and movie workers started on their own branches.
  - Step 4 is done: input reaches the game's own code.
  - The back-button banner is ported.
  - `play.sh` was added.
  - Step 5 has started.
- **2026-12-18:** first version of this table. Steps 1–3 were done, and step 4 was blocked on the engine's callback objects.
