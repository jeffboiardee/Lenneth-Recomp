#pragma once

// The launcher's updater: the latest GitHub release (its JSON from the releases API, fetched with curl by the
// launcher), the archive for this platform checked against the release's SHA256SUMS.txt, then unpacked over the
// installation. Files in use (the launcher itself, its DLLs) are renamed to <name>.update-old first and removed at the
// next start; the player's files (saves, settings, game data, imported audio, portable.txt) are never touched.
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct ReleaseAsset {
    std::string name, url;
    std::uint64_t size = 0;
};

struct ReleaseInfo {
    std::string tag, version, page;  // version: the tag without its v
    std::vector<ReleaseAsset> assets;
};

// Parses the releases API's answer (GET /repos/<owner>/<repo>/releases/latest).
bool parse_release(const std::string &json, ReleaseInfo *out, std::string *error);

// < 0, 0, > 0 as a is older than, the same as or newer than b ("1.2.0", "1.10.0-beta.1"; a pre-release is older
// than its release).
int compare_versions(const std::string &a, const std::string &b);

// The SHA-256 of a file as lowercase hex, empty when it can't be read.
std::string sha256_file(const std::string &path);

// The hash given for `file_name` in a SHA256SUMS.txt ("<hex>  <name>" lines), empty when it isn't listed.
std::string sum_for(const std::string &sums, const std::string &file_name);

// Unpacks `zip` (one top folder, as the release archives are) over `install_dir`. progress gets 0..1. With `only`
// ("Lenneth Recomp.app/"), just that folder of the archive is unpacked, its contents going into `install_dir`.
bool apply_update(const std::string &zip, const std::string &install_dir,
                  const std::function<void(double)> &progress, std::string *error, const std::string &only = {});

// Removes the *.update-old files a previous update left (call at start).
void remove_update_leftovers(const std::string &install_dir);
