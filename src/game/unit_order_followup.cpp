// LP64 override for src/unit_order_followup.cpp (provisional_sub_a0d50 / Unit_FollowUpOrderOrIdle, RVA 0xa0d50).
// Uses canonical LP64 Building::team, SquadMember, and g_drLp64UnitSrcDst instead of raw i386 offsets.

#include "unit.h"
#include "unit_type.h"
#include <string.h>

struct DrLp64SrcDstPair {
    void *srcDef;
    void *dstDef;
    int resource;
};

struct SavedOrderState { int first, second, third; };

static inline void *buildingTypePtr(void *b) {
    void *p = 0;
    memcpy(&p, b, sizeof(p));
    return p;
}

static inline int buildingTeamField(void *b) {
    int t = 0;
    // Building::team is at LP64 offset 152 (building_full.h)
    memcpy(&t, reinterpret_cast<const unsigned char *>(b) + 152, sizeof(t));
    return t;
}

static inline SavedOrderState &orderState(SquadMember *unit) {
    return *reinterpret_cast<SavedOrderState *>(reinterpret_cast<char *>(unit) + 272);
}

static inline SavedOrderState &savedOrderState(SquadMember *unit) {
    return *reinterpret_cast<SavedOrderState *>(reinterpret_cast<char *>(unit) + 284);
}

extern "C" {
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
extern unsigned g_gameTick;
void __fastcall Part_RestartDefaultAnim(UnitPart *part);
void __fastcall Unit_ResetIdleAnimTimer(SquadMember *unit);
void *__fastcall Building_FindAtTile(int x, int y);
int __fastcall provisional_Unitmisc_c_routine_at_0x6eef0(SquadMember *unit, void *target);

void __fastcall provisional_sub_a0d50(SquadMember *unit) {
    if (!(unit->flags & 0x10))
        Part_RestartDefaultAnim(unit->parts);
    if (unit->type->flags & 0x40000000)
        Unit_ResetIdleAnimTimer(unit);
    int tid = unit->type->index;
    if (tid >= 0 && tid < 256 && g_drLp64UnitSrcDst[tid][0].srcDef != 0 && unit->order) {
        void *target = Building_FindAtTile(unit->x, unit->y);
        if (target) {
            int tTeam = buildingTeamField(target);
            if (unit->teamIndex == tTeam || tTeam >= 8) {
                void *tType = buildingTypePtr(target);
                for (int i = 0; i < 20; ++i) {
                    if (!g_drLp64UnitSrcDst[tid][i].srcDef && !g_drLp64UnitSrcDst[tid][i].dstDef)
                        break;
                    if ((g_drLp64UnitSrcDst[tid][i].srcDef == tType ||
                         g_drLp64UnitSrcDst[tid][i].dstDef == tType) &&
                        provisional_Unitmisc_c_routine_at_0x6eef0(unit, target))
                        return;
                }
            }
        }
    }
    unit->order = 0;
    unit->orderTick = g_gameTick;
    orderState(unit) = savedOrderState(unit);
}
}
