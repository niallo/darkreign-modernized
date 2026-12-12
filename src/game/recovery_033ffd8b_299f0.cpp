#include "igi_list_draw.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x299f0, 0x29e3c) (1100 bytes), Igidisp.c.
// Semantic symbol: IgiDisp_DrawBuildIcon (@IgiDisp_DrawBuildIcon@32).
// Renders a build-panel unit icon cell: draws the unit sprite with prereq/production
// remap, optional infiltrated-factory progress bar or shaded build progress overlay,
// queue count and paused/stopped status text, button frame, and hover tooltip state.

#include <stdio.h>

#include "graph_blit.h"
#include "graph_draw.h"
#include "retail_strings.h"
#include "sprite.h"
#include "team_data.h"

// LP64-aligned layouts matching UnitType (unit_type.h) and Building (building_full.h).
struct IgiUnitType {
    int unitTypeId;
#ifdef DR_PORT_LP64
    unsigned char unknown04[152 - 4];
    Sprite *iconSprite;             // UnitType::menuSprite @ 152
    unsigned char unknown98[4066 - 160];
    unsigned short prereqId;        // UnitType::prereqId @ 4066
#else
    unsigned char unknown04[0x94 - 0x04];
    Sprite *iconSprite;
    unsigned char unknown98[0xfa2 - 0x98];
    unsigned short prereqId;
#endif
};

struct IgiUnit {
    IgiUnitType *type;
#ifdef DR_PORT_LP64
    unsigned char unknown04[144 - 8];
    int buildState;
    unsigned char unknown6c[180 - 148];
    unsigned short buildPrereqId;
    unsigned char unknown86[2];
    int buildRemaining;
    int buildTotal;
#else
    unsigned char unknown04[0x68 - 0x04];
    int buildState;
    unsigned char unknown6c[0x84 - 0x6c];
    unsigned short buildPrereqId;
    unsigned char unknown86[0x88 - 0x86];
    int buildRemaining;
    int buildTotal;
#endif
};

struct IgiUnitIdSlot {
#ifdef DR_PORT_LP64
    void *ptr;
    int id;
    int pad;
#else
    unsigned char bytes[8];
#endif
};

struct IgiBuildingDef {
#ifdef DR_PORT_LP64
    unsigned char unknown00[632];
#else
    unsigned char unknown00[0x238];
#endif
    unsigned short prereqId;
};

struct IgiBuilding {
    IgiBuildingDef *def;
#ifdef DR_PORT_LP64
    unsigned char unknown04[128 - 8];
    IgiUnitType *buildUnitType;     // Building::unknown40 @ 128
    unsigned char unknown44[152 - 136];
    int team;                       // Building::team @ 152
    unsigned char unknown54[232 - 156];
    IgiUnitIdSlot teamFactoryUnitIds[9]; // Building::teamUnits @ 232 (9 * 16 = 144 -> 376)
    unsigned char unknownE0[464 - 376];
    int paused;                     // Building::unknown110 @ 464
#else
    unsigned char unknown04[0x40 - 0x04];
    IgiUnitType *buildUnitType;
    unsigned char unknown44[0x50 - 0x44];
    int team;
    unsigned char unknown54[0x98 - 0x54];
    IgiUnitIdSlot teamFactoryUnitIds[9];
    unsigned char unknownE0[0x110 - 0xe0];
    int paused;
#endif
};

extern "C" {
void *__fastcall Sprite_GetFrameData(Sprite *sprite, int frame, int index);
int __fastcall Sprite_GetWidth(Sprite *sprite);
int __fastcall Sprite_GetHeight(Sprite *sprite);
int __fastcall Sprite_GetFormat(Sprite *sprite);
IgiUnit *__fastcall UnitId_GetUnit(IgiUnitIdSlot *unitId);
int __fastcall Unit_GetBuildPrereqStatus(unsigned short prereqId, IgiUnit *unit);
unsigned char __fastcall Prereq_CanBuild(unsigned short prereqId, unsigned char team);
unsigned char __fastcall Building_CanProduceUnitType(unsigned short buildingPrereqId,
                                                     unsigned short unitPrereqId,
                                                     unsigned char team);
int __fastcall Ap_GetUnitBuildProgress(IgiBuilding *building, int unitTypeId);
void __fastcall Ap_GetUnitQueueStatus(IgiBuilding *building, int unitTypeId,
                                      int *outCount, int *outPaused);
int __fastcall Ap_HasPendingEntryWork(int unitTypeId);
IgiBuilding *__fastcall provisional_sub_37600(int team, int unitTypeId);
int __fastcall BuildQueue_GetUnitTypeCount(int unitTypeId);
void __fastcall Igidisp_DrawHorizontalBar(int x, int y, int width, int height,
                                          int value, int maxValue, int minFill,
                                          int fillColor, const GraphClipRect *clip);
void __fastcall Graph_DrawPackedSprite(GraphBitmap *bitmap, const GraphClipRect *clip,
                                       GraphDirtyGrid *dirty, int x, int y,
                                       void *pixels, int width, int height,
                                       unsigned char *remap, int format, int special);
void __fastcall Graph_BlitShadedBitmap(GraphBitmap *bitmap, const GraphClipRect *clip,
                                       GraphDirtyGrid *dirty, int x, int y,
                                       const GraphBitmap *source, int width, int height,
                                       int intensity);
void __fastcall provisional_sub_5a900(int x, int y, const char *text, int limit,
                              int fontIndex, const unsigned char *remap,
                              const GraphClipRect *clip, GraphBitmap *bitmap);
int __fastcall Mouse_IsCursorVisible();

extern unsigned char g_paletteRemaps[];
extern int g_viewTeam;
extern int g_igiActiveBuildTab;
extern IgiBuilding *g_igiSelectedBuilding;
GraphBitmap provisional_cursorBitmap = {};
extern GraphBitmap g_igiButtonFrameBitmap;
extern unsigned char g_apEnabledFlag;
extern IgiUnitType *g_igiHoveredEntry;
extern int g_igiMouseButtons;
extern unsigned char igidisp_flag_343d91;
extern unsigned char g_igiHoverActive;
extern int g_igiHoverX;
extern int g_igiHoverY;

extern const char g_igiBuildPausedSuffix[];
extern const char g_igiBuildStoppedSuffix[];
extern const char g_igiBuildEmptySuffix[];
extern const char g_igiBuildCountFmt[];
extern const char g_igiBuildPausedTag[];
extern const char g_igiBuildStoppedTag[];
extern const char g_igiBuildEmptyTag[];
extern const char g_igiBuildTagFmt[];
}

extern "C" void __fastcall IgiDisp_DrawBuildIcon(
    int unused, int x, int y, char *, void *data, int b, int c,
    const GraphClipRect *clip) {
    auto *entry = static_cast<IgiUnitType *>(data);
    char text[256];

    if (entry) {
        int inProgress = 0;
        void *pixels = Sprite_GetFrameData(entry->iconSprite, 0, 0);
        int width = Sprite_GetWidth(entry->iconSprite);
        int height = Sprite_GetHeight(entry->iconSprite);
        int format = Sprite_GetFormat(entry->iconSprite);
        int special = 0;
        unsigned char *remap = g_paletteRemaps + (g_teamData[g_viewTeam].palette << 8);

        if (g_igiActiveBuildTab == 2 && g_igiSelectedBuilding) {
            IgiUnit *unit = UnitId_GetUnit(&g_igiSelectedBuilding->teamFactoryUnitIds[g_viewTeam]);
            if (unit) {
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
        } else {
            if (!Prereq_CanBuild(entry->prereqId, (unsigned char)g_viewTeam)) {
                remap = g_paletteRemaps + 0xa00;
                special = 1;
            } else if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
                if (!Building_CanProduceUnitType(g_igiSelectedBuilding->def->prereqId,
                                                 entry->prereqId,
                                                 (unsigned char)g_igiSelectedBuilding->team)) {
                    remap = g_paletteRemaps + 0xb00;
                    special = 1;
                }
            }
            Graph_DrawPackedSprite(Graph_GetDrawBitmap(), clip, 0, x + 9, y + 2,
                                   pixels, width, height, remap, format, special);

            IgiBuilding *ownBuilding = 0;
            if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
                ownBuilding = g_igiSelectedBuilding;
            }
            int progress = Ap_GetUnitBuildProgress(ownBuilding, entry->unitTypeId);
            if (progress > 0) {
                Graph_BlitShadedBitmap(Graph_GetDrawBitmap(), clip, 0, x, y,
                                       &provisional_cursorBitmap, 64, 50, progress);
            }
            inProgress = (progress > 0);
        }

        int buildCount = 0;
        int isPaused = 0;
        int isStopped = 0;
        int isBuildingPaused = 0;

        if (g_apEnabledFlag) {
            IgiBuilding *ownBuilding = 0;
            if (g_igiSelectedBuilding && g_igiSelectedBuilding->team == g_viewTeam) {
                ownBuilding = g_igiSelectedBuilding;
            }
            Ap_GetUnitQueueStatus(ownBuilding, entry->unitTypeId, &buildCount, &isPaused);
            if (!ownBuilding) {
                isStopped = Ap_HasPendingEntryWork(entry->unitTypeId);
                IgiBuilding *primary = provisional_sub_37600(g_viewTeam, entry->unitTypeId);
                if (primary) {
                    isBuildingPaused = (primary->paused && primary->buildUnitType == entry);
                }
            } else {
                isBuildingPaused = (ownBuilding->paused && ownBuilding->buildUnitType == entry);
            }
        } else {
            buildCount = BuildQueue_GetUnitTypeCount(entry->unitTypeId);
        }

        if (inProgress) {
            buildCount++;
        }

        if (buildCount > 0 || isBuildingPaused) {
            if (buildCount) {
                sprintf(text, DR_STR(g_igiBuildCountFmt, "%d%s"), buildCount,
                        (isPaused || isBuildingPaused)
                            ? DR_STR(g_igiBuildPausedSuffix, " [P]")
                            : (isStopped ? DR_STR(g_igiBuildStoppedSuffix, " [S]")
                                         : DR_STR(g_igiBuildEmptySuffix, "")));
            } else {
                sprintf(text, DR_STR(g_igiBuildTagFmt, "%s"),
                        (isPaused || isBuildingPaused)
                            ? DR_STR(g_igiBuildPausedTag, "[P]")
                            : (isStopped ? DR_STR(g_igiBuildStoppedTag, "[S]")
                                         : DR_STR(g_igiBuildEmptyTag, "")));
            }
            provisional_sub_5a900(x + 11, y + 2, text, 0, 0, g_paletteRemaps, clip, 0);
        }
    }

    unsigned short flags = 0;
    if (Mouse_IsCursorVisible() && g_igiHoveredEntry && entry == g_igiHoveredEntry) {
        flags = (unsigned short)((g_igiMouseButtons & 1) ? 2 : 1);
        flags <<= 6;
    }
    Graph_BlitTransparent(Graph_GetDrawBitmap(), clip, 0, x, y,
                          &g_igiButtonFrameBitmap, flags, 0, 64, 50);
    if (igidisp_flag_343d91 && flags) {
        g_igiHoverX = x;
        g_igiHoverY = y;
        g_igiHoverActive = 1;
    }
}
