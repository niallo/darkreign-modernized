#include "igi_list_draw.h"
#include "graph_blit.h"
#include "graph_draw.h"
#include "retail_strings.h"
#include "sprite.h"
#include "team_data.h"

// LP64-aligned layouts matching BuildingType (building_full.h, sizeof == 816)
// and UnitType (unit_type.h, prereqId @ 4066).
struct IgiBuildEntry {
#ifdef DR_PORT_LP64
    unsigned char unknown00[104];
    Sprite *iconSprite;             // BuildingType::destroyedOverlayImage @ 104
    unsigned char unknown50[632 - 112];
    unsigned short prereqId;        // BuildingType::prereqId @ 632
    unsigned char unknown23a[816 - 634];
#else
    unsigned char unknown00[0x4c];
    Sprite *iconSprite;
    unsigned char unknown50[0x238 - 0x50];
    unsigned short prereqId;
    unsigned char unknown23a[0x2cc - 0x23a];
#endif
};

struct IgiUnitType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[4066];
#else
    unsigned char unknown00[0xfa2];
#endif
    unsigned short prereqId;
};

struct IgiUnit {
    IgiUnitType *type;
    unsigned char unknown04[0x10 - 0x04];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;
    unsigned char unknown11[0x68 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_104_4[8];
#endif
    int buildState;
    unsigned char unknown6c[0x84 - 0x6c];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_132_2[8];
#endif
    unsigned short buildPrereqId;
    unsigned char unknown86[0x88 - 0x86];
    int buildRemaining;
    int buildTotal;
};

struct IgiUnitIdSlot {
#ifdef DR_PORT_LP64
    void *unit;
    int id;
    int pad;
#else
    unsigned char bytes[8];
#endif
};

struct IgiBuildingState {
#ifdef DR_PORT_LP64
    unsigned char unknown00[232];
#else
    unsigned char unknown00[0x98];
#endif
    IgiUnitIdSlot teamFactoryUnitIds[9];
};

extern "C" {
void *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int index);
int __fastcall Sprite_GetWidth(Sprite *sprite);
int __fastcall Sprite_GetHeight(Sprite *sprite);
int __fastcall Sprite_GetFormat(Sprite *sprite);
IgiUnit *__fastcall UnitId_GetUnit(IgiUnitIdSlot *unitId);
int __fastcall Unit_GetBuildPrereqStatus(unsigned short prereqId, IgiUnit *unit);
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, unsigned char team);
unsigned char __fastcall Building_CanProduceUnitType(unsigned short unitPrereqId,
                                              unsigned short entryPrereqId,
                                              unsigned char team);
int __fastcall Mouse_IsCursorVisible();
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Igidisp_DrawHorizontalBar(int x, int y, int width, int height,
                                      int current, int total, int arg7, int color,
                                      const GraphClipRect *clip);
void __fastcall Graph_DrawPackedSprite(GraphBitmap *bitmap, const GraphClipRect *clip,
                                       GraphDirtyGrid *dirty, int x, int y,
                                       void *pixels, int width, int height,
                                       unsigned char *remap, int format, int special);

extern unsigned char g_paletteRemaps[];
extern int g_viewTeam;
extern int g_igiActiveBuildTab;
extern int g_igiActionMode;
extern int g_igiMouseButtons;
extern unsigned short g_igiSelectedBuildingIndex;
extern IgiBuildEntry *g_gridBuildingTypes;
extern IgiBuildingState *g_igiSelectedBuilding;
extern IgiUnit *g_igiSelectedUnit;
IgiBuildEntry *g_igiHoveredEntry = {};
extern GraphBitmap g_igiButtonFrameBitmap;
extern unsigned char igidisp_flag_343d91;
extern unsigned char g_igiHoverActive;
extern int g_igiHoverX;
extern int g_igiHoverY;
extern const char retail_source_path_001d0bc0[];
extern const char igidisp_assert_firstunit[];
}

// Target: GOG 2.1.0.46 DKREIGN.EXE [0x29e40, 0x2a132) (754 bytes), Igidisp.c.
extern "C" void __fastcall IgiDisp_DrawBuildButton(
    int unused, int x, int y, char *, void *data, int b, int c,
    const GraphClipRect *clip) {
    auto *entry = static_cast<IgiBuildEntry *>(data);
    IgiBuildEntry *saved = 0;
    int special = 0;

    if (entry) {
        saved = entry;
        void *pixels = Sprite_GetFrameData(entry->iconSprite, 0, 0);
        int width = Sprite_GetWidth(entry->iconSprite);
        int height = Sprite_GetHeight(entry->iconSprite);
        int format = Sprite_GetFormat(entry->iconSprite);
        unsigned char *remap = g_paletteRemaps + (g_teamData[g_viewTeam].palette << 8);

        if (g_igiActiveBuildTab == 3) {
            if (g_igiSelectedBuilding) {
                IgiUnit *unit;
                if ((unit = UnitId_GetUnit(&g_igiSelectedBuilding->teamFactoryUnitIds[g_viewTeam])) != 0) {
                    switch (Unit_GetBuildPrereqStatus(entry->prereqId, unit)) {
                    case 0:
                        remap = g_paletteRemaps + 0xc00;
                        special = 1;
                        break;
                    case 2:
                        remap = g_paletteRemaps + 0xa00;
                        special = 1;
                        break;
                    }
                    Graph_DrawPackedSprite(Graph_GetDrawBitmap(), clip, 0, x + 9, y + 2,
                                           pixels, width, height, remap, format, special);
                    if (unit->buildState == 3 && unit->buildPrereqId == entry->prereqId) {
                        Igidisp_DrawHorizontalBar(x + 16, y + 5, 32, 5,
                                              unit->buildTotal - unit->buildRemaining,
                                              unit->buildTotal, 0, 24, clip);
                    }
                }
            }
        } else {
            if (!g_igiSelectedUnit) {
                DR_ASSERT_AT(1359, retail_source_path_001d0bc0,
                             igidisp_assert_firstunit, "igi_nfo.firstunit");
            }
            if (Prereq_CanBuild(entry->prereqId, (unsigned char)g_viewTeam)) {
                if (Building_CanProduceUnitType(g_igiSelectedUnit->type->prereqId,
                                         entry->prereqId,
                                         g_igiSelectedUnit->teamIndex)) {
                    remap = g_paletteRemaps + (g_teamData[g_viewTeam].palette << 8);
                    special = 0;
                } else {
                    remap = g_paletteRemaps + 0xb00;
                    special = 1;
                }
            } else {
                remap = g_paletteRemaps + 0xa00;
                special = 1;
            }
            Graph_DrawPackedSprite(Graph_GetDrawBitmap(), clip, 0, x + 9, y + 2,
                                   pixels, width, height, remap, format, special);
        }
    }

    unsigned short flags = 0;
    unsigned short active = 0;
    if (g_igiActionMode == 9 && saved && &g_gridBuildingTypes[g_igiSelectedBuildingIndex] == saved) {
        flags = 0x80;
    }
    if (Mouse_IsCursorVisible() && g_igiHoveredEntry && entry == g_igiHoveredEntry) {
        if (!flags) {
            flags = (unsigned short)((g_igiMouseButtons & 1) ? 2 : 1);
            flags <<= 6;
        }
        active = 1;
    }
    Graph_BlitTransparent(Graph_GetDrawBitmap(), clip, 0, x, y,
                          &g_igiButtonFrameBitmap, flags, 0, 64, 50);
    if (igidisp_flag_343d91 && active) {
        g_igiHoverX = x;
        g_igiHoverY = y;
        g_igiHoverActive = 1;
    }
}
