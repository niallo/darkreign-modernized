#include "unit_part.h"
#include "unit_part_draw.h"
#include "sortdisp.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall Sprite_GetRotationCount(const Sprite *);
int __fastcall Direction_ToSpriteRotation(unsigned, int);
extern const char partsDirectionCondition402[], partsDirectionFile402[];
extern const char g_partGetDirectionCondition[], g_partGetDirectionFile[];
extern const char g_partGetDirectionSpriteCondition[], g_partGetDirectionSpriteFile[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x67b20. Original name unknown.
// The caller supplies a Parts-associated pointer in ECX. The raw-storage
// draw view follows the shared partial layout and is verified under VC4.2.
extern "C" void __fastcall provisional_sub_67b20(UnitPart *part) {
    if (!part)
        Game_Assert(402, partsDirectionFile402, partsDirectionCondition402);
    if (!part)
        Game_Assert(276, g_partGetDirectionFile, g_partGetDirectionCondition);
    if (!partDrawView(part).draw.sprite)
        Game_Assert(277, g_partGetDirectionSpriteFile, g_partGetDirectionSpriteCondition);
    int count = Sprite_GetRotationCount(partDrawView(part).draw.sprite);
    int rotation = Direction_ToSpriteRotation(part->direction, count);
    SortDisplay_SetDirection(part->display, rotation);
}
