// vp-settings.ini: optional user settings that override the game's own (see vp-settings-example.ini in the
// repository root for every parameter). Looked for at startup; without the file nothing is overridden and nothing is
// written. With it, values present in the file override the game's settings, and a setting changed in game (a game
// option, an Extra, fullscreen, a settings page) is written back to the file, changing only that value.
//
// Where: VALKYRIE_SETTINGS (a file path; "0" = none; a .json path means its .ini), else vp-settings.ini beside the
// executable, in the app bundle's Resources, in the working directory, or in the repository root (as the custom-bgm
// folder). A vp-settings.json from earlier versions found there (with no .ini) is converted once to vp-settings.ini.
//
// Format: [section] headers, key = value lines, comments starting with ; or #. Values: true / false, numbers, text
// (quotes optional), lists separated by commas. Paths name the section and key with dots: "options.bgm_volume" is
// bgm_volume in [options]; "input.keyboard.up" is up in [input.keyboard].
#pragma once

#include <string>
#include <vector>

// True when a settings file was found and parsed (an empty file counts: no overrides, written back on a change).
bool vp_settings_present();
const std::string &vp_settings_path();

// Each returns false (leaving *out alone) when the key is absent or of another type.
bool vp_settings_bool(const char *path, bool *out);
bool vp_settings_int(const char *path, int *out);
bool vp_settings_string(const char *path, std::string *out);
// A string or an array of strings (input bindings).
bool vp_settings_strings(const char *path, std::vector<std::string> *out);
// The keys of an object, in file order (comment keys left out).
std::vector<std::string> vp_settings_keys(const char *path);

// Store a value and rewrite the file when it changed (without a settings file the value holds for this run only).
void vp_settings_set_bool(const char *path, bool value);
void vp_settings_set_int(const char *path, int value);
void vp_settings_set_string(const char *path, const std::string &value);
