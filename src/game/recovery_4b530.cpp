// Port LP64 override for src/recovery_4b530.cpp (AIBuild_CostOfObject).
// Uses canonical LP64 UnitType cost @ 440 (i386 +0x1a8 + 16) and
// BuildingType::cost @ 388 (building_full.h).
#include "retail_strings.h"
#include "building_full.h"
#include "unit_type.h"

static inline unsigned short unitTypeCost(const UnitType *ut) {
    // UnitType::maxHealth is at LP64 428 (i386 +0x19c); cost is i386 +0x1a8 -> LP64 440.
    return *reinterpret_cast<const unsigned short *>(reinterpret_cast<const unsigned char *>(ut) + 440);
}

extern "C" {
unsigned char __fastcall Prereq_IsUnitType(int objectId);
unsigned char __fastcall Prereq_IsBuilding(int objectId);
UnitType *__fastcall Prereq_GetUnitType(int objectId);
BuildingType *__fastcall Prereq_GetBuildingType(int objectId);
void __cdecl Game_Report(int level, const char *fmt, ...);

extern const char *g_reportFile;
extern int g_reportLine;
extern char aibuildPath1624[];
extern char aibuildUnknownCost[];

int __fastcall AIBuild_CostOfObject(int objectId) {
    int cost;
    if (Prereq_IsUnitType(objectId)) {
        cost = unitTypeCost(Prereq_GetUnitType(objectId));
    } else if (Prereq_IsBuilding(objectId)) {
        cost = Prereq_GetBuildingType(objectId)->cost;
    } else {
        cost = 1000000000;
        g_reportFile = DR_STR(aibuildPath1624, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 1624;
        Game_Report(1, DR_STR(aibuildUnknownCost, "AIBuild_CostOfObject (%d) - input is not a building or unit\n"), objectId);
    }
    return cost;
}
}
