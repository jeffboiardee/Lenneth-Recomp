#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <set>
#include <string>
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_GameCenterManager::CheckNotSendAchievementList() (ELF 0x301cb0; generated/0x401cb0.c is
// pending: it does not compile). The original returns at once unless GooglePlayGamesManager::isSignInConnect() is
// positive, and only then re-sends unsent achievements through the Google Play Games JNI bridge. The host build has
// no Google Play Games sign-in, so this is the not-signed-in path: nothing to do.
void fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList(Lib_GameCenterManager *) {}

static lift_fn_register lift_reg_game_center_check_not_send(
    0x301cb0UL,
    reinterpret_cast<void *>(static_cast<void (*)(Lib_GameCenterManager *)>(
        &fine_lib_Lib_GameCenterManager_CheckNotSendAchievementList)));

// Local achievements. The Android release unlocks its 44 Google Play Games achievements through
// fine_lib::Lib_GameCenterManager::SetAchievementID(char const*) (ELF 0x30152c) and shows them with
// ShowAchievementList() (ELF 0x301bc4, Options > Achievements). The host has no Google Play Games, so both are
// replaced here:
//   SetAchievementID  records the ID in achievements.txt in the save folder (VALKYRIE_SAVE_DIR, or
//                     ~/Library/Application Support/ValkyrieProfileRecomp/), with the date, and on a new unlock
//                     shows "Achievement unlocked: ..." in the window title. As in the original, the last one
//                     (CgkI6M2Vg8gcEAIQLQ) is granted once the other 43 are held (0x301724: count >= 0x2b).
//   ShowAchievementList  shows the count in the window title; the file lists all 44, ticked or not.
// The names and descriptions live on Google's servers (not in the game), so the labels below are descriptive,
// taken from the code that grants each ID (Field::SceSetParty for the recruits, CVPDataBase::AddEnemyKill, ...).
// Thresholds from that code: CheckAchievementValkyrieLevel (levels 20 / 40 / 60 / 80 / 90), AddEnemyKill (100 / 500 /
// 1000), addMatPower (total >> 4 >= 625, >> 5 >= 3125, >= 1000000), checkVoiceCol (1179 lines: the whole collection);
// the milestones are taken to go up in id order.
// Divergence: the original's pending-send list and its vp_achive_file.bytes are not kept (nothing to send to).
// VALKYRIE_TRACE_ACHIEVEMENTS=1 also logs every call.
namespace {

constexpr unsigned long kGetCharacterName = 0x321c3c;  // CVPDataBase::GetCharacterName(int), table lookup only
constexpr const char *kPrefix = "CgkI6M2Vg8gcEAIQ";
constexpr const char *kAllId = "CgkI6M2Vg8gcEAIQLQ";

struct Achievement {
    const char *suffix;  // the two characters after kPrefix
    int character;       // recruited character id (1-based), or 0
    const char *label;
};

// In the order of their numeric ids (44 .. 87).
const Achievement kAchievements[] = {
    {"LA", 0, "Start a new game"},
    {"LQ", 0, "Unlock every other achievement"},
    {"Lg", 0, "Watch the staff roll (ending)"},
    {"Lw", 0, "Watch the staff roll (other ending)"},
    {"MA", 0, "Game over"},
    {"MQ", 0, "Lenneth reaches level 20"},
    {"Mg", 0, "Lenneth reaches level 40"},
    {"Mw", 0, "Lenneth reaches level 60"},
    {"NA", 0, "Lenneth reaches level 80"},
    {"NQ", 0, "Lenneth reaches level 90"},
    {"Ng", 0, "Send an einherjar to Valhalla"},
    {"Nw", 3, nullptr},
    {"OA", 4, nullptr},
    {"OQ", 6, nullptr},
    {"Og", 7, nullptr},
    {"Ow", 5, nullptr},
    {"PA", 9, nullptr},
    {"PQ", 13, nullptr},
    {"Pg", 8, nullptr},
    {"Pw", 12, nullptr},
    {"QA", 23, nullptr},
    {"QQ", 15, nullptr},
    {"Qg", 16, nullptr},
    {"Qw", 20, nullptr},
    {"RA", 21, nullptr},
    {"RQ", 10, nullptr},
    {"Rg", 11, nullptr},
    {"Rw", 17, nullptr},
    {"SA", 18, nullptr},
    {"SQ", 19, nullptr},
    {"Sg", 22, nullptr},
    {"Sw", 14, nullptr},
    {"TA", 2, nullptr},
    {"TQ", 25, nullptr},
    {"Tg", 24, nullptr},
    {"Tw", 0, "Watch a movie"},
    {"UA", 0, "Complete the Voice Collection"},
    {"UQ", 0, "Open a treasure chest"},
    {"Ug", 0, "Gain 10,000 Materialize Points"},
    {"Uw", 0, "Gain 100,000 Materialize Points"},
    {"VA", 0, "Gain 1,000,000 Materialize Points"},
    {"VQ", 0, "Defeat 100 enemies"},
    {"Vg", 0, "Defeat 500 enemies"},
    {"Vw", 0, "Defeat 1,000 enemies"},
};
constexpr int kCount = sizeof kAchievements / sizeof kAchievements[0];

std::string valkyrie_writable_dir_ref();

std::string full_id(const Achievement &a) { return std::string(kPrefix) + a.suffix; }

std::string label_of(const Achievement &a) {
    if (a.label != nullptr) return a.label;
    const char *name = reinterpret_cast<const char *>(lift_fcall(kGetCharacterName, 0, a.character));
    std::string n = (name != nullptr && *name != '\0') ? name : "character " + std::to_string(a.character);
    return "Recruit " + n;
}

const Achievement *find(const std::string &id) {
    for (const Achievement &a : kAchievements) {
        if (id == full_id(a)) return &a;
    }
    return nullptr;
}

struct State {
    bool loaded = false;
    std::set<std::string> unlocked;
    std::string dates[kCount];
};

State &state() {
    static State s;
    return s;
}

int index_of(const Achievement *a) { return static_cast<int>(a - kAchievements); }

void load(State &s) {
    if (s.loaded) return;
    s.loaded = true;
    std::FILE *f = std::fopen((valkyrie_writable_dir_ref() + "achievements.txt").c_str(), "r");
    if (f == nullptr) return;
    char line[512];
    while (std::fgets(line, sizeof line, f) != nullptr) {
        if (std::strncmp(line, "[x]", 3) != 0) continue;
        const char *p = std::strstr(line, kPrefix);
        if (p == nullptr) continue;
        std::string id(p, std::strlen(kPrefix) + 2);
        const Achievement *a = find(id);
        if (a == nullptr) continue;
        s.unlocked.insert(id);
        std::string date(line + 3, static_cast<size_t>(p - line - 3));
        while (!date.empty() && date.front() == ' ') date.erase(0, 1);
        while (!date.empty() && date.back() == ' ') date.pop_back();
        s.dates[index_of(a)] = date;
    }
    std::fclose(f);
}

void save(const State &s) {
    const std::string path = valkyrie_writable_dir_ref() + "achievements.txt";
    const std::string tmp = path + ".tmp";
    std::FILE *f = std::fopen(tmp.c_str(), "w");
    if (f == nullptr) return;
    std::fprintf(f, "# Valkyrie Profile: Lenneth - local achievements: %zu of %d unlocked.\n", s.unlocked.size(),
                 kCount);
    std::fprintf(f, "# Kept by the game (the Android release used Google Play Games); the labels are descriptive.\n");
    for (const Achievement &a : kAchievements) {
        const std::string id = full_id(a);
        const bool got = s.unlocked.count(id) != 0;
        std::fprintf(f, "[%c] %-16s  %s  %s\n", got ? 'x' : ' ', got ? s.dates[index_of(&a)].c_str() : "",
                     id.c_str(), label_of(a).c_str());
    }
    const bool ok = std::fclose(f) == 0;
    if (ok) std::rename(tmp.c_str(), path.c_str());
}

}  // namespace

std::string valkyrie_writable_dir();
void valkyrie_title_notice(const std::string &text);
void valkyrie_achievement_notice(const std::string &text);  // lift/achievement_notice_port.cpp

namespace {

std::string valkyrie_writable_dir_ref() { return valkyrie_writable_dir(); }

void game_center_set_achievement_id(void *self, const char *id) {
    static const bool trace = std::getenv("VALKYRIE_TRACE_ACHIEVEMENTS") != nullptr;
    if (trace) std::fprintf(stderr, "achievement: %s\n", id != nullptr ? id : "(null)");
    if (id == nullptr) return;
    const Achievement *a = find(id);
    if (a == nullptr) return;
    State &s = state();
    load(s);
    if (!s.unlocked.insert(id).second) return;
    char date[32] = "";
    const std::time_t now = std::time(nullptr);
    if (const std::tm *t = std::localtime(&now)) std::strftime(date, sizeof date, "%Y-%m-%d %H:%M", t);
    s.dates[index_of(a)] = date;
    save(s);
    const std::string label = label_of(*a);
    std::fprintf(stderr, "achievement unlocked: %s (%zu/%d)\n", label.c_str(), s.unlocked.size(), kCount);
    valkyrie_title_notice("Achievement unlocked: " + label + " (" + std::to_string(s.unlocked.size()) + "/" +
                          std::to_string(kCount) + ")");
    valkyrie_achievement_notice("Achievement unlocked: " + label);
    if (s.unlocked.size() >= static_cast<size_t>(kCount - 1) && s.unlocked.count(kAllId) == 0) {
        game_center_set_achievement_id(self, kAllId);
    }
}

void game_center_show_achievement_list() {
    State &s = state();
    load(s);
    save(s);  // writes the full list even before the first unlock
    valkyrie_title_notice("Achievements: " + std::to_string(s.unlocked.size()) + " of " + std::to_string(kCount) +
                          " unlocked (list in achievements.txt in the save folder)");
    std::fprintf(stderr, "achievements: %zu of %d unlocked (%sachievements.txt)\n", s.unlocked.size(), kCount,
                 valkyrie_writable_dir().c_str());
}

}  // namespace

static lift_fn_register lift_reg_game_center_set_achievement_id(
    0x30152cUL, reinterpret_cast<void *>(&game_center_set_achievement_id));
static lift_fn_register lift_reg_game_center_show_achievement_list(
    0x301bc4UL, reinterpret_cast<void *>(&game_center_show_achievement_list));

// The list for the in-game Achievements screen (lift/camp_settings_menu_port.cpp).
int valkyrie_achievement_count() { return kCount; }
int valkyrie_achievements_unlocked() {
    auto &s = state();
    load(s);
    return static_cast<int>(s.unlocked.size());
}
std::string valkyrie_achievement_label(int i) { return i >= 0 && i < kCount ? label_of(kAchievements[i]) : std::string(); }
// Whether achievement i is unlocked, and when ("YYYY-MM-DD HH:MM").
bool valkyrie_achievement_unlocked(int i, std::string *date) {
    if (i < 0 || i >= kCount) return false;
    auto &s = state();
    load(s);
    const bool got = s.unlocked.count(full_id(kAchievements[i])) != 0;
    if (date != nullptr) *date = got ? s.dates[i] : std::string();
    return got;
}
