#include "unit_part.h"
#include "explosion.h"

// Provisional name and interpretation, GOG 2.1.0.46 DKREIGN.EXE RVA 0x67ac0.
// Shared views follow the retained Parts/Expl evidence; original TU extent unknown.
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall UnitPart_GetPosition(UnitPart *, ExplosionPosition *);
void __fastcall SortDisplay_SetPosition(SortDisplayElement *, int, int);
extern const char partsCondition392[], partsFile392[];
extern const char partsCondition393[], partsFile393[];
void __fastcall provisional_sub_67ac0(UnitPart *part) {
    if (!part) Game_Assert(392, partsFile392, partsCondition392);
    if (!part->display) Game_Assert(393, partsFile393, partsCondition393);
    ExplosionPosition pos;
    UnitPart_GetPosition(part, &pos);
    SortDisplay_SetPosition(part->display, pos.x, pos.y);
}
}
