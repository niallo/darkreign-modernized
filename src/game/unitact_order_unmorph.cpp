// Reconstruction of UnitAct_OrderUnmorph from Unitact.c (line 400).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa1390, 0xa1422), 146 bytes.
// Queue / provisional symbol provenance: provisional_sub_a1390.
// Compiler profile: vc42-squad.

#include "retail_strings.h"

struct ExplosionType;

struct UnmorphUnitType {
    unsigned char reserved00[0xf60];
    ExplosionType *morphExplosion;    // +0xf60
    unsigned int morphDuration;       // +0xf64
    ExplosionType *disguiseExplosion; // +0xf68
    unsigned int disguiseDuration;    // +0xf6c
};

struct UnmorphUnit {
    UnmorphUnitType *type;            // +0x00
    unsigned char reserved04[0x58 - 0x04];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_0[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_2[8];
#endif
    int order;                        // +0x58
    unsigned int orderTick;           // +0x5c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_4[8];
#endif
    unsigned int unmorphTimer;        // +0x60
    unsigned char reserved64[0x100 - 0x64];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_256_1[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_256_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_256_5[8];
#endif
    int specialMode;                  // +0x100
};

static const int UNIT_ORDER_UNMORPH = 0x11;

extern "C" {
extern const char g_unitActUnmorphAssertUnit[];  // RVA 0x1f621c ("u")
extern const char g_unitActUnmorphSourceFile[];  // RVA 0x1f6220 ("D:\\Dev\\Projects\\DarkReign\\Unitact.c")
extern unsigned int g_gameTick;                  // RVA 0x3275bc

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_CreateExplosion(UnmorphUnit *u, ExplosionType *explosionType);
void __fastcall provisional_sub_a0d50(UnmorphUnit *u);

void __fastcall UnitAct_OrderUnmorph(UnmorphUnit *u)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            400,
            g_unitActUnmorphSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActUnmorphAssertUnit,
            "u");
    }

    if (u->specialMode == 2) {
        Unit_CreateExplosion(u, u->type->morphExplosion);
        u->order = UNIT_ORDER_UNMORPH;
        u->unmorphTimer = u->type->morphDuration;
    } else if (u->specialMode == 3) {
        Unit_CreateExplosion(u, u->type->disguiseExplosion);
        u->order = UNIT_ORDER_UNMORPH;
        u->unmorphTimer = u->type->disguiseDuration;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
