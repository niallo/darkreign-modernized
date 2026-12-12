#define DR_NATIVE_ARCHIVE
#include "packman.h"
#include "game_report.h"
#include "game_error.h"
#include "win32_shims/windows.h"

extern "C" {
char initEntryFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initEntryMessage[] = "Executing InitBaseSystem()";
char initAlreadyFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initAlreadyMessage[] = "BaseSystem already initialised";
char initVersionFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initVersionText[] = "DarkReign v1.4";
char initVersionFormat[] = "%s";
char initStartFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initStartFormat[] = "START     dir set to \"%s\"";
char initHomeFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initHomeFormat[] = "HOME      dir set to \"%s\"";
char initGameFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initGameFormat[] = "GAME      dir set to \"%s\"";
char initInputFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initInputMessage[] = "Unable to initialise input";
char initVideoFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initVideoMessage[] = "Unable to initialise video";
char initSoundsName[] = "sounds";
char initSoundsExName[] = "soundsEx";
char initSpritesName[] = "sprites";
char initSpritesExName[] = "spritesEx";
char initTextfilesName[] = "textfiles";
char initCacheFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initCacheFormat[] = "Sound cache set to %dk";
char initCursorExt[] = "";
char initCursorName[] = "mouse.crs";
char initCursorSub[] = "";
char initCursorDir[] = "";
char initCursorFile[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
char initCursorMessage[] = "Mouse Cursors [%s]";
char initStringExt[] = "";
char initStringSub[] = "";
char initStringDir[] = "";
char initExpansionExt[] = "";
char initExpansionSub[] = "";
char initExpansionDir[] = "";

void __fastcall Display_Initialize();
void __fastcall Tactics_ProcessCommandLine();
int __fastcall Video_Initialize(HWND, int, int, int, int);
void __fastcall Key_InitScanCodeTable();
void __fastcall Key_Initialize();
void __fastcall Debug_InitializeModuleReport();
void __fastcall Sound_SetFirstCdTrack(int);
void __fastcall Sound_SetCacheLimit(unsigned);
void __fastcall Sound_SetPackClasses(const PackClass *, const PackClass *);
void __fastcall Sound_Init(int, int);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __fastcall sub_40570(PackClass *);
void __fastcall Mlstring_InitTables();
void __fastcall sub_40610(const char *, int, int);
int __fastcall Input_Initialize(HWND, HINSTANCE, int);
void __fastcall Tfparse_SetPackClass(PackClass *);
void __fastcall provisional_sub_5a0d0();
void __fastcall sub_64490();
void __fastcall Cursor_ResetState();
int __fastcall provisional_sub_66e90(const char *);
void __fastcall EditBox_InitCharSets();
void __fastcall Mouse_SetupEvents();
void __fastcall Ai_InitFsm();
void __fastcall Save_ResetDefaultFlags();
void __fastcall Random_SetClockSeed(unsigned);
void __fastcall BackBuffer_Initialize();
void __fastcall Orders_ResetSnapshotState();

HWND g_gameWindow = {};
HINSTANCE g_gameInstance = {};
extern volatile unsigned char slot_34f163, slot_34f166;
extern unsigned char g_enableDigitalAudio, g_enableCdAudio;
extern char g_tacticsWorkingDirectory[], g_homeDirectory[], g_gameDirectory[];
extern char g_localDirectory[], g_runLoadingRoot[], g_stringFile[], g_expansionStringFile[];
extern unsigned g_tacticsSoundCache;
extern PackClass sounds, soundsEx, sprites, spritesEx, textfiles;
}

extern "C" void __fastcall InitBaseSystem()
{
    char path[260];

    g_reportFile = initEntryFile;
    g_reportLine = 857;
    Game_Report(16, initEntryMessage);
    const unsigned char windowed = slot_34f166;
    const unsigned char initialized = slot_34f163;
    const int fullscreen = !windowed;
    if (initialized == 1) {
        g_errorFile = initAlreadyFile;
        g_errorLine = 863;
        Game_Error(4, initAlreadyMessage);
    }
    slot_34f163 = 1;

    Tactics_ProcessCommandLine();
    Display_Initialize();
    Orders_ResetSnapshotState();

    g_reportFile = initVersionFile;
    g_reportLine = 877;
    Game_Report(4, initVersionFormat, initVersionText);
    g_reportFile = initStartFile;
    g_reportLine = 880;
    Game_Report(4, initStartFormat, g_tacticsWorkingDirectory);
    g_reportFile = initHomeFile;
    g_reportLine = 881;
    Game_Report(4, initHomeFormat, g_homeDirectory);
    g_reportFile = initGameFile;
    g_reportLine = 882;
    Game_Report(4, initGameFormat, g_gameDirectory);

    Debug_InitializeModuleReport();
    if (!Input_Initialize(g_gameWindow, g_gameInstance, fullscreen)) {
        g_errorFile = initInputFile;
        g_errorLine = 890;
        Game_Error(4, initInputMessage);
    }
    if (!Video_Initialize(g_gameWindow, 640, 480, 8, fullscreen)) {
        g_errorFile = initVideoFile;
        g_errorLine = 896;
        Game_Error(4, initVideoMessage);
    }
    Key_Initialize();

    Packman_Initialize();
    Packman_RegisterClass(initSoundsName, &sounds);
    Packman_RegisterClass(initSoundsExName, &soundsEx);
    Packman_RegisterClass(initSpritesName, &sprites);
    Packman_RegisterClass(initSpritesExName, &spritesEx);
    Packman_RegisterClass(initTextfilesName, &textfiles);
    Tfparse_SetPackClass(&textfiles);
    sub_40570(&textfiles);
    Sound_Init((signed char)g_enableDigitalAudio, (signed char)g_enableCdAudio);
    Sound_SetPackClasses(&sounds, &soundsEx);
    Sound_SetCacheLimit(g_tacticsSoundCache * 1024);
    Sound_SetFirstCdTrack(2);
    g_reportFile = initCacheFile;
    g_reportLine = 924;
    Game_Report(4, initCacheFormat, g_tacticsSoundCache);

    Cursor_ResetState();
    Path_JoinParts(path, g_runLoadingRoot, initCursorDir, initCursorSub, initCursorName, initCursorExt);
    if (!provisional_sub_66e90(path)) {
        g_errorFile = initCursorFile;
        g_errorLine = 933;
        Game_Error(0, initCursorMessage, path);
    }
    Mouse_SetupEvents();
    BackBuffer_Initialize();
    sub_64490();
    provisional_sub_5a0d0();
    Mlstring_InitTables();

    Path_JoinParts(path, g_localDirectory, initStringDir, initStringSub, g_stringFile, initStringExt);
    sub_40610(path, 0, 1);
    Path_JoinParts(path, g_localDirectory, initExpansionDir, initExpansionSub, g_expansionStringFile, initExpansionExt);
    sub_40610(path, 0, 1);
    Key_InitScanCodeTable();
    EditBox_InitCharSets();
    Save_ResetDefaultFlags();
    Ai_InitFsm();
    Random_SetClockSeed(timeGetTime());
}
