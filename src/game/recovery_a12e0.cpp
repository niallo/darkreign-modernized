// Reconstruction of Unitact_DisguiseAsOverlayType from Unitact.c (lines 365-366).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0xa12e0, 0xa138b), 171 bytes.
// Queue symbol: @Unitact_DisguiseAsOverlayType@8.

#include "retail_strings.h"

struct ExplosionType;
struct GameMessage;
struct OverlayType;

struct DisguiseUnitType {
    unsigned char reserved00[0xf68];
    ExplosionType *disguiseExplosion; // +0xf68
    unsigned int disguiseDuration;    // +0xf6c
};

struct DisguiseUnit {
    DisguiseUnitType *type;           // +0x00
    unsigned char reserved04[0x10 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;          // +0x10
    unsigned char reserved11[0x58 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_1[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_88_3[8];
#endif
    int order;                        // +0x58
    unsigned int orderTick;           // +0x5c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_96_5[8];
#endif
    OverlayType *disguiseOverlayType; // +0x60
    unsigned int disguiseTimer;       // +0x64
    unsigned char reserved68[0x12c - 0x68];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[20];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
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
    int x;                            // +0x12c
    int y;                            // +0x130
};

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
int __fastcall Unit_CanDisguiseAsOverlay(DisguiseUnit *u, OverlayType *otypeinto);
void __fastcall Unit_CreateExplosion(DisguiseUnit *u, ExplosionType *explosionType);
void __fastcall Effect_PlayAt(GameMessage *effect, int x, int y);
void __fastcall provisional_sub_a0d50(DisguiseUnit *u);

void __fastcall Unitact_DisguiseAsOverlayType(DisguiseUnit *u, OverlayType *otypeinto)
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
        Unit_CreateExplosion(u, u->type->disguiseExplosion);
        if ((int)u->teamIndex == g_viewTeam) {
            Effect_PlayAt(g_msgSfxMorph, u->x, u->y);
        }
        u->order = UNIT_ORDER_DISGUISE;
        u->disguiseTimer = u->type->disguiseDuration;
        u->disguiseOverlayType = otypeinto;
    } else {
        provisional_sub_a0d50(u);
    }

    u->orderTick = g_gameTick;
}
}
