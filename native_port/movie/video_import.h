#pragma once

// `--import-video` (the launcher's Video page): writes video files from the player's own game data and PS1 discs into
// the custom-videos folder.
//   android: every movie of movieData.cpk as <name>.mp4 (s00_all.mp4, ...), which then plays as a custom video.
//   ps1:     the PlayStation opening and ending from the US and Japanese discs as ps1/opening-us.mp4, final-us.mp4,
//            opening-jp.mp4, final-jp.mp4, in their own 4:3 shape. The game plays them in place of s00_all / s14_all
//            when video.ps1_movies is on (lift/xp_movie_port.cpp).
// Both are MPEG-4 Part 2 pictures and AAC sound.
// Files already there are kept, unless overwrite is set.

#include <functional>
#include <string>
#include <vector>

namespace valkyrie::movie {

struct VideoImportOptions {
    bool android = false, ps1 = false, overwrite = false;
    std::string folder;     // custom-videos
    std::string movie_cpk;  // the game data's movieData.cpk
    std::vector<std::string> us_discs, jp_discs;  // PS1 disc images, either disc of each release
};

// Returns false when something asked for could not be written; `summary` says what was done.
bool import_videos(const VideoImportOptions &options, const std::function<void(double, const std::string &)> &progress,
                   std::vector<std::string> *summary);

}  // namespace valkyrie::movie
