#include "win32_shims/windows.h"
#include "win32_shims/io.h"
#include <string.h>
#include "scenario_paths_inline.h"
#include "tactics_media.h"
#include "game_error.h"

extern "C" {
extern int g_hasOriginalCd, g_hasExpansionCd;
extern char g_scenarioTypeDirectory[260];
extern char g_tacticsCommandLine[], g_tacticsPlayerName[];
extern int g_runMode, g_tacticsUsePrimarySession, slot_34f2b4;
extern unsigned char g_runSkipFrontend0, slot_34f2b8;
unsigned char g_enableDigitalAudio, g_enableCdAudio;
extern char g_mode2SuccessFile[], g_mode2SuccessMessage[];
extern char g_mode2UnavailableFile[], g_mode2UnavailableMessage[];
extern char g_mode2ErrorFile[], g_mode2ErrorMessage[];
int __fastcall Tactics_ParseCommandLineOption(const char *, const char *, int *, char *, int);
void __fastcall Tactics_ConfigureSinglePlayerLaunch();
void __fastcall Tactics_ConfigureMultiplayerLaunch();
void __fastcall Tactics_ResetLaunchSelection();
int __fastcall NetSession_Thaw();
void __fastcall Net_StartThread();
char *__fastcall String_CopyBounded(char *, const char *, unsigned);

char retail_source_path_001c5968[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c59c4[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c5a6c[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c5ab0[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c5af8[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c5b3c[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char retail_source_path_001c5b80[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";

static inline void selectNetwork(int kind)
{
    g_runMode = 1;
    slot_34f2b4 = kind;
    Tactics_ConfigureMultiplayerLaunch();
}

static inline int hasLaunchMedia()
{
    const int media = detectMediaLogged();
    if (media == 1 && g_hasOriginalCd)
        return 1;
    if (media == 2 && g_hasExpansionCd)
        return 1;
    return 0;
}

static inline void launchInstant()
{
    if (hasLaunchMedia()) {
        g_reportFile = g_mode2SuccessFile;
        g_reportLine = 410;
        Game_Report(4, g_mode2SuccessMessage);
    } else {
        g_reportFile = g_mode2UnavailableFile;
        g_reportLine = 414;
        Game_Report(4, g_mode2UnavailableMessage);
        g_errorFile = g_mode2ErrorFile;
        g_errorLine = 415;
        Game_Error(4, g_mode2ErrorMessage);
    }
    g_tacticsUsePrimarySession = 1;
    g_runMode = 1;
    Tactics_ConfigureSinglePlayerLaunch();
}

void __fastcall Tactics_ProcessCommandLine()
{
    int number;
    char value[256];
    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "launch", 0, value, sizeof(value))) {
        g_reportFile = retail_source_path_001c5968;
        g_reportLine = 715;
        Game_Report(4, "Got Cmd: launch %s", value);
        if (!memcmp(value, "single", sizeof("single"))) {
            g_runMode = 2;
            Tactics_ConfigureSinglePlayerLaunch();
        } else if (!memcmp(value, "edit", sizeof("edit"))) {
            g_runMode = 5;
            Tactics_ResetLaunchSelection();
        } else if (!memcmp(value, "multi", sizeof("multi"))) {
            selectNetwork(0);
            if (_access("freeze.dat", 0) == 0) {
                g_reportFile = retail_source_path_001c59c4;
                g_reportLine = 742;
                Game_Report(4096, "Freeze File detected");
                slot_34f2b8 = 1;
                if (!NetSession_Thaw()) {
                    MessageBoxA(0, "Error whilst thawing session", "Command Line Error", MB_ICONERROR);
                    g_runMode = 6;
                    return;
                }
                Net_StartThread();
            }
        }

        if (!memcmp(value, "ipx", sizeof("ipx")))
            selectNetwork(2);
        else if (!memcmp(value, "internet", sizeof("internet")))
            selectNetwork(1);
        else if (!memcmp(value, "modem", sizeof("modem")))
            selectNetwork(4);
        else if (!memcmp(value, "serial", sizeof("serial")))
            selectNetwork(3);
        else if (!memcmp(value, "manualip", sizeof("manualip")))
            selectNetwork(5);
        else if (!memcmp(value, "instant", sizeof("instant")))
            launchInstant();
    }

    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "map", 0, value, sizeof(value))) {
        g_reportFile = retail_source_path_001c5a6c;
        g_reportLine = 815;
        Game_Report(4, "Got Cmd: map [%s]", value);
        strcpy(g_scenarioBaseName, value);
        buildScenarioPaths(g_scenarioTypeDirectory);
    }

    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "postexit", &number, 0, 0)) {
        g_reportFile = retail_source_path_001c5ab0;
        g_reportLine = 822;
        Game_Report(4, "Got Cmd: postexit [%d]", number);
        g_runSkipFrontend0 = static_cast<unsigned char>(number);
    }

    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "digaudio", &number, 0, 0)) {
        g_reportFile = retail_source_path_001c5af8;
        g_reportLine = 829;
        Game_Report(4, "Got Cmd: digaudio [%d]", number);
        g_enableDigitalAudio = static_cast<unsigned char>(number);
    }

    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "cdaudio", &number, 0, 0)) {
        g_reportFile = retail_source_path_001c5b3c;
        g_reportLine = 836;
        Game_Report(4, "Got Cmd: cdaudio [%d]", number);
        g_enableCdAudio = static_cast<unsigned char>(number);
    }

    if (Tactics_ParseCommandLineOption(g_tacticsCommandLine, "name", 0, value, sizeof(value))) {
        g_reportFile = retail_source_path_001c5b80;
        g_reportLine = 843;
        Game_Report(4, "Got Cmd: name [%s]", value);
        String_CopyBounded(g_tacticsPlayerName, value, 64);
    }
}
}
