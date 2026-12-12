// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa7d60..0xa833b (1499 bytes).
// Provisional queue symbol: @provisional_sub_a7d60@4
// Reconstructed Tfscen.c routine: Tfscen_LoadScenario (inlining
// Tfscen_LoadTeamEndConds, Tfscen_ResolveEndCondPath, and
// Tfscen_LoadTeamEndCondFile).

#include "win32_shims/io.h"
#include <string.h>
#include "game_error.h"
#include "retail_strings.h"
#include "team_data.h"
#include "tfparse.h"

typedef void (__fastcall *ScenarioProgressCallback)(const char *status);

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
TextReader *__fastcall Tfparse_OpenReader(const char *path, int fromPack);
void __fastcall Tfparse_DestroyReader(TextReader *reader);
unsigned __fastcall Tfparse_ReadToken(TextReader *reader, char *token, int capacity);
unsigned __fastcall Tfparse_PeekToken(TextReader *reader, char *token, int capacity);
int __fastcall provisional_sub_48bb0(TextReader *reader, const char *keyword, char *outValue, int capacity);
int __fastcall Tfparse_ReadNamedInteger(TextReader *reader, const char *keyword, int *outValue);
void __cdecl Tfparse_ReportError(TextReader *reader, const char *message, ...);
void __cdecl Game_Report(int level, const char *format, ...);
int __fastcall Tactics_SelectTerrain(const char *terrainName);
void __fastcall provisional_Tactics_c_routine_at_0xd7b0(void);
int __fastcall Palette_LoadInfo(const char *palettePath);
int __fastcall provisional_sub_18b70(const char *tilesPath);
void __fastcall Tactics_LoadTextFiles(ScenarioProgressCallback progressCallback);
void __fastcall Units_ResolveUnitTypes(void); // unbound callee at 0x74250
void __fastcall provisional_sub_3d090(const char *mapPath);
int __fastcall provisional_Tfscen_c_routine_at_0xa8340(TextReader *reader);
void __fastcall provisional_Tfscen_c_routine_at_0xa8930(TextReader *reader);
void __fastcall Ovl_ShowAllOverlays(void);
int __fastcall provisional_Tfendcnd_c_routine_at_0x9c750(TextReader *reader, int selector, int team);
void __fastcall Tfscen_LoadTeamFsms(void);

// Bound retail .data globals:
extern int g_tfscenCurrentTeam;                 // 0x317a88 (_context_317a88)
extern const char *endcond_paths[9];       // 0x317a90 (_endcond_paths)
extern const char *g_reportFile;               // 0x327608 (_d_327608)
extern int g_reportLine;                       // 0x32772c (_d_32772c)
extern int g_tfparseErrorLine;                    // 0x332fb4 (_data_332fb4)
extern const char *g_tfparseErrorFile;            // 0x332fb8 (_data_332fb8)
extern char g_aiDirectory[];               // 0x34dff4 (_g_aiDirectory)
extern char g_scenarioBaseName[];          // 0x34e718 (_g_scenarioBaseName)
extern char g_scenarioDirectory[];     // 0x34e81c (_g_aiAipPrimaryDirectory)
extern char g_scenarioDescriptorPath[];    // 0x34e920 (_g_scenarioDescriptorPath)
extern char g_scenarioMapPath[];           // 0x34ea24 (_g_scenarioMapPath)
extern char terrainTiles[];                // 0x34ed3d (_terrainTiles)
extern char terrainPalette[];              // 0x34ee41 (_terrainPalette)
extern unsigned char g_mpFogOfWarDisabled; // 0x34f172 (_g_mpFogOfWarDisabled)
extern unsigned char g_mpShroudDisabled;   // 0x34f173 (_g_mpShroudDisabled)
extern unsigned char slot_34f178; // 0x34f178 (_research_slot_34f178)
extern int slot_34f284;                    // 0x34f284 (_slot_34f284)
extern int g_mpUnitLimit;                  // 0x34f288 (_g_mpUnitLimit)

// Bound retail .data strings from Tfscen_LoadTeamEndConds:
extern const char g_tfscenEndCondOpenFile[];            // 0x1f6c20
extern const char g_tfscenEndCondOpenFmt[];             // 0x1f6c44
extern const char g_tfscenEndCondReadFile[];            // 0x1f6c58
extern const char g_tfscenEndCondReadFmt[];             // 0x1f6c7c
extern const char g_tfscenDefineEndCondTreeKeyword[18]; // 0x1f6c98
extern const char g_tfscenEndCondKeywordFile[];         // 0x1f6cac
extern const char g_tfscenEndCondKeywordFmt[];          // 0x1f6cd0
extern const char g_tfscenEndCondNotFoundFile[];        // 0x1f6cec
extern const char g_tfscenEndCondNotFoundFmt[];         // 0x1f6d10

// Unbound retail .data strings for Tfscen_LoadScenario:
extern const char g_tfscenLoadingStartMsg[];            // 0x1f6d44: "Loading .."
extern const char g_tfscenPrimaryScnExt[];              // 0x1f6d50: ".scn"
extern const char g_tfscenTacticsScnName[];             // 0x1f6d58: "tactics"
extern const char g_tfscenPrimaryScnEmptySecond[];      // 0x1f6d60: ""
extern const char g_tfscenPrimaryScnEmptyFirst[];       // 0x1f6d64: ""
extern const char g_tfscenFallbackScnExt[];             // 0x1f6d68: ".scn"
extern const char g_tfscenFallbackScnEmptySecond[];     // 0x1f6d70: ""
extern const char g_tfscenFallbackScnEmptyFirst[];      // 0x1f6d74: ""
extern const char g_tfscenScenarioOpenFile[];           // 0x1f6d78: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenScenarioOpenFmt[];            // 0x1f6d9c: "scenario file [%s]"
extern const char g_tfscenLoadingVersionMsg[];          // 0x1f6db0: "Loading .. Version"
extern const char g_tfscenSetVersionPeekKeyword[11];    // 0x1f6dc4: "SetVersion"
extern const char g_tfscenSetVersionReadKeyword[];      // 0x1f6dd0: "SetVersion"
extern const char g_tfscenVersionErrorFile[];           // 0x1f6ddc: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenUnsupportedVersionFmt[];      // 0x1f6e00: "Unsupported scenario version [%s]"
extern const char g_tfscenSetDefaultTerrainKeyword[];   // 0x1f6e24: "SetDefaultTerrain"
extern const char g_tfscenDefaultTerrainErrorFile[];    // 0x1f6e38: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenDefaultTerrainSyntaxMsg[];    // 0x1f6e5c: "Text file syntax error"
extern const char g_tfscenLoadingTerrainMsg[];          // 0x1f6e74: "Loading .. Terrain"
extern const char g_tfscenTerrainPaletteErrorFile[];    // 0x1f6e88: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTerrainPaletteErrorFmt[];     // 0x1f6eac: "terrain palette [%s]"
extern const char g_tfscenTerrainLibErrorFile[];        // 0x1f6ec4: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTerrainLibErrorFmt[];         // 0x1f6ee8: "terrain lib [%s]"
extern const char g_tfscenSetTechLevelPeekKeyword[13];  // 0x1f6efc: "SetTechLevel"
extern const char g_tfscenSetTechLevelReadKeyword[];    // 0x1f6f0c: "SetTechLevel"
extern const char g_tfscenTechLevelSyntaxFile[];        // 0x1f6f1c: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTechLevelSyntaxMsg[];         // 0x1f6f40: "Text file syntax error"
extern const char g_tfscenTechLevelDefaultFile[];       // 0x1f6f58: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTechLevelDefaultMsg[];        // 0x1f6f7c: "TechLevel is not specified, assuming default"
extern const char g_tfscenTechLevelOverrideFile[];      // 0x1f6fac: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTechLevelOverrideFmt[];       // 0x1f6fd0: "Scenario Tech Level is being overided to %d"
extern const char g_tfscenLoadingMapMsg[];              // 0x1f6ffc: "Loading .. Map"
extern const char g_tfscenPrimaryMapExt[];              // 0x1f700c: ".map"
extern const char g_tfscenTacticsMapName[];             // 0x1f7014: "tactics"
extern const char g_tfscenPrimaryMapEmptySecond[];      // 0x1f701c: ""
extern const char g_tfscenPrimaryMapEmptyFirst[];       // 0x1f7020: ""
extern const char g_tfscenFallbackMapExt[];             // 0x1f7024: ".map"
extern const char g_tfscenFallbackMapEmptySecond[];     // 0x1f702c: ""
extern const char g_tfscenFallbackMapEmptyFirst[];      // 0x1f7030: ""
extern const char g_tfscenLoadingTeamInfoMsg[];         // 0x1f7034: "Loading .. Team Info"
extern const char g_tfscenSetTeamKeyword[8];            // 0x1f704c: "SetTeam"
extern const char g_tfscenTeamInfoErrorFile[];          // 0x1f7054: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char g_tfscenTeamInfoErrorMsg[];           // 0x1f7078: "Unable to load team info from scenario"
extern const char g_tfscenLoadingMapObjectsMsg[];       // 0x1f70a0: "Loading .. Map Objects"
extern const char g_tfscenLoadingEndCondsMsg[];         // 0x1f70b8: "Loading .. End Conditions"
extern const char g_tfscenLoadingFsmsMsg[];             // 0x1f70d4: "Loading .. FSMs"
extern const char g_tfscenLoadingCompleteMsg[];         // 0x1f70e4: "Loading .. Complete"
}

static inline int __fastcall Tfscen_ResolveEndCondPath(char *outPath, const char *fileName) {
    Path_JoinParts(outPath, g_scenarioDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    Path_JoinParts(outPath, g_aiDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    outPath[0] = '\0';
    return 0;
}

static inline void __fastcall Tfscen_LoadTeamEndCondFile(int team, const char *endcondPath) {
    char token[64];
    TextReader *reader = Tfparse_OpenReader(endcondPath, 0);
    if (!reader) {
        g_errorFile = DR_STR(g_tfscenEndCondOpenFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 385;
        Game_Error(0, DR_STR(g_tfscenEndCondOpenFmt, "endcond file [%s]"), endcondPath);
    }
    g_tfscenCurrentTeam = team;
    if (!Tfparse_ReadToken(reader, token, 64)) {
        g_errorFile = DR_STR(g_tfscenEndCondReadFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 393;
        Game_Error(4, DR_STR(g_tfscenEndCondReadFmt, "Not an aicondtree fsm [%s]"), endcondPath);
    }
    if (memcmp(token, DR_STR(g_tfscenDefineEndCondTreeKeyword, "DefineEndCondTree"), 18) == 0) {
        provisional_Tfendcnd_c_routine_at_0x9c750(reader, 0, team);
    } else {
        g_errorFile = DR_STR(g_tfscenEndCondKeywordFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 401;
        Game_Error(4, DR_STR(g_tfscenEndCondKeywordFmt, "Not an aicondtree fsm [%s]"), endcondPath);
    }
    Tfparse_DestroyReader(reader);
}

static inline void __fastcall Tfscen_LoadTeamEndCondsInline(void) {
    int team;
    char endcondPath[260];

    for (team = 0; team < 9; ++team) {
        const char *endcondName = endcond_paths[team];
        if (endcondName) {
            if (Tfscen_ResolveEndCondPath(endcondPath, endcondName)) {
                Tfscen_LoadTeamEndCondFile(team, endcondPath);
            } else {
                g_errorFile = DR_STR(g_tfscenEndCondNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                g_errorLine = 435;
                Game_Error(4, DR_STR(g_tfscenEndCondNotFoundFmt, "Endcondition file not found for ai team #%d '%s'"), team, endcondName);
            }
        }
    }
}

extern "C" void __fastcall Tfscen_LoadScenario(ScenarioProgressCallback progressCallback) {
    TextReader *reader;
    int version;
    int teamIndex;
    char teamToken[64];
    char buffer[260];

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingStartMsg, "Loading .."));
    }

    Path_JoinParts(g_scenarioDescriptorPath, g_scenarioDirectory,
                   DR_STR(g_tfscenPrimaryScnEmptyFirst, ""),
                   DR_STR(g_tfscenPrimaryScnEmptySecond, ""),
                   DR_STR(g_tfscenTacticsScnName, "tactics"),
                   DR_STR(g_tfscenPrimaryScnExt, ".scn"));
    reader = Tfparse_OpenReader(g_scenarioDescriptorPath, 0);
    if (!reader) {
        Path_JoinParts(g_scenarioDescriptorPath, g_scenarioDirectory,
                       DR_STR(g_tfscenFallbackScnEmptyFirst, ""),
                       DR_STR(g_tfscenFallbackScnEmptySecond, ""),
                       g_scenarioBaseName,
                       DR_STR(g_tfscenFallbackScnExt, ".scn"));
        reader = Tfparse_OpenReader(g_scenarioDescriptorPath, 0);
        if (!reader) {
            g_errorFile = DR_STR(g_tfscenScenarioOpenFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_errorLine = 468;
            Game_Error(0, DR_STR(g_tfscenScenarioOpenFmt, "scenario file [%s]"), g_scenarioDescriptorPath);
        }
    }

    g_tfscenCurrentTeam = 0;
    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingVersionMsg, "Loading .. Version"));
    }

    Tfparse_PeekToken(reader, buffer, 260);
    if (memcmp(buffer, DR_STR(g_tfscenSetVersionPeekKeyword, "SetVersion"), 11) != 0 ||
        !Tfparse_ReadNamedInteger(reader, DR_STR(g_tfscenSetVersionReadKeyword, "SetVersion"), &version) ||
        version != 2) {
        g_errorFile = DR_STR(g_tfscenVersionErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 485;
        Game_Error(4, DR_STR(g_tfscenUnsupportedVersionFmt, "Unsupported scenario version [%s]"), reader);
    }

    if (!provisional_sub_48bb0(reader, DR_STR(g_tfscenSetDefaultTerrainKeyword, "SetDefaultTerrain"), buffer, 260)) {
        g_tfparseErrorFile = DR_STR(g_tfscenDefaultTerrainErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_tfparseErrorLine = 489;
        Tfparse_ReportError(reader, DR_STR(g_tfscenDefaultTerrainSyntaxMsg, "Text file syntax error"));
    }

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingTerrainMsg, "Loading .. Terrain"));
    }

    if (!slot_34f178) {
        Tactics_SelectTerrain(buffer);
        provisional_Tactics_c_routine_at_0xd7b0();
        if (!Palette_LoadInfo(terrainPalette)) {
            g_errorFile = DR_STR(g_tfscenTerrainPaletteErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_errorLine = 503;
            Game_Error(0, DR_STR(g_tfscenTerrainPaletteErrorFmt, "terrain palette [%s]"), buffer);
        }
        if (!provisional_sub_18b70(terrainTiles)) {
            g_errorFile = DR_STR(g_tfscenTerrainLibErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_errorLine = 507;
            Game_Error(0, DR_STR(g_tfscenTerrainLibErrorFmt, "terrain lib [%s]"), buffer);
        }
    } else {
        provisional_Tactics_c_routine_at_0xd7b0();
    }

    Tfparse_PeekToken(reader, buffer, 64);
    if (memcmp(buffer, DR_STR(g_tfscenSetTechLevelPeekKeyword, "SetTechLevel"), 13) == 0) {
        if (!Tfparse_ReadNamedInteger(reader, DR_STR(g_tfscenSetTechLevelReadKeyword, "SetTechLevel"), &slot_34f284)) {
            g_tfparseErrorFile = DR_STR(g_tfscenTechLevelSyntaxFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_tfparseErrorLine = 521;
            Tfparse_ReportError(reader, DR_STR(g_tfscenTechLevelSyntaxMsg, "Text file syntax error"));
        }
    } else {
        slot_34f284 = 100;
        g_reportFile = DR_STR(g_tfscenTechLevelDefaultFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 527;
        Game_Report(2, DR_STR(g_tfscenTechLevelDefaultMsg, "TechLevel is not specified, assuming default"));
    }

    if (g_mpUnitLimit != 100) {
        g_reportFile = DR_STR(g_tfscenTechLevelOverrideFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 532;
        Game_Report(4, DR_STR(g_tfscenTechLevelOverrideFmt, "Scenario Tech Level is being overided to %d"), g_mpUnitLimit);
        slot_34f284 = g_mpUnitLimit;
        g_mpUnitLimit = 100;
    }

    Tactics_LoadTextFiles(progressCallback);
    Units_ResolveUnitTypes();

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingMapMsg, "Loading .. Map"));
    }

    Path_JoinParts(g_scenarioMapPath, g_scenarioDirectory,
                   DR_STR(g_tfscenPrimaryMapEmptyFirst, ""),
                   DR_STR(g_tfscenPrimaryMapEmptySecond, ""),
                   DR_STR(g_tfscenTacticsMapName, "tactics"),
                   DR_STR(g_tfscenPrimaryMapExt, ".map"));
    if (_access(g_scenarioMapPath, 0) != 0) {
        Path_JoinParts(g_scenarioMapPath, g_scenarioDirectory,
                       DR_STR(g_tfscenFallbackMapEmptyFirst, ""),
                       DR_STR(g_tfscenFallbackMapEmptySecond, ""),
                       g_scenarioBaseName,
                       DR_STR(g_tfscenFallbackMapExt, ".map"));
    }
    provisional_sub_3d090(g_scenarioMapPath);

    for (teamIndex = 0; teamIndex < 9; ++teamIndex) {
        g_teamData[teamIndex].value250 = -1;
        g_teamData[teamIndex].value24C = -1;
    }

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingTeamInfoMsg, "Loading .. Team Info"));
    }

    while (Tfparse_PeekToken(reader, teamToken, 64) &&
           memcmp(teamToken, DR_STR(g_tfscenSetTeamKeyword, "SetTeam"), 8) == 0) {
        if (!provisional_Tfscen_c_routine_at_0xa8340(reader)) {
            g_tfparseErrorFile = DR_STR(g_tfscenTeamInfoErrorFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_tfparseErrorLine = 563;
            Tfparse_ReportError(reader, DR_STR(g_tfscenTeamInfoErrorMsg, "Unable to load team info from scenario"));
        }
    }

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingMapObjectsMsg, "Loading .. Map Objects"));
    }

    provisional_Tfscen_c_routine_at_0xa8930(reader);
    Tfparse_DestroyReader(reader);

    if (g_mpShroudDisabled && !g_mpFogOfWarDisabled) {
        Ovl_ShowAllOverlays();
    }

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingEndCondsMsg, "Loading .. End Conditions"));
    }

    Tfscen_LoadTeamEndCondsInline();

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingFsmsMsg, "Loading .. FSMs"));
    }

    Tfscen_LoadTeamFsms();

    if (progressCallback) {
        progressCallback(DR_STR(g_tfscenLoadingCompleteMsg, "Loading .. Complete"));
    }
}
