#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8eb00, 0x8ecb5) (437 bytes).
// Queue placeholder symbol: @provisional_sub_8eb00@0 (Save.c routine at 0x8eb00, line 1318).
// Semantic name: Save_PreSaveParse (@Save_PreSaveParse@0).
//
// Pre-save preparation routine called from SaveBody (0x8ee60) before pointer/block
// registration and paired with post-save restoration at 0x8ecc0:
// - Snapshots per-team prerequisite flags from g_prereqRecords into four flat buffers.
// - Clears the build queue, frees cached path nodes, and closes the prerequisite table.
// - Unlinks all on-map units, removes building fog/overview/mapgrid links, unlinks
//   overlays, and shuts down active file records.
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
extern const char g_savePreParseFile[];     // RVA 0x1ef0a4 ("D:\\Dev\\Projects\\DarkReign\\Save.c")
extern const char g_savePreParseMessage[];  // RVA 0x1ef0c8 ("- pre save parsing")

extern int g_gridBuildingTypeCount;         // RVA 0x31791c (_g_gridBuildingTypeCount)
extern PrereqRecord *g_prereqRecords;       // RVA 0x317a78 (_g_prereqRecords)
extern unsigned char *g_savePrereqHasPrereqs; // RVA 0x30cb78 (legacy _d_30cb78)
extern unsigned char *g_savePrereqCanBuild;   // RVA 0x30cb7c (legacy _d_30cb7c)
extern unsigned char *g_savePrereqExtraFlags; // RVA 0x30cb80 (legacy _d_30cb80)
extern unsigned char *g_savePrereqAvailable;  // RVA 0x30cb84 (legacy _d_30cb84)

int __fastcall Units_UnitTypeCount();                                         // RVA 0x736c0
void *__fastcall Game_Allocate(int size);                                     // RVA 0x26220
void __fastcall BuildQueue_Clear();                                           // RVA 0x6df90 (legacy @f_6df90@0)
void __fastcall Path_ClearFreeNodes();                                        // RVA 0x55a0 (unbound)
void __fastcall Prereq_Close();                                               // RVA 0xc1d60
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator);        // RVA 0x6b570
Unit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);           // RVA 0x6b6f0
void __fastcall Unit_UnlinkTileOccupant(Unit *unit);                          // RVA 0x71ff0
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask); // RVA 0x6bf30
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);     // RVA 0x6c0a0
void __fastcall Fog_RemoveBuildingCoverage(Building *building);               // RVA 0x1cfb0
void __fastcall provisional_sub_1e180(OverviewArea *area);               // RVA 0x1e180
void __fastcall RemoveBuildingAt(Building *building, int tileX, int tileY);   // RVA 0x1e440
void __fastcall Ovl_UnlinkAllOverlays();                                      // RVA 0x77170
void __fastcall File_ShutdownRecords();                                       // RVA 0xce440
}

extern "C" void __fastcall Save_PreSaveParse() {
    g_reportFile = DR_STR(g_savePreParseFile, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1318;
    Game_Report(128, DR_STR(g_savePreParseMessage, "- pre save parsing"));

    g_savePrereqHasPrereqs = static_cast<unsigned char *>(
        Game_Allocate((Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9));
    g_savePrereqCanBuild = static_cast<unsigned char *>(
        Game_Allocate((Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9));
    g_savePrereqAvailable = static_cast<unsigned char *>(
        Game_Allocate((Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9));
    g_savePrereqExtraFlags = static_cast<unsigned char *>(
        Game_Allocate((Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9));

    for (int i = 0; i < Units_UnitTypeCount() + g_gridBuildingTypeCount + 1; ++i) {
        for (int team = 0; team < 9; ++team) {
            g_savePrereqHasPrereqs[i * 9 + team] = g_prereqRecords[i].hasPrereqs[team];
            g_savePrereqCanBuild[i * 9 + team] = g_prereqRecords[i].canBuild[team];
            g_savePrereqAvailable[i * 9 + team] = g_prereqRecords[i].available[team];
            g_savePrereqExtraFlags[i * 9 + team] = g_prereqRecords[i].extraFlags[team];
        }
    }

    BuildQueue_Clear();
    Path_ClearFreeNodes();
    Prereq_Close();

    union {
        UnitTeamIterator unit;
        BuildTeamIterator building;
    } iter;

    UnitTeamIterator_StartAll(&iter.unit);
    Unit *unit;
    while ((unit = UnitTeamIterator_Next(&iter.unit)) != 0) {
        if (unit->flags & 2) {
            Unit_UnlinkTileOccupant(unit);
        }
    }

    BuildTeamIterator_Start(&iter.building, 0, 7);
    Building *building;
    while ((building = BuildTeamIterator_Next(&iter.building)) != 0) {
        Fog_RemoveBuildingCoverage(building);
        provisional_sub_1e180(building->overviewArea);
        RemoveBuildingAt(building, building->tileX, building->tileY);
    }

    Ovl_UnlinkAllOverlays();
    File_ShutdownRecords();
}
