// Reconstruction of UnitAct_OrderMorph from Unitact.c (lines 327-329).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa1210, 0xa12dd), 205 bytes.
// Queue / provisional symbol provenance: provisional_sub_a1210.

#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

struct ExplosionType;
struct GameMessage;

static const int TEAM_MAXTEAMS = 9;
static const int UNIT_ORDER_MORPH = 0x10;

extern "C" {
extern const char g_unitActMorphAssertUnit[];
extern const char g_unitActMorphAssertTargetType[];
extern const char g_unitActMorphAssertTargetTeam[];
extern const char g_unitActMorphUnitSourceFile[];
extern const char g_unitActMorphTargetTypeSourceFile[];
extern const char g_unitActMorphTargetTeamSourceFile[];

extern int g_viewTeam;
extern GameMessage *g_msgSfxMorph;
extern unsigned int g_gameTick;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Unit_CanMorphInto(SquadMember *u, UnitType *utypeinto);
void __fastcall Unit_CreateExplosion(SquadMember *u, ExplosionType *explosionType);
void __fastcall Effect_PlayAt(GameMessage *effect, int x, int y);
void __fastcall provisional_sub_a0d50(SquadMember *u);

void __fastcall UnitAct_OrderMorph(SquadMember *u, UnitType *utypeinto, int teaminto)
{
    if (!u) {
        DR_ASSERT_FILE_AT(
            327,
            g_unitActMorphUnitSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActMorphAssertUnit,
            "u");
    }
    if (!utypeinto) {
        DR_ASSERT_FILE_AT(
            328,
            g_unitActMorphTargetTypeSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActMorphAssertTargetType,
            "utypeinto");
    }
    if (teaminto < 0 || teaminto >= TEAM_MAXTEAMS) {
        DR_ASSERT_FILE_AT(
            329,
            g_unitActMorphTargetTeamSourceFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
            g_unitActMorphAssertTargetTeam,
            "teaminto >= 0 && teaminto < TEAM_MAXTEAMS");
    }

    if (Unit_CanMorphInto(u, utypeinto)) {
        Unit_CreateExplosion(u, u->type->morphUnitExplosion);
        if ((int)u->teamIndex == g_viewTeam) {
            Effect_PlayAt(g_msgSfxMorph, u->x, u->y);
        }
        u->order = UNIT_ORDER_MORPH;
        u->moveRequest = u->type->morphUnitValue;
        u->disguiseUnit = utypeinto;
        u->destinationY = teaminto;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
