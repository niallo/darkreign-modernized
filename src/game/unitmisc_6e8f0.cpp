// LP64 override for src/unitmisc_6e8f0.cpp (provisional_ConvertUnit, RVA 0x6e8f0).
// Uses canonical LP64 SquadMember (unit.h), cargoList at offset 976 (matching
// recovery_d1d6a960_lane09.cpp), UnitType (unit_type.h), and UnitPart (unit_part.h).

#include "game_report.h"
#include "part_type.h"
#include "unit.h"
#include "unit_part.h"
#include "unit_type.h"
#include "unitlist.h"
#include "unitlist_layout.h"
#include <string.h>

struct UnitVec3 {
    int x;
    int y;
    int z;
};

struct UnitListIterator {
    unsigned char raw[0x40];
};

struct PartWeaponState {
    int state;
    int nextFireTick;
};

static inline UnitList *unitHoldList(SquadMember *u) {
    return reinterpret_cast<UnitList *>(reinterpret_cast<unsigned char *>(u) + 976);
}
static inline UnitVec3 &unitSavedC8(SquadMember *u) {
    return *reinterpret_cast<UnitVec3 *>(u->unknownc8);
}
static inline UnitVec3 &unitSavedD4(SquadMember *u) {
    return *reinterpret_cast<UnitVec3 *>(u->unknownc8 + 12);
}
static inline int &unitFieldEC(SquadMember *u) {
    return *reinterpret_cast<int *>(u->unknowne4 + (0xec - 0xe4));
}
static inline unsigned char utHoldSize(const UnitType *t) {
    return t->unknown1a0[0x1ac - 0x1a0];
}
static inline unsigned char utHoldCapacity(const UnitType *t) {
    return t->unknown1af[0];
}
static inline unsigned char utMaxHoldSize(const UnitType *t) {
    return t->unknown1af[1];
}
static inline int utFieldEE8(const UnitType *t) {
    // tfunit_91030.cpp: chargeWeaponTime (i386 +0xee8) -> LP64 +16 after emp/terraform ptrs.
    return *reinterpret_cast<const int *>(t->unknownce8 + (0xee8 - 0xce8) + 16);
}
static inline PartWeaponState *partWeaponState(UnitPart *p) {
    return reinterpret_cast<PartWeaponState *>(p->unknown84 + 4);
}
static inline SquadMember *partOwner(UnitPart *p) {
    return reinterpret_cast<SquadMember *>(p->owner);
}

extern "C" {
extern int g_gameTick;

extern const char condition_1e6578[];
extern const char file_1e657c[];
extern const char condition_1e65a4[];
extern const char file_1e65a8[];
extern const char file_1e65d0[];
extern const char message_1e65f8[];
extern const char condition_1e6490[];
extern const char file_1e6498[];
extern const char condition_1e64c0[];
extern const char file_1e64c4[];
extern const char condition_1e6970[];
extern const char file_1e6974[];
extern const char file_1e699c[];
extern const char message_1e69c4[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __fastcall UnitList_AppendList(UnitList *dest, const UnitList *source);
void __fastcall provisional_ListInsert(UnitList *list, void *value, unsigned id, int group);
void __fastcall provisional_sub_67b20(UnitPart *part);
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, const UnitList *list);
SquadMember *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);
SquadMember *__fastcall Unit_AtTile(int level, int x, int y);
int __fastcall provisional_sub_6d5f0(SquadMember *unit, int x, int y,
                                     int *outX, int *outY, int radius);
int __fastcall Unit_SumCargoWeight(SquadMember *unit);
void __fastcall provisional_Unitinit_c_routine_at_0x72ee0(
    SquadMember *unit, UnitType *type, int team, int id);
void __fastcall Unit_InitializeAtPosition(SquadMember *unit, UnitType *type, int team, int id, int x, int y);
void __fastcall Unit_Destroy(SquadMember *unit);
void __fastcall Unit_ReleaseWithoutDestroy(SquadMember *unit);
void __fastcall Unit_SetTilePosition(SquadMember *unit, int x, int y);
void __fastcall Unit_AddToTile(SquadMember *unit);
void __fastcall Unit_RemoveFromTile(SquadMember *unit);
void __fastcall Igievnt_ReplaceUnit(int oldId, SquadMember *unit);
}

static inline int unitHoldSize(SquadMember *unit) {
    int total = (int)utHoldSize(unit->type);
    UnitList *hl = unitHoldList(unit);
    if ((int)UnitList_GetCount(hl) > 0) {
        UnitListIterator iter;
        provisional_sub_6b7d0(&iter, hl);
        SquadMember *sub;
        while ((sub = provisional_Iterate_06b7e0(&iter)) != 0) {
            total += Unit_SumCargoWeight(sub);
        }
    }
    return total;
}

static inline void unitAddToHold(SquadMember *holder, SquadMember *unit) {
    if (!holder)
        Game_Assert(1299, file_1e6498, condition_1e6490);
    if (!unit)
        Game_Assert(1300, file_1e64c4, condition_1e64c0);
    if (unit->flags & 2)
        Unit_RemoveFromTile(unit);
    provisional_ListInsert(unitHoldList(holder), unit,
                           (unsigned)unit->id, (int)unit->teamIndex);
}

static inline void unitEjectFromHold(SquadMember *unit, int x, int y) {
    if (!unit)
        Game_Assert(2618, file_1e6974, condition_1e6970);
    if (!(unit->flags & 2)) {
        int outX, outY;
        if (provisional_sub_6d5f0(unit, x, y, &outX, &outY, 5)) {
            Unit_SetTilePosition(unit, outX, outY);
            Unit_AddToTile(unit);
        } else {
            Unit_Destroy(unit);
        }
    } else {
        g_reportFile = file_1e699c;
        g_reportLine = 2635;
        Game_Report(2, message_1e69c4, unit->id);
    }
}

extern "C" SquadMember *__fastcall provisional_ConvertUnit(
    SquadMember *u, UnitType *ut, int keepId) {
    if (!u)
        Game_Assert(1547, file_1e657c, condition_1e6578);
    if (!ut)
        Game_Assert(1548, file_1e65a8, condition_1e65a4);

    UnitList *hl = unitHoldList(u);
    UnitList savedHold;
    UnitList_Init(&savedHold);
    if (UnitList_GetCount(hl)) {
        UnitList_AppendList(&savedHold, hl);
        UnitList_Reset(hl);
    }

    int onMap = (int)((u->flags & 2) != 0);
    unsigned savedDir = 0;
    if (onMap) {
        if (u->moveLevel != ut->moveLevel) {
            if (Unit_AtTile(ut->moveLevel, u->x, u->y)) {
                g_reportFile = file_1e65d0;
                g_reportLine = 1566;
                Game_Report(2, message_1e65f8);
                UnitList_Reset(&savedHold);
                return 0;
            }
        }
        savedDir = u->parts->direction;
    }

    int healthRatio = (u->health << 8) / u->type->maxHealth;
    UnitVec3 savedC8 = unitSavedC8(u);
    UnitVec3 savedD4 = unitSavedD4(u);
    int team = (int)u->teamIndex;
    int savedX = u->x;
    int savedY = u->y;
    int oldId = u->id;
    int newId = keepId ? oldId : -1;

    Unit_ReleaseWithoutDestroy(u);

    if (onMap) {
        Unit_InitializeAtPosition(u, ut, team, newId, savedX, savedY);
        for (UnitPart *part = u->parts; part != 0; part = part->next) {
            part->direction = savedDir;
            provisional_sub_67b20(part);
            PartWeaponState *ws = partWeaponState(part);
            SquadMember *owner = partOwner(part);
            for (int i = 0; i < part->type->weaponCount; ++i) {
                if ((owner->type->flags & 0x400000) && ws[i].state == 1) {
                    ws[i].state = 0;
                    owner->flags |= 0x20;
                    unitFieldEC(owner) = utFieldEE8(owner->type);
                }
                ws[i].nextFireTick =
                    part->type->weapons[i].weapon->firingInterval + g_gameTick;
            }
        }
    } else {
        provisional_Unitinit_c_routine_at_0x72ee0(u, ut, team, newId);
    }

    UnitListIterator iter;
    provisional_sub_6b7d0(&iter, &savedHold);
    SquadMember *held;
    while ((held = provisional_Iterate_06b7e0(&iter)) != 0) {
        if ((int)UnitList_GetCount(hl) < (int)utHoldCapacity(u->type) &&
            (int)utMaxHoldSize(u->type) >= unitHoldSize(held)) {
            unitAddToHold(u, held);
        } else {
            unitEjectFromHold(held, u->x, u->y);
        }
    }

    UnitList_Reset(&savedHold);

    u->health = (u->type->maxHealth * healthRatio + 0x80) >> 8;
    unitSavedC8(u) = savedC8;
    unitSavedD4(u) = savedD4;

    Igievnt_ReplaceUnit(oldId, u);
    return u;
}
