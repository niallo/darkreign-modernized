#include "state_views.h"
// LP64 override for src/unit_act_process_order4.cpp (UnitAct_ProcessOrder4, RVA 0xa20a0).
// Uses canonical LP64 SquadMember (matching port/overrides/unit_act_a1950.cpp),
// Building/BuildingType (building_full.h), UnitType (unit_type.h), TeamData (team_data.h),
// and void * message handles.

#include "building_full.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit.h"
#include "unit_id_handle.h"
#include "unit_type.h"

namespace {
struct SpyBuildId {
    Building *building;
    int id;
};
struct SpyPlanState {
    int nrplans;
    unsigned short plans[4];
};

static inline SpyBuildId *spyTargetBuildId(SquadMember *u) {
    return reinterpret_cast<SpyBuildId *>(&u->destinationX);
}
static inline int &spyOrderArg0(SquadMember *u) {
    return u->destinationX;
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
static inline int &spyEntryX(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 16);
}
static inline int &spyEntryY(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 20);
}
static inline int &spyInfiltrateTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 24);
}
static inline unsigned short &spyStealingPlanId(SquadMember *u) {
    return *reinterpret_cast<unsigned short *>(u->unknown70 + 28);
}
static inline int &spyStealTimer(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknown70 + 32);
}
static inline int &spyMorphState(SquadMember *u) {
    // i386 +0x100 -> LP64 336 (just after morphUnitType at 328..335)
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + 336);
}
static inline SpyPlanState *spyPlans(SquadMember *u) {
    // i386 +0x11c -> LP64 SquadMember::unknown110 + (0x11c - 0x110) = 356 + 12 = 368
    return reinterpret_cast<SpyPlanState *>(u->unknown110 + (0x11c - 0x110));
}
static inline int &spyExposedTimer(SquadMember *u) {
    // i386 +0x128 -> LP64 SquadMember::unknown110 + (0x128 - 0x110) = 356 + 24 = 380
    return *reinterpret_cast<int *>(u->unknown110 + (0x128 - 0x110));
}

static inline int utInfiltrateMinTime(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xe48 - 0xce8));
}
static inline int utInfiltrateMaxTime(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xe4c - 0xce8));
}
static inline int utSpyExposedDuration(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xe50 - 0xce8));
}
static inline int utUnmorphEffect2(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xf60 - 0xce8));
}
static inline int utUnmorphDuration2(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xf64 - 0xce8));
}
static inline int utUnmorphEffect3(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xf68 - 0xce8));
}
static inline int utUnmorphDuration3(const UnitType *t) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xf6c - 0xce8));
}
static inline unsigned char utTechLevel(const UnitType *t) {
    return t->unknownfa0[0xfc6 - 0xfa0];
}
static inline int btSpecialKind(const BuildingType *bt) {
    return *reinterpret_cast<const int *>(bt->unknown23a + (0x278 - 0x23a));
}
static inline UnitId *bldgInfiltrators(Building *b) {
    return b->teamUnits;
}
static inline unsigned char &bldgInfiltratedFlag(Building *b) {
    // i386 +0x150 -> Building::unknown144 + (0x150 - 0x144)
    return b->unknown144[0x150 - 0x144];
}

static inline int AbsInt(int value) {
    return value < 0 ? -value : value;
}
} // namespace

extern "C" {
Building *__fastcall BuildId_Get(SpyBuildId *ref);
int __fastcall Unit_IsStopped(SquadMember *u);
int __fastcall UnitId_IsValid(UnitId *id);
void __fastcall UnitId_Set(UnitId *id, SquadMember *u);
void __fastcall provisional_sub_a0d50(SquadMember *u);
void __fastcall Unit_RemoveFromTile(SquadMember *u);
void __fastcall provisional_Team_001dc0(int sourceTeam, int destinationTeam);
void __fastcall Units_RefreshTeamRelations(int team);
void __fastcall Build_RefreshTeamRelations(int team);
int __fastcall Random_NextLevelSeeded(int range);
int __fastcall Igievnt_HasSingleSelectedUnit(void);
int __fastcall Igievnt_IsUnitSelected(SquadMember *u);
void __fastcall Igievnt_SelectBuilding(Building *b);
void __fastcall Prereq_EnableForTeam(unsigned short prereqId, unsigned char teamIndex);
unsigned char __fastcall Prereq_IsBuilding(unsigned short prereqId);
int __fastcall Units_UnitTypeCount(void);
UnitType *__fastcall Units_GetUnitType(int index);
unsigned short *__fastcall Prereq_GetForType(unsigned short prereqId);
int __fastcall provisional_sub_6d5f0(SquadMember *u, int x, int y,
                                            int *outX, int *outY, int radius);
int __fastcall PathRequest_NextId(void);
void __fastcall Unit_RequestMove(SquadMember *u, int x, int y, int pathId);
void __fastcall Effect_PlayAt(void *msgId, int x, int y);
void __fastcall Igievnt_NotifyEvent(int eventId);
void __fastcall Gamemsg_Play(void *msgId);
void __cdecl Effect_PlayFormattedAt(void *msgId, int x, int y, ...);
int __fastcall UnitAct_ExitInfiltratedBuilding(SquadMember *u);
void __fastcall Unit_CreateExplosion(SquadMember *u, int effectId);
void __fastcall Game_Assert(int line, const char *file, const char *expr);


extern int g_viewTeam;
extern int g_gameTick;
extern int slot_34f284;

extern void *g_msgPlansBackHq;
extern void *g_msgSpyStolePlans;
extern void *g_msgSfxKlaxon;
extern void *g_msgUactSpyInfil;
extern void *g_msgUactSpyComp;

extern char g_unitActUnmorphAssertUnit[];
extern char g_unitActUnmorphSourceFile[];
extern char g_unitActAssertSpyPlans[];
extern char retail_source_path_001f6578[];

static inline void UnitAct_UnmorphInline(SquadMember *u) {
    if (!u) {
        DR_ASSERT_AT(400, g_unitActUnmorphSourceFile, g_unitActUnmorphAssertUnit, "u");
    }
    if (spyMorphState(u) == 2) {
        Unit_CreateExplosion(u, utUnmorphEffect2(u->type));
        u->order = 0x11;
        spyOrderArg0(u) = utUnmorphDuration2(u->type);
    } else if (spyMorphState(u) == 3) {
        Unit_CreateExplosion(u, utUnmorphEffect3(u->type));
        u->order = 0x11;
        spyOrderArg0(u) = utUnmorphDuration3(u->type);
    } else {
        provisional_sub_a0d50(u);
    }
    u->orderTick = g_gameTick;
}

void __fastcall UnitAct_ProcessOrder4(SquadMember *u) {
    if (!Unit_IsStopped(u)) {
        return;
    }

    switch (spyOrderSubState(u)) {
    case 0: {
        Building *b = reinterpret_cast<Building *>(BuildId_Get(spyTargetBuildId(u)));
        if (!b) {
            return;
        }
        if (spyTargetX(u) != u->x || spyTargetY(u) != u->y) {
            provisional_sub_a0d50(u);
            return;
        }
        if (!g_buildingStateAllowEnemyEnter[b->state]) {
            return;
        }
        provisional_sub_a0d50(u);
        if (UnitId_IsValid(&bldgInfiltrators(b)[u->teamIndex])) {
            return;
        }
        if (!btSpecialKind(b->type)) {
            return;
        }
        spyEntryX(u) = u->x;
        spyEntryY(u) = u->y;
        UnitId_Set(&bldgInfiltrators(b)[u->teamIndex], u);
        bldgInfiltratedFlag(b) = 0;
        Unit_RemoveFromTile(u);
        if (btSpecialKind(b->type) == 2) {
            provisional_Team_001dc0(u->teamIndex, b->team);
        }
        if (btSpecialKind(b->type) == 1) {
            ++g_teamData[u->teamIndex].values44[b->team];
            Units_RefreshTeamRelations(b->team);
            Build_RefreshTeamRelations(b->team);
        }
        u->order = 4;
        spyOrderSubState(u) = 2;
        spyInfiltrateTimer(u) =
            utInfiltrateMinTime(u->type) +
            Random_NextLevelSeeded(utInfiltrateMaxTime(u->type) - utInfiltrateMinTime(u->type));
        if (u->teamIndex == g_viewTeam && Igievnt_HasSingleSelectedUnit() &&
            Igievnt_IsUnitSelected(u)) {
            Igievnt_SelectBuilding(b);
        }
        return;
    }

    case 1: {
        Building *b = reinterpret_cast<Building *>(BuildId_Get(spyTargetBuildId(u)));
        if (!b) {
            return;
        }
        if (AbsInt(u->x - spyTargetX(u)) > 1 ||
            AbsInt(u->y - spyTargetY(u)) > 1) {
            if (spyRetryCount(u) <= 5) {
                Unit_RequestMove(u, spyTargetX(u), spyTargetY(u), PathRequest_NextId());
                spyRetryCount(u)++;
                return;
            }
            provisional_sub_a0d50(u);
            return;
        }
        if (!g_buildingStateAllowReturnPlans[b->state]) {
            return;
        }
        SpyPlanState *sp = spyPlans(u);
        for (int i = 0; i < sp->nrplans; ++i) {
            unsigned short plan = sp->plans[i];
            Prereq_EnableForTeam(plan, u->teamIndex);
            if (Prereq_IsBuilding(plan)) {
                int count = Units_UnitTypeCount();
                for (int j = 0; j < count; ++j) {
                    UnitType *ut = Units_GetUnitType(j);
                    if (utTechLevel(ut) <= slot_34f284) {
                        unsigned short *prereq = Prereq_GetForType(ut->prereqId);
                        while (*prereq != 0) {
                            if (*prereq == plan) {
                                Prereq_EnableForTeam(ut->prereqId, u->teamIndex);
                                break;
                            }
                            ++prereq;
                        }
                    }
                }
            }
        }
        sp->nrplans = 0;
        provisional_sub_a0d50(u);

        int exitX = b->tileX + b->type->assocOffsetX;
        int exitY = b->tileY + b->type->assocOffsetY + 3;
        int outX, outY;
        if (provisional_sub_6d5f0(u, exitX, exitY, &outX, &outY, 4)) {
            Unit_RequestMove(u, outX, outY, PathRequest_NextId());
        }
        if (u->teamIndex == g_viewTeam) {
            Effect_PlayAt(g_msgPlansBackHq, u->x, u->y);
            Igievnt_NotifyEvent(1);
        }
        return;
    }

    case 3: {
        if (spyStealTimer(u) > 0) {
            Building *b = reinterpret_cast<Building *>(BuildId_Get(spyTargetBuildId(u)));
            if (b && g_buildingStateAllowStealTick[b->state]) {
                spyStealTimer(u)--;
            }
        } else {
            SpyPlanState *sp = spyPlans(u);
            if (sp->nrplans >= 4) {
                DR_ASSERT_AT(1809, retail_source_path_001f6578, g_unitActAssertSpyPlans,
                             "u->spy.nrplans < UNITS_MAXSTOLEN");
            }
            sp->plans[sp->nrplans] = spyStealingPlanId(u);
            sp->nrplans++;
            spyOrderSubState(u) = 2;
            if (u->teamIndex == g_viewTeam) {
                Gamemsg_Play(g_msgSpyStolePlans);
            }
        }
        // Intentional fallthrough into case 2.
    }

    case 2: {
        Building *b = reinterpret_cast<Building *>(BuildId_Get(spyTargetBuildId(u)));
        if (b && spyInfiltrateTimer(u) <= 0) {
            if (g_buildingStateAllowSpyDetect[b->state] &&
                UnitAct_ExitInfiltratedBuilding(u)) {
                UnitAct_UnmorphInline(u);
                if (b->team == g_viewTeam) {
                    Gamemsg_Play(g_msgSfxKlaxon);
                    Effect_PlayFormattedAt(g_msgUactSpyInfil, b->tileX, b->tileY,
                                           b->type->description);
                }
                if (u->teamIndex == g_viewTeam) {
                    Gamemsg_Play(g_msgSfxKlaxon);
                    Effect_PlayFormattedAt(g_msgUactSpyComp, b->tileX, b->tileY,
                                           b->team, b->type->description);
                }
                spyExposedTimer(u) = utSpyExposedDuration(u->type);
            } else {
                spyInfiltrateTimer(u) = 10;
            }
        }
        spyInfiltrateTimer(u)--;
        return;
    }

    case 4: {
        Building *b = reinterpret_cast<Building *>(BuildId_Get(spyTargetBuildId(u)));
        if (!b) {
            return;
        }
        if (!g_buildingStateAllowSpyExit[b->state]) {
            return;
        }
        if (!UnitAct_ExitInfiltratedBuilding(u)) {
            spyInfiltrateTimer(u) = 10;
        }
        return;
    }
    }
}
}
