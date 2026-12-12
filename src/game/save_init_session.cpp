#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8ecc0, 0x8ee4b) (395 bytes).
// Queue placeholder symbol: @provisional_sub_8ecc0@0 (Save.c routine at 0x8ecc0, line 1378).
// Semantic name: Save_PostSaveParse (@Save_PostSaveParse@0).
//
// Post-save restoration routine called from SaveBody (0x8ee60) and paired with
// pre-save preparation Save_PreSaveParse (0x8eb00):
// - Reinitializes file records, relinks on-map units, re-adds buildings to the
//   map grid, overview grid, and fog of war, and relinks map overlays.
// - Reinitializes the prerequisite table, restores per-team prerequisite flags
//   from the four snapshot buffers, refreshes all 9 teams, frees the snapshot
//   buffers, and dispatches in-game event 1.
#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "unit.h"

typedef SquadMember Unit;

struct PrereqEquivalentNode;

struct PrereqRecord {
    unsigned char kind;                     // +0x00
    unsigned char unknown01[3];             // +0x01..+0x03
    void *typePtr;                          // +0x04
    unsigned char unknown08[0x0c - 0x08];   // +0x08..+0x0b
    unsigned short *requiredPrereqs;        // +0x0c
    unsigned short *directPrereqs;          // +0x10
    unsigned short *producerPrereqs;        // +0x14
    PrereqEquivalentNode *equivalents;      // +0x18
    int unitCount[9];                       // +0x1c..+0x3f
    unsigned char hasPrereqs[9];            // +0x40..+0x48
    unsigned char canBuild[9];              // +0x49..+0x51
    unsigned char available[9];             // +0x52..+0x5a
    unsigned char extraFlags[9];            // +0x5b..+0x63
};

DR_I386_SIZE_CHECK(DrPrereqRecordSizeCheck, sizeof(PrereqRecord) == 0x64);

struct UnitTeamIterator {
    unsigned char raw[0x40];
};

struct BuildTeamIterator {
    unsigned char raw[0x40];
};

extern "C" {
extern const char g_savePostParseFile[];    // RVA 0x1ef0dc ("D:\\Dev\\Projects\\DarkReign\\Save.c")
extern const char g_savePostParseMessage[]; // RVA 0x1ef100 ("- post save parsing")

extern int g_gridBuildingTypeCount;           // RVA 0x31791c (_g_gridBuildingTypeCount)
extern PrereqRecord *g_prereqRecords;         // RVA 0x317a78 (_g_prereqRecords)
extern unsigned char *g_savePrereqHasPrereqs; // RVA 0x30cb78 (_g_savePrereqHasPrereqs)
extern unsigned char *g_savePrereqCanBuild;   // RVA 0x30cb7c (_g_savePrereqCanBuild)
extern unsigned char *g_savePrereqExtraFlags; // RVA 0x30cb80 (_g_savePrereqExtraFlags)
extern unsigned char *g_savePrereqAvailable;  // RVA 0x30cb84 (_g_savePrereqAvailable)

void __fastcall File_InitRecords();                                                     // RVA 0xce3c0
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator);                  // RVA 0x6b570
Unit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);                     // RVA 0x6b6f0
void __fastcall Unit_LinkTileOccupant(Unit *unit);                                      // RVA 0x71ec0
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask); // RVA 0x6bf30
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);               // RVA 0x6c0a0
void __fastcall AddBuildingAt(Building *building, int tileX, int tileY);                // RVA 0x1e250
void __fastcall provisional_insert_1e0d0(OverviewArea *area);                         // RVA 0x1e0d0
void __fastcall Fog_AddBuildingCoverage(Building *building);                            // RVA 0x1b6a0
void __fastcall Ovl_LinkAllOverlays();                                                  // RVA 0x77150
void __fastcall Prereq_Init();                                                          // RVA 0xc10b0
int __fastcall Units_UnitTypeCount();                                                   // RVA 0x736c0
void __fastcall Prereq_RefreshTeam(int team);                                           // RVA 0xc1ea0
void __fastcall Game_FreeSlot(void *slot);                                              // RVA 0x262e0
void __fastcall Igievnt_NotifyEvent(int eventType);                                     // RVA 0xbf660
}

extern "C" void __fastcall Save_PostSaveParse() {
    g_reportFile = DR_STR(g_savePostParseFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1378;
    Game_Report(128, DR_STR(g_savePostParseMessage, "- post save parsing"));

    File_InitRecords();

    union {
        UnitTeamIterator unit;
        BuildTeamIterator building;
    } iter;

    UnitTeamIterator_StartAll(&iter.unit);
    Unit *unit;
    while ((unit = UnitTeamIterator_Next(&iter.unit)) != 0) {
        if (unit->flags & 2) {
            Unit_LinkTileOccupant(unit);
        }
    }

    BuildTeamIterator_Start(&iter.building, 0, 7);
    Building *building;
    while ((building = BuildTeamIterator_Next(&iter.building)) != 0) {
        AddBuildingAt(building, building->tileX, building->tileY);
        provisional_insert_1e0d0(building->overviewArea);
        Fog_AddBuildingCoverage(building);
    }

    Ovl_LinkAllOverlays();
    Prereq_Init();

    for (int i = 0; i < Units_UnitTypeCount() + g_gridBuildingTypeCount + 1; ++i) {
        for (int team = 0; team < 9; ++team) {
            g_prereqRecords[i].hasPrereqs[team] = g_savePrereqHasPrereqs[i * 9 + team];
            g_prereqRecords[i].canBuild[team] = g_savePrereqCanBuild[i * 9 + team];
            g_prereqRecords[i].available[team] = g_savePrereqAvailable[i * 9 + team];
            g_prereqRecords[i].extraFlags[team] = g_savePrereqExtraFlags[i * 9 + team];
        }
    }

    for (int team = 0; team < 9; ++team) {
        Prereq_RefreshTeam(team);
    }

    Game_FreeSlot(&g_savePrereqHasPrereqs);
    Game_FreeSlot(&g_savePrereqCanBuild);
    Game_FreeSlot(&g_savePrereqAvailable);
    Game_FreeSlot(&g_savePrereqExtraFlags);

    Igievnt_NotifyEvent(1);
}
