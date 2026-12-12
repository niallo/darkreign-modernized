#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x7db90, 0x7dcf4).
// Queue provenance: provisional_sub_7db90. Descriptive name, original unknown.
#include "unit_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include <stddef.h>

struct EndcondRegion {
    int id;
    signed int shape : 8;
    unsigned int shapeFlags : 24;
    int x1;
    int y1;
    int x2;
    int y2;
};

struct EndcondRegionCondition {
    int kind;
    int targetTeam;
    int unknown08;
    EndcondRegion *region;
};

struct UnitAreaIterator {
    alignas(8) unsigned storage[18];
};

DR_I386_SIZE_CHECK(CheckDisplayTeamOffset, offsetof(SquadMember, displayTeamForViewer) == 0x36);
DR_I386_SIZE_CHECK(CheckSpecialModeOffset, offsetof(SquadMember, specialMode) == 0x100);

extern "C" {
extern const char g_endcondValidateRegionSourceFile[];
extern const char g_endcondValidateNoRegionMessage[];
void __fastcall UnitAreaIterator_Start(UnitAreaIterator *iterator, int team, int relationshipMask,
                                       int movementType, int x1, int y1, int x2, int y2);
SquadMember *__fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator);
int __fastcall provisional_sub_6d4f0(int x, int y, unsigned radius, int team, int relationshipMask);

int __fastcall Endcond_ValidateRegionCondition(int viewerTeam, EndcondRegionCondition *condition)
{
    int found = 0;
    EndcondRegion *region = condition->region;
    if (!region) {
        g_reportFile = DR_STR(g_endcondValidateRegionSourceFile,
                              "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
        g_reportLine = 575;
        Game_Report(1, DR_STR(g_endcondValidateNoRegionMessage, "NO REGION PTR"));
        return 0;
    }

    int x1 = region->x1 / 24;
    int y1 = region->y1 / 24;
    switch (region->shape) {
    case 0: {
        int x2 = region->x2 / 24;
        int y2 = region->y2 / 24;
        for (int otherTeam = 0; otherTeam < 9 && !found; ++otherTeam) {
            UnitAreaIterator iterator;
            UnitAreaIterator_Start(&iterator, otherTeam, 0, 6, x1, y1, x2, y2);
            while (!found) {
                SquadMember *unit = UnitAreaIterator_Next(&iterator);
                if (!unit) {
                    break;
                }
                if (unit->displayTeamForViewer[viewerTeam] == condition->targetTeam &&
                    !(unit->flags & 8) && unit->specialMode != 3 && unit->field08 != 4) {
                    found = 1;
                }
            }
        }
        break;
    }
    case 1:
        if (provisional_sub_6d4f0(x1, y1, region->x2 / 24, condition->targetTeam, 0)) {
            found = 1;
        }
        break;
    }
    return found != 0;
}
}
