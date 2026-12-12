#include "dr_types.h"
// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA [0xa2780, 0xa2914) (404 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Unitact.c (queue symbol: provisional_sub_a2780).
// Semantic name: UnitAct_ProcessTerraform (descriptive name; original spelling unproven).
//
// Completes a terraformer unit's detonation sequence: once Unit_CompletePartOperation
// reports completion, paints a circular region of terrain corners around the unit's tile
// position using a 21-entry quarter-circle lookup table and UnitAct_SetCornerSpan,
// spawns the unit type's terraform explosion at (effectX, effectY), and destroys the unit.

#include <stddef.h>

#include "explosion.h"

struct TerraformUnitType {
    unsigned char unknown00[0xd78];
    int terraformRadius;
    int terraformTile;
    unsigned char unknownD80[0xd94 - 0xd80];
    ExplosionType *terraformExplosion;
};

struct TerraformUnit {
    TerraformUnitType *type;
    unsigned char unknown04[0x10 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[0x12c - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_1[36];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif
    int x;
    int y;
    int effectX;
    int effectY;
};

DR_I386_SIZE_CHECK(CheckTerraformRadiusOffset, offsetof(TerraformUnitType, terraformRadius) == 0xd78);
DR_I386_SIZE_CHECK(CheckTerraformTileOffset, offsetof(TerraformUnitType, terraformTile) == 0xd7c);
DR_I386_SIZE_CHECK(CheckTerraformExplosionOffset, offsetof(TerraformUnitType, terraformExplosion) == 0xd94);
DR_I386_SIZE_CHECK(CheckTerraformUnitTeamOffset, offsetof(TerraformUnit, teamIndex) == 0x10);
DR_I386_SIZE_CHECK(CheckTerraformUnitXOffset, offsetof(TerraformUnit, x) == 0x12c);
DR_I386_SIZE_CHECK(CheckTerraformUnitEffectXOffset, offsetof(TerraformUnit, effectX) == 0x134);

extern "C" {
extern const float g_unitActTerraformHalf;       // .rdata RVA 0x1b2444 (0.5f)
extern const float g_unitActTerraformTableScale; // .rdata RVA 0x1b2448 (20.0f)
int __fastcall provisional_Unitmisc_c_routine_at_0x70500(TerraformUnit *unit);
void __fastcall UnitAct_SetCornerSpan(int y, int xStart, int xEnd, int corner);
int __fastcall Explosion_Create(ExplosionId *ref, ExplosionType *type, UnitPart *part,
                                int palette, int frame, int direction,
                                int x, int y, Sprite *sprite);
void __fastcall notifyOwner(TerraformUnit *unit, int health);
}

extern "C" void __fastcall UnitAct_ProcessTerraform(TerraformUnit *unit) {
    float circleTable[21] = {
        1.0f,  1.0f,  0.99f, 0.99f, 0.98f, 0.97f, 0.95f,
        0.94f, 0.92f, 0.89f, 0.87f, 0.84f, 0.80f, 0.76f,
        0.71f, 0.66f, 0.60f, 0.53f, 0.44f, 0.31f, 0.0f
    };

    if (!provisional_Unitmisc_c_routine_at_0x70500(unit))
        return;

    int centerX = unit->x;
    int centerY = unit->y;
    int radius = unit->type->terraformRadius;
    int tile = unit->type->terraformTile;
    float floatRadius = (float)radius;

    UnitAct_SetCornerSpan(centerY, centerX - radius, centerX + radius, tile);

    for (int dy = 1; dy <= radius; ++dy) {
        int index = (int)((((float)dy - g_unitActTerraformHalf) / floatRadius) * g_unitActTerraformTableScale + g_unitActTerraformHalf);
        int halfWidth = (int)(circleTable[index] * floatRadius + g_unitActTerraformHalf);
        UnitAct_SetCornerSpan(centerY - dy, centerX - halfWidth, centerX + halfWidth, tile);
        UnitAct_SetCornerSpan(centerY + dy, centerX - halfWidth, centerX + halfWidth, tile);
    }

    ExplosionId explosion;
    Explosion_Create(&explosion, unit->type->terraformExplosion, 0,
                     unit->teamIndex, 0, 0, unit->effectX, unit->effectY, 0);
    notifyOwner(unit, 0);
}
