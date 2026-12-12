#include "dr_types.h"
/*
 * Recovery lane DRAIN-4673346a-6340: retail RVAs [0x6340, 0x6500).
 *   0x6340 (32 B)  provisional_sub_6340 -> Unit_IsOrderTargeting
 *   0x6360 (224 B) provisional_sub_6360 -> PathSearch_CanShareTileWithOccupant
 *   0x6440 (192 B) provisional_sub_6440 -> PathSearch_CanShareTileWithOccupantSimple
 * Names are inferred from behaviour; field meanings beyond offsets are provisional.
 * Callees reuse existing claims: Unit_AtTile@12 (0x6cc50), UnitId_GetUnit@4
 * (0x26100), Team_GetRelationship@8 (0x1a20), 0x41690 routine.
 */

struct PathUnitType {
    unsigned char pad0[0xef0];
    int crushPower;      // +0xef0
    int crushResistance; // +0xef4
};

struct PathUnit {
    const PathUnitType *type; // +0x00
    unsigned char pad04[0x08];
    int level;                // +0x0c (map layer passed to Unit_AtTile)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamId;     // +0x10
    unsigned char pad11[0x47];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_5[8];
#endif
    int orderKind;            // +0x58
    unsigned char pad5c[0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_7[8];
#endif
    int orderArg;             // +0x60


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_100_2[4];
#endif
    int orderRef[1];          // +0x64 (unit id handle)
    unsigned char pad68[0x120];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_3[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_6[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_8[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_9[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_392_11[8];
#endif
    int state;                // +0x188 (value 1 => always passable)
    unsigned char pad18c[0x30];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_444_4[4];
#endif
    int group;                // +0x1bc
};

extern "C" {
int __fastcall Team_GetRelationship(int teamA, int teamB);
PathUnit *__fastcall UnitId_GetUnit(int *unitId);
PathUnit *__fastcall Unit_AtTile(int level, int x, int y);
int __fastcall provisional_Unitmove_c_routine_at_0x41690(PathUnit *self, PathUnit *other); // existing claim 0x41690; name still provisional
}

extern "C" int __fastcall Unit_IsOrderTargeting(PathUnit *unit, PathUnit *target) {
    if (unit->orderKind == 10 && unit->orderArg == (dr_iptr)target)
        return 1;
    return 0;
}

extern "C" int __fastcall PathSearch_CanShareTileWithOccupant(PathUnit *self, int x, int y) {
    PathUnit *other = Unit_AtTile(self->level, x, y);
    if (!other)
        return 1;
    if (other->state != 1 &&
        !(other->group && self->group == other->group)) {
        if (self->orderKind == 1 && self->orderArg == 2 &&
            UnitId_GetUnit(self->orderRef) == other)
            return 1;
        if ((other->type->crushResistance <= self->type->crushPower &&
             Team_GetRelationship(self->teamId, other->teamId) == 1) ||
            (self->orderKind == 10 && self->orderArg == (dr_iptr)other) ||
            provisional_Unitmove_c_routine_at_0x41690(self, other))
            return 1;
        return 0;
    }
    return 1;
}

extern "C" int __fastcall PathSearch_CanShareTileWithOccupantSimple(PathUnit *self, int x, int y) {
    PathUnit *other = Unit_AtTile(self->level, x, y);
    if (!other)
        return 1;
    if (self == other)
        return 1;
    if (self->orderKind == 1 && self->orderArg == 2 &&
        UnitId_GetUnit(self->orderRef) == other)
        return 1;
    if ((self->type->crushPower >= other->type->crushResistance &&
         Team_GetRelationship(self->teamId, other->teamId) == 1) ||
        (self->orderKind == 10 && self->orderArg == (dr_iptr)other) ||
        provisional_Unitmove_c_routine_at_0x41690(self, other))
        return 1;
    return 0;
}
