#include "dr_types.h"
// Scoped extension proposals, not canonical shared layout changes.
// Common offsets agree with include/unit.h, unit_type.h, building_id.h,
// team_data.h. New type EMP fields also appear in src/tfunit_91030.cpp.
// The order-specific overlay replaces shared opaque/order operand storage.
#include <stddef.h>
#include "explosion.h"
struct EmpSoundSlot { unsigned char storage[16]; };
struct EmpUnitType {
    unsigned char unknown00[0xd48];
    int empRange, empDisableTime, empBlastDelay, empRefireDelay;
    EmpSoundSlot empSound;
    int empAnimSection;
    ExplosionType *empExplosion;
};
struct EmpBuildingType {
    unsigned char unknown00[0x224];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_0[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_2[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_4[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_548_5[4];
#endif
    unsigned footprint;
    unsigned char unknown228[0x27c - 0x228];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_636_3[4];
#endif
    unsigned flags;
};
struct EmpBuilding {
    EmpBuildingType *type;
    unsigned char unknown04[0x4c - 4];
    int id; // shared Building::id
    int team;
    int state; // shared Building::state
    unsigned char unknown58[0x70 - 0x58];
    int x, y;
};
struct EmpBuildId { EmpBuilding *building; int id; }; // BuildId ABI
struct EmpBuildIterator { unsigned storage[16]; }; // existing iterator ABI
struct EmpUnit {
    EmpUnitType *type;
    int id;
    unsigned char unknown08[8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[0x60 - 0x11];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_1[4];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_6[8];
#endif
    EmpBuildId target;
    int approachRetries;


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_108_2[4];
#endif
    int affectedTeam;
    unsigned char unknown70[0x12c - 0x70];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[16];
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
    int x, y;
    int effectX, effectY;
};
struct EmpTeamData {
#ifdef DR_PORT_LP64
    unsigned char unknown00[872];
    int empDisableTime, empBlastDelay, empRefireDelay;
    unsigned char unknown26c[904 - 884];
#else
    unsigned char unknown00[0x260];
    int empDisableTime, empBlastDelay, empRefireDelay;
    unsigned char unknown26c[8];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(EmpTeamData) == 904, "EmpTeamData LP64 stride");
#endif
#if !defined(EMP_HOST_TEST) && !defined(DR_PORT_LP64)
#define EMP_OFFSET(TYPE, FIELD, OFFSET) typedef char check_##TYPE##_##FIELD[offsetof(TYPE, FIELD) == OFFSET ? 1 : -1]
EMP_OFFSET(EmpUnit, teamIndex, 0x10);
EMP_OFFSET(EmpUnit, target, 0x60);
EMP_OFFSET(EmpUnit, approachRetries, 0x68);
EMP_OFFSET(EmpUnit, affectedTeam, 0x6c);
EMP_OFFSET(EmpUnit, x, 0x12c);
EMP_OFFSET(EmpUnit, effectX, 0x134);
EMP_OFFSET(EmpUnitType, empRange, 0xd48);
EMP_OFFSET(EmpUnitType, empExplosion, 0xd6c);
EMP_OFFSET(EmpBuildingType, footprint, 0x224);
EMP_OFFSET(EmpBuildingType, flags, 0x27c);
EMP_OFFSET(EmpBuilding, team, 0x50);
EMP_OFFSET(EmpBuilding, x, 0x70);
EMP_OFFSET(EmpTeamData, empDisableTime, 0x260);
EMP_OFFSET(EmpTeamData, empRefireDelay, 0x268);
DR_I386_SIZE_CHECK(check_team_stride, sizeof(EmpTeamData) == 0x274);
#endif
