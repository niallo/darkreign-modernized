// LP64 override for src/unitact_a1db0.cpp (RVA 0xa1db0, UnitAct_StartTerraform).
// Matches LP64 UnitType layout in port/overrides/tfunit_91030.cpp:
//   terraformSound at 0xd98 (3480), terraformAnimSection at 0xda8 (3496).

#include "unit.h"

struct TerraformSoundSlot {
    unsigned char raw[16];
};

struct UnitType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[0xd98];
#else
    unsigned char unknown00[0xd80];
#endif
    TerraformSoundSlot terraformSound;
    int terraformAnimSection;
};

extern "C" {
void __fastcall Unit_StopMotion(SquadMember *unit);
void __fastcall Unit_StartPartOperation(SquadMember *unit, int animSection, int mode);
int __fastcall IgiEvent_PlayPositionalSound(TerraformSoundSlot *request, int tileX, int tileY, int owner);
extern unsigned int g_gameTick;

void __fastcall UnitAct_StartTerraform(SquadMember *unit) {
    Unit_StopMotion(unit);
    unit->order = 6;
    unit->orderTick = g_gameTick;
    Unit_StartPartOperation(unit, unit->type->terraformAnimSection, 2);
    IgiEvent_PlayPositionalSound(&unit->type->terraformSound, unit->x, unit->y, unit->id);
}
}
