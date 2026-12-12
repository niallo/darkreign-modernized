#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0xa99b0, 0xa9dbf) (1039 bytes).
// Source unit: Tfscen.c (queue symbol: @fn_a99b0@12).
// Semantic name: Tfscen_ParseAddBuildingAt (descriptive name; original spelling unproven).
//
// Parses an AddBuildingAt or AddDamagedBuildingAt scenario directive, validates
// the building definition and expansion-CD permissions for the active team,
// checks placement, reserves the part ID, creates the building instance, and
// applies the damaged health percentage when requested.

#include <stddef.h>

#include "game_report.h"
#include "retail_strings.h"
#include "team_data_full.h"
#include "tfparse.h"

struct TfscenBuildingType {
    unsigned char unknown00[240];
    char name[64];                 // arm64: 240 (description)
    unsigned char unknown130[440 - 304];
    int maxHealth;                 // arm64: 440
    unsigned char unknown17c[612 - 444];
    unsigned int lowFlags224 : 8;  // arm64: 612
    signed int side : 8;
    signed int width : 4;
    signed int height : 4;
    unsigned int highFlags224 : 8;
    unsigned char unknown228[816 - 616];
};

struct TfscenBuilding {
    TfscenBuildingType *type;      // +0x00
};

DR_I386_SIZE_CHECK(TfscenBuildingTypeSizeCheck, sizeof(TfscenBuildingType) == 0x2cc);
DR_I386_SIZE_CHECK(TfscenBuildingTypeNameOffsetCheck, offsetof(TfscenBuildingType, name) == 0xc8);
DR_I386_SIZE_CHECK(TfscenBuildingTypeMaxHealthOffsetCheck, offsetof(TfscenBuildingType, maxHealth) == 0x178);

extern "C" {
// Claimed callees in config/claims.json:
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue); // RVA 0x487c0
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int capacity);   // RVA 0x48820
void __cdecl Tfparse_ReportError(TextReader *reader, const char *format, ...);                // RVA 0x4a2e0
void __fastcall Game_Assert(int line, const char *file, const char *condition);               // RVA 0x28740
void __fastcall Build_SetHealth(TfscenBuilding *building, int health);                        // RVA 0xc93d0

// Bound callees in config/bindings.json:
int __fastcall FindBuildingDefinition(const char *typeName);                                  // RVA 0x4090
int __fastcall NetSession_IsActive(void);                                                     // RVA 0x18d400
int __fastcall provisional_Build_c_routine_at_0xcde90(
    TfscenBuildingType *buildingType, int tileX, int tileY, unsigned char *out, struct Excluded *excluded);    // RVA 0xcde90
int __fastcall Part_ReserveId(int partId);                                                    // RVA 0x6c190
TfscenBuilding *__fastcall Build_CreateAt(
    TfscenBuildingType *buildingType, int team, int partId, int tileX, int tileY);            // RVA 0xc5480

// Bound globals in config/bindings.json:
extern int g_tfscenCurrentTeam;              // RVA 0x317a88
extern TfscenBuildingType *g_gridBuildingTypes; // RVA 0x31793c
extern const char *g_tfparseErrorFile;       // RVA 0x332fb8
extern int g_tfparseErrorLine;               // RVA 0x332fb4
extern int g_tacticsPostInitFlag;         // RVA 0x34d704
extern int accountErrorExpansion;            // RVA 0x34d708
extern int accountErrorBase;                 // RVA 0x34d70c
extern int g_tacticsTeamPermissionError;     // RVA 0x34d710
extern int g_tacticsUsePrimarySession;       // RVA 0x34f294

// Unbound globals (proposed semantic bindings):
extern unsigned char g_tfscenPlacementFailed; // RVA 0x1f6950 (legacy _data_1f6950)
extern unsigned char g_mpUseThreeRigs;        // RVA 0x34f177 (legacy _slot_34f177)

// Unbound retail .data strings (proposed semantic bindings):
extern const char g_tfscenAddBuildingAtKeyword[];         // RVA 0x1f7c30
extern const char g_tfscenAddDamagedBuildingAtKeyword[];  // RVA 0x1f7c40
extern const char g_tfscenSourceFileLine1455[];           // RVA 0x1f7c58 (retail_source_path_001f7c58)
extern const char g_tfscenBuildingNotDefinedFmt[];        // RVA 0x1f7c7c
extern const char g_tfscenSourceFileLine1461[];           // RVA 0x1f7ca8 (retail_source_path_001f7ca8)
extern const char g_tfscenBuildingNotDefinedExpFmt[];     // RVA 0x1f7ccc
extern const char g_tfscenSourceFileLine1469[];           // RVA 0x1f7d14 (retail_source_path_001f7d14)
extern const char g_tfscenBuildingForbiddenExpFmt[];      // RVA 0x1f7d38
extern const char g_tfscenSourceFileLine1527[];           // RVA 0x1f7d7c (retail_source_path_001f7d7c)
extern const char g_tfscenInvalidBuildingLocationFmt[];   // RVA 0x1f7da0
extern const char g_tfscenSourceFileLine1531[];           // RVA 0x1f7dc4 (retail_source_path_001f7dc4)
extern const char g_tfscenCannotPlaceBuildingFmt[];       // RVA 0x1f7de8
extern const char g_tfscenBuildAssertCond[];              // RVA 0x1f7e10
extern const char g_tfscenSourceFileLine1539[];           // RVA 0x1f7e18 (retail_source_path_001f7e18)
}

extern "C" int __fastcall Tfscen_ParseAddBuildingAt(
    TextReader *reader,
    int skipKeyword,
    int isDamaged)
{
    int tileX;
    int tileY;
    int buildingId;
    int healthPercent;
    int missingBaseError;
    int missingExpansionError;
    int teamPermissionError;
    char token[64];
    char typeName[64];
    char stateToken[64];
    int team;

    tileX = -1;
    team = g_tfscenCurrentTeam;
    teamPermissionError = 0;
    missingExpansionError = 0;
    missingBaseError = 0;
    tileY = -1;
    healthPercent = -1;

    if (!skipKeyword) {
        if (!isDamaged) {
            if (!Tfparse_ExpectToken(
                    reader,
                    DR_STR(g_tfscenAddBuildingAtKeyword, "AddBuildingAt"),
                    token)) {
                return 0;
            }
        } else {
            if (!Tfparse_ExpectToken(
                    reader,
                    DR_STR(g_tfscenAddDamagedBuildingAtKeyword, "AddDamagedBuildingAt"),
                    token)) {
                return 0;
            }
        }
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &buildingId)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, typeName, 64)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &tileX)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &tileY)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, stateToken, 64)) {
        return 0;
    }
    if (isDamaged) {
        if (!Tfparse_ReadIntegerToken(reader, token, &healthPercent)) {
            return 0;
        }
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    int buildingTypeIndex = FindBuildingDefinition(typeName);
    if (buildingTypeIndex < 0) {
        if (g_tacticsPostInitFlag) {
            g_reportFile = DR_STR(
                g_tfscenSourceFileLine1455,
                "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_reportLine = 1455;
            Game_Report(
                1,
                DR_STR(
                    g_tfscenBuildingNotDefinedFmt,
                    "building type [%s] accessed but not defined"),
                typeName);
            missingExpansionError = 1;
        } else {
            g_reportFile = DR_STR(
                g_tfscenSourceFileLine1461,
                "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_reportLine = 1461;
            Game_Report(
                1,
                DR_STR(
                    g_tfscenBuildingNotDefinedExpFmt,
                    "building type [%s] accessed but not defined - do you need expansion cd?"),
                typeName);
            missingBaseError = 1;
        }
    } else if (!g_teamData[team].expansionPermission &&
               g_gridBuildingTypes[buildingTypeIndex].side > 3) {
        g_reportFile = DR_STR(
            g_tfscenSourceFileLine1469,
            "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 1469;
        Game_Report(
            1,
            DR_STR(
                g_tfscenBuildingForbiddenExpFmt,
                "Player %d forbidden to use building type [%s] without expansion cd!"),
            team,
            typeName);
        teamPermissionError = 1;
    }

    if ((!g_mpUseThreeRigs &&
         ((!NetSession_IsActive() && !g_tacticsUsePrimarySession) ||
          g_teamData[team].type != 0)) ||
        team >= 8) {
        if (teamPermissionError) {
            g_tacticsTeamPermissionError = 1;
            return 1;
        }
        if (missingExpansionError) {
            accountErrorExpansion = 1;
            return 1;
        }
        if (missingBaseError) {
            accountErrorBase = 1;
            return 1;
        }
        if (buildingTypeIndex != -1) {
            if (tileX <= 0 || tileY <= 0) {
                g_tfparseErrorFile = DR_STR(
                    g_tfscenSourceFileLine1527,
                    "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                g_tfparseErrorLine = 1527;
                Tfparse_ReportError(
                    reader,
                    DR_STR(
                        g_tfscenInvalidBuildingLocationFmt,
                        "Invalid building location (%d %d)"),
                    tileX,
                    tileY);
            }
            if (!provisional_Build_c_routine_at_0xcde90(
                    &g_gridBuildingTypes[buildingTypeIndex], tileX, tileY, nullptr, nullptr)) {
                g_reportFile = DR_STR(
                    g_tfscenSourceFileLine1531,
                    "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
                g_reportLine = 1531;
                Game_Report(
                    1,
                    DR_STR(
                        g_tfscenCannotPlaceBuildingFmt,
                        "Cannot place building (%s, %d) at %d,%d"),
                    g_gridBuildingTypes[buildingTypeIndex].name,
                    buildingId,
                    tileX,
                    tileY);
                g_tfscenPlacementFailed = 1;
            }
            Part_ReserveId(buildingId);
            TfscenBuilding *build = Build_CreateAt(
                &g_gridBuildingTypes[buildingTypeIndex],
                team,
                buildingId,
                tileX,
                tileY);
            if (!build) {
                DR_ASSERT_FILE_AT(
                    1539,
                    g_tfscenSourceFileLine1539,
                    "D:\\Dev\\Projects\\DarkReign\\Tfscen.c",
                    g_tfscenBuildAssertCond,
                    "build");
            }
            if (isDamaged) {
                int health = (build->type->maxHealth * healthPercent) / 100;
                if (health <= 0) {
                    health = 1;
                }
                Build_SetHealth(build, health);
            }
        }
    }

    return 1;
}
