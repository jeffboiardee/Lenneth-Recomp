#include <SDL2/SDL.h>

#include <cstdlib>
#include <cstdio>
#include <exception>
#include <execinfo.h>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

enum class BattleState : int;
enum class AppScene : int;

struct PlatformBackendConfig {
    std::string title;
    int width = 1920;
    int height = 1080;
    bool use_vsync = true;
    bool enable_input = true;
};

class PlatformRuntime {
public:
    PlatformRuntime() = default;

    bool initialize(const PlatformBackendConfig& config) {
        config_ = config;
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
            std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
            return false;
        }

        const Uint32 flags = SDL_WINDOW_SHOWN;
        window_ = SDL_CreateWindow(config.title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                   config.width, config.height, flags);
        if (window_ == nullptr) {
            std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
            SDL_Quit();
            return false;
        }

        const Uint32 renderer_flags = config.use_vsync ? (SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)
                                                      : SDL_RENDERER_ACCELERATED;
        renderer_ = SDL_CreateRenderer(window_, -1, renderer_flags);
        if (renderer_ == nullptr) {
            std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << '\n';
            SDL_DestroyWindow(window_);
            SDL_Quit();
            return false;
        }

        std::cout << "PlatformRuntime::initialize(" << config.title << ", " << config.width << ", "
                  << config.height << ")\n";
        return true;
    }

    void shutdown() {
        if (renderer_ != nullptr) {
            SDL_DestroyRenderer(renderer_);
            renderer_ = nullptr;
        }
        if (window_ != nullptr) {
            SDL_DestroyWindow(window_);
            window_ = nullptr;
        }
        SDL_Quit();
    }

    void pumpEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    should_close_ = true;
                    break;
                case SDL_KEYDOWN:
                    if (config_.enable_input) {
                        std::cout << "SDL key down: " << event.key.keysym.sym << "\n";
                    }
                    break;
                default:
                    break;
            }
        }
    }

    void renderFrame() {
        if (renderer_ == nullptr) {
            return;
        }
        SDL_SetRenderDrawColor(renderer_, 20, 18, 26, 255);
        SDL_RenderClear(renderer_);
        SDL_SetRenderDrawColor(renderer_, 74, 117, 255, 255);
        SDL_Rect rect{40, 40, 160, 90};
        SDL_RenderFillRect(renderer_, &rect);
        SDL_RenderPresent(renderer_);
    }

    bool shouldClose() const { return should_close_; }

private:
    PlatformBackendConfig config_{};
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool should_close_ = false;
};

class CrossPlatformRuntimeLayer {
public:
    explicit CrossPlatformRuntimeLayer(const PlatformBackendConfig& config)
        : config_(config) {}

    bool initialize() {
        std::cout << "CrossPlatformRuntimeLayer::initialize() => backend ready for " << config_.title
                  << " on a platform-neutral host runtime\n";
        return platform_runtime_.initialize(config_);
    }

    void pumpEvents() { platform_runtime_.pumpEvents(); }
    void renderFrame() { platform_runtime_.renderFrame(); }
    bool shouldClose() const { return platform_runtime_.shouldClose(); }
    void shutdown() { platform_runtime_.shutdown(); }

private:
    PlatformBackendConfig config_;
    PlatformRuntime platform_runtime_;
};

enum class AppScene : int {
    kTitle,
    kField,
    kBattle,
    kWin,
    kLose,
    kGameOver,
};

enum class BattleState : int {
    kUnknown = -1,
    kInit = 2,
    kInitAltA = 3,
    kSetup = 4,
    kSetupAltA = 5,
    kSetupAltB = 6,
    kTransitionA = 7,
    kTransitionB = 8,
    kLoad = 9,
    kLoadAltA = 10,
    kResolutionA = 11,
    kResolutionB = 12,
    kTransitionC = 13,
    kLoadAltB = 14,
    kResolutionC = 15,
};

struct BattleSwitchVectorEntry {
    BattleState state;
    const char* family;
    const char* semantic;
    const char* target;
};

struct AssetResourceEntry {
    std::string name;
    std::string category;
    std::string description;
};

class AssetResourceCatalog {
public:
    static std::vector<AssetResourceEntry> buildCatalog() {
        return {
            {"cg", "sprites", "sprite and UI art / bitmap content"},
            {"face", "portraits", "character portrait and face textures"},
            {"field", "world", "field/world map and layout data"},
            {"fonts", "ui", "glyphs and menu text resources"},
            {"godcamp", "scene", "camp/world scene content"},
            {"ssbp", "sprites", "sprite strip and texture atlas data"},
            {"winData", "result_ui", "battle result and win UI resources"},
            {"winDataCommon", "common_result_ui", "shared result display data"},
            {"wldmap", "map", "world map and transition map data"},
            {"discData.cpk", "packaged_asset", "disc content bundle"},
            {"movieData.cpk", "packaged_asset", "movie content bundle"},
            {"soundData.cpk", "packaged_asset", "audio content bundle"},
            {"ver.txt", "meta", "version metadata"},
        };
    }

    static void printCatalog(const std::string& asset_root) {
        const auto entries = buildCatalog();
        std::cout << "AssetResourceCatalog::printCatalog() -> " << asset_root << "\n";
        for (const auto& entry : entries) {
            const std::string path = asset_root + "/" + entry.name;
            std::ifstream stream(path);
            const bool resolved = stream.good();
            std::cout << "  [" << (resolved ? "OK" : "MISSING") << "] " << entry.name
                      << " | category=" << entry.category << " | " << entry.description
                      << " | path=" << path << "\n";
        }
    }
};

class HostRuntimeApplication {
public:
    explicit HostRuntimeApplication(std::string asset_root)
        : asset_root_(std::move(asset_root)) {}

    bool initialize(const char* title, int width, int height) {
        PlatformBackendConfig config{title, width, height, true, true};
        if (!platform_runtime_.initialize(config)) {
            return false;
        }

        enumerateAssetRoot();
        std::cout << "HostRuntimeApplication::initialize() -> runtime bootstrap complete\n";
        return true;
    }

    void enumerateAssetRoot() {
        AssetResourceCatalog::printCatalog(asset_root_);
        std::cout << "Runtime asset root resolved to: " << asset_root_ << "\n";
    }

    void runSceneFrame(AppScene scene, BattleState& battle_state) {
        std::cout << "HostRuntimeApplication::runSceneFrame(scene=" << static_cast<int>(scene)
                  << ", battle_state=" << static_cast<int>(battle_state) << ")\n";

        switch (scene) {
            case AppScene::kTitle:
                std::cout << "  runtime: title screen->field transition ready\n";
                break;
            case AppScene::kField:
                std::cout << "  runtime: field data path resolved from extracted asset tree\n";
                break;
            case AppScene::kBattle:
                std::cout << "  runtime: battle dispatch routed to current battle state family\n";
                break;
            case AppScene::kWin:
                std::cout << "  runtime: battle win route -> result display\n";
                break;
            case AppScene::kLose:
                std::cout << "  runtime: battle lose route -> result display\n";
                break;
            case AppScene::kGameOver:
                std::cout << "  runtime: game-over route -> terminal result display\n";
                break;
            default:
                break;
        }
    }

    bool shouldClose() const { return platform_runtime_.shouldClose(); }
    void pumpEvents() { platform_runtime_.pumpEvents(); }
    void renderFrame() { platform_runtime_.renderFrame(); }
    void shutdown() { platform_runtime_.shutdown(); }

private:
    std::string asset_root_;
    PlatformRuntime platform_runtime_;
};

enum class BattleSubloop {
    kStart,
    kAction,
    kAway,
    kLose,
    kWin,
    kGameOver,
};

enum class BattlePhase {
    kBoot,
    kStart,
    kAction,
    kTransition,
    kLoad,
    kResolution,
    kGameOver,
};

struct BattleSubloopDescriptor {
    BattleSubloop id;
    const char* symbol;
    const char* family;
    const char* classification;
    const char* evidence;
};

struct BattleRuntimeNode {
    BattleState state;
    BattlePhase phase;
    BattleSubloop subloop;
    const char* label;
    const char* next;
};

struct AndroidBridgeState {
    bool initialized = false;
    bool running = false;
    int width = 0;
    int height = 0;
    std::string apk_path;
    void* asset_manager = nullptr;
};

namespace cocos2d {

class EventDispatcher {
public:
    void dispatchCustomEvent(const std::string& name, void* payload = nullptr) {
        std::cout << "EventDispatcher::dispatchCustomEvent(\"" << name << "\") [payload="
                  << payload << "]\n";
    }
};

class IMEDispatcher {
public:
    void initialize() {
        std::cout << "IMEDispatcher::initialize()\n";
    }
};

void lift_file_utils_set_asset_manager(void* manager);  // native_port/lift/file_utils_path_port.cpp

class FileUtilsAndroid {
public:
    void setAssetManager(void* asset_manager) {
        asset_manager_ = asset_manager;
        lift_file_utils_set_asset_manager(asset_manager);
        std::cout << "FileUtilsAndroid::setAssetManager(" << asset_manager << ")\n";
    }

private:
    void* asset_manager_ = nullptr;
};

class GLViewImpl {
public:
    void create(const std::string& name, int width, int height) {
        std::cout << "GLViewImpl::create(\"" << name << "\", " << width << ", " << height << ")\n";
        width_ = width;
        height_ = height;
    }

    void setFrameSize(int width, int height) {
        width_ = width;
        height_ = height;
    }

private:
    int width_ = 0;
    int height_ = 0;
};

class Application {
public:
    void run() {
        std::cout << "Application::run()\n";
    }
};

class Director {
public:
    Director() = default;

    void setDefaultValues() {
        std::cout << "Director::setDefaultValues()\n";
    }

    void setOpenGLView(GLViewImpl* view) {
        view_ = view;
        std::cout << "Director::setOpenGLView(" << view << ")\n";
    }

    void setEventDispatcher(EventDispatcher* dispatcher) {
        dispatcher_ = dispatcher;
        std::cout << "Director::setEventDispatcher(" << dispatcher << ")\n";
    }

    void setState(const AndroidBridgeState& state) {
        state_ = state;
    }

    void renderFrame() {
        std::cout << "Director::renderFrame() [w=" << state_.width << ", h=" << state_.height << "]\n";
    }

    void onPause() {
        state_.running = false;
        if (dispatcher_ != nullptr) {
            dispatcher_->dispatchCustomEvent("director_on_pause");
        }
    }

    void onResume() {
        state_.running = true;
        if (dispatcher_ != nullptr) {
            dispatcher_->dispatchCustomEvent("director_on_resume");
        }
    }

private:
    AndroidBridgeState state_{};
    EventDispatcher* dispatcher_ = nullptr;
    GLViewImpl* view_ = nullptr;
};

}  // namespace cocos2d

class BattleStateMachine {
public:
    static const char* stateName(BattleState state) {
        switch (state) {
            case BattleState::kInit: return "init";
            case BattleState::kInitAltA: return "init_alt_a";
            case BattleState::kSetup: return "setup";
            case BattleState::kSetupAltA: return "setup_alt_a";
            case BattleState::kSetupAltB: return "setup_alt_b";
            case BattleState::kTransitionA: return "transition_a";
            case BattleState::kTransitionB: return "transition_b";
            case BattleState::kLoad: return "load";
            case BattleState::kLoadAltA: return "load_alt_a";
            case BattleState::kResolutionA: return "resolution_a";
            case BattleState::kResolutionB: return "resolution_b";
            case BattleState::kTransitionC: return "transition_c";
            case BattleState::kLoadAltB: return "load_alt_b";
            case BattleState::kResolutionC: return "resolution_c";
            default: return "unknown";
        }
    }

    static const char* subloopName(BattleSubloop subloop) {
        switch (subloop) {
            case BattleSubloop::kStart: return "Start_MainLoop";
            case BattleSubloop::kAction: return "Action_MainLoop";
            case BattleSubloop::kAway: return "BtlAway_MainLoop";
            case BattleSubloop::kLose: return "BtlLose_MainLoop";
            case BattleSubloop::kWin: return "BtlWin_MainLoop";
            case BattleSubloop::kGameOver: return "GameOverPicture::updateEv";
            default: return "unknown_subloop";
        }
    }

    static const char* exactFamily(BattleState state) {
        switch (state) {
            case BattleState::kInit:
            case BattleState::kInitAltA:
                return "battle loop / post-init dispatcher";
            case BattleState::kSetup:
            case BattleState::kSetupAltA:
            case BattleState::kSetupAltB:
                return "battle instance creation / init path";
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                return "transition / loop path";
            case BattleState::kLoad:
            case BattleState::kLoadAltA:
            case BattleState::kLoadAltB:
                return "transition / load / cleanup path";
            case BattleState::kResolutionA:
            case BattleState::kResolutionB:
            case BattleState::kResolutionC:
                return "end-of-round / resolution path";
            default:
                return "unknown";
        }
    }

    static void describeExactSwitchVector() {
        const BattleSwitchVectorEntry entries[] = {
            {BattleState::kInit, "main loop / post-init dispatcher", "states 2,3", "0x537154"},
            {BattleState::kSetup, "battle instance creation / init path", "states 4,5,6", "0x536cac"},
            {BattleState::kTransitionA, "transition / loop path", "states 7,8,13", "0x537080"},
            {BattleState::kLoad, "transition / load / cleanup path", "states 9,10,14", "0x537038"},
            {BattleState::kResolutionA, "end-of-round / resolution path", "states 11,12,15", "0x5370b8"},
        };

        std::cout << "Exact _Z10BattleMainv switch-vector groups:\n";
        for (const auto& entry : entries) {
            std::cout << "  state " << entry.semantic << " -> " << entry.target << " :: "
                      << entry.family << "\n";
        }
    }

    static void dispatch(BattleState state) {
        std::cout << "BattleStateMachine::dispatch(" << stateName(state) << ")\n";
        switch (state) {
            case BattleState::kInit:
            case BattleState::kInitAltA:
            case BattleState::kSetup:
            case BattleState::kSetupAltA:
            case BattleState::kSetupAltB:
                std::cout << "  => battle instance setup and startup transition\n";
                std::cout << "     next subloop family: " << subloopName(BattleSubloop::kStart)
                          << " / " << subloopName(BattleSubloop::kAction) << "\n";
                break;
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                std::cout << "  => scene/module transition\n";
                std::cout << "     transition family: " << subloopName(BattleSubloop::kAway)
                          << "\n";
                break;
            case BattleState::kLoad:
            case BattleState::kLoadAltA:
            case BattleState::kLoadAltB:
                std::cout << "  => resource and module load phase\n";
                std::cout << "     load family: " << subloopName(BattleSubloop::kAction)
                          << "\n";
                break;
            case BattleState::kResolutionA:
            case BattleState::kResolutionB:
            case BattleState::kResolutionC:
                std::cout << "  => resolution / result loop family\n";
                std::cout << "     result family: " << subloopName(BattleSubloop::kWin)
                          << " / " << subloopName(BattleSubloop::kLose)
                          << " / " << subloopName(BattleSubloop::kGameOver) << "\n";
                break;
            default:
                std::cout << "  => unclassified native battle state\n";
                break;
        }
    }

    static void describeSubloopBodies() {
        const BattleSubloopDescriptor descriptors[] = {
            {BattleSubloop::kStart, "Start_MainLoop", "init/setup", "battle start initializer",
             "initializes battle state, object buffers, and transition data before entering the active combat loop"},
            {BattleSubloop::kAction, "Action_MainLoop", "main combat", "combat frame loop",
             "checks battle state, updates frame pacing, loads VRAM/resource data, and drives the main combat loop"},
            {BattleSubloop::kAway, "BtlAway_MainLoop", "transition", "away/scene transition loop",
             "handles inter-scene or away-module transition and branch dispatch for battle state shifts"},
            {BattleSubloop::kLose, "BtlLose_MainLoop", "resolution", "defeat result path",
             "handles battle loss result flow, message state, object cleanup, and resource release"},
            {BattleSubloop::kWin, "BtlWin_MainLoop", "resolution", "victory result path",
             "handles win-state progression, message UI, and post-battle cleanup/resource transitions"},
            {BattleSubloop::kGameOver, "GameOverPicture::updateEv", "terminal result", "game-over update loop",
             "finalizes the game-over result path and terminal outcome presentation"},
        };

        std::cout << "Recovered native battle subloop body map:\n";
        for (const auto& descriptor : descriptors) {
            std::cout << "  - " << descriptor.symbol << " :: family=" << descriptor.family
                      << " :: role=" << descriptor.classification << " :: evidence=" << descriptor.evidence
                      << "\n";
        }
    }
};

class NativeRuntimeModel {
public:
    static void describeSceneFlow() {
        std::cout << "Canonical native runtime flow: AppMain -> Title::TitleNewGameDecision -> "
                     "Field::InitField* -> _Z10BattleMainv -> Battle::CValkyrieBattleApp::* -> "
                     "CMenuBattleMain::*\n";
    }

    static void describeBattleStateFamilies() {
        std::cout << "Recovered state families in _Z10BattleMainv:\n";
        std::cout << "  2,3 -> init/setup family\n";
        std::cout << "  4,5,6 -> setup/init bootstrap family\n";
        std::cout << "  7,8,13 -> transition family (away/scene switch)\n";
        std::cout << "  9,10,14 -> load family\n";
        std::cout << "  11,12,15 -> resolution family (win/lose/game-over)\n";
    }

    static void describeBattleStateDiagram() {
        std::cout << "Battle state diagram:\n";
        std::cout << "  setup/init (2,3,4,5,6) -> Start_MainLoop -> Action_MainLoop\n";
        std::cout << "  Action_MainLoop -> transition (7,8,13) -> BtlAway_MainLoop\n";
        std::cout << "  Action_MainLoop -> load (9,10,14) -> Action_MainLoop / resource reload\n";
        std::cout << "  Action_MainLoop -> resolution (11,12,15) -> {BtlWin_MainLoop, BtlLose_MainLoop, GameOverPicture::updateEv}\n";
    }

    static void describeExactSwitchVector() {
        BattleStateMachine::describeExactSwitchVector();
    }
};

class BattleNativeSlice {
public:
    static void startMainLoop(BattleState state) {
        std::cout << "BattleNativeSlice::startMainLoop(state=" << BattleStateMachine::stateName(state)
                  << ")\n";
        std::cout << "  - read battle context pointer and thread state\n";
        std::cout << "  - zero object slots and initialize wing/party runtime values\n";
        std::cout << "  - set battle frame counters and object flags for the new combat state\n";
        std::cout << "  - call Set_WingValkyrieObject and prepare active scene state\n";
        std::cout << "  -> handoff to Action_MainLoop for the live battle frame\n";
    }

    static void exactStartActionSlice(BattleState state) {
        std::cout << "BattleNativeSlice::exactStartActionSlice(state="
                  << BattleStateMachine::stateName(state) << ")\n";
        std::cout << "  Start_MainLoop phase:\n";
        std::cout << "    1. validate battle context and thread-local state\n";
        std::cout << "    2. initialize object slots, party/wing arrays, and frame counters\n";
        std::cout << "    3. seed battle flags and scene transition state\n";
        std::cout << "    4. prepare menu, camera, and world default values\n";
        std::cout << "    5. handoff to Action_MainLoop for combat lifetime updates\n";
        std::cout << "  Action_MainLoop phase:\n";
        std::cout << "    1. gate frame pacing and draw timing\n";
        std::cout << "    2. recover controller/menu state and update world/camera\n";
        std::cout << "    3. flush OTags, update active entities, and refresh battle timers\n";
        std::cout << "    4. load CLUT / image rects through XpPs1VRam when resource handles are valid\n";
        std::cout << "    5. branch to away/win/lose/game-over depending on state family\n";
    }

    static void actionMainLoop(BattleState state) {
        std::cout << "BattleNativeSlice::actionMainLoop(state=" << BattleStateMachine::stateName(state)
                  << ")\n";
        std::cout << "  - frame gate and draw timing check\n";
        std::cout << "  - ensure CMenuManager exists and recover controller data\n";
        std::cout << "  - clear OTags, update world matrix, and handle background/camera state\n";
        std::cout << "  - run BattlePhageManage and object-update loops\n";
        std::cout << "  - load CLUT/image data through XpPs1VRam::loadClut/loadImage when rect resources are valid\n";
        std::cout << "  - update battle-state flags, menu state, and active-vram resource caches\n";
        std::cout << "  -> continue active combat cycle or branch to away/win/lose/game-over family\n";
    }

    static void awayMainLoop() {
        std::cout << "BattleNativeSlice::awayMainLoop()\n";
        std::cout << "  - transition branch: scene/module away logic\n";
        std::cout << "  - swap combat resources and reset transition flags\n";
    }

    static void loseMainLoop() {
        std::cout << "BattleNativeSlice::loseMainLoop()\n";
        std::cout << "  - defeat result path\n";
        std::cout << "  - message/window state, cleanup, and resource release\n";
    }

    static void winMainLoop() {
        std::cout << "BattleNativeSlice::winMainLoop()\n";
        std::cout << "  - victory result path\n";
        std::cout << "  - victory UI and post-battle cleanup\n";
    }

    static void gameOverUpdate() {
        std::cout << "BattleNativeSlice::gameOverUpdate()\n";
        std::cout << "  - final game-over resolution branch\n";
        std::cout << "  - terminal outcome presentation and final cleanup\n";
    }
};

class BattleScheduler {
public:
    static const char* switchGroup(BattleState state) {
        switch (state) {
            case BattleState::kInit:
            case BattleState::kInitAltA:
                return "0x537154 :: main loop / post-init dispatcher";
            case BattleState::kSetup:
            case BattleState::kSetupAltA:
            case BattleState::kSetupAltB:
                return "0x536cac :: battle instance creation / init path";
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                return "0x537080 :: transition / loop path";
            case BattleState::kLoad:
            case BattleState::kLoadAltA:
            case BattleState::kLoadAltB:
                return "0x537038 :: transition / load / cleanup path";
            case BattleState::kResolutionA:
            case BattleState::kResolutionB:
            case BattleState::kResolutionC:
                return "0x5370b8 :: end-of-round / resolution path";
            default:
                return "unknown";
        }
    }

    static void step(BattleState state) {
        std::cout << "BattleScheduler::step(" << BattleStateMachine::stateName(state) << ") -> "
                  << switchGroup(state) << "\n";

        switch (state) {
            case BattleState::kInit:
            case BattleState::kInitAltA:
            case BattleState::kSetup:
            case BattleState::kSetupAltA:
            case BattleState::kSetupAltB:
                BattleNativeSlice::startMainLoop(state);
                BattleNativeSlice::actionMainLoop(state);
                break;
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                BattleNativeSlice::awayMainLoop();
                break;
            case BattleState::kLoad:
            case BattleState::kLoadAltA:
            case BattleState::kLoadAltB:
                BattleNativeSlice::actionMainLoop(state);
                break;
            case BattleState::kResolutionA:
                BattleNativeSlice::winMainLoop();
                break;
            case BattleState::kResolutionB:
                BattleNativeSlice::loseMainLoop();
                break;
            case BattleState::kResolutionC:
                BattleNativeSlice::gameOverUpdate();
                break;
            default:
                std::cout << "  -> unclassified battle state\n";
                break;
        }
    }

    static void runExactVector() {
        const BattleState states[] = {
            BattleState::kInit,
            BattleState::kSetup,
            BattleState::kTransitionA,
            BattleState::kLoad,
            BattleState::kResolutionA
        };

        for (const auto state : states) {
            step(state);
        }
    }
};

class BattleTransitionRouter {
public:
    static void describe() {
        std::cout << "BattleTransitionRouter: transition and resolution handlers are first-class runtime branches\n";
        std::cout << "  - away/transition: BtlAway_MainLoop -> scene/module transition cleanup\n";
        std::cout << "  - win: BtlWin_MainLoop -> result banner and post-battle state setup\n";
        std::cout << "  - lose: BtlLose_MainLoop -> defeat flow, message state, and cleanup\n";
        std::cout << "  - game over: GameOverPicture::updateEv -> terminal result presentation\n";
    }

    static void run(BattleState state) {
        switch (state) {
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                std::cout << "BattleTransitionRouter::run -> away transition branch\n";
                BattleNativeSlice::awayMainLoop();
                break;
            case BattleState::kResolutionA:
                std::cout << "BattleTransitionRouter::run -> win resolution branch\n";
                BattleNativeSlice::winMainLoop();
                break;
            case BattleState::kResolutionB:
                std::cout << "BattleTransitionRouter::run -> lose resolution branch\n";
                BattleNativeSlice::loseMainLoop();
                break;
            case BattleState::kResolutionC:
                std::cout << "BattleTransitionRouter::run -> game-over terminal branch\n";
                BattleNativeSlice::gameOverUpdate();
                break;
            default:
                std::cout << "BattleTransitionRouter::run -> no transition branch for "
                          << BattleStateMachine::stateName(state) << "\n";
                break;
        }
    }
};

class BattleOutcomeCorrelation {
public:
    static void describe() {
        std::cout << "BattleOutcomeCorrelation: high-confidence group mapping from _Z10BattleMainv\n";
        std::cout << "  state 2,3 -> main loop / post-init dispatcher\n";
        std::cout << "  state 4,5,6 -> setup / new battle instance\n";
        std::cout << "  state 7,8,13 -> away / transition family\n";
        std::cout << "  state 9,10,14 -> load / resource refresh family\n";
        std::cout << "  state 11,12,15 -> resolution family; current best mapping is:\n";
        std::cout << "    - kResolutionA -> BtlWin_MainLoop\n";
        std::cout << "    - kResolutionB -> BtlLose_MainLoop\n";
        std::cout << "    - kResolutionC -> GameOverPicture::updateEv\n";
        std::cout << "  Note: exact live gameplay IDs still need runtime validation beyond the static dispatcher evidence.\n";
    }
};

class FinalPortingOrder {
public:
    static void describe() {
        std::cout << "Final porting order (canonical implementation sequence):\n";
        std::cout << "  1. bootstrap: JNI/Cocos2d engine bridge\n";
        std::cout << "  2. title_field_entry: title -> field/battle transition\n";
        std::cout << "  3. battle_dispatcher: exact switch-driven state machine\n";
        std::cout << "  4. battle_core_loop: Start_MainLoop + Action_MainLoop + battle menu loop\n";
        std::cout << "  5. result_and_transition_branches: away/win/lose/game-over handlers\n";
        std::cout << "  6. validation: exact-byte extraction + manifest checks\n";
        std::cout << "\n";
        std::cout << "Canonical state-group order:\n";
        std::cout << "  2,3 -> 0x537154 -> main combat family\n";
        std::cout << "  4,5,6 -> 0x536cac -> setup/init family\n";
        std::cout << "  7,8,13 -> 0x537080 -> away/transition family\n";
        std::cout << "  9,10,14 -> 0x537038 -> load/resource family\n";
        std::cout << "  11,12,15 -> 0x5370b8 -> resolution family\n";
    }
};

class BattleEngineShim {
public:
    static BattleRuntimeNode resolve(BattleState state) {
        switch (state) {
            case BattleState::kInit:
            case BattleState::kInitAltA:
            case BattleState::kSetup:
            case BattleState::kSetupAltA:
            case BattleState::kSetupAltB:
                return {state, BattlePhase::kStart, BattleSubloop::kStart, "Start_MainLoop",
                        "Action_MainLoop"};
            case BattleState::kTransitionA:
            case BattleState::kTransitionB:
            case BattleState::kTransitionC:
                return {state, BattlePhase::kTransition, BattleSubloop::kAway, "BtlAway_MainLoop",
                        "Action_MainLoop"};
            case BattleState::kLoad:
            case BattleState::kLoadAltA:
            case BattleState::kLoadAltB:
                return {state, BattlePhase::kLoad, BattleSubloop::kAction, "Action_MainLoop",
                        "Action_MainLoop"};
            case BattleState::kResolutionA:
            case BattleState::kResolutionB:
            case BattleState::kResolutionC:
                return {state, BattlePhase::kResolution, BattleSubloop::kWin, "BtlWin_MainLoop",
                        "BtlLose_MainLoop / GameOverPicture::updateEv"};
            default:
                return {state, BattlePhase::kBoot, BattleSubloop::kAction, "unknown",
                        "unknown"};
        }
    }

    static void runFrame(BattleState current) {
        const BattleRuntimeNode node = resolve(current);
        std::cout << "BattleEngineShim::runFrame(state=" << BattleStateMachine::stateName(current)
                  << ") -> phase=";
        switch (node.phase) {
            case BattlePhase::kBoot: std::cout << "boot"; break;
            case BattlePhase::kStart: std::cout << "start"; break;
            case BattlePhase::kAction: std::cout << "action"; break;
            case BattlePhase::kTransition: std::cout << "transition"; break;
            case BattlePhase::kLoad: std::cout << "load"; break;
            case BattlePhase::kResolution: std::cout << "resolution"; break;
            case BattlePhase::kGameOver: std::cout << "game_over"; break;
        }
        std::cout << " | subloop=" << node.label << " | next=" << node.next << "\n";
    }
};

class InputRouter {
public:
    static bool isAdvanceKey(int key_code) {
        return key_code == SDLK_RETURN || key_code == SDLK_SPACE || key_code == SDLK_ESCAPE;
    }

    static bool isBattleResultKey(int key_code) {
        return key_code == SDLK_1 || key_code == SDLK_2 || key_code == SDLK_3;
    }
};

class InteractiveSceneStateMachine {
public:
    static const char* sceneName(AppScene scene) {
        switch (scene) {
            case AppScene::kTitle: return "title";
            case AppScene::kField: return "field";
            case AppScene::kBattle: return "battle";
            case AppScene::kWin: return "win";
            case AppScene::kLose: return "lose";
            case AppScene::kGameOver: return "game_over";
            default: return "unknown";
        }
    }

    static void advance(AppScene& scene, BattleState& battle_state, int key_code) {
        switch (scene) {
            case AppScene::kTitle:
                if (InputRouter::isAdvanceKey(key_code)) {
                    std::cout << "InteractiveSceneStateMachine::advance: title -> field\n";
                    scene = AppScene::kField;
                }
                break;
            case AppScene::kField:
                if (InputRouter::isAdvanceKey(key_code)) {
                    std::cout << "InteractiveSceneStateMachine::advance: field -> battle\n";
                    battle_state = BattleState::kInit;
                    scene = AppScene::kBattle;
                }
                break;
            case AppScene::kBattle:
                if (key_code == SDLK_1) {
                    std::cout << "InteractiveSceneStateMachine::advance: battle -> win branch\n";
                    battle_state = BattleState::kResolutionA;
                    scene = AppScene::kWin;
                } else if (key_code == SDLK_2) {
                    std::cout << "InteractiveSceneStateMachine::advance: battle -> lose branch\n";
                    battle_state = BattleState::kResolutionB;
                    scene = AppScene::kLose;
                } else if (key_code == SDLK_3) {
                    std::cout << "InteractiveSceneStateMachine::advance: battle -> game-over branch\n";
                    battle_state = BattleState::kResolutionC;
                    scene = AppScene::kGameOver;
                }
                break;
            case AppScene::kWin:
            case AppScene::kLose:
            case AppScene::kGameOver:
                if (InputRouter::isAdvanceKey(key_code)) {
                    std::cout << "InteractiveSceneStateMachine::advance: result -> title\n";
                    scene = AppScene::kTitle;
                    battle_state = BattleState::kInit;
                }
                break;
            default:
                break;
        }
    }

    static void renderScene(AppScene scene, BattleState battle_state) {
        std::cout << "Scene: " << sceneName(scene) << " | battle_state="
                  << BattleStateMachine::stateName(battle_state) << "\n";
        switch (scene) {
            case AppScene::kTitle:
                std::cout << "  title state: start flow, press Enter or Space to enter the field\n";
                break;
            case AppScene::kField:
                std::cout << "  field state: initialize world data, press Enter or Space to enter battle\n";
                break;
            case AppScene::kBattle:
                std::cout << "  battle state: press 1=win, 2=lose, 3=game_over\n";
                break;
            case AppScene::kWin:
                std::cout << "  win route: BtlWin_MainLoop\n";
                break;
            case AppScene::kLose:
                std::cout << "  lose route: BtlLose_MainLoop\n";
                break;
            case AppScene::kGameOver:
                std::cout << "  game-over route: GameOverPicture::updateEv\n";
                break;
            default:
                break;
        }
    }
};

class AndroidJNIShim {
public:
    explicit AndroidJNIShim(AndroidBridgeState& state) : state_(state) {}

    void nativeInit(int width, int height) {
        state_.width = width;
        state_.height = height;
        state_.initialized = true;
        state_.running = true;

        std::cout << "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit(" << width << ", "
                  << height << ")\n";

        director_.setState(state_);
        director_.setDefaultValues();
        view_.create("ValkyrieProfileNative", width, height);
        director_.setOpenGLView(&view_);
        director_.setEventDispatcher(&dispatcher_);
        app_.run();
    }

    void nativeRender() {
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender()\n";
        director_.renderFrame();
        BattleStateMachine::dispatch(BattleState::kInit);
    }

    void nativeOnResume() {
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnResume()\n";
        director_.onResume();
    }

    void nativeOnPause() {
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeOnPause()\n";
        director_.onPause();
    }

    void nativeSetApkPath(const std::string& path) {
        state_.apk_path = path;
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetApkPath(\"" << path << "\")\n";
    }

    void nativeSetContext(void* asset_manager) {
        state_.asset_manager = asset_manager;
        file_utils_.setAssetManager(asset_manager);
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetContext(" << asset_manager
                  << ")\n";
    }

    void nativeSetAudioDeviceInfo(int sample_rate, int buffer_size) {
        std::cout << "Java_org_cocos2dx_lib_Cocos2dxHelper_nativeSetAudioDeviceInfo(sample_rate="
                  << sample_rate << ", buffer_size=" << buffer_size << ")\n";
    }

    void nativeTouchesBegin(const std::vector<int>& points) {
        std::cout << "Cocos2dxRenderer_nativeTouchesBegin(size=" << points.size() << ")\n";
    }

    void nativeKeyEvent(int key_code, bool is_pressed) {
        std::cout << "Cocos2dxRenderer_nativeKeyEvent(key=" << key_code << ", pressed="
                  << (is_pressed ? "true" : "false") << ")\n";
    }

private:
    AndroidBridgeState& state_;
    cocos2d::Application app_;
    cocos2d::Director director_;
    cocos2d::GLViewImpl view_;
    cocos2d::EventDispatcher dispatcher_;
    cocos2d::FileUtilsAndroid file_utils_;
    cocos2d::IMEDispatcher ime_dispatcher_;
};

}  // namespace

int main(int argc, char** argv) {
    std::set_terminate([]() {
        if (auto ex = std::current_exception()) {
            try { std::rethrow_exception(ex); }
            catch (const std::exception& e) { std::fprintf(stderr, "TERMINATE: %s\n", e.what()); }
            catch (...) { std::fprintf(stderr, "TERMINATE: non-std exception\n"); }
        }
        void* bt[64];
        int n = backtrace(bt, 64);
        backtrace_symbols_fd(bt, n, 2);
        std::abort();
    });
    // Asset root precedence: first argument, then VALKYRIE_ASSET_ROOT, then ./assets.
    std::string asset_root = "./assets";
    if (const char* env_root = std::getenv("VALKYRIE_ASSET_ROOT"); env_root && *env_root) {
        asset_root = env_root;
    }
    if (argc > 1) {
        asset_root = argv[1];
    }

    HostRuntimeApplication runtime(asset_root);
    if (!runtime.initialize("ValkyrieProfileNative", 1920, 1080)) {
        return 1;
    }

    CrossPlatformRuntimeLayer host_layer({"ValkyrieProfileNative", 1920, 1080, true, true});
    if (!host_layer.initialize()) {
        std::cerr << "CrossPlatformRuntimeLayer initialization failed\n";
        return 1;
    }

    AndroidBridgeState bridge_state{};
    AndroidJNIShim bridge{bridge_state};

    std::cout << "Valkyrie Profile native port scaffold initialized\n";
    std::cout << "Bridge assumptions: Java JNI -> Cocos2d Director/Application -> SDL2 runtime\n\n";
    NativeRuntimeModel::describeSceneFlow();
    NativeRuntimeModel::describeBattleStateFamilies();
    NativeRuntimeModel::describeBattleStateDiagram();
    NativeRuntimeModel::describeExactSwitchVector();
    BattleStateMachine::describeSubloopBodies();
    std::cout << "BattleStateMachine semantic families recovered from \\_Z10BattleMainv:\n";
    BattleStateMachine::dispatch(BattleState::kSetup);
    BattleStateMachine::dispatch(BattleState::kTransitionA);
    BattleStateMachine::dispatch(BattleState::kLoadAltA);
    BattleStateMachine::dispatch(BattleState::kResolutionA);
    std::cout << "\nBattleEngineShim deterministic battle schedule:\n";
    BattleEngineShim::runFrame(BattleState::kSetup);
    BattleEngineShim::runFrame(BattleState::kTransitionA);
    BattleEngineShim::runFrame(BattleState::kLoadAltA);
    BattleEngineShim::runFrame(BattleState::kResolutionA);
    std::cout << "\nBattleNativeSlice function-level port mapping:\n";
    BattleNativeSlice::exactStartActionSlice(BattleState::kSetup);
    BattleNativeSlice::startMainLoop(BattleState::kSetup);
    BattleNativeSlice::actionMainLoop(BattleState::kLoadAltA);
    BattleNativeSlice::awayMainLoop();
    BattleNativeSlice::winMainLoop();
    BattleNativeSlice::loseMainLoop();
    BattleNativeSlice::gameOverUpdate();
    std::cout << "\nBattleOutcomeCorrelation high-confidence runtime mapping:\n";
    BattleOutcomeCorrelation::describe();
    std::cout << "\nFinal porting order (implementation sequence):\n";
    FinalPortingOrder::describe();
    std::cout << "\nBattleTransitionRouter runtime branches:\n";
    BattleTransitionRouter::describe();
    BattleTransitionRouter::run(BattleState::kTransitionA);
    BattleTransitionRouter::run(BattleState::kResolutionA);
    BattleTransitionRouter::run(BattleState::kResolutionB);
    BattleTransitionRouter::run(BattleState::kResolutionC);
    std::cout << "\nBattleScheduler exact switch-vector execution:\n";
    BattleScheduler::runExactVector();
    std::cout << '\n';

    AppScene scene = AppScene::kTitle;
    BattleState battle_state = BattleState::kInit;
    std::cout << "Interactive scene loop enabled: Title -> Field -> Battle -> result routes\n";
    InteractiveSceneStateMachine::renderScene(scene, battle_state);

    bridge.nativeSetApkPath("/data/app/com.square_enix.android_googleplay.ValkyrieProfilew/base.apk");
    bridge.nativeSetContext(reinterpret_cast<void*>(0x12345678));
    bridge.nativeSetAudioDeviceInfo(48000, 2048);
    bridge.nativeInit(1920, 1080);
    bridge.nativeRender();
    bridge.nativeTouchesBegin({1, 2, 3});
    bridge.nativeKeyEvent(4, true);
    bridge.nativeOnResume();
    bridge.nativeRender();
    bridge.nativeOnPause();

    for (int frame = 0; frame < 6 && !runtime.shouldClose() && !host_layer.shouldClose(); ++frame) {
        runtime.pumpEvents();
        host_layer.pumpEvents();
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_KEYDOWN) {
                const auto key = event.key.keysym.sym;
                std::cout << "Host input: " << key << "\n";
                InteractiveSceneStateMachine::advance(scene, battle_state, key);
                InteractiveSceneStateMachine::renderScene(scene, battle_state);
                runtime.runSceneFrame(scene, battle_state);
                if (scene == AppScene::kBattle) {
                    BattleStateMachine::dispatch(battle_state);
                    BattleEngineShim::runFrame(battle_state);
                } else if (scene == AppScene::kWin || scene == AppScene::kLose || scene == AppScene::kGameOver) {
                    BattleTransitionRouter::run(battle_state);
                }
            }
            if (event.type == SDL_QUIT) {
                runtime.shutdown();
                host_layer.shutdown();
                return 0;
            }
        }
        runtime.renderFrame();
        host_layer.renderFrame();
    }

    runtime.shutdown();
    host_layer.shutdown();
    return 0;
}
