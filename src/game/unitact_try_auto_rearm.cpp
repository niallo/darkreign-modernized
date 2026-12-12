// Clean-room reconstruction of UnitAct_TryAutoRearm from Unitact.c.
// Target: GOG 2.1.0.46 DKREIGN.EXE RVA [0xa43d0, 0xa44ab) (219 bytes).
// Queue symbol: provisional_sub_a43d0.
// Source clue: D:\Dev\Projects\DarkReign\Unitact.c (inlined enterBuilding
// Game_Assert sites at lines 163 and 164).
#include "building_id.h"
#include "retail_strings.h"
#include "unit_type.h"

struct UnitActPosition {
    int x;
    int y;
};

struct UnitActOrder {
    int type;
    int field5c;
    union {
        BuildId building;
        struct {
            int mode;
            int field64;
        } target;
    } data;
    UnitActPosition position;
    int field70;
    int unknown74[7];
};

struct UnitActUnit {
    UnitType *type;
    int id;
    int field08;
    int moveLevel;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[0x1c - 0x11];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_28_1[4];
#endif
    BuildId container;
    unsigned char unknown24[0x58 - 0x24];
    UnitActOrder order;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_144_6[8];
#endif
    UnitActOrder previousOrder;
    unsigned char unknownc8[0x12c - 0xc8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_9[8];
#endif
    UnitActPosition position;
};

extern "C" {
extern const char condition_1f6048[];
extern const char path_1f6050[];
extern const char condition_1f6074[];
extern const char path_1f6080[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_64070(BuildId *ref, Building *building);
int __fastcall Unit_SumPartWeaponCounters(UnitActUnit *unit);
int __fastcall Unit_SumPartWeaponField(UnitActUnit *unit);
Building *__fastcall Build_FindRearmBuilding(int team, unsigned char flag, int x, int y);
void __fastcall Build_AddUnitToQueue(Building *building, UnitActUnit *unit);
}

static inline void enterRearmBuilding(UnitActUnit *unit, Building *building, int order)
{
    if (!unit)
        DR_ASSERT_FILE_AT(163, path_1f6050, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          condition_1f6048, "unit");
    if (!building)
        DR_ASSERT_FILE_AT(164, path_1f6080, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          condition_1f6074, "building");
    unit->order.type = order;
    unit->order.position = unit->position;
    unit->order.field70 = 0;
    provisional_sub_64070(&unit->order.data.building, building);
    Build_AddUnitToQueue(building, unit);
}

extern "C" int __fastcall UnitAct_TryAutoRearm(UnitActUnit *unit)
{
    if (Unit_SumPartWeaponCounters(unit) == 0 &&
        Unit_SumPartWeaponField(unit) != 0 &&
        !(unit->type->flags & 0x400000)) {
        Building *building = Build_FindRearmBuilding(
            unit->teamIndex,
            unit->field08 == 0,
            unit->position.x,
            unit->position.y);
        if (building) {
            if (!BuildId_Get(&unit->container))
                enterRearmBuilding(unit, building, 14);
            return 1;
        }
    }

    return 0;
}
