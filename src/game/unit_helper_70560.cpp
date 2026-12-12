// GOG 2.1.0.46 DKREIGN.EXE RVA [0x70560, 0x705de) (size 126 bytes).
// Queue symbol: provisional_sub_70560.
// Spawns an explosion effect at a unit's primary part using its current
// sprite, frame, direction, palette, and screen position.

#include "explosion.h"
#include "unit_full.h"

extern "C" {
int __fastcall UnitPart_GetSpriteFrame(UnitPart *part);
int __fastcall UnitPart_GetSpriteDirection(UnitPart *part);
int __fastcall provisional_Parts_c_routine_at_0x67770(UnitPart *part);
Sprite *__fastcall UnitPart_GetSprite(UnitPart *part);
void __fastcall UnitPart_GetPosition(UnitPart *part, ExplosionPosition *position);
int __fastcall Explosion_Create(ExplosionId *ref, ExplosionType *type, UnitPart *part,
                                int palette, int frame, int direction,
                                int x, int y, Sprite *sprite);
}

extern "C" void __fastcall Unit_CreateExplosion(Unit *unit, ExplosionType *explosionType) {
    if (explosionType) {
        int palette;
        int frame;
        int direction;
        ExplosionPosition position;
        ExplosionId explosionId;

        frame = UnitPart_GetSpriteFrame(unit->parts);
        direction = UnitPart_GetSpriteDirection(unit->parts);
        palette = provisional_Parts_c_routine_at_0x67770(unit->parts);
        Sprite *sprite = UnitPart_GetSprite(unit->parts);
        UnitPart_GetPosition(unit->parts, &position);
        Explosion_Create(&explosionId, explosionType, 0, palette, frame, direction,
                         position.x, position.y, sprite);
    }
}
