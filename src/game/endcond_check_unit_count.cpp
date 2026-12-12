// LP64 override for src/endcond_check_unit_count.cpp (Endcond_CheckUnitCount).
// Uses canonical UnitType from unit_type.h instead of hardcoded 32-bit 0xfa2 offset.
#include "game_report.h"
#include "retail_strings.h"
#include "unit_type.h"

struct EndcondUnit {
    UnitType *type;
};

struct UnitTeamIterator {
    unsigned storage[16];
};

struct EndcondUnitCountCondition {
    unsigned char unknown00[0x0c];
    const char *unitTypeName;
    int cachedTypeId;
    int minimumCount;
};

extern "C" {
extern const char g_endcondUnitCountSourceFile[];
extern const char g_endcondUnknownUnitTypeFormat[];

unsigned short __fastcall Prereq_FindTypeId(const char *name);
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *iterator, int team, int relationshipMask, int movementType);
EndcondUnit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);

int __fastcall Endcond_CheckUnitCount(int team, EndcondUnitCountCondition *condition)
{
    UnitTeamIterator iterator;
    EndcondUnit *unit;
    int count = 0;

    if (condition->cachedTypeId == 0) {
        condition->cachedTypeId = Prereq_FindTypeId(condition->unitTypeName);
        if (condition->cachedTypeId == 0) {
            g_reportFile = DR_STR(g_endcondUnitCountSourceFile, "D:\\Dev\\Projects\\DarkReign\\Endcond.c");
            g_reportLine = 899;
            Game_Report(1, DR_STR(g_endcondUnknownUnitTypeFormat, "No such unit type [%s]"), condition->unitTypeName);
            condition->cachedTypeId = -1;
        }
    }

    if (condition->cachedTypeId != -1) {
        UnitTeamIterator_Start(&iterator, team, 0, 6);
        while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
            if (unit->type && unit->type->prereqId == condition->cachedTypeId) {
                count++;
            }
        }
        if (count >= condition->minimumCount) {
            return 1;
        }
    }
    return 0;
}
}
