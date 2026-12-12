#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE [0xcf360, 0xcf76e) (1038 bytes).
// Orders.c (lines 1188..1330): Orders_DumpLists.
// Opens <working_dir>\listdump.log in append-text mode, logs header with view
// team and simulation tick, dumps sync strings and all 9 teams' state/tables
// when a network session is active, then dumps all buildings and all units.

#include <stdio.h>

#include "game_report.h"
#include "retail_strings.h"
#include "unit_full.h"
#include "unit_type.h"

namespace {

struct OrdersTeamResource {
    int supply;
    int used;
    int pending;
};

struct OrdersTeamData {
    int type;                           // +0x00
    unsigned char unknown04[0x1c];      // +0x04..+0x1f
    int relationships[9];               // +0x20..+0x43
    int lineOfSight[9];                 // +0x44..+0x67
    int seeResource[9];                 // +0x68..+0x8b
    int credits;                        // +0x8c
    int unknown90;                      // +0x90
    OrdersTeamResource resources[5];    // +0x94..+0xcf
    unsigned char unknownD0[0x38];      // +0xd0..+0x107
    int unitCount;                      // +0x108
    int side;                           // +0x10c
    unsigned char unknown110[0x100];    // +0x110..+0x20f
    int killUnits;                      // +0x210
    int killBuildings;                  // +0x214
    int lossUnits;                      // +0x218
    int lossBuildings;                  // +0x21c
    int madeUnits;                      // +0x220
    int madeBuildings;                  // +0x224
    int resourcesCollected[5];          // +0x228..+0x23b
    unsigned char unknown23c[0x18];     // +0x23c..+0x253
    int defaultAutonomy;                // +0x254
    int defaultTenacity;                // +0x258
    int defaultSelfPreservation;        // +0x25c
    unsigned char unknown260[0x14];     // +0x260..+0x273
};

DR_I386_SIZE_CHECK(OrdersTeamDataSizeCheck, sizeof(OrdersTeamData) == 0x274);

struct OrdersBuildingType {
    unsigned char unknown00[0xc8];      // +0x00..+0xc7
    char name[64];                      // +0xc8
};

struct OrdersBuilding {
    OrdersBuildingType *type;           // +0x00
    unsigned char unknown04[0x48];      // +0x04..+0x4b
    int id;                             // +0x4c
    int team;                           // +0x50
    int order;                          // +0x54
    unsigned char unknown58[0x10];      // +0x58..+0x67
    int health;                         // +0x68
    int unknown6c;                      // +0x6c
    int tileX;                          // +0x70
    int tileY;                          // +0x74
    unsigned char unknown78[0xdc];      // +0x78..+0x153
    OrdersBuilding *nextGlobal;         // +0x154
};

struct UnitTeamIterator {
    unsigned storage[15];
};

DR_I386_SIZE_CHECK(UnitTeamIteratorSizeCheck, sizeof(UnitTeamIterator) == 0x3c);

} // namespace

extern "C" {
extern char g_tacticsWorkingDirectory[];
extern int g_viewTeam;
extern OrdersTeamData g_teamData[9];
extern OrdersBuilding *g_buildingList;

// Externally bound retail .data string literals in Orders.c (0x1fc1c8..0x1fc4d0)
extern const char g_ordersDumpLogExtension[];           // RVA 0x1fc250
extern const char g_ordersDumpFileName[];               // RVA 0x1fc258
extern const char g_ordersDumpPathPartSecond[];         // RVA 0x1fc264
extern const char g_ordersDumpPathPartFirst[];          // RVA 0x1fc268
extern const char g_ordersDumpOpenMode[];               // RVA 0x1fc26c
extern const char g_ordersDumpStartSourcePath[];        // RVA 0x1fc270
extern const char g_ordersDumpStartFormat[];            // RVA 0x1fc294
extern const char g_ordersDumpHeaderFormat[];           // RVA 0x1fc2b0
extern const char g_ordersDumpTeamSummaryFormat[];      // RVA 0x1fc2d8
extern const char g_ordersDumpRelationsHeading[];       // RVA 0x1fc330
extern const char g_ordersDumpRelationsValueFormat[];   // RVA 0x1fc344
extern const char g_ordersDumpRelationsNewline[];       // RVA 0x1fc348
extern const char g_ordersDumpLineOfSightHeading[];     // RVA 0x1fc34c
extern const char g_ordersDumpLineOfSightValueFormat[]; // RVA 0x1fc364
extern const char g_ordersDumpLineOfSightNewline[];     // RVA 0x1fc368
extern const char g_ordersDumpSeeResourceHeading[];     // RVA 0x1fc36c
extern const char g_ordersDumpSeeResourceValueFormat[]; // RVA 0x1fc384
extern const char g_ordersDumpSeeResourceNewline[];     // RVA 0x1fc388
extern const char g_ordersDumpResourcesHeading[];       // RVA 0x1fc38c
extern const char g_ordersDumpResourceTupleFormat[];    // RVA 0x1fc3a0
extern const char g_ordersDumpResourcesNewline[];       // RVA 0x1fc3b0
extern const char g_ordersDumpStatsHeading[];           // RVA 0x1fc3b4
extern const char g_ordersDumpStatsFormat[];            // RVA 0x1fc3c4
extern const char g_ordersDumpCollectedValueFormat[];   // RVA 0x1fc428
extern const char g_ordersDumpStatsBlankLine[];         // RVA 0x1fc42c
extern const char g_ordersDumpBuildingHeading[];        // RVA 0x1fc430
extern const char g_ordersDumpBuildingFormat[];         // RVA 0x1fc1c8
extern const char g_ordersDumpUnitHeading[];            // RVA 0x1fc444
extern const char g_ordersDumpUnitFormat[];             // RVA 0x1fc214
extern const char g_ordersDumpCompleteSourcePath[];     // RVA 0x1fc454
extern const char g_ordersDumpCompleteMessage[];        // RVA 0x1fc478
extern const char g_ordersDumpOpenErrorSourcePath[];    // RVA 0x1fc490
extern const char g_ordersDumpOpenErrorMessage[];       // RVA 0x1fc4b4

void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
const char *__fastcall provisional_sub_23d0(int teamIndex);
int __fastcall provisional_Shared_simulation_tick_getter_071b80(void);            // RVA 0x71b80 (claimed @provisional_Shared_simulation_tick_getter_071b80@0)
int __fastcall NetSession_IsActive(void);           // RVA 0x18d400
void __fastcall Orders_DumpSyncStrings(FILE *file); // RVA 0xa7330 (unbound)
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator); // RVA 0x6b570
Unit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);    // RVA 0x6b6f0
}

extern "C" void __fastcall Orders_DumpLists(const void *order)
{
    char path[256];
    UnitTeamIterator unitIter;
    FILE *file;
    int other;
    int team;
    OrdersBuilding *building;
    Unit *unit;

    (void)order;

    Path_JoinParts(
        path,
        g_tacticsWorkingDirectory,
        DR_STR(g_ordersDumpPathPartFirst, ""),
        DR_STR(g_ordersDumpPathPartSecond, ""),
        DR_STR(g_ordersDumpFileName, "listdump"),
        DR_STR(g_ordersDumpLogExtension, ".log"));
    file = fopen(path, DR_STR(g_ordersDumpOpenMode, "at"));
    if (file) {
        setvbuf(file, NULL, _IOFBF, 4096);

        g_reportFile = DR_STR(g_ordersDumpStartSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1188;
        Game_Report(4, DR_STR(g_ordersDumpStartFormat, "Dumping lists to [%s]..."), path);

        fprintf(
            file,
            DR_STR(g_ordersDumpHeaderFormat, " ! List dump   Team:[%d] Cycle:[%10d]\n"),
            g_viewTeam,
            provisional_Shared_simulation_tick_getter_071b80());

        if (NetSession_IsActive()) {
            Orders_DumpSyncStrings(file);

            for (team = 0; team < 9; ++team) {
                fprintf(
                    file,
                    DR_STR(g_ordersDumpTeamSummaryFormat, "Team:[%d]: Name:[%s] Type:[%d] Side:[%d] Credits:[%d] UnitCount:[%d] DefATS:[%d %d %d]\n"),
                    team,
                    provisional_sub_23d0(team),
                    g_teamData[team].type,
                    g_teamData[team].side,
                    g_teamData[team].credits,
                    g_teamData[team].unitCount,
                    g_teamData[team].defaultAutonomy,
                    g_teamData[team].defaultTenacity,
                    g_teamData[team].defaultSelfPreservation);
            }

            fprintf(file, DR_STR(g_ordersDumpRelationsHeading, "\nTeam relations:\n"));
            for (team = 0; team < 9; ++team) {
                for (other = 0; other < 9; ++other) {
                    fprintf(file, DR_STR(g_ordersDumpRelationsValueFormat, " %d"), g_teamData[team].relationships[other]);
                }
                fprintf(file, DR_STR(g_ordersDumpRelationsNewline, "\n"));
            }

            fprintf(file, DR_STR(g_ordersDumpLineOfSightHeading, "\nTeam line of sight:\n"));
            for (team = 0; team < 9; ++team) {
                for (other = 0; other < 9; ++other) {
                    fprintf(file, DR_STR(g_ordersDumpLineOfSightValueFormat, " %d"), g_teamData[team].lineOfSight[other]);
                }
                fprintf(file, DR_STR(g_ordersDumpLineOfSightNewline, "\n"));
            }

            fprintf(file, DR_STR(g_ordersDumpSeeResourceHeading, "\nTeam see resource:\n"));
            for (team = 0; team < 9; ++team) {
                for (other = 0; other < 9; ++other) {
                    fprintf(file, DR_STR(g_ordersDumpSeeResourceValueFormat, " %d"), g_teamData[team].seeResource[other]);
                }
                fprintf(file, DR_STR(g_ordersDumpSeeResourceNewline, "\n"));
            }

            fprintf(file, DR_STR(g_ordersDumpResourcesHeading, "\nTeam resources:\n"));
            for (team = 0; team < 9; ++team) {
                for (other = 0; other < 5; ++other) {
                    fprintf(
                        file,
                        DR_STR(g_ordersDumpResourceTupleFormat, " SUP:[%d %d %d]"),
                        g_teamData[team].resources[other].supply,
                        g_teamData[team].resources[other].used,
                        g_teamData[team].resources[other].pending);
                }
                fprintf(file, DR_STR(g_ordersDumpResourcesNewline, "\n"));
            }

            fprintf(file, DR_STR(g_ordersDumpStatsHeading, "\nTeam stats:\n"));
            for (team = 0; team < 9; ++team) {
                fprintf(
                    file,
                    DR_STR(g_ordersDumpStatsFormat, "Team:[%d] KillU:[%d] KillB:[%d] LossU:[%d] LossB:[%d] MadeU:[%d] MadeB:[%d]\n ResourcesCollected:"),
                    team,
                    g_teamData[team].killUnits,
                    g_teamData[team].killBuildings,
                    g_teamData[team].lossUnits,
                    g_teamData[team].lossBuildings,
                    g_teamData[team].madeUnits,
                    g_teamData[team].madeBuildings);
                for (other = 0; other < 5; ++other) {
                    fprintf(file, DR_STR(g_ordersDumpCollectedValueFormat, " %d"), g_teamData[team].resourcesCollected[other]);
                }
                fprintf(file, DR_STR(g_ordersDumpStatsBlankLine, "\n\n"));
            }
        }

        building = g_buildingList;
        fprintf(file, DR_STR(g_ordersDumpBuildingHeading, "\nBuilding dump\n\n"));
        while (building != NULL) {
            fprintf(
                file,
                DR_STR(g_ordersDumpBuildingFormat, " ! Build id:[%4d] team:[%d] x:[%4d] y:[%4d] hp:[%4d] ord:[%3d] type:[%s]\n"),
                building->id,
                building->team,
                building->tileX,
                building->tileY,
                building->health,
                building->order,
                building->type->name);
            building = building->nextGlobal;
        }

        fprintf(file, DR_STR(g_ordersDumpUnitHeading, "\nUnit dump\n\n"));
        UnitTeamIterator_StartAll(&unitIter);
        while ((unit = UnitTeamIterator_Next(&unitIter)) != NULL) {
            fprintf(
                file,
                DR_STR(g_ordersDumpUnitFormat, "Unit id:[%4d] team:[%d] x:[%4d] y:[%4d] hp:[%4d] type:[%s]\n"),
                unit->id,
                (int)unit->teamIndex,
                unit->x,
                unit->y,
                unit->health,
                unit->type->symbol);
        }

        g_reportFile = DR_STR(g_ordersDumpCompleteSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1326;
        Game_Report(4, DR_STR(g_ordersDumpCompleteMessage, "...List dump complete"));
        fclose(file);
    } else {
        g_reportFile = DR_STR(g_ordersDumpOpenErrorSourcePath, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1330;
        Game_Report(2, DR_STR(g_ordersDumpOpenErrorMessage, "Couldn't open list dump file"));
    }
}
