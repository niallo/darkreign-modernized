#include <cstddef>
#include "state_views.h"
// Provisional reconstruction of Unitmisc.c routine at RVA 0x6f210 (1702 bytes)
// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded build/game.pe SHA-256
// c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
//
// Calling convention: free __fastcall taking (unit in ECX, building in EDX),
// plain RET (0 bytes stack cleanup), returning int (0 = in-progress / continue
// docking, 1 = transfer phase finished). Caller at RVA 0xa535c passes unit in
// ECX and building in EDX and tests EAX != 0.
//
// All field and type names below are provisional and express only observed
// offsets in the decoded retail binary.

#include "building_full.h"
#include "unit_part.h"

struct UnitResourceSpec {
    int maxLoad;     // +0x00 (+0xca8 + slot * 12)
    int loadRate;    // +0x04 (+0xcac + slot * 12)
    int unloadRate;  // +0x08 (+0xcb0 + slot * 12)
};

struct UnitType6f210 {
#ifdef DR_PORT_LP64
    unsigned char unknown00[0xca8 + 16]; // arm64: resources at 3256 (flags at 3316)
#else
    unsigned char unknown00[0xca8];
#endif
    UnitResourceSpec resources[5]; // +0xca8..+0xce3
#ifdef DR_PORT_LP64
    unsigned char unknownCE4[3996 - 3316];
#else
    unsigned char unknownCE4[0x28c];
#endif
    int loadFacing;   // +0xf70
    int loadAnim;     // +0xf74
    int unloadFacing; // +0xf78
    int unloadAnim;   // +0xf7c
};

#ifdef DR_PORT_LP64
// The definition parser and transfer logic must agree on the animation fields.
static_assert(offsetof(UnitType6f210, loadFacing) == 3996);
#endif

typedef UnitPart UnitPart6f210;

struct TrailNode6f210 {
    unsigned char unknown00[0x10];
    TrailNode6f210 *field10; // +0x10 (next)
};

struct TrailHeader6f210 {
    TrailNode6f210 *head; // +0x00
    TrailNode6f210 *field04; // +0x08 (tail)
};

struct Unit6f210 {
    UnitType6f210 *type;   // +0x00
    unsigned char unknown04[0x0c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char team;    // +0x10
    unsigned char unknown11[0x07];
    unsigned int flags;    // +0x18 (bit 0x10: transfer anim started)
    unsigned char unknown1C[0x24];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_64_1[4];
#endif
    int cargo[5];          // +0x40..+0x53
    TrailHeader6f210 *trail; // +0x54

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_7[8];
#endif
    int order1Type;        // +0x58
    unsigned char unknown5C[0x10];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_2[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_9[8];
#endif
    int order1Field6c;     // +0x6c


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_3[4];
#endif
    int order1Field70;     // +0x70
    unsigned char unknown74[0x1c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_10[8];
#endif
    int order2Type;        // +0x90
    unsigned char unknown94[0x10];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_164_4[4];
#endif
    int order2FieldA4;     // +0xa4

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_168_5[4];
#endif
    int order2FieldA8;     // +0xa8
    unsigned char unknownAC[0x16c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_6[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_8[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_11[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_12[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_13[16];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix5_536[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_14[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_15[8];
#endif
    UnitPart6f210 *parts;  // +0x218
};

typedef Building Building6f210;

extern "C" {
extern const char assertStartUnit[];  // RVA 0x1e6bc8 ("u")
extern const char assertStartFile[];  // RVA 0x1e6bcc ("D:\\Dev\\Projects\\DarkReign\\Unitmisc.c")
extern const char assertReadyUnit[];  // RVA 0x1e6bf4 ("u")
extern const char assertReadyFile[];  // RVA 0x1e6bf8 ("D:\\Dev\\Projects\\DarkReign\\Unitmisc.c")
extern const char clearOrderUnit[];  // RVA 0x1e5ec0 ("u")
extern const char assertClearFile[];  // RVA 0x1e5ec4 ("D:\\Dev\\Projects\\DarkReign\\Unitmisc.c")

// Missing binding #2: RVA 0x317a4a (addend 0), indexed byte table by building->index54.

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Anim_Start(UnitPart6f210 *part, int anim, int speed, int mode);
int __fastcall UnitPart_GetAnimationStatus(UnitPart6f210 *part);
int __fastcall UnitPart_IsIdle(UnitPart6f210 *part);
// Missing binding #1: RVA 0x68830, __fastcall(part, facing), plain RET.
void __fastcall Parts_SetTurnTarget(UnitPart6f210 *part, int facing);
void __fastcall Build_AdjustResource(Building6f210 *building, int slot, int delta, int account);
void __fastcall provisional_sub_56590(TrailHeader6f210 *trail);
void __fastcall provisional_sub_a0e40(Unit6f210 *unit);
}

static inline void startPartsAnim(Unit6f210 *unit, int anim) {
    if (!unit)
        Game_Assert(2751, assertStartFile, assertStartUnit);
    for (UnitPart6f210 *part = unit->parts; part; part = part->next) {
        Anim_Start(part, anim, 0x10000, 2);
    }
}

static inline int partsAnimReady(Unit6f210 *unit) {
    if (!unit)
        Game_Assert(2769, assertReadyFile, assertReadyUnit);
    for (UnitPart6f210 *part = unit->parts; part; part = part->next) {
        if (!UnitPart_GetAnimationStatus(part))
            return 0;
    }
    return 1;
}

static inline int prepareFacingAndAnim(Unit6f210 *unit, int facing, int anim) {
    if (facing != -1) {
        if (static_cast<int>(unit->parts->direction >> 16) != facing) {
            if (UnitPart_IsIdle(unit->parts)) {
                Parts_SetTurnTarget(unit->parts, facing);
            }
            return 0;
        }
        if (!(unit->flags & 0x10)) {
            startPartsAnim(unit, anim);
            unit->flags |= 0x10;
        }
        if (!partsAnimReady(unit)) {
            return 0;
        }
        unit->flags &= ~0x10;
    }
    return 1;
}

extern "C" int __fastcall provisional_Unitmisc_c_routine_at_0x6f210(
    Unit6f210 *unit, Building6f210 *building) {
    unsigned char buildingFullFlag = 0;
    int carriedSlot = 0;

    for (; carriedSlot < 5; ++carriedSlot) {
        if (unit->cargo[carriedSlot] > 0)
            break;
    }

    if (carriedSlot == 5) {
        for (int i = 0; i < 5; ++i) {
            if (unit->type->resources[i].maxLoad > 0 &&
                building->type->resources[i].rateFlag > 0 &&
                building->resources[i].amount > 0) {
                if (!prepareFacingAndAnim(unit, unit->type->loadFacing, unit->type->loadAnim))
                    return 0;

                int delta = unit->type->resources[i].maxLoad - unit->cargo[i];
                if (delta >= building->resources[i].amount)
                    delta = building->resources[i].amount;
                if (delta >= unit->type->resources[i].loadRate)
                    delta = unit->type->resources[i].loadRate;
                if (delta <= 0)
                    delta = 0;

                Build_AdjustResource(building, i, -delta, 0);
                unit->cargo[i] += delta;
                if (unit->type->resources[i].maxLoad != unit->cargo[i])
                    return 0;
            }
        }
    } else if (building->type->resources[carriedSlot].rateFlag > 0) {
        if (building->resources[carriedSlot].amount <= 0)
            return 0;

        if (!prepareFacingAndAnim(unit, unit->type->loadFacing, unit->type->loadAnim))
            return 0;

        int delta = unit->type->resources[carriedSlot].maxLoad - unit->cargo[carriedSlot];
        if (delta >= building->resources[carriedSlot].amount)
            delta = building->resources[carriedSlot].amount;
        if (delta >= unit->type->resources[carriedSlot].loadRate)
            delta = unit->type->resources[carriedSlot].loadRate;
        if (delta <= 0)
            delta = 0;

        Build_AdjustResource(building, carriedSlot, -delta, 0);
        unit->cargo[carriedSlot] += delta;
        if (unit->type->resources[carriedSlot].maxLoad != unit->cargo[carriedSlot])
            return 0;
    } else {
        int maxStorage = building->type->resources[carriedSlot].unknown08[0];
        int curAmount = building->resources[carriedSlot].amount;

        if (curAmount < maxStorage && static_cast<int>(unit->team) == building->team) {
            if (!prepareFacingAndAnim(unit, unit->type->unloadFacing, unit->type->unloadAnim))
                return 0;

            int delta;
            if (building->flags & 1) {
                delta = building->type->resources[carriedSlot].unknown08[0] -
                        building->resources[carriedSlot].amount;
                if (delta >= unit->cargo[carriedSlot])
                    delta = unit->cargo[carriedSlot];
                if (delta >= unit->type->resources[carriedSlot].unloadRate)
                    delta = unit->type->resources[carriedSlot].unloadRate;
                if (delta <= 0)
                    delta = 0;
            } else {
                delta = 0;
            }

            Build_AdjustResource(building, carriedSlot, delta, 1);
            unit->cargo[carriedSlot] -= delta;
            if (building->type->resources[carriedSlot].unknown08[0] ==
                building->resources[carriedSlot].amount) {
                buildingFullFlag = 1;
            } else if (unit->cargo[carriedSlot] != 0) {
                return 0;
            }
        } else if (maxStorage > 0 && curAmount >= maxStorage &&
                   static_cast<int>(unit->team) == building->team) {
            buildingFullFlag = 1;
        } else {
            int canLoadAny = 0;
            for (int j = 0; j < 5 && !canLoadAny; ++j) {
                if (unit->type->resources[j].maxLoad > 0 &&
                    building->type->resources[j].rateFlag > 0 &&
                    building->resources[j].amount > 0) {
                    canLoadAny = 1;
                }
            }
            if (canLoadAny) {
                for (int j = 0; j < 5; ++j) {
                    if (unit->cargo[j] > 0)
                        unit->cargo[j] = 0;
                }
                return 0;
            }
        }
    }

    if (buildingFullFlag) {
        if (building->type->resources[carriedSlot].unknown08[1] == 0) {
            if (unit->trail->head->field10 == unit->trail->field04) {
                if (!unit)
                    Game_Assert(255, assertClearFile, clearOrderUnit);
                provisional_sub_56590(unit->trail);
                if (unit->order1Type == 9) {
                    unit->order1Field6c = 0;
                    unit->order1Field70 = 0;
                }
                if (unit->order2Type == 9) {
                    unit->order2FieldA4 = 0;
                    unit->order2FieldA8 = 0;
                }
                provisional_sub_a0e40(unit);
                return 0;
            }
        } else {
            if (unit->cargo[carriedSlot] > 0) {
                if (provisional_flag_317a4a[building->state] != 0 ||
                    unit->trail->head->field10 == unit->trail->field04) {
                    return 0;
                }
            }
        }
    }

    return 1;
}
