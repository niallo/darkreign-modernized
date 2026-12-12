// Port LP64 override for src/recovery_4c610.cpp (Aibuild_StartIdleFactoryProduction).
// Uses canonical LP64 BuildingType (prereqId @ 632, flags @ 700),
// Building (state @ 156, aiAccount/aiCost @ 1128/1132 after MapgridBuildingLinks),
// and UnitType cost @ 440.
#include <stddef.h>
#include "retail_strings.h"
#include "building_full.h"
#include "unit_type.h"

struct AiBuildState {
    int team;
};

struct BuildTeamIterator {
    alignas(8) unsigned char opaque[0x80];
};

static inline unsigned short unitTypeCost(const UnitType *ut) {
    return *reinterpret_cast<const unsigned short *>(reinterpret_cast<const unsigned char *>(ut) + 440);
}

static inline int &buildingAiAccount(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 512);
}

static inline int &buildingAiCost(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 516);
}

extern "C" {
extern const char text_1d8070[];
extern const char text_1d8080[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int team, int filter);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iter);
int __fastcall Aibuild_EvaluatePlan(
    AiBuildState *state, int producerPrereq, int flag, int *outAccount, int *outX, int *outY);
UnitType *__fastcall Prereq_GetUnitType(int prereqId);
void __fastcall Build_StartUnitProduction(Building *building, UnitType *unitType);

void __fastcall Aibuild_StartIdleFactoryProduction(AiBuildState *state)
{
    BuildTeamIterator iter;
    Building *building;
    int account;
    int unusedCoord;

    BuildTeamIterator_Start(&iter, state->team, 0);
    while ((building = BuildTeamIterator_Next(&iter)) != 0) {
        BuildingType *type = building->type;
        if ((type->flags & 0x40) == 0) {
            continue;
        }
        if (building->state != 0) {
            continue;
        }
        int prereqId = Aibuild_EvaluatePlan(
            state, type->prereqId, 0, &account, &unusedCoord, &unusedCoord);
        if (prereqId == 0) {
            continue;
        }
        UnitType *unit_type_ptr = Prereq_GetUnitType(prereqId);
        if (!unit_type_ptr) {
            DR_ASSERT_FILE_AT(
                2617,
                text_1d8080,
                "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
                text_1d8070,
                "unit_type_ptr");
        }
        buildingAiAccount(building) = account;
        buildingAiCost(building) = unitTypeCost(unit_type_ptr);
        Build_StartUnitProduction(building, unit_type_ptr);
    }
}
}
