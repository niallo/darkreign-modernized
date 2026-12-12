// LP64 override for src/recovered_cd510.cpp (provisional_sub_cd510).
// Uses canonical Building from building_full.h instead of 32-bit View_cd510.
#include "building_full.h"
#include "team_data.h"
#include "unit_id.h"

extern "C" {
extern const char condition_cd510_1fba48[], file_cd510_1fba4c[];
extern int g_viewTeam;
extern TeamData g_teamData[9];
void __fastcall Game_Assert(int, const char *, const char *);
unsigned char __fastcall Team_HasMutualRelationship(int, int, int);
void __fastcall Ovl_SetPaletteMode(Overlay *, unsigned, unsigned);
SquadMember *__fastcall UnitId_GetUnit(UnitId *);
void __fastcall Unit_RefreshMotion(SquadMember *);
}

static inline void overlays_cd510(Building *b, unsigned mode, unsigned palette) {
    if (b->primaryOverlay) Ovl_SetPaletteMode(b->primaryOverlay, mode, palette);
    if (b->secondaryOverlay) Ovl_SetPaletteMode(b->secondaryOverlay, mode, palette);
    if (b->animOverlay) Ovl_SetPaletteMode(b->animOverlay, mode, palette);
    if (b->statusOverlay && reinterpret_cast<uintptr_t>(b->statusOverlay) != ~static_cast<uintptr_t>(0) &&
        reinterpret_cast<uintptr_t>(b->statusOverlay) != 0xffffffffu) {
        Ovl_SetPaletteMode(b->statusOverlay, mode, palette);
    }
}

extern "C" void __fastcall provisional_sub_cd510(Building *b) {
    if (!b) Game_Assert(6453, file_cd510_1fba4c, condition_cd510_1fba48);
    if (Team_HasMutualRelationship(b->team, g_viewTeam, 4)) {
        switch (b->state) {
        case 9: case 10: overlays_cd510(b, 1, 10); break;
        default: overlays_cd510(b, 0, g_teamData[b->team].palette); break;
        }
    } else {
        overlays_cd510(b, 0, g_teamData[b->team].palette);
    }
    UnitId *attached = b->attachedUnits;
    for (int slot = 0; slot < 4; ++slot) {
        SquadMember *unit = UnitId_GetUnit(&attached[slot]);
        if (unit) Unit_RefreshMotion(unit);
    }
    SquadMember *unit = UnitId_GetUnit(&b->attachedUnits[4]);
    if (unit) Unit_RefreshMotion(unit);
}
