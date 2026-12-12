// Reconstruction of UnitAct_OrderMorph from Unitact.c (lines 327-329).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa1210, 0xa12dd), 205 bytes.
// Queue / provisional symbol provenance: provisional_sub_a1210.

#include "retail_strings.h"

struct ExplosionType;
struct GameMessage;

struct MorphUnitType {
    unsigned char reserved00[0xf60];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_3936_0[24];
#endif
    ExplosionType *morphExplosion; // +0xf60
    unsigned int morphDuration;    // +0xf64
};

struct MorphUnit {
    MorphUnitType *type;           // +0x00
    unsigned char reserved04[0x10 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;       // +0x10
    unsigned char reserved11[0x58 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_3[8];
#endif
    int order;                     // +0x58
    unsigned int orderTick;        // +0x5c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_6[8];
#endif
    MorphUnitType *morphTargetType;// +0x60
    int morphTargetTeam;           // +0x64


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_4[4];
#endif
    unsigned int morphTimer;       // +0x68
    unsigned char reserved6c[0x12c - 0x6c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_9[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_10[8];
#endif
    int x;                         // +0x12c
    int y;                         // +0x130
};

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
int __fastcall Unit_CanMorphInto(MorphUnit *u, MorphUnitType *utypeinto);
void __fastcall Unit_CreateExplosion(MorphUnit *u, ExplosionType *explosionType);
void __fastcall Effect_PlayAt(GameMessage *effect, int x, int y);
void __fastcall provisional_sub_a0d50(MorphUnit *u);

void __fastcall UnitAct_OrderMorph(MorphUnit *u, MorphUnitType *utypeinto, int teaminto)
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
        Unit_CreateExplosion(u, u->type->morphExplosion);
        if ((int)u->teamIndex == g_viewTeam) {
            Effect_PlayAt(g_msgSfxMorph, u->x, u->y);
        }
        u->order = UNIT_ORDER_MORPH;
        u->morphTimer = u->type->morphDuration;
        u->morphTargetType = utypeinto;
        u->morphTargetTeam = teaminto;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
