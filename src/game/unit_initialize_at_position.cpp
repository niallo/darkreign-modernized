// GOG 2.1.0.46 DKREIGN.EXE decoded [0x72f20, 0x730bf) (415 bytes).
// Provisional symbol: provisional_sub_72f20 (known entry binding: @callee_72f20@24).
// Source provenance: D:\Dev\Projects\DarkReign\Unitinit.c (lines 882-886 and inlined placement lines 1209-1213).
// Initializes a unit record and places it at tile coordinates (x, y), updating
// pixel coordinates, part display positions, and tile occupancy.

#include "retail_strings.h"
#include "unit_part.h"
#include "unit_type.h"

struct UnitTilePoint {
    int x;
    int y;
};

// Provisional unit layout view for fields accessed by Unit_InitializeAtPosition.
// Offsets 0x12c, 0x130, 0x134, 0x138, 0x1d0, 0x1d4, 0x1da, and 0x218 are
// directly observed in retail instructions of [0x72f20, 0x730bf).
struct UnitPlacementView {
    unsigned char unknown00[0x12c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_0[44];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_10[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_12[8];
#endif
    UnitTilePoint tilePos;
    UnitTilePoint pixelPos;
    unsigned char unknown13c[0x1d0 - 0x13c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_464_1[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_464_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_464_8[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_464_9[8];
#endif
    UnitTilePoint previousTilePos;
    unsigned char unknown1d8[2];
    unsigned char placementStateFlag;
    unsigned char unknown1db[0x218 - 0x1db];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_11[8];
#endif
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_fix6_536[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_536_13[8];
#endif
    UnitPart *parts;
};

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_initialize(UnitPlacementView *u, UnitType *type, int team, int id);
void __fastcall provisional_sub_67ac0(UnitPart *part);
void __fastcall Unit_UpdateShadowDisplay(UnitPlacementView *u);
void __fastcall Unit_AddToTile(UnitPlacementView *u);

extern int g_mapWidth;
extern int g_mapHeight;

extern const char literal_1e7384[];
extern const char literal_1e738c[];
extern const char literal_1e73b4[];
extern const char literal_1e73bc[];
extern const char literal_1e73e4[];
extern const char literal_1e73f4[];
extern const char literal_1e741c[];
extern const char literal_1e742c[];
extern const char literal_1e7454[];
extern const char literal_1e7458[];
extern const char literal_1e7868[];
extern const char literal_1e786c[];
extern const char literal_1e7894[];
extern const char literal_1e7898[];
extern const char literal_1e78c0[];
extern const char literal_1e78cc[];
extern const char literal_1e78f4[];
extern const char literal_1e78f8[];
extern const char literal_1e7920[];
extern const char literal_1e792c[];

void __fastcall Unit_InitializeAtPosition(
    UnitPlacementView *u, UnitType *type, int team, int id, int x, int y)
{
    if (!(x > 0)) {
        DR_ASSERT_FILE_AT(882, literal_1e738c, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e7384, "x > 0");
    }
    if (!(y > 0)) {
        DR_ASSERT_FILE_AT(883, literal_1e73bc, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e73b4, "y > 0");
    }
    if (!(x < g_mapWidth)) {
        DR_ASSERT_FILE_AT(884, literal_1e73f4, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e73e4, "x < mapsizex");
    }
    if (!(y < g_mapHeight)) {
        DR_ASSERT_FILE_AT(885, literal_1e742c, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e741c, "y < mapsizey");
    }
    if (!u) {
        DR_ASSERT_FILE_AT(886, literal_1e7458, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e7454, "u");
    }

    provisional_initialize(u, type, team, id);

    if (!u) {
        DR_ASSERT_FILE_AT(1209, literal_1e786c, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e7868, "u");
    }
    if (!(x > 0)) {
        DR_ASSERT_FILE_AT(1210, literal_1e7898, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e7894, "x>0");
    }
    if (!(x < g_mapWidth)) {
        DR_ASSERT_FILE_AT(1211, literal_1e78cc, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e78c0, "x<mapsizex");
    }
    if (!(y > 0)) {
        DR_ASSERT_FILE_AT(1212, literal_1e78f8, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e78f4, "y>0");
    }
    if (!(y < g_mapHeight)) {
        DR_ASSERT_FILE_AT(1213, literal_1e792c, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c", literal_1e7920, "y<mapsizey");
    }

    u->tilePos.x = x;
    u->tilePos.y = y;
    u->previousTilePos = u->tilePos;
    u->placementStateFlag = 0;
    u->pixelPos.x = u->tilePos.x * 24;
    u->pixelPos.y = u->tilePos.y * 24;

    for (UnitPart *part = u->parts; part != 0; part = part->next) {
        provisional_sub_67ac0(part);
    }

    Unit_UpdateShadowDisplay(u);
    Unit_AddToTile(u);
}

}
