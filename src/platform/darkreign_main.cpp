#include "state_views.h"
#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "ai_campaign.h"
#include "gameplay_tests.h"
#include "mp_menu.h"
#include "sdl_audio.h"
#include "sdl_input.h"
#include "sdl_net_dp.h"
#include "sdl_smacker.h"
#include "sdl_video.h"
#include "vfs.h"

#include <SDL3/SDL.h>

#include <atomic>
#include <cctype>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#if __has_include(<execinfo.h>)
#include <execinfo.h>
#endif
#include <filesystem>
#include <fstream>
#include <string>
#include <unistd.h>

extern "C" {
extern char g_tacticsWorkingDirectory[260];
extern char g_tacticsCommandLine[260];
extern void *g_gameWindow;
extern void *g_gameInstance;
extern unsigned char g_tacticsRunDirectly;
extern int g_tacticsWindowActive;
extern int g_tacticsMaxUpdatesPerFrame;
extern unsigned g_gameTick;
extern unsigned g_drHeadlessMaxTicks;
extern int g_drTurboMode;

void Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
char *String_CopyBounded(char *, const char *, int);
int Tactics_LoadConfig(const char *);
void Game_OpenReport(const char *);
void Game_CloseReport(void);
void Tactics_Run(int, int);

extern int g_expansionInstalled;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
extern int g_hasAnyCd;
extern int g_tacticsPostInitFlag;
}

static bool hasTacticsConfig(const std::filesystem::path &dir) {
    std::error_code ec;
    if (!std::filesystem::is_directory(dir, ec)) return false;
    for (const auto &entry : std::filesystem::directory_iterator(dir, ec)) {
        if (!entry.is_regular_file(ec)) continue;
        std::string name = entry.path().filename().string();
        for (char &c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (name == "tactics.cfg") return true;
    }
    return false;
}

static std::string resolveValidGameDataDir(const std::filesystem::path &candidate) {
    std::error_code ec;
    if (candidate.empty()) return {};
    if (std::filesystem::is_directory(candidate / "dark", ec) && hasTacticsConfig(candidate)) {
        return candidate.string();
    }
    std::filesystem::path appSub = candidate / "app";
    if (std::filesystem::is_directory(appSub / "dark", ec) && hasTacticsConfig(appSub)) {
        return appSub.string();
    }
    return {};
}

static std::string loadSavedDataDir(const std::string &userDir) {
    if (userDir.empty()) return {};
    std::ifstream in(std::filesystem::path(userDir) / "data_dir.txt");
    std::string line;
    if (!in || !std::getline(in, line)) return {};
    while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
        line.pop_back();
    }
    return resolveValidGameDataDir(line);
}

static void saveDataDir(const std::string &userDir, const std::string &dataDir) {
    if (userDir.empty() || dataDir.empty()) return;
    std::error_code ec;
    std::filesystem::create_directories(userDir, ec);
    std::ofstream out(std::filesystem::path(userDir) / "data_dir.txt", std::ios::trunc);
    if (out) {
        out << dataDir << "\n";
    }
}

struct FolderDialogState {
    std::atomic<bool> done{false};
    std::string selected;
};

static void SDLCALL onFolderSelected(void *userdata, const char *const *filelist, int /*filter*/) {
    auto *state = static_cast<FolderDialogState *>(userdata);
    if (filelist && filelist[0] && filelist[0][0]) {
        state->selected = filelist[0];
    }
    state->done.store(true, std::memory_order_release);
}

static std::string promptForGameDataDir(const std::string &userDir) {
    if (!SDL_WasInit(SDL_INIT_VIDEO)) {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            return {};
        }
    }

    const char *home = std::getenv("HOME");
    std::string defaultLoc = (home && *home) ? std::string(home) : std::string("/");

    for (;;) {
        SDL_MessageBoxButtonData buttons[2] = {};
        buttons[0].flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
        buttons[0].buttonID = 1;
        buttons[0].text = "Select Game Folder...";
        buttons[1].flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
        buttons[1].buttonID = 0;
        buttons[1].text = "Quit";

        SDL_MessageBoxData box = {};
        box.flags = SDL_MESSAGEBOX_INFORMATION;
        box.title = "Dark Reign — Game Data Required";
        box.message =
            "Dark Reign game data (dark/ and TACTICS.CFG) was not found.\n\n"
            "Dark Reign Modernized does not include copyrighted game assets. "
            "Select the folder containing your extracted GOG or retail CD Dark Reign files, "
            "or copy them into:\n"
            "~/Library/Application Support/DarkReign/data";
        box.numbuttons = 2;
        box.buttons = buttons;

        int clicked = 0;
        if (!SDL_ShowMessageBox(&box, &clicked) || clicked != 1) {
            return {};
        }

        FolderDialogState state;
        SDL_ShowOpenFolderDialog(onFolderSelected, &state, nullptr, defaultLoc.c_str(), false);
        while (!state.done.load(std::memory_order_acquire)) {
            SDL_Event ev;
            SDL_WaitEventTimeout(&ev, 25);
        }

        if (state.selected.empty()) {
            continue;
        }

        std::string resolved = resolveValidGameDataDir(state.selected);
        if (!resolved.empty()) {
            saveDataDir(userDir, resolved);
            return resolved;
        }

        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            "Invalid Dark Reign Folder",
            "The selected folder does not contain both dark/ and TACTICS.CFG.\n\n"
            "Please select the folder containing your extracted Dark Reign game files.",
            nullptr);
        defaultLoc = state.selected;
    }
}

static void initMediaFlags(bool originalMode) {
    g_expansionInstalled = originalMode ? 0 : 1;
    g_hasOriginalCd = 1;
    g_hasExpansionCd = originalMode ? 0 : 1;
    g_hasAnyCd = 1;
    g_expansionCdMirror = originalMode ? 0 : 1;
    g_tacticsPostInitFlag = 0;
}

#if !defined(__SANITIZE_ADDRESS__)
#if __has_include(<execinfo.h>)
static void crashSignalHandler(int sig) {
    void *frames[32];
    int count = backtrace(frames, 32);
    char msg[64];
    int len = std::snprintf(msg, sizeof(msg), "\n[darkreign] FATAL signal %d\n", sig);
    if (len > 0) (void)write(STDERR_FILENO, msg, static_cast<size_t>(len));
    backtrace_symbols_fd(frames, count, STDERR_FILENO);
    _exit(128 + sig);
}
#endif
#endif

int main(int argc, char **argv) {
#if !defined(__SANITIZE_ADDRESS__)
#if __has_include(<execinfo.h>)
    std::signal(SIGBUS, crashSignalHandler);
    std::signal(SIGSEGV, crashSignalHandler);
#endif
#endif
    std::string dataDir;
    std::string userDir;
    std::string cmdLine;
    std::string screenshotOut;
    std::string scriptInput;
    std::string dumpStatePath;
    std::string gameplayTestMode;
    unsigned dumpInterval = 50;
    unsigned screenshotFrame = 0;
    unsigned maxTicks = 0;
    bool headless = false;
    bool startFullscreen = false;
    bool aiCampaign = false;
    bool originalMode = false;
    DrMpCliConfig mpCli{};

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--help") == 0 || std::strcmp(argv[i], "-h") == 0) {
            std::printf(
                "Usage: darkreign [options] [game-flags...]\n"
                "  --data-dir <path>         Dark Reign data directory (containing dark/ and music/)\n"
                "  --user-dir <path>         Writable directory for saves/logs (default: ~/Library/Application Support/DarkReign)\n"
                "  --original                Run in original Dark Reign mode (disable Rise of the Shadowhand expansion)\n"
                "  --fullscreen              Start in fullscreen mode (toggle anytime with Cmd+Enter or Alt+Enter)\n"
                "  --headless                Run with hidden window for automated tests\n"
                "  --max-ticks <N>           Exit cleanly after N simulation ticks\n"
                "  --screenshot-frame <N>    Capture a PNG at frame N\n"
                "  --screenshot-out <path>   Destination PNG path\n"
                "  --script-input <spec>     Semicolon-separated scripted input actions\n"
                "  --mp-host                 Host a Direct-IP multiplayer match\n"
                "  --mp-join <HOST[:PORT]>   Join a Direct-IP multiplayer match\n"
                "  --mp-port <PORT>          TCP port for Direct-IP multiplayer (default: 26214)\n"
                "  --mp-map <MAP>            Multiplayer map name (default: 2ALASKA)\n"
                "  --mp-name <NAME>          Multiplayer player name\n"
                "  -launch=single -map=Burn  Launch a skirmish map directly\n");
            return 0;
        } else if (std::strcmp(argv[i], "--mp-host") == 0) {
            mpCli.enabled = true;
            mpCli.isHost = true;
        } else if (std::strcmp(argv[i], "--mp-join") == 0 && i + 1 < argc) {
            mpCli.enabled = true;
            mpCli.isHost = false;
            char hostBuf[128] = {};
            uint16_t parsedPort = mpCli.port;
            if (dr_net_parse_host_port(argv[++i], hostBuf, sizeof(hostBuf), &parsedPort, mpCli.port)) {
                mpCli.hostAddr = hostBuf;
                mpCli.port = parsedPort;
            }
        } else if (std::strcmp(argv[i], "--mp-port") == 0 && i + 1 < argc) {
            mpCli.port = static_cast<uint16_t>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--mp-map") == 0 && i + 1 < argc) {
            mpCli.mapName = argv[++i];
        } else if (std::strcmp(argv[i], "--mp-name") == 0 && i + 1 < argc) {
            mpCli.playerName = argv[++i];
        } else if (std::strcmp(argv[i], "--mp-wait-peers") == 0 && i + 1 < argc) {
            mpCli.waitPeers = static_cast<int>(std::strtol(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--mp-dump-state") == 0 && i + 1 < argc) {
            mpCli.dumpStatePath = argv[++i];
        } else if (std::strcmp(argv[i], "--mp-test-orders") == 0) {
            mpCli.testOrders = true;
        } else if (std::strcmp(argv[i], "--mp-no-upnp") == 0) {
            mpCli.disableUpnp = true;
        } else if (std::strcmp(argv[i], "--data-dir") == 0 && i + 1 < argc) {
            dataDir = argv[++i];
        } else if (std::strcmp(argv[i], "--user-dir") == 0 && i + 1 < argc) {
            userDir = argv[++i];
        } else if (std::strcmp(argv[i], "--max-ticks") == 0 && i + 1 < argc) {
            maxTicks = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--screenshot-frame") == 0 && i + 1 < argc) {
            screenshotFrame = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--screenshot-out") == 0 && i + 1 < argc) {
            screenshotOut = argv[++i];
        } else if (std::strcmp(argv[i], "--script-input") == 0 && i + 1 < argc) {
            scriptInput = argv[++i];
        } else if (std::strcmp(argv[i], "--ai-campaign") == 0) {
            aiCampaign = true;
        } else if (std::strcmp(argv[i], "--gameplay-test") == 0 && i + 1 < argc) {
            gameplayTestMode = argv[++i];
        } else if (std::strncmp(argv[i], "--gameplay-test=", 16) == 0) {
            gameplayTestMode = argv[i] + 16;
        } else if (std::strcmp(argv[i], "--turbo") == 0) {
            g_drTurboMode = 1;
        } else if (std::strcmp(argv[i], "--dump-state") == 0 && i + 1 < argc) {
            dumpStatePath = argv[++i];
        } else if (std::strcmp(argv[i], "--dump-interval") == 0 && i + 1 < argc) {
            dumpInterval = static_cast<unsigned>(std::strtoul(argv[++i], nullptr, 10));
        } else if (std::strcmp(argv[i], "--headless") == 0) {
            headless = true;
        } else if (std::strcmp(argv[i], "--original") == 0) {
            originalMode = true;
        } else if (std::strcmp(argv[i], "--fullscreen") == 0) {
            startFullscreen = true;
        } else if (std::strncmp(argv[i], "-psn_", 5) == 0) {
            // macOS LaunchServices process serial number argument; ignore.
        } else {
            if (!cmdLine.empty()) cmdLine += ' ';
            cmdLine += argv[i];
        }
    }

    if (!scriptInput.empty()) {
        headless = true;
        if (maxTicks == 0) maxTicks = 120;
    }
    if (!screenshotOut.empty()) {
        headless = true;
        if (screenshotFrame == 0) screenshotFrame = 30;
        if (maxTicks == 0) maxTicks = screenshotFrame + 10;
    } else if (maxTicks == 0 && cmdLine.find("-postexit=1") != std::string::npos) {
        maxTicks = 30;
    }

    if (userDir.empty()) {
        const char *home = std::getenv("HOME");
        if (home && *home) {
            std::filesystem::path appSupport =
                std::filesystem::path(home) / "Library" / "Application Support" / "DarkReign";
            std::error_code ec;
            std::filesystem::create_directories(appSupport, ec);
            if (!ec) {
                userDir = appSupport.string();
            }
        }
    }

    if (dataDir.empty()) {
        std::error_code ec;
        const char *envData = std::getenv("DARKREIGN_DATA_DIR");
        if (envData && *envData) {
            dataDir = resolveValidGameDataDir(envData);
        }
        if (dataDir.empty()) {
            dataDir = loadSavedDataDir(userDir);
        }
        if (dataDir.empty()) {
            const char *home = std::getenv("HOME");
            if (home && *home) {
                std::filesystem::path appSupportData =
                    std::filesystem::path(home) / "Library" / "Application Support" / "DarkReign" / "data";
                dataDir = resolveValidGameDataDir(appSupportData);
            }
        }
        if (dataDir.empty() && argc > 0 && argv[0] && *argv[0]) {
            std::filesystem::path exePath = std::filesystem::weakly_canonical(argv[0], ec);
            if (!ec) {
                std::filesystem::path resData = exePath.parent_path().parent_path() / "Resources" / "data";
                dataDir = resolveValidGameDataDir(resData);
            }
        }
        if (dataDir.empty()) {
            char cwd[1024];
            if (getcwd(cwd, sizeof(cwd))) {
                dataDir = resolveValidGameDataDir(cwd);
            }
        }
        if (dataDir.empty() && !headless) {
            dataDir = promptForGameDataDir(userDir);
            if (dataDir.empty()) {
                return 1;
            }
        }
        if (dataDir.empty()) {
            std::fprintf(stderr,
                         "darkreign: game data (dark/ and TACTICS.CFG) not found.\n"
                         "Pass --data-dir <path>, set DARKREIGN_DATA_DIR, or install assets into\n"
                         "~/Library/Application Support/DarkReign/data\n");
            return 2;
        }
    } else {
        std::string resolved = resolveValidGameDataDir(dataDir);
        if (!resolved.empty()) {
            dataDir = resolved;
        }
    }
    if (userDir.empty()) {
        userDir = dataDir;
    }

    dr_vfs_set_data_root(dataDir);
    dr_vfs_set_user_root(userDir);
    if (chdir(userDir.c_str()) != 0) {
        std::fprintf(stderr, "darkreign: failed to chdir to %s\n", userDir.c_str());
        return 1;
    }

    dr_sdl_video_configure(headless ? 1 : 0, screenshotFrame,
                           screenshotOut.empty() ? nullptr : screenshotOut.c_str());
    dr_sdl_video_set_start_fullscreen(startFullscreen ? 1 : 0);
    if (!scriptInput.empty()) {
        dr_sdl_input_load_script(scriptInput.c_str());
    }

    if (mpCli.enabled) {
        if (!cmdLine.empty()) cmdLine += ' ';
        cmdLine += "-launch=multi -postexit=1";
    }
    dr_mp_configure_cli(mpCli);

    std::snprintf(g_tacticsWorkingDirectory, sizeof(g_tacticsWorkingDirectory), "%s", ".");
    String_CopyBounded(g_tacticsCommandLine, cmdLine.c_str(), static_cast<int>(sizeof(g_tacticsCommandLine)));

    char cfgPath[260];
    Path_JoinParts(cfgPath, g_tacticsWorkingDirectory, "", "", "tactics.cfg", "");
    std::fprintf(stderr, "[darkreign] dataDir=%s userDir=%s cmdLine=\"%s\" headless=%d screenshotFrame=%u\n",
                 dataDir.c_str(), userDir.c_str(), g_tacticsCommandLine, headless ? 1 : 0, screenshotFrame);

    if (!Tactics_LoadConfig(cfgPath)) {
        std::fprintf(stderr, "darkreign: Tactics_LoadConfig(%s) failed\n", cfgPath);
        return 2;
    }

    static int dummyWindow = 1;
    g_gameWindow = &dummyWindow;
    g_gameInstance = &dummyWindow;
    g_tacticsRunDirectly = 1;
    g_tacticsWindowActive = 1;
    g_tacticsMaxUpdatesPerFrame = 3;
    g_drHeadlessMaxTicks = maxTicks;

    std::error_code mediaError;
    const bool expansion = std::filesystem::is_regular_file(
        dr_vfs_resolve_read("dark/PackmnEx.cfg"), mediaError) &&
        std::filesystem::is_directory(dr_vfs_resolve_read("dark/deftxtEx"), mediaError);
    initMediaFlags(originalMode || !expansion);
    dr_ai_campaign_configure(aiCampaign, dumpStatePath, dumpInterval, false);
    dr_gameplay_test_configure(gameplayTestMode);
    Game_OpenReport(".");
    Tactics_Run(0, 1);
    dr_mp_on_shutdown();
    dr_ai_campaign_on_shutdown();
    int gameplayTestRc = dr_gameplay_test_on_shutdown();
    Game_CloseReport();

    DrAudioStats astats{};
    dr_sdl_audio_get_stats(&astats);
    std::fprintf(stderr,
                 "[darkreign] Tactics_Run returned cleanly (g_gameTick=%u, flips=%u, screenshotSaved=%d, "
                 "sfxLoaded=%u, sfxStarted=%u, cdTracks=%u, cdPlays=%u, audioFrames=%u, "
                 "smkOpens=%u, smkFrames=%u, smkAudioBytes=%llu)\n",
                 g_gameTick, dr_sdl_video_get_flip_count(), dr_sdl_video_get_screenshot_saved(),
                 astats.samplesLoaded, astats.samplesStarted, astats.redbookTracksFound,
                 astats.redbookPlays, astats.framesMixed,
                 dr_sdl_smacker_get_opens(), dr_sdl_smacker_get_frames_decoded(),
                 static_cast<unsigned long long>(dr_sdl_smacker_get_audio_bytes()));

    if (!screenshotOut.empty() && !dr_sdl_video_get_screenshot_saved()) {
        std::fprintf(stderr, "darkreign: ERROR: screenshot was not saved to %s\n", screenshotOut.c_str());
        return 3;
    }
    return gameplayTestRc;
}
