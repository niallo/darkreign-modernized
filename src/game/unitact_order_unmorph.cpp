// Reconstruction of UnitAct_OrderUnmorph from Unitact.c (line 400).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa1390, 0xa1422), 146 bytes.
// Queue / provisional symbol provenance: provisional_sub_a1390.
// Compiler profile: vc42-squad.

#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"
#include <cstddef>

struct ExplosionType;

#ifdef DR_PORT_LP64
// Match the definition parser (tfunit_91030.cpp) and unit_state.h.
static_assert(offsetof(UnitType, morphUnitExplosion) == 3968);
static_assert(offsetof(UnitType, morphOverlayExplosion) == 3984);
static_assert(offsetof(SquadMember, specialMode) == 336);
#endif

static const int UNIT_ORDER_UNMORPH = 0x11;

extern "C" {
extern const char g_unitActUnmorphAssertUnit[];  // RVA 0x1f621c ("u")
extern const char g_unitActUnmorphSourceFile[];  // RVA 0x1f6220 ("D:\\Dev\\Projects\\DarkReign\\Unitact.c")
extern unsigned int g_gameTick;                  // RVA 0x3275bc

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Unit_CreateExplosion(SquadMember *u, ExplosionType *explosionType);
void __fastcall provisional_sub_a0d50(SquadMember *u);

void __fastcall UnitAct_OrderUnmorph(SquadMember *u)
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
        Unit_CreateExplosion(u, u->type->morphUnitExplosion);
        u->order = UNIT_ORDER_UNMORPH;
        u->destinationX = u->type->morphUnitValue;
    } else if (u->specialMode == 3) {
        Unit_CreateExplosion(u, u->type->morphOverlayExplosion);
        u->order = UNIT_ORDER_UNMORPH;
        u->destinationX = u->type->morphOverlayValue;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
