// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xaa6b0, 0xaa7be).
// Descriptive name, not proven original spelling. ECX is a FILE* argument.
#include <stdio.h>
#include "retail_strings.h"

struct ScenarioBuildingType {
    unsigned char unknown00[0x88];
    char name[0xf0];               // +0x88
    int maxHealth;                 // +0x178
};

struct ScenarioBuilding {
    ScenarioBuildingType *type;    // +0x00
    unsigned char unknown04[0x48];
    int id;                        // +0x4c
    int team;                      // +0x50
    unsigned char unknown54[0x14];
    int health;                    // +0x68
    int healthDirty;               // +0x6c
    int tileX;                     // +0x70
    int tileY;                     // +0x74
    unsigned char unknown78[0xdc];
    ScenarioBuilding *nextGlobal;  // +0x154
};

extern "C" {
extern ScenarioBuilding *g_buildingList; // RVA 0x31792c
extern const char g_tfscenBuildingHeader[];             // RVA 0x1f82b4
extern const char g_tfscenBuildingTeamHeader[];         // RVA 0x1f82d8
extern const char g_tfscenBuildingDefaultTeamCommand[]; // RVA 0x1f82f8
extern const char g_tfscenBuildingDefaultTeamFormat[];  // RVA 0x1f8308
extern const char g_tfscenBuildingDummyScript[];        // RVA 0x1f8314
extern const char g_tfscenAddBuildingCommand[];         // RVA 0x1f8320
extern const char g_tfscenBuildingFormat[];             // RVA 0x1f8330
extern const char g_tfscenDamagedBuildingDummyScript[]; // RVA 0x1f8344
extern const char g_tfscenAddDamagedBuildingCommand[];  // RVA 0x1f8350
extern const char g_tfscenDamagedBuildingFormat[];      // RVA 0x1f8368
}

extern "C" int __fastcall Tfscen_WriteBuildingDeclarations(FILE *stream) {
    fprintf(stream, DR_STR(g_tfscenBuildingHeader, ";\n; *** Building Declarations\n;\n"));
    for (int team = 0; team < 9; ++team) {
        int teamHeaderWritten = 0;
        for (ScenarioBuilding *building = g_buildingList; building; building = building->nextGlobal) {
            if (building->team == team) {
                if (!teamHeaderWritten) {
                    fprintf(stream, DR_STR(g_tfscenBuildingTeamHeader, ";\n; Buildings for Team %d\n;\n"), team);
                    fprintf(stream, DR_STR(g_tfscenBuildingDefaultTeamFormat, "%s(%d)\n\n"),
                            DR_STR(g_tfscenBuildingDefaultTeamCommand, "SetDefaultTeam"), team);
                    teamHeaderWritten = 1;
                }
                int maxHealth = building->type->maxHealth;
                if (maxHealth == building->health) {
                    fprintf(stream, DR_STR(g_tfscenBuildingFormat, "%s(%d %s %d %d %s)\n"),
                            DR_STR(g_tfscenAddBuildingCommand, "AddBuildingAt"),
                            building->id,
                            building->type->name,
                            building->tileX,
                            building->tileY,
                            DR_STR(g_tfscenBuildingDummyScript, "dummy_msc"));
                } else {
                    // Pinned VC4.2 multiplication wraps as the retail SHL/LEA sequence;
                    // signed IDIV retains retail divide-by-zero and overflow faults.
                    fprintf(stream, DR_STR(g_tfscenDamagedBuildingFormat, "%s(%d %s %d %d %s %d)\n"),
                            DR_STR(g_tfscenAddDamagedBuildingCommand, "AddDamagedBuildingAt"),
                            building->id,
                            building->type->name,
                            building->tileX,
                            building->tileY,
                            DR_STR(g_tfscenDamagedBuildingDummyScript, "dummy_msc"),
                            (building->health * 100) / maxHealth);
                }
            }
        }
    }
    return 1;
}
