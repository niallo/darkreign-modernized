// Reconstruction of Unitact_DisguiseAsOverlayType from Unitact.c (lines 365-366).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa12e0, 0xa138b), 171 bytes.
// Queue symbol: @Unitact_DisguiseAsOverlayType@8.

#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

struct ExplosionType;
struct GameMessage;
struct OverlayType;

static const int UNIT_ORDER_DISGUISE = 0x0f;

extern "C" {
extern const char g_unitActDisguiseAssertUnit[];
extern const char g_unitActDisguiseUnitSourceFile[];
extern const char g_unitActDisguiseAssertOverlayType[];
extern const char g_unitActDisguiseOverlayTypeSourceFile[];

extern int g_viewTeam;
GameMessage *g_msgSfxMorph = {};
extern unsigned int g_gameTick;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_CanDisguiseAsOverlay(SquadMember *u, OverlayType *otypeinto);
void __fastcall Unit_CreateExplosion(SquadMember *u, ExplosionType *explosionType);
void __fastcall Effect_PlayAt(GameMessage *effect, int x, int y);
void __fastcall provisional_sub_a0d50(SquadMember *u);

void __fastcall Unitact_DisguiseAsOverlayType(SquadMember *u, OverlayType *otypeinto)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            365,
            g_unitActDisguiseUnitSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActDisguiseAssertUnit,
            "u");
    }
    if (!otypeinto) {
        DR_ASSERT_FILE_AT(
            366,
            g_unitActDisguiseOverlayTypeSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActDisguiseAssertOverlayType,
            "otypeinto");
    }

    if (Unit_CanDisguiseAsOverlay(u, otypeinto)) {
        Unit_CreateExplosion(u, u->type->morphOverlayExplosion);
        if ((int)u->teamIndex == g_viewTeam) {
            Effect_PlayAt(g_msgSfxMorph, u->x, u->y);
        }
        u->order = UNIT_ORDER_DISGUISE;
        u->destinationY = u->type->morphOverlayValue;
        u->disguiseOverlay = otypeinto;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
