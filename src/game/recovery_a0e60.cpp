// Provenance: retail GOG 2.1.0.46 RVA 0xa0e60 (123 bytes), queue symbol provisional_sub_a0e60.
// Source file clue: D:\Dev\Projects\DarkReign\Unitact.c (lines 163-164).
// Records a unit's build/repair action target building, snapshots its position, binds its
// target building handle, and enqueues the unit on the building.

#include "retail_strings.h"

struct UnitPositionPair {
    int x;
    int y;
};

struct UnitBuildActionState {
    unsigned char unknown00[0x58];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_4[8];
#endif
    int actionParam;
    unsigned char unknown5c[0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_6[8];
#endif
    int targetBuildingId[2];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_1[8];
#endif
    UnitPositionPair savedPos;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_112_2[8];
#endif
    int actionStep;
    unsigned char unknown74[0x12c - 0x74];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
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

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_10[8];
#endif
    UnitPositionPair currentPos;
};

extern "C" {
extern char condition_1f6048[]; // retail RVA 0x1f6048: "unit"
extern char path_1f6050[];      // retail RVA 0x1f6050: "D:\\Dev\\Projects\\DarkReign\\Unitact.c"
extern char condition_1f6074[]; // retail RVA 0x1f6074: "building"
extern char path_1f6080[];      // retail RVA 0x1f6080: "D:\\Dev\\Projects\\DarkReign\\Unitact.c"

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_64070(int *handle, void *building);
void __fastcall Build_AddUnitToQueue(void *building, UnitBuildActionState *unit);

void __fastcall UnitAct_QueueBuild(UnitBuildActionState *unit, void *building, int actionParam) {
    if (!unit) {
        DR_ASSERT_AT(163, path_1f6050, condition_1f6048, "unit");
    }
    if (!building) {
        DR_ASSERT_AT(164, path_1f6080, condition_1f6074, "building");
    }

    unit->actionParam = actionParam;
    unit->actionStep = 0;
    unit->savedPos = unit->currentPos;
    provisional_sub_64070(unit->targetBuildingId, building);
    Build_AddUnitToQueue(building, unit);
}
}
