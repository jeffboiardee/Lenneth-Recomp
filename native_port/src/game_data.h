#pragma once

// Where the game's own files are: the assets from the player's APKs and the data image built from the APK's
// libMyGame.so (lift/data_image.h). Nothing of the game ships with the program; the first start imports it from
// the player's APK files (see game_data.cpp for where they are looked for and where the data goes).

#include <string>
#include <vector>

// The folder holding the game's assets (soundData.cpk, ...). Valid after valkyrie_prepare_game_data, and before
// it for a developer build that finds the extracted APK in the source tree.
const std::string &valkyrie_asset_root();

// The data image file (its .relocs sidecar beside it).
const std::string &valkyrie_data_image_path();

// Finds the game data, importing it from APK files first when there is none. apk_args: APK files or folders given
// on the command line (also files dropped onto the program). Returns false, after telling the player why, when
// the game cannot start.
bool valkyrie_prepare_game_data(const std::vector<std::string> &apk_args);

// True for a command-line argument that names an APK file (.apk, .apks, .xapk, .apkm, .obb) or a folder to look in.
bool valkyrie_is_apk_arg(const std::string &arg);

// Why the last valkyrie_prepare_game_data failed, in one paragraph (empty if it did not): the launcher shows it.
const std::string &valkyrie_game_data_error();
