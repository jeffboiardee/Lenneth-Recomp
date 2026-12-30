// Lenneth Recomp launcher: game files (the Android APKs, the PS1 discs), the PS1 audio import, the settings of
// vp-settings.ini and the portable switch, then Play. It runs the game's executable for the imports
// (`--import-only`, `--import-ps1`, with progress on its output) and to play; it never touches the game's code.
#include <SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <atomic>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "child_process.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_sdlrenderer2.h"
#include "ini_file.h"
#include "phone_import.h"
#include "updater.h"
#include "native_port/src/user_paths.h"
#include "tinyfiledialogs.h"

#include <png.h>

#ifndef VALKYRIE_VERSION_STRING
#define VALKYRIE_VERSION_STRING "dev"
#endif
// Updates (CMake VALKYRIE_GITHUB_REPO, VALKYRIE_PLATFORM; the release workflow sets both): the latest release of
// <owner>/<repo> on GitHub, archive lenneth-recomp-<platform>-<version>.zip.
#ifndef VALKYRIE_GITHUB_REPO
#define VALKYRIE_GITHUB_REPO ""
#endif
#ifndef VALKYRIE_PLATFORM
#define VALKYRIE_PLATFORM ""
#endif

namespace fs = std::filesystem;

namespace {

const unsigned char kFontData[] = {
#include "marcellus_ttf.inc"
};
// Marcellus's 1 and 0 read as I and O; the digits come from Cinzel (lining figures in the same Roman style).
const unsigned char kDigitFontData[] = {
#include "cinzel_ttf.inc"
};
// native_port/resources: the logo (sidebar) and the square app icon (window icon).
const unsigned char kLogoPng[] = {
#include "logo_png.inc"
};
const unsigned char kIconPng[] = {
#include "icon_png.inc"
};
const unsigned char kGithubPng[] = {  // resources/github-mark.png
#include "github_png.inc"
};

// An embedded PNG as an RGBA surface (libpng's simplified API).
SDL_Surface *png_surface(const unsigned char *data, std::size_t size) {
    png_image img;
    std::memset(&img, 0, sizeof img);
    img.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_memory(&img, data, size)) return nullptr;
    img.format = PNG_FORMAT_RGBA;
    SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, static_cast<int>(img.width), static_cast<int>(img.height), 32,
                                                    SDL_PIXELFORMAT_RGBA32);
    if (s == nullptr) {
        png_image_free(&img);
        return nullptr;
    }
    if (!png_image_finish_read(&img, nullptr, s->pixels, s->pitch, nullptr)) {
        SDL_FreeSurface(s);
        return nullptr;
    }
    return s;
}

// `src` (RGBA32) shrunk to w x h by averaging the source area under each pixel, with premultiplied alpha (no dark or
// light fringes). A GPU's bilinear filter skips most pixels when shrinking several times, which leaves the edges
// jagged.
SDL_Surface *shrink(SDL_Surface *src, int w, int h) {
    SDL_Surface *dst = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA32);
    if (dst == nullptr) return nullptr;
    const double sx = static_cast<double>(src->w) / w, sy = static_cast<double>(src->h) / h;
    for (int y = 0; y < h; ++y) {
        const double y0 = y * sy, y1 = y0 + sy;
        for (int x = 0; x < w; ++x) {
            const double x0 = x * sx, x1 = x0 + sx;
            double acc[4] = {0, 0, 0, 0}, area = 0;
            for (int yy = static_cast<int>(y0); yy < std::min(src->h, static_cast<int>(std::ceil(y1))); ++yy) {
                const double wy = std::min<double>(yy + 1, y1) - std::max<double>(yy, y0);
                const auto *row = static_cast<const unsigned char *>(src->pixels) + static_cast<std::size_t>(yy) * src->pitch;
                for (int xx = static_cast<int>(x0); xx < std::min(src->w, static_cast<int>(std::ceil(x1))); ++xx) {
                    const double wgt = wy * (std::min<double>(xx + 1, x1) - std::max<double>(xx, x0));
                    const unsigned char *p = row + xx * 4;
                    const double a = p[3] / 255.0;
                    acc[0] += wgt * p[0] * a;
                    acc[1] += wgt * p[1] * a;
                    acc[2] += wgt * p[2] * a;
                    acc[3] += wgt * a;
                    area += wgt;
                }
            }
            unsigned char *q = static_cast<unsigned char *>(dst->pixels) + static_cast<std::size_t>(y) * dst->pitch + x * 4;
            const double a = area > 0 ? acc[3] / area : 0;
            for (int c = 0; c < 3; ++c) q[c] = a > 0 ? static_cast<unsigned char>(std::clamp(acc[c] / acc[3], 0.0, 255.0) + 0.5) : 0;
            q[3] = static_cast<unsigned char>(std::clamp(a * 255.0, 0.0, 255.0) + 0.5);
        }
    }
    return dst;
}

SDL_Texture *g_logo = nullptr;
SDL_Texture *g_github = nullptr;  // the GitHub mark (resources/github-mark.png, from Octicons)
ImVec2 g_logo_size;
constexpr float kLogoHeight = 74;  // in the sidebar, before UI scaling

// ---- colours (the title screen and option menus: ivory, white cards, gold edges, dark serif text) ------------------

constexpr ImU32 rgb(int r, int g, int b, int a = 255) { return IM_COL32(r, g, b, a); }
const ImU32 kBgTop = rgb(250, 247, 240), kBgBottom = rgb(231, 222, 201);
const ImU32 kInk = rgb(43, 36, 24), kInkDim = rgb(118, 102, 74), kInkFaint = rgb(160, 145, 115);
const ImU32 kGold = rgb(184, 150, 62), kGoldDeep = rgb(138, 109, 43), kGoldPale = rgb(227, 207, 148);
const ImU32 kCardTop = rgb(255, 255, 255), kCardBottom = rgb(236, 230, 214);
const ImU32 kCardHotTop = rgb(255, 253, 244), kCardHotBottom = rgb(246, 236, 205);
const ImU32 kOk = rgb(70, 120, 60), kWarn = rgb(160, 90, 30), kBad = rgb(160, 40, 40);

ImVec4 v4(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }

ImFont *g_font = nullptr;
float g_ui = 1.0f;  // UI scale (display DPI)
float px(float v) { return v * g_ui; }

// ---- small helpers -----------------------------------------------------------------------------------------------

fs::path u8p(const std::string &s) { return fs::u8path(s); }
bool is_file(const std::string &p) {
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(u8p(p), ec);
}
bool is_dir(const std::string &p) {
    std::error_code ec;
    return !p.empty() && fs::is_directory(u8p(p), ec);
}
std::string env(const char *n) {
    const char *v = std::getenv(n);
    return v != nullptr ? std::string(v) : std::string();
}
std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
std::string base_name(const std::string &p) {
    const auto s = p.find_last_of("/\\");
    return s == std::string::npos ? p : p.substr(s + 1);
}
int count_files(const std::string &dir, const char *prefix, const char *ext) {
    int n = 0;
    std::error_code ec;
    if (!is_dir(dir)) return 0;
    for (const auto &e : fs::directory_iterator(u8p(dir), ec)) {
        const std::string name = e.path().filename().u8string();
        if (name.rfind(prefix, 0) == 0 && name.size() > std::strlen(ext) &&
            lower(name.substr(name.size() - std::strlen(ext))) == ext)
            ++n;
    }
    return n;
}
std::vector<std::string> split(const std::string &s, char sep) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == sep) {
            if (!cur.empty()) out.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}
std::string join(const std::vector<std::string> &v, char sep) {
    std::string out;
    for (const std::string &s : v) {
        if (!out.empty()) out += sep;
        out += s;
    }
    return out;
}

// ---- drawing -----------------------------------------------------------------------------------------------------

// A card shaped like the game's buttons: pointed ends when `notch` > 0, a white-to-parchment gradient and a double
// gold edge.
void draw_card(ImDrawList *dl, ImVec2 a, ImVec2 b, float notch, bool hot, bool pressed, bool selected, bool disabled) {
    const float ym = (a.y + b.y) * 0.5f;
    auto shape = [&](float inset, std::vector<ImVec2> *pts) {
        const float n = std::max(0.0f, notch - inset * 0.4f);
        pts->clear();
        if (notch > 0) {
            *pts = {{a.x + n + inset, a.y + inset}, {b.x - n - inset, a.y + inset}, {b.x - inset, ym},
                    {b.x - n - inset, b.y - inset}, {a.x + n + inset, b.y - inset}, {a.x + inset, ym}};
        } else {
            *pts = {{a.x + inset, a.y + inset}, {b.x - inset, a.y + inset}, {b.x - inset, b.y - inset}, {a.x + inset, b.y - inset}};
        }
    };
    std::vector<ImVec2> outer, inner;
    shape(0, &outer);
    shape(px(3.5f), &inner);
    // Shadow.
    std::vector<ImVec2> sh = outer;
    for (ImVec2 &p : sh) p = ImVec2(p.x + px(1.5f), p.y + px(2.5f));
    dl->AddConvexPolyFilled(sh.data(), static_cast<int>(sh.size()), rgb(60, 45, 20, 40));
    const int v0 = dl->VtxBuffer.Size;
    dl->AddConvexPolyFilled(outer.data(), static_cast<int>(outer.size()), IM_COL32_WHITE);
    const int v1 = dl->VtxBuffer.Size;
    ImU32 top = hot || selected ? kCardHotTop : kCardTop, bottom = hot || selected ? kCardHotBottom : kCardBottom;
    if (pressed) std::swap(top, bottom);
    if (disabled) {
        top = rgb(240, 237, 230);
        bottom = rgb(222, 217, 205);
    }
    ImGui::ShadeVertsLinearColorGradientKeepAlpha(dl, v0, v1, a, ImVec2(a.x, b.y), top, bottom);
    const ImU32 edge = disabled ? kInkFaint : (selected || hot ? kGoldDeep : kGold);
    dl->AddPolyline(outer.data(), static_cast<int>(outer.size()), edge, ImDrawFlags_Closed, px(selected ? 2.0f : 1.4f));
    dl->AddPolyline(inner.data(), static_cast<int>(inner.size()), disabled ? rgb(205, 198, 182) : kGoldPale,
                    ImDrawFlags_Closed, px(1.0f));
}

void text_at(ImDrawList *dl, float size, ImVec2 pos, ImU32 col, const char *text) {
    dl->AddText(g_font, size, pos, col, text);
}
ImVec2 text_size(float size, const char *text) {
    return g_font->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
}

// A button shaped like the title screen's. Returns true when clicked.
bool hex_button(const char *id_label, ImVec2 size, float font_size = 0, bool disabled = false, bool pointed = true,
                bool selected = false) {
    if (font_size <= 0) font_size = px(19);
    const char *label_end = ImGui::FindRenderedTextEnd(id_label);
    const std::string label(id_label, label_end);
    ImGui::PushID(id_label);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("##b", size);
    const bool hovered = ImGui::IsItemHovered() && !disabled;
    const bool held = ImGui::IsItemActive() && !disabled;
    const bool clicked = ImGui::IsItemClicked() && !disabled;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 q(p.x + size.x, p.y + size.y);
    draw_card(dl, p, q, pointed ? std::min(size.y * 0.45f, px(22)) : 0, hovered, held, selected, disabled);
    const ImVec2 ts = text_size(font_size, label.c_str());
    text_at(dl, font_size, ImVec2(p.x + (size.x - ts.x) * 0.5f, p.y + (size.y - ts.y) * 0.5f - px(1)),
            disabled ? kInkFaint : kInk, label.c_str());
    if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
    ImGui::PopID();
    return clicked;
}

// "◆ TITLE ———" in gold.
void section_header(const char *title) {
    ImGui::Dummy(ImVec2(0, px(6)));
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = px(30), fs = px(21);
    const float cy = p.y + h * 0.5f, d = px(5);
    const ImVec2 dia[4] = {{p.x + d, cy - d}, {p.x + 2 * d, cy}, {p.x + d, cy + d}, {p.x, cy}};
    dl->AddConvexPolyFilled(dia, 4, kGold);
    const ImVec2 ts = text_size(fs, title);
    text_at(dl, fs, ImVec2(p.x + px(18), cy - ts.y * 0.5f - px(1)), kInk, title);
    const float x0 = p.x + px(28) + ts.x, x1 = p.x + ImGui::GetContentRegionAvail().x;
    if (x1 > x0) {
        dl->AddLine(ImVec2(x0, cy), ImVec2(x1, cy), kGoldPale, px(1));
        dl->AddLine(ImVec2(x0, cy + px(2.5f)), ImVec2(x1 - px(40), cy + px(2.5f)), kGoldPale, px(1));
    }
    ImGui::Dummy(ImVec2(0, h + px(4)));
}

// The size of dim_text, when a page wants its descriptions smaller (0: the normal size).
float g_dim_size = 0;

void dim_text(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    if (g_dim_size > 0) ImGui::PushFont(nullptr, g_dim_size);
    ImGui::PushStyleColor(ImGuiCol_Text, v4(kInkDim));
    ImGui::TextWrappedV(fmt, ap);
    ImGui::PopStyleColor();
    if (g_dim_size > 0) ImGui::PopFont();
    va_end(ap);
}

void coloured_text(ImU32 c, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    ImGui::PushStyleColor(ImGuiCol_Text, v4(c));
    ImGui::TextWrappedV(fmt, ap);
    ImGui::PopStyleColor();
    va_end(ap);
}

// ---- settings ----------------------------------------------------------------------------------------------------

struct Choice {
    const char *value, *label;
};
enum class Kind { kBool, kChoice, kSlider };
struct Setting {
    const char *section, *key, *label;
    Kind kind;
    std::vector<Choice> choices;
    const char *def;
    const char *help;
};

const std::vector<Choice> kFilters = {{"nearest", "Nearest (hard pixels)"}, {"sharp", "Sharp bilinear"},
                                      {"bilinear", "Bilinear (smooth)"},     {"2xsai", "2xSaI"},
                                      {"eagle2x", "Eagle2x"},                {"hq2x", "HQ2x"}};
const std::vector<Choice> kCharFilters = {{"same", "Same as Texture Filtering"}, {"nearest", "Nearest (hard pixels)"},
                                          {"bilinear", "Bilinear (smooth)"},     {"2xsai", "2xSaI"},
                                          {"eagle2x", "Eagle2x"},                {"hq2x", "HQ2x"}};
const std::vector<Choice> kOnOff = {{"true", "On"}, {"false", "Off"}};
const std::vector<Choice> kTimes = {{"1", "1x (off)"}, {"2", "2x"}, {"3", "3x"}, {"4", "4x"}, {"5", "5x"}};

const std::vector<Setting> kDisplay = {
    {"display", "window_mode", "Window mode", Kind::kChoice,
     {{"windowed", "Windowed"}, {"borderless", "Fullscreen (borderless)"}, {"exclusive", "Fullscreen (exclusive)"}},
     "windowed", "Borderless fills the desktop; exclusive takes over the display. F11 or Alt+Return switches in game."},
    {"display", "resolution", "Resolution", Kind::kChoice,
     {{"720", "720p"}, {"900", "900p"}, {"1080", "1080p"}, {"1440", "1440p"}, {"1800", "1800p"}, {"2160", "2160p (4K)"},
      {"2880", "2880p"}},
     "1080", "The height the game is drawn at."},
    {"display", "aspect", "Aspect ratio", Kind::kChoice,
     {{"auto", "Automatic (the screen's)"}, {"16:9", "16:9"}, {"16:10", "16:10"}, {"21:9", "21:9"}, {"4:3", "4:3"}},
     "auto", "Applies from the next start."},
    {"display", "target_fps", "Frame rate", Kind::kChoice,
     {{"60", "60"}, {"30", "30 (the game's own)"}, {"20", "20"}, {"15", "15"}},
     "60", "The game runs at the same speed at any frame rate."},
    {"display", "vsync", "V-Sync", Kind::kBool, kOnOff, "true",
     "Match frames to the display's refresh, without tearing. Off can lower input delay."},
    {"display", "filter", "Texture Filtering", Kind::kChoice, kFilters, "bilinear",
     "How the pixel-art picture is drawn: hard pixels, smoothed, or a pixel-art scaler."},
    {"display", "char_filter", "Character Scaling", Kind::kChoice, kCharFilters, "same",
     "The characters' own choice; the backgrounds keep Texture Filtering."},
    {"display", "ps1_textures", "PS1 textures", Kind::kChoice,
     {{"nearest", "Nearest (hard PS1 pixels)"}, {"bilinear", "Bilinear (the remaster's smoothing)"}},
     "nearest", "How the PS1 textures are sampled. Bilinear Texture Filtering always smooths them."},
    {"options", "face_display", "Show portraits", Kind::kBool, kOnOff, "true", "The speaker's portrait in message windows."},
    {"options", "achievement_notice", "Achievement notices", Kind::kBool, kOnOff, "true",
     "A message at the bottom of the screen when an achievement is unlocked."},
};

const std::vector<Setting> kAudio = {
    {"options", "bgm_volume", "Music volume", Kind::kSlider, {}, "50", nullptr},
    {"options", "se_volume", "Sound effects volume", Kind::kSlider, {}, "50", nullptr},
    {"options", "voice_volume", "Voice volume", Kind::kSlider, {}, "50", nullptr},
    {"audio", "ps1_music", "PS1 music", Kind::kBool, kOnOff, "true",
     "Play the soundtrack imported from your PS1 disc (Game Files) in place of the remaster's."},
    {"audio", "ps1_sound_effects", "PS1 sound effects", Kind::kBool, kOnOff, "true",
     "Play the sound effects imported from your PS1 disc in place of the remaster's."},
    {"audio", "undub", "Japanese voices", Kind::kBool, kOnOff, "false",
     "The Japanese voice track imported from your Japanese PS1 discs (Game Files)."},
    {"audio", "undubbed_voices", "Custom voices", Kind::kBool, kOnOff, "false",
     "Your own voice files in the custom-voices folder in place of the game's lines."},
};

const std::vector<Setting> kGameplay = {
    {"options", "text_speed", "Text speed", Kind::kChoice,
     {{"slow", "Slow"}, {"normal", "Normal"}, {"fast", "Fast"}, {"instant", "Instant"}}, "normal", nullptr},
    {"options", "auto_battle", "Auto battle", Kind::kBool, kOnOff, "false", nullptr},
    {"options", "tap_to_run", "Tap to run", Kind::kBool, kOnOff, "false",
     "On: a direction walks, pressed twice quickly (or held 3 s) runs. Off: a direction runs at once."},
    {"options", "gamepad", "Button layout", Kind::kChoice,
     {{"simple", "Simple"}, {"classic", "Classic (as on the PS1)"}}, "simple",
     "Classic swaps the confirm and cancel buttons, as on the PS1."},
    {"input", "confirm_button", "Controller confirm", Kind::kChoice,
     {{"south", "Bottom button (Xbox A / Cross)"}, {"east", "Right button (Xbox B / Circle)"}}, "south", nullptr},
    {"input", "cancel_button", "Controller cancel", Kind::kChoice,
     {{"east", "Right button (Xbox B / Circle)"}, {"south", "Bottom button (Xbox A / Cross)"}}, "east", nullptr},
    {"input", "rumble_intensity", "Rumble Intensity", Kind::kChoice,
     {{"0", "0% (off)"}, {"25", "25%"}, {"50", "50%"}, {"75", "75%"}, {"100", "100%"}}, "100",
     "Controller rumble with attacks, traps and explosions, as on the PS1."},
    {"input", "fast_forward_toggle", "Fast-forward button", Kind::kBool, kOnOff, "true",
     "Press F5 or left analog button (L3) to toggle fast forward speed."},
    {"extras", "materialism", "Materialism", Kind::kBool, kOnOff, "false", nullptr},
    {"extras", "double_damage", "Double damage", Kind::kBool, kOnOff, "false", nullptr},
    {"extras", "immunity", "Immunity", Kind::kBool, kOnOff, "false", nullptr},
    {"extras", "quick_healer", "Quick healer", Kind::kBool, kOnOff, "false", nullptr},
};

const std::vector<Setting> kCheats = {
    {"cheats", "materialize_modifier", "Materialize Points (MP) multiplier", Kind::kChoice, kTimes, "1",
     "Multiplies the points awarded each chapter and found in the field."},
    {"cheats", "exp_modifier", "Experience (EXP) multiplier", Kind::kChoice, kTimes, "1",
     "Multiplies battle EXP."},
    {"cheats", "unlock_movie_gallery", "Unlock the movie gallery", Kind::kBool, kOnOff, "false", nullptr},
    {"cheats", "unlock_voice_gallery", "Unlock the voice gallery", Kind::kBool, kOnOff, "false", nullptr},
    {"cheats", "unlimited_hp_mp_exp", "Unlimited Materialize Points and EXP", Kind::kBool, kOnOff, "false",
     "Materialize Points and the Exp. Orb stay at 999,999 and DME stays full."},
    {"cheats", "infinite_hp", "Never die", Kind::kBool, kOnOff, "false", "Nobody in the party can die in battle."},
    {"cheats", "unlock_all_characters", "Unlock all characters", Kind::kBool, kOnOff, "false",
     "Saves keep what you really have: turning it off again gives back what you had."},
    {"cheats", "unlock_all_abilities", "Unlock all abilities", Kind::kBool, kOnOff, "false", nullptr},
    {"cheats", "unlock_all_items", "Unlock all items", Kind::kBool, kOnOff, "false", nullptr},
    {"cheats", "win_battle", "Instant Victory button", Kind::kBool, kOnOff, "true",
     "In a battle, F9 or the right analog button (R3) wins the battle"},
};

// video.ps1_movies: the PS1 opening and ending imported on the Video page play in place of the Android ones.
const std::vector<Setting> kVideo = {
    {"video", "ps1_movies", "PS1 opening and ending", Kind::kBool, kOnOff, "false",
     "Plays the extracted PlayStation opening and ending in place of the Android ones: the Japanese disc's while "
     "Japanese voices are on (Audio), else the US disc's."},
};

// ---- state -------------------------------------------------------------------------------------------------------

enum Page { kPagePlay, kPageFiles, kPageDisplay, kPageVideo, kPageAudio, kPageGameplay, kPageCheats, kPageCount };
const char *kPageNames[kPageCount] = {"PLAY", "GAME FILES", "DISPLAY", "VIDEO", "AUDIO", "GAMEPLAY", "CHEATS"};

struct App {
    ValkyriePaths paths;
    std::string game_exe;
    std::string example_ini;
    IniFile ini;
    bool ini_exists = false;
    std::map<std::string, std::string> values;  // "section.key" -> value shown
    bool dirty = false;

    // Game files (kept in launcher.ini).
    std::vector<std::string> apks;
    std::string us1, us2, jp1, jp2;
    bool want_sfx = true, want_music = true, want_voices = false;
    bool overwrite = false;          // this import replaces the files imported before (asked in replace_popup)
    bool overwrite_prompt = false;   // open replace_popup

    // Status.
    bool have_data = false;
    int n_sfx = 0, n_bgm = 0, n_voices = 0;

    // A running import.
    ChildProcess child;
    std::string task;  // "game data" / "PS1 audio"
    double task_progress = -1;
    std::string task_line;
    std::vector<std::string> task_results;
    std::string task_name_done;  // the task those results belong to
    bool show_discs = false;  // scroll Game Files to the disc rows
    std::string task_last;  // the last other line (shown when the task fails without a result)
    std::string message;  // bottom status line
    ImU32 message_colour = kInkDim;

    // Updates. check -> (newer) download -> verify and install (a thread) -> restart.
    enum class Update { kOff, kIdle, kChecking, kUpToDate, kAvailable, kDownloading, kInstalling, kReady, kFailed };
    Update update = Update::kIdle;
    bool check_updates = true, auto_update = true;  // launcher.ini [updates]
    bool close_on_play = true;  // launcher.ini [launch] close: the launcher closes when the game starts
    bool update_by_hand = false;                    // the player pressed Check for updates
    ChildProcess update_child;
    // The volume tests (the game's --volume-test), one each for music, sfx and voice, so they can play together.
    ChildProcess volume_child[3];
    std::string volume_written[3];  // the volumes last given to each
    ReleaseInfo release;
    ReleaseAsset asset;
    std::string update_dir, update_error;
    std::shared_ptr<std::atomic<double>> install_progress = std::make_shared<std::atomic<double>>(0.0);
    std::shared_ptr<std::atomic<int>> install_state = std::make_shared<std::atomic<int>>(0);  // 1 ok, 2 failed
    std::shared_ptr<std::string> install_error = std::make_shared<std::string>();

    // Import from your phone (Game Files; phone_import.h): adb on a worker thread.
    PhoneLink phone;
    Uint32 phone_checked = 0;  // when adb was last looked for / the phones last listed (SDL ticks)
    Uint32 phone_listed = 0;
    int files_tab = 0;  // Game Files > Android game: 0 Connect with USB, 1 Connect via Wi-Fi, 2 Import APK file
    QrPairing qr;
    int qr_size = 0;
    Uint32 qr_started = 0;  // when the QR code was made (SDL ticks)
    bool qr_after_restart = false;  // Restart adb on the Wi-Fi tab: a new QR code once the server is back
    std::vector<unsigned char> qr_dark;
    std::string phone_serial;  // the phone chosen in the list
    char pair_address[64] = "", pair_code[16] = "", connect_address[64] = "";
    std::string phone_dir;  // the APKs copied from the phone, while they are imported (removed afterwards)

    bool portable_prompt = false;
    bool want_quit = false;
    Page page = kPagePlay;
};

std::string key_of(const Setting &s) { return std::string(s.section) + "." + s.key; }

std::string launcher_ini_path(const App &a) { return a.paths.save_dir + "/launcher.ini"; }

void refresh_paths(App &a) {
    a.paths = valkyrie_paths();  // with the player's VALKYRIE_* overrides, as the game sees them
}

// A custom audio folder: VALKYRIE_CUSTOM_<name> when set, else <custom root>/<folder>.
std::string custom_dir(const App &a, const char *var, const char *folder) {
    const std::string v = env(var);
    return !v.empty() && v != "0" ? v : a.paths.custom_root + "/" + folder;
}

void refresh_status(App &a) {
    a.have_data = is_file(a.paths.data_dir + "/libmygame_image.bin") && is_dir(a.paths.data_dir + "/assets");
    a.n_sfx = count_files(custom_dir(a, "VALKYRIE_CUSTOM_SFX", "custom-sfx"), "se-", ".wav");
    a.n_bgm = count_files(custom_dir(a, "VALKYRIE_CUSTOM_BGM", "custom-bgm"), "bgm-", ".flac");
    a.n_voices = count_files(custom_dir(a, "VALKYRIE_CUSTOM_UNDUB", "custom-undub"), "vo-", ".flac");
}

void load_settings(App &a) {
    a.ini = IniFile();
    a.ini_exists = a.ini.load(a.paths.settings_file, a.example_ini);
    a.values.clear();
    for (const auto *list : {&kDisplay, &kAudio, &kVideo, &kGameplay, &kCheats}) {
        for (const Setting &s : *list) {
            std::string v;
            a.values[key_of(s)] = a.ini.get(s.section, s.key, &v) && !v.empty() ? lower(v) : s.def;
        }
    }
    a.dirty = false;
}

bool save_settings(App &a) {
    for (const auto *list : {&kDisplay, &kAudio, &kVideo, &kGameplay, &kCheats}) {
        for (const Setting &s : *list) {
            std::string cur;
            const std::string &want = a.values[key_of(s)];
            if (!a.ini.get(s.section, s.key, &cur) || lower(cur) != want) a.ini.set(s.section, s.key, want);
        }
    }
    std::string err;
    if (!a.ini.save(a.paths.settings_file, &err)) {
        a.message = "Settings not saved: " + err;
        a.message_colour = kBad;
        return false;
    }
    a.ini_exists = true;
    a.dirty = false;
    a.message = "Settings saved to " + a.paths.settings_file;
    a.message_colour = kOk;
    return true;
}

void load_launcher_ini(App &a) {
    IniFile f;
    if (!f.load(launcher_ini_path(a))) return;
    std::string v;
    if (f.get("files", "apks", &v)) a.apks = split(v, '|');
    f.get("files", "us_disc_1", &a.us1);
    f.get("files", "us_disc_2", &a.us2);
    f.get("files", "jp_disc_1", &a.jp1);
    f.get("files", "jp_disc_2", &a.jp2);
    if (f.get("import", "sound_effects", &v)) a.want_sfx = v == "true";
    if (f.get("import", "music", &v)) a.want_music = v == "true";
    if (f.get("import", "japanese_voices", &v)) a.want_voices = v == "true";
    if (f.get("updates", "check", &v)) a.check_updates = v != "false";
    if (f.get("updates", "install_automatically", &v)) a.auto_update = v != "false";
    if (f.get("launch", "close", &v)) a.close_on_play = v != "false";
}

void save_launcher_ini(App &a) {
    IniFile f;
    f.load(launcher_ini_path(a));
    f.set("files", "apks", join(a.apks, '|'));
    f.set("files", "us_disc_1", a.us1);
    f.set("files", "us_disc_2", a.us2);
    f.set("files", "jp_disc_1", a.jp1);
    f.set("files", "jp_disc_2", a.jp2);
    f.set("import", "sound_effects", a.want_sfx ? "true" : "false");
    f.set("import", "music", a.want_music ? "true" : "false");
    f.set("import", "japanese_voices", a.want_voices ? "true" : "false");
    f.set("updates", "check", a.check_updates ? "true" : "false");
    f.set("updates", "install_automatically", a.auto_update ? "true" : "false");
    f.set("launch", "close", a.close_on_play ? "true" : "false");
    std::string err;
    f.save(launcher_ini_path(a), &err);
}

// The environment the game gets from the launcher. The game picks the same folders itself (src/user_paths.cpp, and
// it inherits any VALKYRIE_* overrides); it only must not open dialogs, its output being read here.
std::vector<std::string> child_env(const App &) { return {"VALKYRIE_NO_DIALOGS=1"}; }

void start_task(App &a, const char *name, const std::vector<std::string> &args) {
    std::string err;
    a.task_results.clear();
    a.task_last.clear();
    a.task_line = "starting...";
    a.task_progress = -1;
    if (!a.child.start(a.game_exe, args, child_env(a), &err)) {
        a.message = err;
        a.message_colour = kBad;
        return;
    }
    a.task = name;
}

// After a PS1 audio import: the parts imported (sound effects, music, Japanese voices) are switched on and saved to vp-settings.ini at
// once, so the next game start plays them. Only these values are written; other unsaved edits stay unsaved.
void enable_imported_audio(App &a) {
    bool changed = false;
    const std::pair<bool, const char *> parts[] = {{a.want_sfx && a.n_sfx > 0, "ps1_sound_effects"},
                                                   {a.want_music && a.n_bgm > 0, "ps1_music"},
                                                   {a.want_voices && a.n_voices > 0, "undub"}};
    for (const auto &[imported, key] : parts) {
        if (!imported) continue;
        std::string cur;
        if (!a.ini.get("audio", key, &cur) || lower(cur) != "true") {
            a.ini.set("audio", key, "true");
            changed = true;
        }
        a.values[std::string("audio.") + key] = "true";
    }
    if (!changed) return;
    std::string err;
    if (a.ini.save(a.paths.settings_file, &err)) {
        a.ini_exists = true;
        a.message = "PS1 audio imported and switched on (Audio page).";
    } else {
        a.message += " (Settings not saved: " + err + ")";
        a.message_colour = kBad;
    }
}

void poll_task(App &a) {
    for (const std::string &l : a.child.take_lines()) {
        if (l.rfind("progress ", 0) == 0) {
            const auto sp = l.find(' ', 9);
            a.task_progress = std::atof(l.substr(9, sp - 9).c_str());
            if (sp != std::string::npos) a.task_line = l.substr(sp + 1);
        } else if (l.rfind("result ", 0) == 0) {
            a.task_results.push_back(l.substr(7));
        } else if (l.rfind("game data:", 0) == 0 || l.rfind("Lenneth Recomp will", 0) == 0) {
            a.task_line = l;
        } else if (!l.empty()) {
            a.task_last = l;
        }
    }
    if (!a.task.empty() && !a.child.running()) {
        for (const std::string &l : a.child.take_lines())
            if (l.rfind("result ", 0) == 0) a.task_results.push_back(l.substr(7));
        const bool ok = a.child.exit_code() == 0;
        char code[48];
        std::snprintf(code, sizeof code, " (exit code 0x%x)", static_cast<unsigned>(a.child.exit_code()));
        a.message = a.task + (ok ? ": done" : ": did not finish") +
                    (a.task_results.empty() ? (ok ? std::string() : std::string(code) + ": " + a.task_last) : " - " + a.task_results.back());
        a.message_colour = ok ? kOk : kBad;
        const bool was_ps1 = a.task == "PS1 audio";
        a.task_name_done = a.task;
        a.task.clear();
        if (!a.phone_dir.empty()) {  // the files copied from the phone: imported (or not), no longer needed
            std::error_code ec;
            fs::remove_all(u8p(a.phone_dir), ec);
            a.phone_dir.clear();
        }
        refresh_status(a);
        if (ok && was_ps1) enable_imported_audio(a);
    }
}

// The game data import (Game Files): the APKs given.
void import_game_data(App &a) {
    for (const std::string &p : a.apks) {
        std::error_code ec;
        if (!fs::exists(u8p(p), ec)) {  // moved or renamed since it was chosen
            a.message = "Cannot find " + fs::path(u8p(p)).filename().u8string() +
                        ": it may have been moved or renamed. Choose the APK files again.";
            a.message_colour = kBad;
            return;
        }
    }
    std::vector<std::string> args{"--import-only"};
    for (const std::string &p : a.apks) args.push_back(p);
    save_launcher_ini(a);
    start_task(a, "Game data", args);
}

// ---- import from your phone ---------------------------------------------------------------------------------------

// The launcher's data folder (holding game-data): Platform-Tools downloaded by the launcher, and the APKs copied from
// the phone while they are imported.
std::string phone_root(const App &a) {
    const std::string base = !a.paths.data_dir.empty() ? a.paths.data_dir : a.paths.save_dir + "/game-data";
    return u8p(base).parent_path().u8string();
}
std::string phone_copy_dir(const App &a) { return phone_root(a) + "/phone-import"; }

void find_phone_adb(App &a) {
    a.phone.set_adb(find_adb({phone_root(a), a.paths.program_dir, a.paths.install_dir}));
    a.phone_checked = SDL_GetTicks();
}

void new_qr_code(App &a) {
    a.qr = make_qr_pairing();
    a.qr_started = SDL_GetTicks();
    if (!qr_modules(qr_text(a.qr), &a.qr_size, &a.qr_dark)) a.qr_size = 0;
    a.phone.pair_qr(a.qr);
}

// Each frame: the copy finished -> the import; adb looked for again while it is missing (Platform-Tools unpacked by
// hand or downloaded); the phones listed again every few seconds while the USB or Wi-Fi tab is open.
void poll_phone(App &a) {
    std::vector<std::string> files;
    if (a.task.empty() && a.phone.take_pulled(&files)) {  // (waits while the PS1 audio is imported)
        std::vector<std::string> args{"--import-only"};
        args.insert(args.end(), files.begin(), files.end());
        a.phone_dir = phone_copy_dir(a);
        start_task(a, "Game data", args);
        if (a.task.empty()) {  // did not start
            std::error_code ec;
            fs::remove_all(u8p(a.phone_dir), ec);
            a.phone_dir.clear();
        }
    }
    const PhoneLink::Status s = a.phone.status();
    const Uint32 now = SDL_GetTicks();
    if (s.busy || a.page != kPageFiles) return;
    if (a.phone.adb().empty()) {
        if (now - a.phone_checked > 2000) find_phone_adb(a);
    } else if (a.files_tab != 2 && now - a.phone_listed > 3000) {
        a.phone_listed = now;
        a.phone.list_devices(true);
    }
}

void import_ps1(App &a) {
    std::vector<std::string> args{"--import-ps1"};
    if (a.want_sfx) args.push_back("--sfx");
    if (a.want_music) args.push_back("--music");
    if (a.want_voices) args.push_back("--voices");
    if (a.overwrite) args.push_back("--overwrite");
    for (const std::string *p : {&a.us1, &a.us2, &a.jp1, &a.jp2})
        if (!p->empty()) args.push_back(*p);
    save_launcher_ini(a);
    start_task(a, "PS1 audio", args);
}

// The Video page's extractions (the game's --import-video).
void import_videos(App &a, bool android) {
    std::vector<std::string> args{"--import-video", android ? "--android" : "--ps1"};
    if (!android)
        for (const std::string *p : {&a.us1, &a.us2, &a.jp1, &a.jp2})
            if (!p->empty()) args.push_back(*p);
    save_launcher_ini(a);
    start_task(a, android ? "Android videos" : "PS1 videos", args);
}

// <save folder>/logs: game.log (the game's output, from the launcher), game-previous.log (the run before), and the
// game's own crash.log and memory.log.
std::string logs_dir(const ValkyriePaths &p) { return p.save_dir + "/logs"; }

// Where this run's output goes; the last run's log is kept as game-previous.log.
std::string game_log(const ValkyriePaths &p) {
    const fs::path dir = u8p(logs_dir(p));
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (fs::exists(dir / "game.log", ec)) fs::rename(dir / "game.log", dir / "game-previous.log", ec);
    return (dir / "game.log").u8string();
}

// ---- updates -------------------------------------------------------------------------------------------------------

// The releases API URL; LENNETH_UPDATE_API replaces it (tests: a file:// URL).
std::string update_api() {
    if (const std::string e = env("LENNETH_UPDATE_API"); !e.empty()) return e;
    const std::string repo = VALKYRIE_GITHUB_REPO;
    return repo.empty() ? std::string() : "https://api.github.com/repos/" + repo + "/releases/latest";
}

// A release build has a version number; a developer or CI build ("dev", "dev-1a2b3c4") only updates by hand.
bool numbered_version() {
    return std::isdigit(static_cast<unsigned char>(VALKYRIE_VERSION_STRING[0])) != 0 || env("LENNETH_LAUNCHER_TEST_UPDATE") == "1";
}

// The archive's platform name; LENNETH_UPDATE_PLATFORM replaces it (tests of a developer build).
std::string update_platform() {
    const std::string e = env("LENNETH_UPDATE_PLATFORM");
    return !e.empty() ? e : std::string(VALKYRIE_PLATFORM);
}

std::string read_file(const std::string &path) {
    std::ifstream f(u8p(path), std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
}

void update_fail(App &a, const std::string &why) {
    a.update = App::Update::kFailed;
    a.update_error = why;
    if (a.update_by_hand) {
        a.message = "Update: " + why;
        a.message_colour = kBad;
    }
}

// The .app of a macOS copy installed from the disk image (no portable.txt beside it, so likely in /Applications), else
// empty. Updates then stay inside the bundle: the folder around it holds other programs.
std::string installed_app(const ValkyriePaths &p) {
#if defined(__APPLE__)
    const std::string tail = "/Contents/MacOS";
    std::error_code ec;
    if (p.program_dir.size() > tail.size() &&
        p.program_dir.compare(p.program_dir.size() - tail.size(), tail.size(), tail) == 0 &&
        !fs::exists(u8p(valkyrie_portable_marker()), ec))
        return p.program_dir.substr(0, p.program_dir.size() - tail.size());
#endif
    (void)p;
    return {};
}

void check_for_updates(App &a, bool by_hand) {
    if (a.update == App::Update::kChecking || a.update == App::Update::kDownloading ||
        a.update == App::Update::kInstalling || a.update == App::Update::kReady)
        return;
    a.update_by_hand = by_hand;
    const std::string url = update_api();
    if (url.empty()) {
        a.update = App::Update::kOff;
        if (by_hand) {
            a.message = "Updates: this build has no release page to check.";
            a.message_colour = kInkDim;
        }
        return;
    }
    a.update_dir = (installed_app(a.paths).empty() ? a.paths.install_dir : a.paths.save_dir) + "/.update-download";
    std::error_code ec;
    fs::create_directories(u8p(a.update_dir), ec);
    std::string err;
    if (!a.update_child.start("curl",
                              {"-fsSL", "--retry", "2", "-A", "LennethRecomp-Launcher", "-H",
                               "Accept: application/vnd.github+json", "-o", a.update_dir + "/latest.json", url},
                              {}, &err)) {
        return update_fail(a, "curl is needed to check for updates (" + err + ")");
    }
    a.update = App::Update::kChecking;
    if (by_hand) {
        a.message = "Checking for updates...";
        a.message_colour = kInkDim;
    }
}

void download_update(App &a) {
    const ReleaseAsset *sums = nullptr;
    for (const ReleaseAsset &r : a.release.assets)
        if (r.name == "SHA256SUMS.txt") sums = &r;
    if (sums == nullptr) return update_fail(a, "the release has no SHA256SUMS.txt");
    std::error_code ec;
    fs::remove(u8p(a.update_dir + "/" + a.asset.name), ec);
    std::string err;
    if (!a.update_child.start("curl",
                              {"-fsSL", "--retry", "2", "-A", "LennethRecomp-Launcher", "-o",
                               a.update_dir + "/" + a.asset.name + ".part", a.asset.url, "-o",
                               a.update_dir + "/SHA256SUMS.txt", sums->url},
                              {}, &err))
        return update_fail(a, err);
    a.update = App::Update::kDownloading;
}

void install_update(App &a) {
    const std::string zip = a.update_dir + "/" + a.asset.name;
    std::error_code ec;
    fs::rename(u8p(zip + ".part"), u8p(zip), ec);
    if (ec) return update_fail(a, "the download is missing");
    a.update = App::Update::kInstalling;
    a.install_progress->store(0);
    a.install_state->store(0);
    auto progress = a.install_progress;
    auto state = a.install_state;
    auto error = a.install_error;
    const std::string sums_path = a.update_dir + "/SHA256SUMS.txt", name = a.asset.name;
    const std::string app = installed_app(a.paths), root = app.empty() ? a.paths.install_dir : app;
    const std::string only = app.empty() ? "" : "Lenneth Recomp.app/";
    std::thread([=] {
        const std::string want = sum_for(read_file(sums_path), name);
        const std::string got = sha256_file(zip);
        std::string err;
        bool ok = false;
        if (want.empty()) err = name + " is not in SHA256SUMS.txt";
        else if (got != want) err = "the download is damaged (checksum differs); try again";
        else ok = apply_update(zip, root, [&](double f) { progress->store(f); }, &err, only);
        *error = err;
        state->store(ok ? 1 : 2);
    }).detach();
}

// The launcher of this installation (just updated): started again in place of this one.
std::string launcher_exe(const ValkyriePaths &p) {
#if defined(_WIN32)
    return p.program_dir + "/LennethRecomp.exe";
#else
    return p.program_dir + "/LennethRecomp";
#endif
}

void restart_after_update(App &a) {
    std::string err;
    if (ChildProcess::launch_detached(launcher_exe(a.paths), {}, &err)) a.want_quit = true;
    else update_fail(a, err);
}

void poll_update(App &a) {
    a.update_child.take_lines();
    if (a.update == App::Update::kChecking && !a.update_child.running()) {
        if (a.update_child.exit_code() != 0) return update_fail(a, "could not reach GitHub (curl exit code " +
                                                                       std::to_string(a.update_child.exit_code()) + ")");
        std::string err;
        if (!parse_release(read_file(a.update_dir + "/latest.json"), &a.release, &err)) return update_fail(a, err);
        if (compare_versions(a.release.version, VALKYRIE_VERSION_STRING) <= 0 && numbered_version()) {
            a.update = App::Update::kUpToDate;
            if (a.update_by_hand) {
                a.message = std::string("Lenneth Recomp ") + VALKYRIE_VERSION_STRING + " is the latest version.";
                a.message_colour = kOk;
            }
            return;
        }
        const std::string want = "lenneth-recomp-" + update_platform() + "-" + a.release.version + ".zip";
        a.asset = ReleaseAsset();
        for (const ReleaseAsset &r : a.release.assets)
            if (r.name == want) a.asset = r;
        if (a.asset.name.empty()) return update_fail(a, "version " + a.release.version + " has no " + want);
        a.update = App::Update::kAvailable;
        if (a.update_by_hand) {
            a.message = "Version " + a.release.version + " is available.";
            a.message_colour = kOk;
        }
        if (a.auto_update && !a.update_by_hand && numbered_version()) download_update(a);
    } else if (a.update == App::Update::kDownloading && !a.update_child.running()) {
        if (a.update_child.exit_code() != 0)
            return update_fail(a, "the download failed (curl exit code " + std::to_string(a.update_child.exit_code()) + ")");
        install_update(a);
    } else if (a.update == App::Update::kInstalling && a.install_state->load() != 0) {
        if (a.install_state->load() == 2) return update_fail(a, *a.install_error);
        std::error_code ec;
        fs::remove_all(u8p(a.update_dir), ec);
        a.update = App::Update::kReady;
        a.message = "Version " + a.release.version + " is installed.";
        a.message_colour = kOk;
    }
}

// Downloaded so far, 0..1 (the size of the .part file against the release's).
double download_fraction(const App &a) {
    std::error_code ec;
    const auto n = fs::file_size(u8p(a.update_dir + "/" + a.asset.name + ".part"), ec);
    return ec || a.asset.size == 0 ? -1 : std::min(1.0, static_cast<double>(n) / static_cast<double>(a.asset.size));
}

bool updating(const App &a) { return a.update == App::Update::kInstalling; }

// ---- volume test (Audio page) ----------------------------------------------------------------------------------------
// The play button after each volume slider: the game (--volume-test <file> <kind>) plays one sample of that row's kind
// once (a music track, a menu sound, a voice line) at the sliders' values, read from
// <save>/logs/volume-test-<kind>.txt, which is rewritten when a slider moves. Each row has its own player, so music
// can go on while a sound effect or a voice line plays over it; a row's button pressed again while it plays stops it
// (Play, or the launcher closing, stops them all).
const char *const kVolumeKinds[3] = {"music", "sfx", "voice"};

std::string volume_file(const App &a, int k) { return logs_dir(a.paths) + "/volume-test-" + kVolumeKinds[k] + ".txt"; }

std::string volume_text(App &a) {
    return a.values["options.bgm_volume"] + " " + a.values["options.se_volume"] + " " + a.values["options.voice_volume"];
}

void write_volume_file(App &a, int k, const std::string &text) {
    std::error_code ec;
    fs::create_directories(u8p(logs_dir(a.paths)), ec);
    std::ofstream out(u8p(volume_file(a, k)), std::ios::binary | std::ios::trunc);
    out << text;
    a.volume_written[k] = text;
}

bool volume_playing(const App &a, int k) { return a.volume_child[k].running(); }

void stop_volume_test(App &a, int k) {
    if (!a.volume_child[k].running()) return;
    write_volume_file(a, k, "stop");
    a.volume_child[k].kill();
}

// All of them, waiting (up to 1 s) until they have ended: Play then starts the game in silence.
void stop_volume_tests(App &a) {
    for (int k = 0; k < 3; ++k) stop_volume_test(a, k);
    for (int i = 0; i < 20 && (a.volume_child[0].running() || a.volume_child[1].running() || a.volume_child[2].running()); ++i)
        SDL_Delay(50);
}

void toggle_volume_test(App &a, int k) {
    if (volume_playing(a, k)) {
        stop_volume_test(a, k);
        return;
    }
    write_volume_file(a, k, volume_text(a));
    std::string err;
    if (!a.volume_child[k].start(a.game_exe, {"--volume-test", volume_file(a, k), kVolumeKinds[k]}, child_env(a), &err)) {
        a.message = "Volume test: " + err;
        a.message_colour = kBad;
    }
}

// Every frame: the sliders' values to the tests that play.
void poll_volume_test(App &a) {
    const std::string text = volume_text(a);
    for (int k = 0; k < 3; ++k) {
        a.volume_child[k].take_lines();
        if (a.volume_child[k].running() && text != a.volume_written[k]) write_volume_file(a, k, text);
    }
}

// The button: a triangle (play) or a square (stop) on a small card.
void volume_button(App &a, int k) {
    const float h = ImGui::GetFrameHeight();
    const bool playing = volume_playing(a, k);
    const bool off = !a.have_data;
    const bool clicked = hex_button("##volume_test", ImVec2(px(54), h), px(16), off);
    const ImVec2 lo = ImGui::GetItemRectMin(), hi = ImGui::GetItemRectMax();
    const ImVec2 c((lo.x + hi.x) * 0.5f, (lo.y + hi.y) * 0.5f);
    const float r = px(7);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImU32 col = off ? kInkFaint : kGoldDeep;
    if (playing) {
        dl->AddRectFilled(ImVec2(c.x - r * 0.8f, c.y - r * 0.8f), ImVec2(c.x + r * 0.8f, c.y + r * 0.8f), col);
    } else {
        dl->AddTriangleFilled(ImVec2(c.x - r * 0.7f, c.y - r), ImVec2(c.x - r * 0.7f, c.y + r), ImVec2(c.x + r, c.y), col);
    }
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("%s", off ? "Import the game data first (Game Files)."
                                    : playing ? "Stop the sample."
                                              : k == 0 ? "Play a music track at this volume."
                                              : k == 1 ? "Play a sound effect at this volume."
                                                       : "Play a voice line at this volume.");
    if (clicked) toggle_volume_test(a, k);
}

bool play(App &a) {
    stop_volume_tests(a);
    if (updating(a)) return false;  // the game's files are being replaced
    if (a.dirty && !save_settings(a)) return false;
    save_launcher_ini(a);
    std::string err;
    if (!ChildProcess::launch_detached(a.game_exe, {"--window"}, &err, game_log(a.paths))) {
        a.message = err;
        a.message_colour = kBad;
        return false;
    }
    return true;
}

// Moves the player's files between the data folder and the portable folder.
std::string move_files(const ValkyriePaths &from, const ValkyriePaths &to) {
    std::vector<std::pair<std::string, std::string>> moves;
    auto add = [&](const std::string &a, const std::string &b) {
        if (!a.empty() && !b.empty() && a != b) moves.emplace_back(a, b);
    };
    add(from.settings_file, to.settings_file);
    add(from.data_dir, to.data_dir);
    for (const char *n : {"custom-bgm", "custom-sfx", "custom-undub", "custom-voices", "custom-videos"})
        add(from.custom_root + "/" + n, to.custom_root + "/" + n);
    add(logs_dir(from), logs_dir(to));
    std::error_code ec;
    if (is_dir(from.save_dir)) {  // the saves: the files of the save folder
        for (const auto &e : fs::directory_iterator(u8p(from.save_dir), ec)) {
            if (!e.is_regular_file()) continue;
            const std::string name = e.path().filename().u8string();
            if (from.save_dir + "/" + name == from.settings_file) continue;
            add(from.save_dir + "/" + name, to.save_dir + "/" + name);
        }
    }
    int moved = 0, skipped = 0;
    std::string failed;
    for (const auto &m : moves) {
        const fs::path a = u8p(m.first), b = u8p(m.second);
        if (!fs::exists(a, ec)) continue;
        if (fs::exists(b, ec)) {
            ++skipped;
            continue;
        }
        fs::create_directories(b.parent_path(), ec);
        fs::rename(a, b, ec);
        if (ec) {  // another drive: copy, then remove
            ec.clear();
            fs::copy(a, b, fs::copy_options::recursive, ec);
            if (!ec) fs::remove_all(a, ec);
        }
        if (ec) failed = m.first;
        else ++moved;
    }
    std::string out = std::to_string(moved) + " moved";
    if (skipped) out += ", " + std::to_string(skipped) + " left (already there)";
    if (!failed.empty()) out += "; could not move " + failed;
    return out;
}

// The marker's text; scripts/ci/package_release.py writes the same into each release.
const char kPortableText[] =
    "Lenneth Recomp keeps its settings, saves, logs, game data and imported audio in this folder (save, game-data,\n"
    "custom-* and vp-settings.ini) while this file is here.\n"
    "Delete it, or switch Portable off in the launcher's Game Files page, to use your user data folder instead.\n";

void set_portable(App &a, bool on, bool move) {
    const ValkyriePaths from = a.paths;
    const std::string marker = valkyrie_portable_marker();
    std::error_code ec;
    if (on) {
        std::ofstream f(u8p(marker));
        f << kPortableText;
        if (!f) {
            a.message = "Cannot write " + marker + " (is the folder read-only?)";
            a.message_colour = kBad;
            return;
        }
    } else {
        fs::remove(u8p(marker), ec);
    }
    if (a.dirty) save_settings(a);
    save_launcher_ini(a);
    refresh_paths(a);
    std::string moved;
    if (move) moved = move_files(from, a.paths);
    load_settings(a);
    load_launcher_ini(a);
    refresh_status(a);
    a.message = std::string(on ? "Portable: everything is kept in " + a.paths.install_dir
                               : "Using your user data folder " + a.paths.save_dir) +
                (move ? " (" + moved + ")" : "");
    a.message_colour = kOk;
}

// ---- widgets -----------------------------------------------------------------------------------------------------

float label_width() { return std::min(px(250), ImGui::GetContentRegionAvail().x * 0.42f); }

void row_label(const char *label, const char *help) {
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    if (help != nullptr && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", help);
    ImGui::SameLine(label_width());
}

void setting_row(App &a, const Setting &s) {
    ImGui::PushID(s.key);
    row_label(s.label, s.help);
    std::string &v = a.values[key_of(s)];
    ImGui::SetNextItemWidth(std::min(px(360), ImGui::GetContentRegionAvail().x));
    if (s.kind == Kind::kBool) {
        bool b = v == "true";
        if (ImGui::Checkbox("##v", &b)) {
            v = b ? "true" : "false";
            a.dirty = true;
        }
        ImGui::SameLine();
        ImGui::TextColored(v4(kInkDim), "%s", b ? "On" : "Off");
    } else if (s.kind == Kind::kSlider) {
        int n = std::atoi(v.c_str());
        if (ImGui::SliderInt("##v", &n, 0, 100)) {
            v = std::to_string(n);
            a.dirty = true;
        }
        if (std::strcmp(s.section, "options") == 0 && std::strstr(s.key, "_volume") != nullptr) {
            ImGui::SameLine(0, px(10));
            const std::string k = s.key;
            volume_button(a, k == "bgm_volume" ? 0 : k == "se_volume" ? 1 : 2);
        }
    } else {
        const char *shown = v.c_str();
        for (const Choice &c : s.choices)
            if (v == c.value) shown = c.label;
        if (ImGui::BeginCombo("##v", shown)) {
            for (const Choice &c : s.choices) {
                const bool sel = v == c.value;
                if (ImGui::Selectable(c.label, sel)) {
                    v = c.value;
                    a.dirty = true;
                }
                if (sel) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }
    if (s.help != nullptr) {
        ImGui::SetCursorPosX(label_width());
        ImGui::PushStyleColor(ImGuiCol_Text, v4(kInkFaint));
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + std::min(px(520), ImGui::GetContentRegionAvail().x));
        ImGui::SetWindowFontScale(0.85f);
        ImGui::TextWrapped("%s", s.help);
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
    }
    ImGui::Dummy(ImVec2(0, px(4)));
    ImGui::PopID();
}

void settings_page(App &a, const char *title, const std::vector<Setting> &list, std::size_t from = 0,
                   std::size_t to = SIZE_MAX) {
    section_header(title);
    for (std::size_t i = from; i < std::min(to, list.size()); ++i) setting_row(a, list[i]);
}

void reset_page(App &a, const std::vector<Setting> &list) {
    for (const Setting &s : list) a.values[key_of(s)] = s.def;
    a.dirty = true;
}

// A file row: label, the path (or a hint), Browse and Clear.
bool file_row(const char *label, std::string *path, const char *hint, const char *title, int n_patterns,
              const char *const *patterns, const char *pattern_desc, bool busy) {
    bool changed = false;
    ImGui::PushID(label);
    row_label(label, nullptr);
    const float bw = px(96), cw = px(30);
    const float w = std::max(px(120), ImGui::GetContentRegionAvail().x - bw - cw - 2 * ImGui::GetStyle().ItemSpacing.x - px(4));
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetFrameHeight();
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), IM_COL32_WHITE);
    dl->AddRect(p, ImVec2(p.x + w, p.y + h), kGoldPale);
    dl->AddRectFilled(p, ImVec2(p.x + px(3), p.y + h), path->empty() ? kInkFaint : (is_file(*path) ? kOk : kBad));
    ImGui::Dummy(ImVec2(w, h));
    const std::string shown = path->empty() ? std::string(hint) : *path;
    dl->PushClipRect(p, ImVec2(p.x + w - px(6), p.y + h), true);
    const ImVec2 ts = ImGui::CalcTextSize(shown.c_str());
    const float tx = ts.x > w - px(16) ? p.x + w - px(10) - ts.x : p.x + px(10);  // long paths show their end
    dl->AddText(ImVec2(tx, p.y + (h - ts.y) * 0.5f), path->empty() ? kInkFaint : kInk, shown.c_str());
    dl->PopClipRect();
    if (!path->empty() && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", path->c_str());
    ImGui::SameLine();
    if (hex_button("Browse", ImVec2(bw, h), px(16), busy)) {
        const char *r = tinyfd_openFileDialog(title, path->empty() ? nullptr : path->c_str(), n_patterns, patterns,
                                              pattern_desc, 0);
        if (r != nullptr) {
            *path = r;
            changed = true;
        }
    }
    ImGui::SameLine();
    if (hex_button("x", ImVec2(cw, h), px(16), busy || path->empty(), false)) {
        path->clear();
        changed = true;
    }
    ImGui::PopID();
    return changed;
}

// How a folder is shown: in a portable copy, relative to the game's folder ("./save/logs"); else in full.
std::string shown_path(const ValkyriePaths &p, const std::string &path) {
    if (!p.portable || p.install_dir.empty()) return path;
    std::string root = p.install_dir, x = path;
    std::replace(root.begin(), root.end(), '\\', '/');
    std::replace(x.begin(), x.end(), '\\', '/');
    while (!root.empty() && root.back() == '/') root.pop_back();
#if defined(_WIN32)
    const bool inside = lower(x).rfind(lower(root), 0) == 0;  // drive letters and folders in any case
#else
    const bool inside = x.rfind(root, 0) == 0;
#endif
    if (!inside || (x.size() > root.size() && x[root.size()] != '/')) return path;
    return "." + (x.size() == root.size() ? std::string("/") : x.substr(root.size()));
}

// A folder as a link: the label, then the path in gold, underlined when hovered; a click opens it (making it first).
void folder_link(const char *label, const std::string &path, const char *help, const std::string &shown) {
    ImGui::PushID(label);
    row_label(label, help);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    const ImVec2 ts = ImGui::CalcTextSize(shown.c_str());
    const float h = ImGui::GetFrameHeight();
    ImGui::InvisibleButton("##open", ImVec2(std::min(w, ts.x + px(28)), h));
    const bool hot = ImGui::IsItemHovered();
    const float ty = p.y + (h - ts.y) * 0.5f;
    // A small folder mark, then the path (its end when it is too long).
    const float fx = p.x, fy = p.y + h * 0.5f;
    dl->AddRectFilled(ImVec2(fx, fy - px(5)), ImVec2(fx + px(7), fy - px(3)), hot ? kGoldDeep : kGold);
    dl->AddRectFilled(ImVec2(fx, fy - px(3)), ImVec2(fx + px(16), fy + px(6)), hot ? kGoldDeep : kGold);
    dl->PushClipRect(ImVec2(p.x + px(24), p.y), ImVec2(p.x + w, p.y + h), true);
    const float tx = ts.x > w - px(28) ? p.x + w - ts.x : p.x + px(24);
    dl->AddText(ImVec2(tx, ty), hot ? kGoldDeep : rgb(150, 118, 46), shown.c_str());
    if (hot) dl->AddLine(ImVec2(tx, ty + ts.y), ImVec2(tx + ts.x, ty + ts.y), kGoldDeep, px(1));
    dl->PopClipRect();
    if (hot) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        if (help != nullptr) ImGui::SetTooltip("%s\n%s", help, path.c_str());
        else ImGui::SetTooltip("%s", path.c_str());
    }
    if (ImGui::IsItemClicked() && !path.empty()) open_folder(path);
    ImGui::PopID();
}

void status_row(const char *label, ImU32 colour, const std::string &value) {
    ImGui::PushID(label);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::PushStyleColor(ImGuiCol_Text, v4(kInkDim));
    ImGui::TextUnformatted(label);
    ImGui::PopStyleColor();
    ImGui::SameLine(px(170));
    ImGui::PushStyleColor(ImGuiCol_Text, v4(colour));
    ImGui::TextUnformatted(value.c_str());
    ImGui::PopStyleColor();
    const float y = ImGui::GetCursorScreenPos().y + px(2);
    dl->AddLine(ImVec2(p.x, y), ImVec2(p.x + ImGui::GetContentRegionAvail().x, y), rgb(220, 208, 180), px(1));
    ImGui::Dummy(ImVec2(0, px(6)));
    ImGui::PopID();
}

void progress_bar(double f, const std::string &line) {
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x, h = px(12);
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), rgb(236, 230, 214));
    if (f >= 0) {
        dl->AddRectFilledMultiColor(p, ImVec2(p.x + w * static_cast<float>(f), p.y + h), kGoldPale, kGold, kGold,
                                    kGoldPale);
    } else {  // not known: a moving band
        const float t = static_cast<float>(ImGui::GetTime());
        const float x = std::fmod(t * 0.4f, 1.2f) - 0.2f;
        dl->AddRectFilled(ImVec2(p.x + w * std::max(0.0f, x), p.y), ImVec2(p.x + w * std::min(1.0f, x + 0.2f), p.y + h), kGold);
    }
    dl->AddRect(p, ImVec2(p.x + w, p.y + h), kGold);
    ImGui::Dummy(ImVec2(w, h + px(4)));
    dim_text("%s", line.c_str());
}

// ---- pages -------------------------------------------------------------------------------------------------------

// The update's state under Play: what is new, its progress, and its buttons; the two update switches.
void update_panel(App &a) {
    using U = App::Update;
    ImGui::Dummy(ImVec2(0, px(6)));
    section_header("UPDATES");
    const float h = px(34);
    switch (a.update) {
    case U::kAvailable:
        coloured_text(kOk, "Version %s is available (you have %s).", a.release.version.c_str(), VALKYRIE_VERSION_STRING);
        if (hex_button("Update now", ImVec2(px(170), h), px(16), !a.task.empty())) {
            a.update_by_hand = true;
            download_update(a);
        }
        ImGui::SameLine();
        if (hex_button("What's new", ImVec2(px(150), h), px(16), a.release.page.empty())) open_url(a.release.page);
        break;
    case U::kDownloading:
        progress_bar(download_fraction(a), "Downloading version " + a.release.version + "...");
        break;
    case U::kInstalling:
        progress_bar(a.install_progress->load(), "Installing version " + a.release.version + "...");
        break;
    case U::kReady:
        coloured_text(kOk, "Version %s is installed.", a.release.version.c_str());
        if (hex_button("Restart the launcher", ImVec2(px(230), h), px(16))) restart_after_update(a);
        break;
    case U::kFailed:
        coloured_text(kWarn, "Update: %s", a.update_error.c_str());
        if (!a.release.page.empty() && hex_button("Release page", ImVec2(px(170), h), px(16))) open_url(a.release.page);
        break;
    case U::kChecking: dim_text("Checking for updates..."); break;
    case U::kUpToDate: dim_text("You have the latest version (%s).", VALKYRIE_VERSION_STRING); break;
    case U::kOff: dim_text("This build does not check for updates."); break;
    case U::kIdle: break;
    }
    if (a.update == U::kOff) return;
    if (ImGui::Checkbox("Check for updates when the launcher starts", &a.check_updates)) save_launcher_ini(a);
    if (ImGui::Checkbox("Install updates automatically", &a.auto_update)) save_launcher_ini(a);
}

void page_play(App &a) {
    const float avail = ImGui::GetContentRegionAvail().x;
    const bool wide = avail > px(760);
    ImGui::BeginGroup();
    ImGui::BeginChild("status", ImVec2(wide ? avail * 0.5f - px(12) : avail, 0),
                      ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    section_header("GAME STATUS");
    status_row("Version", kInk, VALKYRIE_VERSION_STRING);
    status_row("Game data", a.have_data ? kOk : kBad, a.have_data ? "Imported" : "Not imported yet (Game Files)");
    status_row("PS1 sound effects", a.n_sfx ? kOk : kInkFaint, a.n_sfx ? std::to_string(a.n_sfx) + " imported" : "None");
    status_row("PS1 music", a.n_bgm ? kOk : kInkFaint, a.n_bgm ? std::to_string(a.n_bgm) + " tracks" : "None");
    status_row("Japanese voices", a.n_voices ? kOk : kInkFaint, a.n_voices ? std::to_string(a.n_voices) + " lines" : "None");
    status_row("Files kept in", kInk, a.paths.portable ? "This folder (portable)" : "Your user data folder");
    ImGui::EndChild();
    ImGui::EndGroup();
    if (wide) ImGui::SameLine(0, px(24));
    ImGui::BeginGroup();
    ImGui::BeginChild("play", ImVec2(wide ? 0 : avail, 0), ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    section_header("BEGIN");
    ImGui::Dummy(ImVec2(0, px(8)));
    const float bw = std::min(px(380), ImGui::GetContentRegionAvail().x);
    if (hex_button("Play", ImVec2(bw, px(64)), px(30), !a.have_data || !a.task.empty() || updating(a))) {
        if (play(a) && a.close_on_play) a.want_quit = true;
    }
    ImGui::Dummy(ImVec2(0, px(6)));
    if (!a.have_data) dim_text("Import the game data from your Android APK files first (02 Game Files).");
    else dim_text("Your settings are saved when you start the game.");
    update_panel(a);
    ImGui::EndChild();
    ImGui::EndGroup();

    ImGui::Dummy(ImVec2(0, px(10)));
    section_header("QUICK SETTINGS");
    for (const Setting &s : kDisplay) {
        const std::string k = s.key;
        if (k == "window_mode" || k == "resolution" || k == "filter" || k == "char_filter") setting_row(a, s);
    }
    ImGui::Dummy(ImVec2(0, px(4)));
    if (ImGui::Checkbox("Close the launcher when the game starts", &a.close_on_play)) save_launcher_ini(a);
}

// What a phone's state in `adb devices` means for the player.
std::string phone_state_text(const AdbDevice &d) {
    if (d.state == "device") return "Ready";
    if (d.state == "unauthorized") return "Allow USB debugging on the phone (look at its screen)";
    if (d.state == "authorizing" || d.state == "connecting") return "Waiting for the phone...";
    if (d.state == "offline") return "Offline: plug the cable in again, or turn USB debugging off and on";
    if (d.state.rfind("no permissions", 0) == 0)
        return "No permission to use it over USB: add a udev rule for it (Android docs), or use Wi-Fi";
    return d.state;
}

// The QR code the phone scans to pair (Wireless debugging > Pair device with QR code): dark modules on white with
// the 4-module quiet zone around them.
void draw_qr(const App &a, float module) {
    const int n = a.qr_size, quiet = 4;
    const float side = (n + 2 * quiet) * module;
    ImDrawList *dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    dl->AddRectFilled(p, ImVec2(p.x + side, p.y + side), IM_COL32_WHITE);
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            if (!a.qr_dark[static_cast<std::size_t>(y) * n + x]) continue;
            const float x0 = std::floor(p.x + (x + quiet) * module), y0 = std::floor(p.y + (y + quiet) * module);
            dl->AddRectFilled(ImVec2(x0, y0), ImVec2(std::floor(p.x + (x + quiet + 1) * module),
                                                     std::floor(p.y + (y + quiet + 1) * module)),
                              IM_COL32(0, 0, 0, 255));
        }
    }
    dl->AddRect(p, ImVec2(p.x + side, p.y + side), kGoldPale);
    ImGui::Dummy(ImVec2(side, side));
}

// Game Files > Android game, the USB and Wi-Fi tabs: adb (found, or how to get it), the way to connect, the phones
// found, then Copy and import.
void phone_tab(App &a, int tab) {
    const bool busy = !a.task.empty();
    const PhoneLink::Status s = a.phone.status();
    const bool working = s.busy && !s.quiet;
    const bool blocked = working && !s.waiting;  // a job that should not be stopped by another button
    const float h = ImGui::GetFrameHeight();
    ImGui::PushID("phone");
    dim_text("Import your game installed from your Android phone. This uses adb, "
             "Android's debugging tool, and Developer options on the phone (Settings > About phone: tap Build number "
             "7 times).");
    ImGui::Dummy(ImVec2(0, px(4)));
    if (a.phone.adb().empty()) {
        dim_text("adb was not found. It comes with Google's SDK Platform-Tools: unzip them and put the platform-tools "
                 "folder in %s or beside the launcher, or let the launcher download them there (about 10 MB; by "
                 "downloading you accept the Android SDK terms).",
                 shown_path(a.paths, phone_root(a)).c_str());
        if (hex_button("Get Platform-Tools", ImVec2(px(210), h), px(16)))
            open_url("https://developer.android.com/tools/releases/platform-tools");
        ImGui::SameLine();
        const std::string url = platform_tools_url();
        if (hex_button("Download for me", ImVec2(px(190), h), px(16), working || url.empty()))
            a.phone.download_platform_tools(url, phone_root(a) + "/platform-tools");
        ImGui::SameLine();
        if (hex_button("SDK terms", ImVec2(px(140), h), px(16))) open_url("https://developer.android.com/studio/terms");
    } else {
        // adb, its path and Restart adb on one row, the hint under them.
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("adb");
        ImGui::SameLine(0, px(10));
        ImGui::AlignTextToFramePadding();
        dim_text("%s", shown_path(a.paths, a.phone.adb()).c_str());
        ImGui::SameLine(0, px(16));
        if (hex_button("Restart adb", ImVec2(px(160), h), px(16), blocked)) {
            a.phone.restart_server();
            a.qr_after_restart = tab == 1;
        }
        dim_text("Phone not found? Turn off any VPN, then restart adb.");
        if (tab == 0) {
            dim_text("On the phone: Settings > System > Developer options > USB debugging on. Connect the cable, then "
                     "allow USB debugging when the phone asks.");
        } else {
            if ((a.qr_size == 0 || a.qr_after_restart) && !working) {  // adb found after the tab was opened, or restarted
                a.qr_after_restart = false;
                new_qr_code(a);
            }
            if (a.qr_size > 0) {
                ImGui::BeginGroup();
                draw_qr(a, std::max(3.0f, std::floor(px(5))));
                ImGui::EndGroup();
                ImGui::SameLine(0, px(18));
            }
            ImGui::BeginGroup();
            dim_text("Android 11+: Developer options > Wireless debugging (on) > Pair device with QR code, then scan.");
            dim_text("Phone and computer must share a Wi-Fi network (no mobile data or guest Wi-Fi).");
            if (hex_button("New code", ImVec2(px(150), h), px(16), blocked)) new_qr_code(a);
            if (s.waiting && SDL_GetTicks() - a.qr_started > 20000) {
                coloured_text(kWarn, "Scanned, but nothing happens? The phone answers over the local network, and a VPN "
                                     "(turn it off, or allow LAN access), a guest Wi-Fi or a router that isolates "
                                     "devices can block it. Pairing with a code (below) works without that.");
            }
            ImGui::Dummy(ImVec2(0, px(6)));
            dim_text("Or with Pair device with pairing code: the IP address and port, and the code the phone shows.");
            ImGui::SetNextItemWidth(px(200));
            ImGui::InputTextWithHint("##pair_address", "192.168.1.20:41231", a.pair_address, sizeof a.pair_address);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(px(110));
            ImGui::InputTextWithHint("##pair_code", "123456", a.pair_code, sizeof a.pair_code);
            ImGui::SameLine();
            if (hex_button("Pair", ImVec2(px(100), h), px(16), blocked || !a.pair_address[0] || !a.pair_code[0]))
                a.phone.pair_code(a.pair_address, a.pair_code);
            dim_text("Paired before? The IP address and port shown under Wireless debugging:");
            ImGui::SetNextItemWidth(px(200));
            ImGui::InputTextWithHint("##connect_address", "192.168.1.20:37099", a.connect_address, sizeof a.connect_address);
            ImGui::SameLine();
            if (hex_button("Connect", ImVec2(px(120), h), px(16), blocked || !a.connect_address[0]))
                a.phone.connect(a.connect_address);
            ImGui::EndGroup();
        }
        ImGui::Dummy(ImVec2(0, px(4)));
        // The phone to copy from: the one chosen, else the first ready one.
        bool chosen_ready = false;
        for (const AdbDevice &d : s.devices) chosen_ready |= d.serial == a.phone_serial && d.state == "device";
        if (!chosen_ready) {
            for (const AdbDevice &d : s.devices)
                if (d.state == "device") {
                    a.phone_serial = d.serial;
                    chosen_ready = true;
                    break;
                }
        }
        if (s.devices.empty()) dim_text("No phone found yet.");
        for (const AdbDevice &d : s.devices) {
            const std::string label = (d.model.empty() ? d.serial : d.model + " (" + d.serial + ")") + "##" + d.serial;
            ImGui::BeginDisabled(d.state != "device");
            if (ImGui::RadioButton(label.c_str(), d.serial == a.phone_serial && d.state == "device")) a.phone_serial = d.serial;
            ImGui::EndDisabled();
            ImGui::SameLine();
            coloured_text(d.state == "device" ? kOk : kWarn, "%s", phone_state_text(d).c_str());
            if (d.state == "unauthorized") {
                ImGui::Indent(px(34));
                dim_text("Unlock the phone and tap Allow (tick Always allow from this computer). No prompt? Plug the "
                         "cable in again, or on the phone: Developer options > Revoke USB debugging authorizations, "
                         "then plug it in again.");
                ImGui::PushID(d.serial.c_str());
                if (hex_button("Ask the phone again", ImVec2(px(220), h), px(16), blocked)) a.phone.ask_again(d.serial);
                ImGui::PopID();
                ImGui::Unindent(px(34));
            }
        }
        if (hex_button("Copy and import", ImVec2(px(210), h), px(16), busy || blocked || !chosen_ready))
            a.phone.pull(a.phone_serial, phone_copy_dir(a));
        ImGui::SameLine();
        dim_text("Copies the game's APK files (about 900 MB) into a temporary folder, imports them, then deletes them.");
    }
    ImGui::PopID();
}

// The phone's job (shown on every tab, so it can be cancelled from any of them).
void phone_status(App &a) {
    const PhoneLink::Status s = a.phone.status();
    ImGui::PushID("phone_status");
    if (s.busy && !s.quiet) {
        progress_bar(s.progress, s.line);
        if (hex_button("Cancel", ImVec2(px(130), ImGui::GetFrameHeight()), px(16))) a.phone.cancel();
    } else if (!s.error.empty()) {
        coloured_text(kBad, "%s", s.error.c_str());
    } else if (!s.note.empty()) {
        coloured_text(kOk, "%s", s.note.c_str());
    }
    ImGui::PopID();
}

void apk_tab(App &a) {
    const bool busy = !a.task.empty();
    dim_text("The split APKs split_config.arm64_v8a.apk and split_assetPack.apk, or an .apks / .xapk / .apkm bundle "
             "holding them. The game data is copied from them once (about 930 MB).");
    ImGui::Dummy(ImVec2(0, px(4)));
    row_label("APK files", nullptr);
    {
        std::string shown;
        for (const std::string &p : a.apks) shown += (shown.empty() ? "" : "\n") + p;
        ImGui::PushStyleColor(ImGuiCol_Text, v4(a.apks.empty() ? kInkFaint : kInk));
        ImGui::TextWrapped("%s", a.apks.empty() ? "None chosen" : shown.c_str());
        ImGui::PopStyleColor();
    }
    ImGui::SetCursorPosX(label_width());
    if (hex_button("Choose APK files", ImVec2(px(200), ImGui::GetFrameHeight()), px(16), busy)) {
        const char *pats[] = {"*.apk", "*.apks", "*.xapk", "*.apkm", "*.obb"};
        if (const char *r = tinyfd_openFileDialog("Choose the game's APK files", nullptr, 5, pats,
                                                  "Android packages (*.apk, *.apks, *.xapk, *.apkm, *.obb)", 1)) {
            a.apks = split(r, '|');
            save_launcher_ini(a);
        }
    }
    ImGui::SameLine();
    if (hex_button("Import game data", ImVec2(px(210), ImGui::GetFrameHeight()), px(16), busy || a.apks.empty()))
        import_game_data(a);
}

// Game Files > Android game: three ways to get the game's files, as tabs.
void android_section(App &a) {
    section_header("ANDROID GAME (REQUIRED)");
    dim_text("VALKYRIE PROFILE: LENNETH for Android (Square Enix, Google Play), copied from your phone or your personally "
             "dumped APK file.");
    ImGui::Dummy(ImVec2(0, px(4)));
    const PhoneLink::Status s = a.phone.status();
    const bool working = s.busy && !s.quiet;
    const char *names[3] = {"Connect with USB (recommended)", "Connect via Wi-Fi", "Import APK file"};
    const float widths[3] = {px(310), px(210), px(200)};
    const float h = px(40);
    const ImVec2 row = ImGui::GetCursorScreenPos();
    for (int t = 0; t < 3; ++t) {
        if (t) ImGui::SameLine(0, px(8));
        if (hex_button(names[t], ImVec2(widths[t], h), px(17), false, true, a.files_tab == t) && a.files_tab != t) {
            // Leaving the Wi-Fi tab ends the QR code wait (it keeps the phone list from refreshing): a fresh listing
            // replaces it.
            if (a.files_tab == 1 && s.waiting) {
                a.phone_listed = SDL_GetTicks();
                a.phone.list_devices(false);
            }
            a.files_tab = t;
            if (!a.phone.adb().empty() && !working) {
                if (t == 0 || t == 1) {
                    a.phone_listed = SDL_GetTicks();
                    a.phone.list_devices(false);
                }
                if (t == 1 && !s.waiting) new_qr_code(a);
            }
        }
    }
    // A gold rule under the tabs.
    const float line_y = row.y + h + px(14);  // a margin between the tabs and the line
    ImGui::GetWindowDrawList()->AddLine(ImVec2(row.x, line_y), ImVec2(row.x + ImGui::GetContentRegionAvail().x, line_y),
                                        kGoldPale, px(1.2f));
    ImGui::Dummy(ImVec2(0, px(22)));
    if (a.files_tab == 2) apk_tab(a);
    else phone_tab(a, a.files_tab);
    phone_status(a);
    const bool busy = !a.task.empty();
    ImGui::Dummy(ImVec2(0, px(2)));
    coloured_text(a.have_data ? kOk : kWarn, a.have_data ? "Game data imported." : "Game data not imported yet.");
    if (busy && a.task == "Game data") progress_bar(a.task_progress, a.task_line);
}

void disc_rows(App &a, bool busy);

void page_files(App &a) {
    const bool busy = !a.task.empty();
    android_section(a);

    section_header("PLAYSTATION DISCS (OPTIONAL)");
    if (a.show_discs) {  // sent here from another page to choose the discs
        ImGui::SetScrollHereY(0.1f);
        a.show_discs = false;
    }
    dim_text("Your own Valkyrie Profile discs as .cue / .bin or .iso images (convert a .chd with chdman first): the US discs (SLUS-01156 / 01179) "
             "for the PS1 sound effects and music, the Japanese discs (SLPM-86379 / 86380) for the Japanese voices.");
    ImGui::Dummy(ImVec2(0, px(4)));
    disc_rows(a, busy);

    section_header("PS1 ORIGINAL AUDIO");
    const bool have_us = !a.us1.empty() || !a.us2.empty(), have_jp = !a.jp1.empty() || !a.jp2.empty();
    ImGui::Checkbox("Sound effects (US disc)", &a.want_sfx);
    ImGui::SameLine(px(300));
    dim_text("%d imported", a.n_sfx);
    ImGui::Checkbox("Music (US disc)", &a.want_music);
    ImGui::SameLine(px(300));
    dim_text("%d of 75 tracks; takes a few minutes", a.n_bgm);
    ImGui::Checkbox("Japanese voices (Japanese discs)", &a.want_voices);
    ImGui::SameLine(px(300));
    dim_text("%d lines; give both discs for every line", a.n_voices);
    const bool can = a.have_data && !busy && ((a.want_sfx || a.want_music) ? have_us : true) &&
                     (a.want_voices ? have_jp : true) && (a.want_sfx || a.want_music || a.want_voices);
    ImGui::Dummy(ImVec2(0, px(4)));
    if (hex_button("Import PS1 audio", ImVec2(px(240), px(40)), px(18), !can)) {
        // Files of the parts chosen were imported before: ask whether to replace them.
        if ((a.want_sfx && a.n_sfx > 0) || (a.want_music && a.n_bgm > 0) || (a.want_voices && a.n_voices > 0)) {
            a.overwrite_prompt = true;
        } else {
            a.overwrite = false;
            import_ps1(a);
        }
    }
    if (!a.have_data) {
        ImGui::SameLine();
        dim_text("Import the game data first.");
    } else if (!can && !busy) {
        ImGui::SameLine();
        dim_text("Choose the discs the parts need.");
    }
    if (busy && a.task == "PS1 audio") progress_bar(a.task_progress, a.task_line);
    if (!busy && !a.task_results.empty() && a.task_name_done == "PS1 audio") {
        for (const std::string &r : a.task_results) dim_text("%s", r.c_str());
    }

    section_header("WHERE YOUR FILES ARE KEPT");
    bool portable = a.paths.portable;
    if (ImGui::Checkbox("Portable: keep everything in the game's folder", &portable) && !busy) a.portable_prompt = true;
    ImGui::Dummy(ImVec2(0, px(2)));
    dim_text(a.paths.portable ? "Click a folder to open it (./ is the game's folder, %s)." : "Click a folder to open it.",
             a.paths.install_dir.c_str());
    auto folder_link = [&](const char *label, const std::string &path, const char *help) {
        ::folder_link(label, path, help, shown_path(a.paths, path));
    };
    const std::string settings_dir = a.paths.settings_file.substr(0, a.paths.settings_file.find_last_of("/\\"));
    folder_link("Saves", a.paths.save_dir, "Your save files (VP_SaveData*), achievements and the launcher's choices.");
    folder_link("Log files", logs_dir(a.paths),
                "game.log (the last time you played), game-previous.log, and crash.log when the game has crashed.");
    folder_link("Settings", settings_dir, "vp-settings.ini, the file these pages change.");
    folder_link("Game data", a.paths.data_dir, "The game data imported from your APK files.");
    folder_link("PS1 sound effects", custom_dir(a, "VALKYRIE_CUSTOM_SFX", "custom-sfx"), "se-<ID>.wav: imported, or your own.");
    folder_link("PS1 music", custom_dir(a, "VALKYRIE_CUSTOM_BGM", "custom-bgm"), "bgm-01.flac ... bgm-75.flac: imported, or your own.");
    folder_link("Japanese voices", custom_dir(a, "VALKYRIE_CUSTOM_UNDUB", "custom-undub"), "vo-<ID>.flac, imported from the Japanese discs.");
    folder_link("Custom voices", custom_dir(a, "VALKYRIE_CUSTOM_VOICES", "custom-voices"), "Your own voice files (Audio > Custom voices).");
}

// The PS1 disc rows (Game Files and Video share the choices).
void disc_rows(App &a, bool busy) {
    const char *pats[] = {"*.cue", "*.bin", "*.iso", "*.chd"};
    const char *desc = "PS1 disc images (*.cue, *.bin, *.iso, *.chd)";
    bool ch = false;
    ch |= file_row("US disc 1", &a.us1, "Not chosen", "US disc 1 (SLUS-01156)", 4, pats, desc, busy);
    ch |= file_row("US disc 2", &a.us2, "Not chosen", "US disc 2 (SLUS-01179)", 4, pats, desc, busy);
    ch |= file_row("Japanese disc 1", &a.jp1, "Not chosen", "Japanese disc 1 (SLPM-86379)", 4, pats, desc, busy);
    ch |= file_row("Japanese disc 2", &a.jp2, "Not chosen", "Japanese disc 2 (SLPM-86380)", 4, pats, desc, busy);
    if (ch) save_launcher_ini(a);
}

// The progress of a Video page extraction, or the result lines of the last one.
void video_task_status(App &a, const char *name) {
    if (a.task == name) progress_bar(a.task_progress, a.task_line);
    else if (a.task.empty() && a.task_name_done == name)
        for (const std::string &r : a.task_results) dim_text("%s", r.c_str());
}

void page_video(App &a, const std::vector<Setting> &list) {
    const bool busy = !a.task.empty();
    const std::string folder = custom_dir(a, "VALKYRIE_CUSTOM_VIDEOS", "custom-videos");

    section_header("ANDROID VIDEOS");
    dim_text("Extracts the game's movies into the custom-videos folder (.mp4), ready to edit or replace. A file there "
             "plays in place of the movie of the same name. Videos already in the folder are kept.");
    ImGui::Dummy(ImVec2(0, px(4)));
    if (hex_button("Extract Android videos", ImVec2(px(280), px(40)), px(18), busy || !a.have_data))
        import_videos(a, true);
    if (!a.have_data) {
        ImGui::SameLine();
        dim_text("Import the game data first.");
    }
    video_task_status(a, "Android videos");

    section_header("PLAYSTATION OPENING AND ENDING");
    dim_text("Extracts both from your discs into custom-videos/ps1. Disc 1 has the opening, disc 2 the ending; choose "
             "the US discs, the Japanese discs, or both. Once extracted they are also in the game's Movie Gallery.");
    ImGui::Dummy(ImVec2(0, px(4)));
    disc_rows(a, busy);
    const bool have_discs = !a.us1.empty() || !a.us2.empty() || !a.jp1.empty() || !a.jp2.empty();
    if (hex_button("Extract PS1 videos", ImVec2(px(280), px(40)), px(18), busy || !a.have_data || !have_discs))
        import_videos(a, false);
    if (a.have_data && !have_discs) {
        ImGui::SameLine();
        dim_text("Choose your discs.");
    }
    const bool have_us = !a.us1.empty() || !a.us2.empty(), have_jp = !a.jp1.empty() || !a.jp2.empty();
    if (!have_us || !have_jp) {
        ImGui::Dummy(ImVec2(0, px(4)));
        dim_text("%s", !have_us && !have_jp ? "No PlayStation discs chosen yet."
                       : !have_jp           ? "No Japanese discs chosen yet, so only the US videos can be extracted."
                                            : "No US discs chosen yet, so only the Japanese videos can be extracted.");
        if (hex_button("Go to Game Files", ImVec2(px(280), px(40)), px(18), false)) {
            a.page = kPageFiles;
            a.show_discs = true;
        }
    }
    video_task_status(a, "PS1 videos");

    section_header("IN PLACE OF THE ANDROID VIDEOS");
    for (const Setting &s : list) setting_row(a, s);
    int n = 0;
    for (const char *f : {"opening-us", "opening-jp", "final-us", "final-jp"})
        n += is_file(folder + "/ps1/" + f + ".mp4") || is_file(folder + "/ps1/" + f + ".mkv") ? 1 : 0;
    dim_text("%d of 4 PlayStation videos extracted. Save settings to apply.", n);
    ImGui::Dummy(ImVec2(0, px(4)));
    ::folder_link("Custom videos", folder, "<name>.mp4, .mkv, .mov or .webm, e.g. s00_all.mp4.", shown_path(a.paths, folder));
}

// Asked before a PS1 audio import when some of the parts chosen are already there: replace them, keep them (only the
// missing files are imported), or cancel.
void replace_popup(App &a) {
    if (a.overwrite_prompt) {
        ImGui::OpenPopup("Replace");
        a.overwrite_prompt = false;
    }
    ImGui::SetNextWindowSize(ImVec2(px(560), 0));
    if (ImGui::BeginPopupModal("Replace", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar)) {
        section_header("AUDIO ALREADY IMPORTED");
        ImGui::TextWrapped("These files were imported before:");
        if (a.want_sfx && a.n_sfx > 0) coloured_text(kGoldDeep, "Sound effects: %d files", a.n_sfx);
        if (a.want_music && a.n_bgm > 0) coloured_text(kGoldDeep, "Music: %d of 75 tracks", a.n_bgm);
        if (a.want_voices && a.n_voices > 0) coloured_text(kGoldDeep, "Japanese voices: %d lines", a.n_voices);
        ImGui::TextWrapped("Replace them with a new import from the discs? Keep them imports only the files that are "
                           "missing.");
        ImGui::Dummy(ImVec2(0, px(8)));
        if (hex_button("Replace them", ImVec2(px(170), px(38)))) {
            a.overwrite = true;
            import_ps1(a);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (hex_button("Keep them", ImVec2(px(150), px(38)))) {
            a.overwrite = false;
            import_ps1(a);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (hex_button("Cancel", ImVec2(px(130), px(38)))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

void portable_popup(App &a) {
    if (a.portable_prompt) {
        ImGui::OpenPopup("Portable");
        a.portable_prompt = false;
    }
    ImGui::SetNextWindowSize(ImVec2(px(560), 0));
    if (ImGui::BeginPopupModal("Portable", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar)) {
        const bool on = !a.paths.portable;
        section_header(on ? "MAKE THIS COPY PORTABLE" : "USE YOUR USER DATA FOLDER");
        const ValkyriePaths to = valkyrie_paths(on ? 1 : 0);
        ImGui::TextWrapped("Your settings, saves, game data and imported audio will be kept in:");
        coloured_text(kGoldDeep, "%s", on ? to.install_dir.c_str() : to.save_dir.c_str());
        ImGui::TextWrapped("Move the files you have now to the new place? Files already there are left as they are.");
        ImGui::Dummy(ImVec2(0, px(8)));
        if (hex_button("Move my files", ImVec2(px(170), px(38)))) {
            set_portable(a, on, true);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (hex_button("Don't move", ImVec2(px(150), px(38)))) {
            set_portable(a, on, false);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (hex_button("Cancel", ImVec2(px(130), px(38)))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

// ---- frame -------------------------------------------------------------------------------------------------------

void draw_background(ImVec2 size) {
    ImDrawList *bg = ImGui::GetBackgroundDrawList();
    bg->AddRectFilledMultiColor(ImVec2(0, 0), size, kBgTop, kBgTop, kBgBottom, kBgBottom);
    // Faint feathers of gold light from the top right, as behind the title logo.
    for (int i = 0; i < 7; ++i) {
        const float t = static_cast<float>(i) / 6.0f;
        bg->AddLine(ImVec2(size.x * (0.55f + 0.45f * t), 0), ImVec2(size.x, size.y * (0.15f + 0.5f * t)),
                    rgb(214, 190, 120, 26), px(1.2f));
    }
}

// The project's page (the logo and the GitHub mark in the sidebar): the release repository when the build names one.
std::string project_url() {
    const std::string repo = VALKYRIE_GITHUB_REPO;
    return "https://github.com/" + (repo.empty() ? std::string("jeffboiardee/Lenneth-Recomp") : repo);
}

void draw_sidebar(App &a, float width, float height) {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(width, height));
    ImGui::Begin("sidebar", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground |
                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    dl->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(width, height), rgb(255, 253, 247, 230), rgb(255, 253, 247, 160),
                                rgb(245, 238, 222, 160), rgb(245, 238, 222, 230));
    dl->AddLine(ImVec2(width - px(1), 0), ImVec2(width - px(1), height), kGold, px(1.2f));
    dl->AddLine(ImVec2(width - px(4.5f), 0), ImVec2(width - px(4.5f), height), kGoldPale, px(1));
    // Title: the logo, then LENNETH / RECOMP beside it.
    const float x = px(26);
    float tx = x;
    if (g_logo != nullptr) {
        const float h = px(kLogoHeight), w = h * g_logo_size.x / g_logo_size.y;
        dl->AddImage(ImTextureRef(static_cast<ImTextureID>(reinterpret_cast<intptr_t>(g_logo))), ImVec2(px(18), px(16)),
                     ImVec2(px(18) + w, px(16) + h));
        tx = px(18) + w + px(12);
    }
    text_at(dl, px(36), ImVec2(tx, px(26)), kInk, "LENNETH");
    text_at(dl, px(16), ImVec2(tx + px(3), px(66)), kGoldDeep, "R E C O M P");
    // The logo and title open the project's GitHub page.
    ImGui::SetCursorPos(ImVec2(px(12), px(10)));
    if (ImGui::InvisibleButton("##title", ImVec2(width - px(36), px(84)))) open_url(project_url());
    if (ImGui::IsItemHovered()) {
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        ImGui::SetTooltip("Lenneth Recomp on GitHub\n%s", project_url().c_str());
    }
    dl->AddLine(ImVec2(x, px(100)), ImVec2(width - px(30), px(100)), kGold, px(1));
    ImGui::SetCursorPos(ImVec2(px(16), px(122)));
    for (int i = 0; i < kPageCount; ++i) {
        ImGui::PushID(i);
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const ImVec2 size(width - px(40), px(46));
        ImGui::InvisibleButton("##page", size);
        const bool hot = ImGui::IsItemHovered(), sel = a.page == i;
        if (ImGui::IsItemClicked()) a.page = static_cast<Page>(i);
        if (sel || hot) draw_card(dl, p, ImVec2(p.x + size.x, p.y + size.y), px(18), hot, false, sel, false);
        char num[8];
        std::snprintf(num, sizeof num, "%02d", i + 1);
        text_at(dl, px(14), ImVec2(p.x + px(26), p.y + px(15)), kGoldDeep, num);
        text_at(dl, px(19), ImVec2(p.x + px(58), p.y + px(12)), sel ? kInk : kInkDim, kPageNames[i]);
        if (hot) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        ImGui::Dummy(ImVec2(0, px(4)));
        ImGui::PopID();
    }
    // Bottom: version and folder.
    ImGui::SetCursorPos(ImVec2(px(24), height - px(84)));
    if (hex_button("Open data folder", ImVec2(width - px(52), px(34)), px(15)))
        open_folder(a.paths.portable ? a.paths.install_dir : a.paths.save_dir);
    text_at(dl, px(14), ImVec2(px(26), height - px(36)), kInkFaint, "Version " VALKYRIE_VERSION_STRING);
    // The GitHub mark at the right of the version line.
    if (g_github != nullptr) {
        const float s = px(26);
        const ImVec2 p(width - px(28) - s, height - px(42));
        ImGui::SetCursorPos(p);
        if (ImGui::InvisibleButton("##github", ImVec2(s, s))) open_url(project_url());
        const bool hot = ImGui::IsItemHovered();
        dl->AddImage(ImTextureRef(static_cast<ImTextureID>(reinterpret_cast<intptr_t>(g_github))), p,
                     ImVec2(p.x + s, p.y + s), ImVec2(0, 0), ImVec2(1, 1), hot ? rgb(200, 185, 160) : rgb(255, 255, 255));
        if (hot) {
            ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            ImGui::SetTooltip("GitHub: %s", project_url().c_str());
        }
    }
    ImGui::End();
}

void draw_main(App &a, float x, float width, float height) {
    const float bar = px(70);
    // While the game data or the PS1 audio is imported, a progress strip above the bottom bar, on every page.
    const float strip = a.task.empty() ? 0.0f : px(40);
    ImGui::SetNextWindowPos(ImVec2(x, 0));
    ImGui::SetNextWindowSize(ImVec2(width, height - bar - strip));
    ImGui::Begin("main", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground |
                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysVerticalScrollbar);
    ImGui::SetCursorPos(ImVec2(px(36), px(24)));
    ImGui::BeginGroup();
    ImGui::PushItemWidth(px(360));
    ImGui::BeginChild("page", ImVec2(std::min(width - px(72), px(1040)), 0), ImGuiChildFlags_AutoResizeY);
    switch (a.page) {
    case kPagePlay: page_play(a); break;
    case kPageFiles:
        g_dim_size = px(16);  // smaller descriptions on Game Files
        page_files(a);
        g_dim_size = 0;
        break;
    case kPageDisplay: settings_page(a, "DISPLAY", kDisplay); break;
    case kPageAudio:
        settings_page(a, "VOLUME", kAudio, 0, 3);
        settings_page(a, "VOICES AND MUSIC", kAudio, 3);
        break;
    case kPageVideo: page_video(a, kVideo); break;
    case kPageGameplay:
        settings_page(a, "GAMEPLAY", kGameplay, 0, 7);
        settings_page(a, "EXTRAS", kGameplay, 7);
        break;
    case kPageCheats:
        settings_page(a, "CHEATS", kCheats);
        dim_text("Cheats change only what the game has in memory; your saves keep what you really have.");
        break;
    default: break;
    }
    ImGui::Dummy(ImVec2(0, px(20)));
    ImGui::EndChild();
    if (env("LENNETH_LAUNCHER_SHOT_BOTTOM") == "1") ImGui::SetScrollHereY(1.0f);  // screenshots of a page's end
    ImGui::PopItemWidth();
    ImGui::EndGroup();
    portable_popup(a);
    replace_popup(a);
    ImGui::End();

    // Bottom bar.
    ImGui::SetNextWindowPos(ImVec2(x, height - bar - strip));
    ImGui::SetNextWindowSize(ImVec2(width, bar + strip));
    ImGui::Begin("bar", nullptr,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImDrawList *dl = ImGui::GetWindowDrawList();
    if (strip > 0) {
        dl->AddLine(ImVec2(x, height - bar - strip), ImVec2(x + width, height - bar - strip), rgb(220, 208, 180), px(1));
        const std::string what = a.task == "Game data" ? "Importing the game data" : "Importing the PlayStation audio";
        char pct[16] = "";
        if (a.task_progress >= 0) std::snprintf(pct, sizeof pct, "%d%%", static_cast<int>(a.task_progress * 100 + 0.5));
        const float left = px(36), right = width - px(36), y = px(8);
        ImGui::SetCursorPos(ImVec2(left, y));
        const ImVec2 clip0 = ImGui::GetCursorScreenPos();
        ImGui::PushClipRect(clip0, ImVec2(ImGui::GetWindowPos().x + right - px(60), clip0.y + px(20)), true);
        ImGui::PushStyleColor(ImGuiCol_Text, v4(kInk));
        ImGui::TextUnformatted(what.c_str());
        ImGui::PopStyleColor();
        ImGui::SameLine(0, px(10));
        dim_text("%s", a.task_line.c_str());
        ImGui::PopClipRect();
        if (pct[0] != '\0') {
            ImGui::SetCursorPos(ImVec2(right - ImGui::CalcTextSize(pct).x, y));
            dim_text("%s", pct);
        }
        ImGui::SetCursorPos(ImVec2(left, px(28)));
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const float w = right - left, h = px(6);
        dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), rgb(236, 230, 214));
        if (a.task_progress >= 0) {
            dl->AddRectFilledMultiColor(p, ImVec2(p.x + w * static_cast<float>(std::min(a.task_progress, 1.0)), p.y + h),
                                        kGoldPale, kGold, kGold, kGoldPale);
        } else {
            const float t = static_cast<float>(ImGui::GetTime()), b = std::fmod(t * 0.4f, 1.2f) - 0.2f;
            dl->AddRectFilled(ImVec2(p.x + w * std::max(0.0f, b), p.y), ImVec2(p.x + w * std::min(1.0f, b + 0.2f), p.y + h), kGold);
        }
        dl->AddRect(p, ImVec2(p.x + w, p.y + h), kGold);
    }
    dl->AddLine(ImVec2(x, height - bar), ImVec2(x + width, height - bar), kGold, px(1));
    ImGui::SetCursorPos(ImVec2(px(36), strip + px(16)));
    const std::vector<Setting> *page_list = a.page == kPageDisplay   ? &kDisplay
                                            : a.page == kPageAudio    ? &kAudio
                                            : a.page == kPageVideo    ? &kVideo
                                            : a.page == kPageGameplay ? &kGameplay
                                            : a.page == kPageCheats   ? &kCheats
                                                                      : nullptr;
    if (hex_button("Reset to defaults", ImVec2(px(170), px(38)), px(16), page_list == nullptr)) reset_page(a, *page_list);
    ImGui::SameLine(0, px(12));
    if (hex_button(a.dirty ? "Save settings *" : "Save settings", ImVec2(px(170), px(38)), px(16), !a.dirty))
        save_settings(a);
    // Check for updates, at the right.
    const float ub = px(200);
    const float msg_x = ImGui::GetCursorPosX();
    ImGui::SameLine(width - ub - px(36));
    const bool update_busy = a.update == App::Update::kChecking || a.update == App::Update::kDownloading ||
                             a.update == App::Update::kInstalling;
    if (a.update == App::Update::kReady) {
        if (hex_button("Restart to update", ImVec2(ub, px(38)), px(16))) restart_after_update(a);
    } else if (hex_button("Check for updates", ImVec2(ub, px(38)), px(16), update_busy || update_api().empty())) {
        check_for_updates(a, true);
    }
    (void)msg_x;
    ImGui::SameLine(px(36) + 2 * px(170) + px(12) + px(18));
    ImGui::SetCursorPosY(strip + px(26));
    ImGui::PushStyleColor(ImGuiCol_Text, v4(a.message_colour));
    ImGui::PushClipRect(ImGui::GetCursorScreenPos(),
                        ImVec2(ImGui::GetWindowPos().x + width - ub - px(48), ImGui::GetWindowPos().y + strip + bar), true);
    ImGui::TextUnformatted(a.message.c_str());
    ImGui::PopClipRect();
    ImGui::PopStyleColor();
    ImGui::End();
}

void apply_style() {
    ImGuiStyle &s = ImGui::GetStyle();
    s = ImGuiStyle();
    ImGui::StyleColorsLight(&s);
    s.WindowPadding = ImVec2(14, 12);
    s.FramePadding = ImVec2(10, 7);
    s.ItemSpacing = ImVec2(10, 9);
    s.WindowRounding = s.ChildRounding = s.FrameRounding = s.PopupRounding = s.GrabRounding = s.ScrollbarRounding = 0;
    s.FrameBorderSize = 1;
    s.PopupBorderSize = 1;
    s.WindowBorderSize = 0;
    s.ScrollbarSize = 12;
    s.GrabMinSize = 14;
    ImVec4 *c = s.Colors;
    c[ImGuiCol_Text] = v4(kInk);
    c[ImGuiCol_TextDisabled] = v4(kInkFaint);
    c[ImGuiCol_WindowBg] = v4(rgb(250, 247, 240));
    c[ImGuiCol_ChildBg] = ImVec4(1, 1, 1, 0);
    c[ImGuiCol_PopupBg] = v4(rgb(253, 251, 245));
    c[ImGuiCol_Border] = v4(kGold);
    c[ImGuiCol_FrameBg] = v4(rgb(255, 255, 255));
    c[ImGuiCol_FrameBgHovered] = v4(rgb(253, 248, 232));
    c[ImGuiCol_FrameBgActive] = v4(rgb(248, 238, 210));
    c[ImGuiCol_CheckMark] = v4(kGoldDeep);
    c[ImGuiCol_SliderGrab] = v4(kGold);
    c[ImGuiCol_SliderGrabActive] = v4(kGoldDeep);
    c[ImGuiCol_Button] = v4(rgb(255, 255, 255));
    c[ImGuiCol_ButtonHovered] = v4(rgb(250, 242, 220));
    c[ImGuiCol_ButtonActive] = v4(rgb(240, 228, 196));
    c[ImGuiCol_Header] = v4(rgb(245, 234, 204));
    c[ImGuiCol_HeaderHovered] = v4(rgb(250, 242, 220));
    c[ImGuiCol_HeaderActive] = v4(rgb(240, 228, 196));
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = v4(rgb(214, 196, 150));
    c[ImGuiCol_ScrollbarGrabHovered] = v4(kGold);
    c[ImGuiCol_ScrollbarGrabActive] = v4(kGoldDeep);
    c[ImGuiCol_ModalWindowDimBg] = v4(rgb(60, 50, 30, 90));
    c[ImGuiCol_NavHighlight] = v4(kGold);
    s.ScaleAllSizes(g_ui);
}

// The game beside the launcher: LennethRecomp-Game in a release, valkyrie_game in a developer build.
std::string game_exe_path(const ValkyriePaths &p) {
#if defined(_WIN32)
    const char *ext = ".exe";
#else
    const char *ext = "";
#endif
    for (const char *name : {"LennethRecomp-Game", "valkyrie_game"}) {
        const std::string exe = p.program_dir + "/" + name + ext;
        if (is_file(exe)) return exe;
    }
    return p.program_dir + "/LennethRecomp-Game" + ext;
}

}  // namespace

int main(int argc, char **argv) {
    SDL_SetMainReady();
    App a;
    refresh_paths(a);
    a.game_exe = game_exe_path(a.paths);
    for (const char *candidate : {"/vp-settings-example.ini", "/../Resources/vp-settings-example.ini"}) {
        if (is_file(a.paths.program_dir + candidate)) a.example_ini = a.paths.program_dir + candidate;
    }
    if (a.example_ini.empty() && is_file(a.paths.install_dir + "/vp-settings-example.ini"))
        a.example_ini = a.paths.install_dir + "/vp-settings-example.ini";
    load_settings(a);
    load_launcher_ini(a);
    refresh_status(a);
    // APK files given to the launcher (dropped on it): remembered for Game Files.
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        const std::string ext = lower(arg.substr(arg.find_last_of('.') == std::string::npos ? arg.size() : arg.find_last_of('.')));
        if (arg == "--play" && a.have_data) {
            std::string err;
            return ChildProcess::launch_detached(a.game_exe, {"--window"}, &err, game_log(a.paths)) ? 0 : 1;
        }
        if (ext == ".apk" || ext == ".apks" || ext == ".xapk" || ext == ".apkm" || ext == ".obb") a.apks.push_back(arg);
    }
    // APK files put beside the program (the way the game itself finds them).
    if (a.apks.empty()) {
        for (const std::string &dir : {a.paths.install_dir, a.paths.program_dir}) {
            std::error_code ec;
            if (!is_dir(dir)) continue;
            for (const auto &e : fs::directory_iterator(u8p(dir), ec)) {
                const std::string f = e.path().u8string();
                const std::string x = lower(e.path().extension().u8string());
                if ((x == ".apk" || x == ".apks" || x == ".xapk" || x == ".apkm" || x == ".obb") &&
                    std::find(a.apks.begin(), a.apks.end(), f) == a.apks.end())
                    a.apks.push_back(f);
            }
        }
    }
    if (!a.have_data) a.page = kPageFiles;  // nothing to play yet: start where the game data is imported
    {
        const std::string app = installed_app(a.paths);
        remove_update_leftovers(app.empty() ? a.paths.install_dir : app);  // the old files an update renamed
    }
    {
        std::error_code ec;
        fs::remove_all(u8p(phone_copy_dir(a)), ec);  // APKs copied from a phone by a run that did not finish
    }
    find_phone_adb(a);
    if (update_api().empty()) a.update = App::Update::kOff;

#ifdef SDL_HINT_WINDOWS_DPI_AWARENESS  // SDL 2.24+; Ubuntu 22.04 has SDL 2.0.20 (and the hint is for Windows only)
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
#endif
    SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    float ddpi = 96;
#if !defined(__APPLE__)
    if (SDL_GetDisplayDPI(0, &ddpi, nullptr, nullptr) != 0 || ddpi < 60) ddpi = 96;
    g_ui = std::clamp(ddpi / 96.0f, 1.0f, 3.0f);
#endif
    SDL_Window *window = SDL_CreateWindow("Lenneth Recomp", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          static_cast<int>(1240 * g_ui), static_cast<int>(780 * g_ui),
                                          SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
        return 1;
    }
#if !defined(_WIN32)  // Windows: SDL uses the program's own icon (win/valkyrie_game.rc), drawn for each size
    if (SDL_Surface *icon = png_surface(kIconPng, sizeof kIconPng)) {
        SDL_SetWindowIcon(window, icon);
        SDL_FreeSurface(icon);
    }
#endif
    SDL_SetWindowMinimumSize(window, static_cast<int>(900 * g_ui), static_cast<int>(600 * g_ui));
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (renderer == nullptr) {
        std::fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
        return 1;
    }

    if (SDL_Surface *logo = png_surface(kLogoPng, sizeof kLogoPng)) {
        // Shrunk once to the pixels it is drawn at (window pixels x the high-DPI framebuffer scale).
        int ww = 0, wh = 0, ow = 0, oh = 0;
        SDL_GetWindowSize(window, &ww, &wh);
        SDL_GetRendererOutputSize(renderer, &ow, &oh);
        const float fb = ww > 0 ? static_cast<float>(ow) / ww : 1.0f;
        const int th = std::max(1, static_cast<int>(std::lround(px(kLogoHeight) * fb)));
        const int tw = std::max(1, static_cast<int>(std::lround(static_cast<double>(th) * logo->w / logo->h)));
        g_logo_size = ImVec2(static_cast<float>(logo->w), static_cast<float>(logo->h));
        if (SDL_Surface *small = th < logo->h ? shrink(logo, tw, th) : nullptr) {
            SDL_FreeSurface(logo);
            logo = small;
        }
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        g_logo = SDL_CreateTextureFromSurface(renderer, logo);
        if (g_logo != nullptr) SDL_SetTextureBlendMode(g_logo, SDL_BLENDMODE_BLEND);
        SDL_FreeSurface(logo);
    }
    if (SDL_Surface *mark = png_surface(kGithubPng, sizeof kGithubPng)) {
        int ww = 0, ow = 0, wh = 0, oh = 0;
        SDL_GetWindowSize(window, &ww, &wh);
        SDL_GetRendererOutputSize(renderer, &ow, &oh);
        const float fb = ww > 0 ? static_cast<float>(ow) / ww : 1.0f;
        const int side = std::max(1, static_cast<int>(std::lround(px(26) * fb)));
        if (SDL_Surface *small = side < mark->w ? shrink(mark, side, side) : nullptr) {
            SDL_FreeSurface(mark);
            mark = small;
        }
        g_github = SDL_CreateTextureFromSurface(renderer, mark);
        if (g_github != nullptr) SDL_SetTextureBlendMode(g_github, SDL_BLENDMODE_BLEND);
        SDL_FreeSurface(mark);
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    ImFontConfig cfg;
    cfg.FontDataOwnedByAtlas = false;
    static const ImWchar kDigits[] = {'0', '9', 0};
    cfg.GlyphExcludeRanges = kDigits;
    g_font = io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(kFontData), sizeof kFontData, px(18), &cfg);
    ImFontConfig digits;
    digits.FontDataOwnedByAtlas = false;
    digits.MergeMode = true;
    digits.GlyphRanges = kDigits;
    digits.ExtraSizeScale = 1.14f;  // Cinzel's figures are small beside Marcellus's capitals
    digits.GlyphOffset = ImVec2(0, 0);
    io.Fonts->AddFontFromMemoryTTF(const_cast<unsigned char *>(kDigitFontData), sizeof kDigitFontData, px(18), &digits);
    ImGui::GetStyle().FontSizeBase = px(18);
    apply_style();
    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    // LENNETH_LAUNCHER_SHOT=<file.bmp>[:<page 1-7>]: draws the page, saves it and exits (README screenshots, tests).
    std::string shot = env("LENNETH_LAUNCHER_SHOT");
    int shot_frames = 0;
    if (!shot.empty()) {
        const auto colon = shot.find_last_of(':');
        if (colon != std::string::npos && colon > 1 && std::isdigit(static_cast<unsigned char>(shot[colon + 1]))) {
            a.page = static_cast<Page>(std::clamp(std::atoi(shot.c_str() + colon + 1) - 1, 0, kPageCount - 1));
            shot.resize(colon);
        }
    }
    // LENNETH_LAUNCHER_TEST_IMPORT=1 (with a shot): runs the PS1 audio import first and takes the shot when it ends.
    const bool test_import = !shot.empty() && env("LENNETH_LAUNCHER_TEST_IMPORT") == "1";
    if (test_import) import_ps1(a);
    const bool shot_during = env("LENNETH_LAUNCHER_SHOT_DURING") == "1";
    // LENNETH_LAUNCHER_TEST_PHONE=<1 USB | 2 Wi-Fi> (shots): Import from your phone with that way chosen; the shot once
    // the phones are listed (or the QR code waits).
    const int test_phone = std::atoi(env("LENNETH_LAUNCHER_TEST_PHONE").c_str());
    if (test_phone == 1 || test_phone == 2) a.files_tab = test_phone - 1;
    if ((test_phone == 1 || test_phone == 2) && !a.phone.adb().empty()) {
        const int m = test_phone;
        if (m == 1) a.phone.list_devices(false);
        else new_qr_code(a);
    }
    if (env("LENNETH_LAUNCHER_TEST_REPLACE") == "1") a.overwrite_prompt = true;  // the replace question, for a shot
    // LENNETH_LAUNCHER_TEST_VOLUME=<0-2> (tests): that row's volume sample starts at once.
    if (const std::string v = env("LENNETH_LAUNCHER_TEST_VOLUME"); !v.empty()) toggle_volume_test(a, std::atoi(v.c_str()) % 3);  // the shot while the import runs
    // LENNETH_LAUNCHER_TEST_UPDATE=1 (with a shot): checks, downloads and installs, and takes the shot at the end.
    const bool test_update = !shot.empty() && env("LENNETH_LAUNCHER_TEST_UPDATE") == "1";
    if (test_update) {
        a.auto_update = true;
        check_for_updates(a, false);
    } else if (shot.empty() && a.check_updates && a.update != App::Update::kOff) {
        check_for_updates(a, false);
    }
    bool quit = false;
    while (!quit && !a.want_quit) {

        SDL_Event ev;
        const bool busy = !a.task.empty() || a.phone.status().busy || a.update == App::Update::kChecking ||
                          a.update == App::Update::kDownloading || a.update == App::Update::kInstalling;
        if (!busy && shot.empty() && SDL_WaitEventTimeout(&ev, 250)) {
            ImGui_ImplSDL2_ProcessEvent(&ev);
            if (ev.type == SDL_QUIT) quit = true;
        }
        while (SDL_PollEvent(&ev)) {
            ImGui_ImplSDL2_ProcessEvent(&ev);
            if (ev.type == SDL_QUIT) quit = true;
            if (ev.type == SDL_DROPFILE) {
                const std::string f = ev.drop.file;
                SDL_free(ev.drop.file);
                const std::string ext = lower(f.substr(f.find_last_of('.') == std::string::npos ? f.size() : f.find_last_of('.')));
                if (ext == ".apk" || ext == ".apks" || ext == ".xapk" || ext == ".apkm" || ext == ".obb") {
                    if (std::find(a.apks.begin(), a.apks.end(), f) == a.apks.end()) a.apks.push_back(f);
                    a.page = kPageFiles;
                    save_launcher_ini(a);
                }
            }
        }
        poll_task(a);
        poll_phone(a);
        poll_update(a);
        poll_volume_test(a);
        // LENNETH_LAUNCHER_QUIT_AFTER=<frames> (tests): then what Play does before the game starts (the samples stop),
        // and the launcher closes.
        if (static const int quit_after = std::atoi(env("LENNETH_LAUNCHER_QUIT_AFTER").c_str()); quit_after > 0) {
            static int frames = 0;
            if (++frames == quit_after) {
                stop_volume_tests(a);
                a.want_quit = true;
            }
        }
        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();
        const ImVec2 size = io.DisplaySize;
        draw_background(size);
        const float side = std::max(px(250), std::min(px(300), size.x * 0.24f));
        draw_sidebar(a, side, size.y);
        draw_main(a, side, size.x - side, size.y);
        ImGui::Render();
        SDL_RenderSetScale(renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
        SDL_SetRenderDrawColor(renderer, 250, 247, 240, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        const bool update_done = a.update != App::Update::kChecking && a.update != App::Update::kDownloading &&
                                 a.update != App::Update::kInstalling &&
                                 !(a.update == App::Update::kAvailable && a.auto_update);
        if (!shot.empty() && (!test_import || a.task.empty() || (shot_during && a.task_progress > 0.15)) && (!test_update || update_done) &&
            (test_phone == 0 || !a.phone.status().busy || a.phone.status().waiting) && ++shot_frames == 4) {
            int w = 0, h = 0;
            SDL_GetRendererOutputSize(renderer, &w, &h);
            SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
            if (surf != nullptr && SDL_RenderReadPixels(renderer, nullptr, SDL_PIXELFORMAT_ARGB8888, surf->pixels, surf->pitch) == 0)
                SDL_SaveBMP(surf, shot.c_str());
            SDL_FreeSurface(surf);
            break;
        }
        SDL_RenderPresent(renderer);
        if (busy) SDL_Delay(15);
    }
    if (a.dirty && !quit) save_settings(a);
    a.child.kill();
    a.phone.cancel();
    a.update_child.kill();
    stop_volume_tests(a);
    // An update being installed finishes first (a half-replaced installation would not start).
    while (a.update == App::Update::kInstalling && a.install_state->load() == 0) SDL_Delay(50);
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
