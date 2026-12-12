// LP64 override for src/unit_set_part_record.cpp (provisional_sub_41c60).
// Uses canonical LP64 SquadMember (unit_state.h), UnitPart (unit_part.h),
// PartDrawInfo (unit_part_draw.h), and OverlayType (overlay_type.h).
#include "overlay_type.h"
#include "unit_part.h"
#include "unit_part_draw.h"
#include "unit_state.h"

extern "C" {
extern char condition_unit41c60[], file_unit41c60[], condition_type41c60[], file_type41c60[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall UnitPart_SetDrawInfo(UnitPart *, PartDrawInfo *);
void __fastcall UnitPart_Hide(UnitPart *);

void __fastcall provisional_sub_41c60(SquadMember *unit, OverlayType *type) {
    if (!unit) Game_Assert(1711, file_unit41c60, condition_unit41c60);
    if (!type) Game_Assert(1712, file_type41c60, condition_type41c60);
    PartDrawInfo record;
    record.sprite = reinterpret_cast<Sprite *>(type->unknown154[2]);
    record.frame = -1;
    record.animation = -1;
    record.extra = -1;
    UnitPart *node = unit->parts;
    UnitPart_SetDrawInfo(node, &record);
    for (node = node->next; node; node = node->next) UnitPart_Hide(node);
    unit->specialMode = 3;
}
}
