#include "state_views.h"
// LP64 override for src/unit_act_a1950.cpp (UnitAct_SetSpyOrder, RVA 0xa1950).
// Uses canonical LP64 SquadMember (unit.h), Building (building_full.h), UnitType (unit_type.h),
// and TeamData (team_data.h) instead of i386 byte offsets (preventing BuildId_Set from
// overwriting SquadMember::trail at offset 96).

#include "building_full.h"
#include "game_error.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit.h"
#include "unit_type.h"

struct SpyBuildId {
    Building *building;
    int id;
};

static inline SpyBuildId *spyTargetBuildId(SquadMember *u) {
    return reinterpret_cast<SpyBuildId *>(&u->destinationX);
}
static inline int &spyOrderSubState(SquadMember *u) {
    return *reinterpret_cast<int *>(&u->moveRequest);
}
static inline int &spyRetryCount(SquadMember *u) {
    return *reinterpret_cast<int *>(&u->field6c);
}
static inline int &spyTargetX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 8);
}
static inline int &spyTargetY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 12);
}
static inline int &spyInfiltrateTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 24);
}
static inline unsigned short &spyPrereqId(SquadMember *u) {
    return *reinterpret_cast<unsigned short *>(u->unknown70 + 28);
}
static inline int &spyStealTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 32);
}
static inline int &spyStealTimerCopy(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 36);
}

extern "C" {
extern const char g_unitActAssertBIn[];
extern const char retail_source_path_001f6414[];
extern const char retail_source_path_001f6438[];
extern const char g_unitActInvalidSpyOrderModeFmt[];
extern int g_gameTick;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
SquadMember *__fastcall Unit_FindOffMapByIdAndTeam(int unitId, int team);
void __fastcall provisional_sub_64070(SpyBuildId *ref, Building *building);
Building *__fastcall BuildId_Get(SpyBuildId *ref);
void __fastcall Build_CancelBuildingOrders(Building *building);
unsigned char __fastcall Prereq_IsBuilding(unsigned short id);
BuildingType *__fastcall Prereq_GetBuildingType(unsigned short id);
UnitType *__fastcall Prereq_GetUnitType(unsigned short id);
int __fastcall Build_FindNearestFootprintTile(BuildingType *definition, int buildingTileX, int buildingTileY,
                                              SquadMember *unit, int fromTileX, int fromTileY,
                                              int modeFlag, int team, int *outX, int *outY);
int __fastcall UnitAct_ExitInfiltratedBuilding(SquadMember *unit);
int __fastcall PathRequest_NextId(void);
void __fastcall Unit_RequestMove(SquadMember *unit, int x, int y, int pathId);
}

extern "C" void __fastcall UnitAct_SetSpyOrder(int unitId, int team, Building *b_in, int mode,
                                               unsigned short prereqId) {
    SquadMember *unit = 0;

    if (b_in == 0) {
        DR_ASSERT_AT(749, retail_source_path_001f6414, g_unitActAssertBIn, "b_in");
    }

    switch (mode) {
    case 0:
    case 1:
        unit = Unit_FindByIdAndTeam(unitId, team);
        break;
    case 3:
    case 4:
        unit = Unit_FindOffMapByIdAndTeam(unitId, team);
        break;
    case 5:
        Build_CancelBuildingOrders(b_in);
        return;
    default:
        g_errorFile = retail_source_path_001f6438;
        g_errorLine = 775;
        Game_Error(4, g_unitActInvalidSpyOrderModeFmt, mode);
        break;
    }

    if (unit == 0)
        return;

    switch (mode) {
    case 0: {
        provisional_sub_64070(spyTargetBuildId(unit), b_in);
        spyOrderSubState(unit) = mode;
        spyPrereqId(unit) = prereqId;
        unit->order = 4;
        unit->orderTick = g_gameTick;
        spyRetryCount(unit) = 0;
        Building *building = BuildId_Get(spyTargetBuildId(unit));
        if (building == 0)
            return;
        if (!Build_FindNearestFootprintTile(building->type, building->tileX, building->tileY, unit,
                                            unit->x, unit->y, 1, -1,
                                            &spyTargetX(unit), &spyTargetY(unit)))
            return;
        Unit_RequestMove(unit, spyTargetX(unit), spyTargetY(unit), PathRequest_NextId());
        return;
    }
    case 1: {
        provisional_sub_64070(spyTargetBuildId(unit), b_in);
        spyOrderSubState(unit) = mode;
        spyPrereqId(unit) = prereqId;
        unit->order = 4;
        unit->orderTick = g_gameTick;
        spyRetryCount(unit) = 0;
        Building *building = BuildId_Get(spyTargetBuildId(unit));
        if (building == 0)
            return;
        spyTargetX(unit) = building->tileX + building->type->assocOffsetX;
        spyTargetY(unit) = building->tileY + building->type->assocOffsetY;
        Unit_RequestMove(unit, spyTargetX(unit), spyTargetY(unit), PathRequest_NextId());
        return;
    }
    case 3: {
        provisional_sub_64070(spyTargetBuildId(unit), b_in);
        spyOrderSubState(unit) = mode;
        spyPrereqId(unit) = prereqId;
        unit->order = 4;
        unit->orderTick = g_gameTick;
        spyRetryCount(unit) = 0;
        int stealTime = 100;
        if (Prereq_IsBuilding(prereqId)) {
            BuildingType *type = Prereq_GetBuildingType(prereqId);
            if (type) stealTime = type->stealTime;
        }
        spyStealTimer(unit) = stealTime;
        spyStealTimerCopy(unit) = stealTime;
        return;
    }
    case 4: {
        provisional_sub_64070(spyTargetBuildId(unit), b_in);
        spyOrderSubState(unit) = mode;
        spyPrereqId(unit) = prereqId;
        unit->order = 4;
        unit->orderTick = g_gameTick;
        spyRetryCount(unit) = 0;
        Building *building = BuildId_Get(spyTargetBuildId(unit));
        if (building == 0)
            return;
        if (!g_buildingStateAllowSpyExit[building->state])
            return;
        if (UnitAct_ExitInfiltratedBuilding(unit))
            return;
        spyInfiltrateTimer(unit) = 10;
        return;
    }
    }
}
