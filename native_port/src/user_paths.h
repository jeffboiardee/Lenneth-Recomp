#pragma once

#include <string>

// Where the game keeps the player's files, shared by the game and the launcher so both agree.
//
// Portable: a file named portable.txt in the install folder (the folder holding the game's executable, or on macOS
// the folder holding Lenneth Recomp.app) keeps everything in that folder: save/, game-data/, vp-settings.ini and the
// custom-* audio folders. Otherwise the player's data folder holds them:
//   Windows  %APPDATA%\ValkyrieProfileRecomp (game-data in %LOCALAPPDATA%\ValkyrieProfileRecomp)
//   macOS    ~/Library/Application Support/ValkyrieProfileRecomp
//   Linux    $XDG_DATA_HOME/ValkyrieProfileRecomp (~/.local/share/ValkyrieProfileRecomp)
// Environment variables the player sets (VALKYRIE_SAVE_DIR, VALKYRIE_DATA_DIR, VALKYRIE_SETTINGS, VALKYRIE_CUSTOM_*)
// still win.
struct ValkyriePaths {
    std::string program_dir;  // folder of the running executable
    std::string install_dir;  // folder the player unpacked the game into
    bool portable = false;
    std::string save_dir;       // saves, achievements, display.cfg, the PS1 sound cache
    std::string data_dir;       // game-data (imported from the APKs)
    std::string settings_file;  // vp-settings.ini
    std::string custom_root;    // holds custom-bgm, custom-sfx, custom-undub, custom-voices
};

// The paths for portable or not (as the marker file says when `portable` is -1).
ValkyriePaths valkyrie_paths(int portable = -1);

// The marker file's path.
std::string valkyrie_portable_marker();

// Game: sets VALKYRIE_SAVE_DIR, VALKYRIE_DATA_DIR, VALKYRIE_SETTINGS and VALKYRIE_CUSTOM_* from valkyrie_paths()
// where the player has not set them. A developer build (no VALKYRIE_RELEASE) does this only when portable, so its
// source-tree defaults keep working.
void valkyrie_apply_paths();

// The executable's folder (UTF-8, forward slashes).
std::string valkyrie_program_dir();
