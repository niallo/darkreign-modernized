// LP64 override for src/save_load_game.cpp (Save_LoadGame).
// Fixes g_saveTypeDescriptors count reset loop for LP64 24-byte SaveTypeDescriptor stride.
#include <string.h>
#include "game_report.h"
#include "retail_strings.h"
#include "save_type_descriptor.h"

#include "header_settings.h"

extern "C" {
unsigned long __stdcall timeGetTime();

extern SaveHeader g_saveHeader;
extern unsigned g_saveFlags;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
extern unsigned g_scenarioDirectoryKind;
extern char g_scenarioBaseName[];
extern SaveHeaderSettings headerSettings;

extern const char g_saveLoadStartFile[];
extern const char g_saveLoadStartMessage[];
extern const char g_saveLoadDataFile[];
extern const char g_saveLoadDataMessage[];
extern const char g_saveLoadDeferredFile[];
extern const char g_saveLoadDeferredMessage[];
extern const char g_saveLoadScenarioFile[];
extern const char g_saveLoadScenarioFormat[];
extern const char g_saveLoadTimingFile[];
extern const char g_saveLoadTimingFormat[];
extern const char g_saveLoadCompletedFile[];
extern const char g_saveLoadCompletedMessage[];

void *__fastcall provisional_sub_325a0();
int __fastcall CFile_OpenRead(void *file, const char *path);
int __fastcall CFile_ReadData(void *file, void *buffer, int size);
unsigned __fastcall ReadWord(void *file);
unsigned __fastcall BlockChecksum(const void *data, unsigned size);
int __fastcall Save_LoadBody(void *file, bool validateOnly);
int __fastcall CFile_Close(void *file);
void __fastcall provisional_sub_32610(void *file);
}

static inline int validateHeader(void *file) {
    if (!CFile_ReadData(file, &g_saveHeader, sizeof(g_saveHeader)) ||
        g_saveHeader.directory >= 4 || !memchr(g_saveHeader.name, 0, sizeof(g_saveHeader.name)) ||
        strpbrk(g_saveHeader.name, "\\/:") || !strcmp(g_saveHeader.name, ".."))
        return 1;
    unsigned checksum = ReadWord(file);
    if (BlockChecksum(&g_saveHeader, sizeof(g_saveHeader)) != checksum)
        return 1;
    if ((g_saveHeader.expansion && !g_hasExpansionCd) ||
        (!g_saveHeader.expansion && !g_hasOriginalCd) ||
        g_saveHeader.major != 3 || g_saveHeader.minor != 7)
        return 3;
    if (g_saveHeader.settings.gameType == 0xe7 && g_saveHeader.settings.missionFlag != 0)
        g_saveHeader.settings.gameType = 0xeb;
    if (g_saveHeader.settings.gameType < 0xeb || g_saveHeader.settings.gameType > 0xee)
        return 3;
    return 0;
}

extern "C" int __fastcall Save_LoadGame(const char *path, int loadData) {
    unsigned long start = timeGetTime();
    int result = 1;

    g_reportFile = DR_STR(g_saveLoadStartFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1748;
    Game_Report(4, DR_STR(g_saveLoadStartMessage, "Loading saved game in progress"));

    Save_ResetTypeCounts();

    void *file = provisional_sub_325a0();
    if (file) {
        if (CFile_OpenRead(file, path)) {
            result = validateHeader(file);
            // Reject corrupt snapshots before leaving the current match.
            if (!result && !loadData && !g_saveHeader.argument && !g_saveHeader.settings.missionFlag &&
                !Save_LoadBody(file, true))
                result = 1;
            if (result == 0) {
                memcpy(&headerSettings, &g_saveHeader.settings, sizeof(headerSettings));
                if (g_saveHeader.argument == 0 &&
                    g_scenarioDirectoryKind == g_saveHeader.directory &&
                    _strcmpi(g_saveHeader.name, g_scenarioBaseName) == 0) {
                    if (loadData) {
                        g_reportFile = DR_STR(g_saveLoadDataFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
                        g_reportLine = 1766;
                        Game_Report(128, DR_STR(g_saveLoadDataMessage, "Actual data load in progress"));
                        result = Save_LoadBody(file, false) ? 0 : 1;
                        g_saveFlags &= ~8u;
                    } else {
                        g_reportFile = DR_STR(g_saveLoadDeferredFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
                        g_reportLine = 1772;
                        Game_Report(128, DR_STR(g_saveLoadDeferredMessage, "data load possible but deffered"));
                        result = 2;
                        g_saveFlags |= 8u;
                    }
                } else {
                    g_reportFile = DR_STR(g_saveLoadScenarioFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
                    g_reportLine = 1779;
                    Game_Report(128, DR_STR(g_saveLoadScenarioFormat, "Scenario different: File=%s Game=%s"),
                                g_saveHeader.name, g_scenarioBaseName);
                    result = 2;
                    g_saveFlags |= 8u;
                }
            }
            CFile_Close(file);
        }
        provisional_sub_32610(file);
    }

    unsigned long elapsed = timeGetTime() - start;
    g_reportFile = DR_STR(g_saveLoadTimingFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1789;
    Game_Report(128, DR_STR(g_saveLoadTimingFormat, "Time: %8.1fs"), elapsed * 0.001f);

    g_reportFile = DR_STR(g_saveLoadCompletedFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1790;
    Game_Report(4, DR_STR(g_saveLoadCompletedMessage, "Loading saved game completed"));
    return result;
}
