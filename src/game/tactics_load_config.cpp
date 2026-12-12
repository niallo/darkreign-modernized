#include "win32_shims/windows.h"
#include "win32_shims/io.h"
#include "game_error.h"

#include "tactics_report_options.h"

extern "C" {
extern char g_tacticsProfilePath[256];
extern const char g_tacticsProfileEmpty[];
extern unsigned g_reportCategoryMask;
extern volatile unsigned char g_reportResetFile;
extern unsigned char g_reportToStdOut, g_reportToFile;
extern unsigned char g_reportMonochrome, g_reportToDebugger;
extern char g_reportPath[260];
extern int g_reportMonochromeColumns, g_reportMonochromeRow;
extern signed char g_tacticsDefaultFire, g_tacticsDefaultMove, g_videoPaletteIntensity;
extern int g_tacticsInfoDelay, g_tacticsDigitalVolume, g_tacticsActiveNetScan;
extern short g_tacticsScrollSpeed;
extern unsigned char g_tacticsEnablePanning, g_tacticsEnableAdvanced;
extern char g_tacticsPlayerName[64], g_tacticsActiveNetServer[64];
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
int __fastcall Tactics_ReadProfileInt(const char *, const char *, int, int, int);
int __fastcall Tactics_ReadProfileString(const char *, const char *, const char *, char *, unsigned);
void __fastcall Tactics_DefaultConfigSettings();
void __fastcall Tactics_ReadStartupOptions();
void __fastcall Tactics_ReadTraceOptions();
void __fastcall Tactics_SetGameSpeed(int);
void __fastcall Tactics_ReadMultiplayerOptions();
void __fastcall Tactics_ReadNetworkOptions();
}

extern "C" const char g_cfgFileMissingSource[] = "D:\\Dev\\Projects\\DarkReign\\Tftact.c";
extern "C" const char g_cfgFileMissingMessage[] = "Configuration File : %s";
extern "C" const char g_cfgClearLog[] = "ClearLog";
extern "C" const char g_cfgLoggingClear[] = "Logging";
extern "C" const char g_cfgLoggingFlags[] = "Logging";
extern "C" const char g_cfgLogToFile[] = "LogToFile";
extern "C" const char g_cfgLoggingFile[] = "Logging";
extern "C" const char g_cfgLogToStdOut[] = "LogToStdOut";
extern "C" const char g_cfgLoggingStdOut[] = "Logging";
extern "C" const char g_cfgLogToDebugger[] = "LogToDebugger";
extern "C" const char g_cfgLoggingDebugger[] = "Logging";
extern "C" const char g_cfgLogToMono[] = "LogToMono";
extern "C" const char g_cfgLoggingMono[] = "Logging";
extern "C" const char g_cfgLogName[] = "Name";
extern "C" const char g_cfgLoggingFileSection[] = "Logging.File";
extern "C" const char g_cfgLogNameDefault[] = "";
extern "C" const char g_cfgMonoColumns[] = "Columns";
extern "C" const char g_cfgMonoColumnSection[] = "Logging.Mono";
extern "C" const char g_cfgMonoReserve[] = "ReservedLines";
extern "C" const char g_cfgMonoReserveSection[] = "Logging.Mono";
extern "C" const char g_cfgFireKey[] = "DefaultFire";
extern "C" const char g_cfgFireSection[] = "UserPreferences";
extern "C" const char g_cfgMoveKey[] = "DefaultMove";
extern "C" const char g_cfgMoveSection[] = "UserPreferences";
extern "C" const char g_cfgInfoDelay[] = "InfoDelay";
extern "C" const char g_cfgInfoDelaySection[] = "UserPreferences";
extern "C" const char g_cfgGameSpeed[] = "GameSpeed";
extern "C" const char g_cfgGameSpeedSection[] = "UserPreferences";
extern "C" const char g_cfgBrightness[] = "Brightness";
extern "C" const char g_cfgBrightnessSection[] = "UserPreferences";
extern "C" const char g_cfgScrollSpeed[] = "ScrollSpeed";
extern "C" const char g_cfgScrollSpeedSection[] = "UserPreferences";
extern "C" const char g_cfgDigitalVolume[] = "DigitalVolume";
extern "C" const char g_cfgDigitalVolumeSection[] = "UserPreferences";
extern "C" const char g_cfgPanning[] = "EnablePanning";
extern "C" const char g_cfgPanningSection[] = "UserPreferences";
extern "C" const char g_cfgAdvanced[] = "EnableAdvanced";
extern "C" const char g_cfgAdvancedSection[] = "UserPreferences";
extern "C" const char g_cfgPlayerName[] = "PlayerName";
extern "C" const char g_cfgPlayerNameSection[] = "MultiPlayer";
extern "C" const char g_cfgPlayerNameDefault[] = "";
extern "C" const char g_cfgActiveNetServer[] = "ActiveNetServer";
extern "C" const char g_cfgActiveNetServerSection[] = "MultiPlayer";
extern "C" const char g_cfgActiveNetServerDefault[] = "";
extern "C" const char g_cfgActiveNetScan[] = "ActiveNetScan";
extern "C" const char g_cfgActiveNetScanSection[] = "MultiPlayer";
extern "C" const char g_cfgPlayerNameErrorSource[] = "D:\\Dev\\Projects\\DarkReign\\Tftact.c";
extern "C" const char g_cfgPlayerNameError[] = "No Playername was supplied in %s";
extern "C" const char g_cfgActiveNetErrorSource[] = "D:\\Dev\\Projects\\DarkReign\\Tftact.c";
extern "C" const char g_cfgActiveNetError[] = "No ActiveNet Server was found in %s";

static inline int profileFlag(int value) {
    if (value < 0) return 0;
    if (value > 1) return 1;
    return value;
}

extern "C" int __fastcall Tactics_LoadConfig(const char *path) {
    if (_access(path, 4) != 0) {
        g_errorFile = g_cfgFileMissingSource;
        g_errorLine = 370;
        Game_Error(0, g_cfgFileMissingMessage, path);
        return 0;
    }

    String_CopyBounded(g_tacticsProfilePath, path, sizeof(g_tacticsProfilePath));
    Tactics_DefaultConfigSettings();
    Tactics_ReadStartupOptions();

    g_reportResetFile = Tactics_ReadProfileInt(g_cfgLoggingClear, g_cfgClearLog, 1, 0, 1);
    g_reportCategoryMask = 0;
    for (const ReportOption *option = g_reportOptionTable; option < g_reportOptionTable + 13; ++option) {
        if (Tactics_ReadProfileInt(g_cfgLoggingFlags, option->key, 0, 0, 1))
            g_reportCategoryMask |= option->mask;
    }
    g_reportToFile = Tactics_ReadProfileInt(g_cfgLoggingFile, g_cfgLogToFile, 0, 0, 1);
    g_reportToStdOut = Tactics_ReadProfileInt(g_cfgLoggingStdOut, g_cfgLogToStdOut, 0, 0, 1);
    g_reportToDebugger = Tactics_ReadProfileInt(g_cfgLoggingDebugger, g_cfgLogToDebugger, 0, 0, 1);
    g_reportMonochrome = Tactics_ReadProfileInt(g_cfgLoggingMono, g_cfgLogToMono, 0, 0, 1);
    if (g_reportMonochrome)
        g_reportCategoryMask |= 0x2000;
    Tactics_ReadProfileString(g_cfgLoggingFileSection, g_cfgLogName, g_cfgLogNameDefault,
                             g_reportPath, sizeof(g_reportPath));
    g_reportMonochromeColumns = Tactics_ReadProfileInt(g_cfgMonoColumnSection, g_cfgMonoColumns, 79, 0, 79);
    g_reportMonochromeRow = Tactics_ReadProfileInt(g_cfgMonoReserveSection, g_cfgMonoReserve, 3, 0, 24);
    Tactics_ReadTraceOptions();
    Tactics_ReadTraceOptions();
    if (!g_reportCategoryMask)
        g_reportCategoryMask = 3;

    int fire = GetPrivateProfileIntA(g_cfgFireSection, g_cfgFireKey, g_tacticsDefaultFire, g_tacticsProfilePath);
    g_tacticsDefaultFire = profileFlag(fire);
    int move = GetPrivateProfileIntA(g_cfgMoveSection, g_cfgMoveKey, g_tacticsDefaultMove, g_tacticsProfilePath);
    g_tacticsDefaultMove = profileFlag(move);
    g_tacticsInfoDelay = Tactics_ReadProfileInt(g_cfgInfoDelaySection, g_cfgInfoDelay,
                                              g_tacticsInfoDelay, 0, 1000);
    Tactics_SetGameSpeed(Tactics_ReadProfileInt(g_cfgGameSpeedSection, g_cfgGameSpeed, 20, 0, 60));
    g_videoPaletteIntensity = Tactics_ReadProfileInt(g_cfgBrightnessSection, g_cfgBrightness, 5, 1, 9);
    g_tacticsScrollSpeed = Tactics_ReadProfileInt(g_cfgScrollSpeedSection, g_cfgScrollSpeed, 20, 0, 50);
    g_tacticsDigitalVolume = Tactics_ReadProfileInt(g_cfgDigitalVolumeSection, g_cfgDigitalVolume, 70, 0, 127);
    g_tacticsEnablePanning = Tactics_ReadProfileInt(g_cfgPanningSection, g_cfgPanning, 0, 0, 1);
    g_tacticsEnableAdvanced = Tactics_ReadProfileInt(g_cfgAdvancedSection, g_cfgAdvanced, 0, 0, 1);

    const unsigned playerProfileLimit = 16;
    g_tacticsPlayerName[0] = 0;
    g_tacticsActiveNetServer[0] = 0;
    if (!GetPrivateProfileStringA(g_cfgPlayerNameSection, g_cfgPlayerName, g_tacticsProfileEmpty,
                                  g_tacticsPlayerName, playerProfileLimit, g_tacticsProfilePath)) {
        String_CopyBounded(g_tacticsPlayerName, g_cfgPlayerNameDefault, playerProfileLimit);
    }
    if (!GetPrivateProfileStringA(g_cfgActiveNetServerSection, g_cfgActiveNetServer, g_tacticsProfileEmpty,
                                  g_tacticsActiveNetServer, sizeof(g_tacticsActiveNetServer), g_tacticsProfilePath)) {
        String_CopyBounded(g_tacticsActiveNetServer, g_cfgActiveNetServerDefault, sizeof(g_tacticsActiveNetServer));
    }
    g_tacticsActiveNetScan = Tactics_ReadProfileInt(g_cfgActiveNetScanSection, g_cfgActiveNetScan,
                                                  g_tacticsActiveNetScan, 0, 1);
    Tactics_ReadMultiplayerOptions();
    Tactics_ReadNetworkOptions();
    if (!g_tacticsPlayerName[0]) {
        g_errorFile = g_cfgPlayerNameErrorSource;
        g_errorLine = 799;
        Game_Error(4, g_cfgPlayerNameError, g_tacticsProfilePath);
    }
    if (!g_tacticsActiveNetServer[0]) {
        g_errorFile = g_cfgActiveNetErrorSource;
        g_errorLine = 802;
        Game_Error(4, g_cfgActiveNetError, g_tacticsProfilePath);
    }
    return 1;
}

#include "win32_shims/mmsystem.h"

extern "C" {
unsigned __fastcall Timer_GetRate();
extern int g_gameSpeed;
extern unsigned g_gameTickStep, g_gameLastTick;
}

// VC4.2 (pinned profile) store-forwards g_gameSpeed into a register across the
// Timer_GetRate calls unless each read is a volatile-qualified access; retail
// reloads the global after every call, so the reads stay volatile-cast.
extern "C" void __fastcall Tactics_SetGameSpeed(int speed) {
    if (speed <= 1)
        speed = 1;
    if (speed >= 60)
        speed = 60;
    g_gameSpeed = speed;
    if (Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000 < 1)
        g_gameTickStep = 1;
    else
        g_gameTickStep = Timer_GetRate() * *(volatile int *)&g_gameSpeed / 1000;
    g_gameLastTick = timeGetTime();
}
