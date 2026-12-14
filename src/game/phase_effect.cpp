#include "battle_camera.h"
// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
#include "game_error.h"
#include "graph_draw.h"
#include "team.h"
#include "unit.h"
#include "unit_type.h"

struct PhaseNode {
    int x, y;
    int unitId;
    int team;
    int large;
    PhaseNode *next;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
unsigned short *__fastcall PhaseEffect_BuildMask(int large);

void __cdecl Raster_DrawPhaseEffect(unsigned char *destination, const unsigned short *mask,
    unsigned char *scratch, int x, int y, int size, int left, int top, int right, int bottom, int pitch);

extern int g_viewTeam;
extern int g_mapViewX, g_mapViewY;

PhaseNode *g_phaseNodes = 0;
unsigned short *g_phaseSmallMask = 0;
unsigned short *g_phaseLargeMask = 0;
unsigned char *g_phaseScratch = 0;
short g_phaseLargeSize;
short g_phaseSmallSize;

extern const char g_phaseScratchFile[] = "D:\\Dev\\Projects\\DarkReign\\PhaseEff.c";
extern const char g_phaseScratchFormat[] = "phase effect temporary buffer";
extern const char g_phaseNodeFile[] = "D:\\Dev\\Projects\\DarkReign\\PhaseEff.c";
extern const char g_phaseNodeFormat[] = "phasenode";
}

extern "C" void __fastcall PhaseEffect_Initialize() {
    g_phaseNodes = 0;
    g_phaseSmallSize = 32;
    g_phaseLargeSize = 64;
    g_phaseSmallMask = PhaseEffect_BuildMask(0);
    g_phaseLargeMask = PhaseEffect_BuildMask(1);
    g_phaseScratch = static_cast<unsigned char *>(Game_Allocate(g_phaseLargeSize * g_phaseLargeSize));
    if (!g_phaseScratch) {
        g_errorFile = g_phaseScratchFile;
        g_errorLine = 46;
        Game_Error(3, g_phaseScratchFormat);
    }
}

static inline void drawNode(const PhaseNode *node) {
    int x;
    short size;
    const unsigned short *mask;
    if (node->large == 0) {
        size = g_phaseSmallSize;
        mask = g_phaseSmallMask;
    } else {
        size = g_phaseLargeSize;
        mask = g_phaseLargeMask;
    }
    short halfSize = size / 2;
    x = node->x - halfSize - g_mapViewX;
    int y = node->y - halfSize - g_mapViewY + 32;
    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    if (bitmap) {
        unsigned char *scratch = g_phaseScratch;
        Raster_DrawPhaseEffect(bitmap->pixels, mask, scratch, x, y, size, 0, 32,
                               BattleSpanX() - 1, BattleSpan() + 31, bitmap->width);
    }
}

#include <math.h>

struct PhaseBitmap {
    unsigned char shades[256];
    GraphBitmap bitmap;
};

extern "C" {
unsigned __fastcall Pcx_LoadBitmap(const char *root, const char *name, GraphBitmap *bitmap,
    int width, int height);

extern char g_graphicsPath[];
extern const char g_phaseSmallMaskName[] = "sphases.pcx";
extern const char g_phaseLargeMaskName[] = "sphaseb.pcx";
extern const char g_phaseMaskAllocationFile[] = "D:\\Dev\\Projects\\DarkReign\\PhaseEff.c";
extern const char g_phaseMaskAllocationFormat[] = "phase effect";
extern const char g_phaseMaskLoadFile[] = "D:\\Dev\\Projects\\DarkReign\\PhaseEff.c";
extern const char g_phaseMaskLoadFormat[] = "phase effect file [%s]";
extern const double g_phaseProjection = 0.4625;
extern const double g_phaseProjectionOffset = 0.5;
}

static inline void __fastcall phaseLoadMaskBitmap(GraphBitmap *bitmap, int width,
    int height, const char *name) {
    if (!Pcx_LoadBitmap(g_graphicsPath, name, bitmap, width, height)) {
        g_errorFile = g_phaseMaskLoadFile;
        g_errorLine = 238;
        Game_Error(0, g_phaseMaskLoadFormat, name);
    }
}

extern "C" unsigned short *__fastcall PhaseEffect_BuildMask(int large) {
    short size;
    const char *name;
    if (large == 0) {
        size = g_phaseSmallSize;
        name = g_phaseSmallMaskName;
    } else {
        size = g_phaseLargeSize;
        name = g_phaseLargeMaskName;
    }

    // Each output pixel stores a source index followed by a shade word.
    unsigned short *mask = static_cast<unsigned short *>(
        Game_Allocate(size * size * (2 * sizeof(unsigned short))));
    if (!mask) {
        g_errorFile = g_phaseMaskAllocationFile;
        g_errorLine = 75;
        Game_Error(3, g_phaseMaskAllocationFormat);
    }

    PhaseBitmap source;
    phaseLoadMaskBitmap(&source.bitmap, size, size, name);

    short half = size >> 1;
    double focal = half * g_phaseProjection;
    int radiusSquared = half * half;
    double limit = radiusSquared - focal * focal;

    for (unsigned short shadeIndex = 0; shadeIndex < 256; ++shadeIndex) {
        int adjustment;
        if (shadeIndex < 128)
            adjustment = (128 - shadeIndex) / 12;
        else
            adjustment = 2 * (128 - shadeIndex) / 11;
        source.shades[shadeIndex] = static_cast<unsigned char>(shadeIndex + adjustment) >> 2;
    }

    // A zero pixel reads the byte immediately after the shade table in retail.
    const unsigned char *shadeEnd =
        reinterpret_cast<const unsigned char *>(&source) + sizeof(source.shades);
    unsigned short index = 0;
    unsigned short *sample = mask;
    for (short y = -half; y < half; ++y) {
        for (short x = -half; x < half;) {
            int xSquared = x * x;
            int ySquared = y * y;
            int row = (y + half) * size + half;
            if (xSquared + ySquared >= limit) {
                *sample = index;
            } else {
                double depth = sqrt(static_cast<double>(radiusSquared - ySquared - xSquared));
                short fromY = static_cast<short>(y / depth * focal + g_phaseProjectionOffset) + half;
                short fromX = static_cast<short>(x / depth * focal + g_phaseProjectionOffset);
                *sample = fromY * size + fromX + half;
            }
            short pixelX = x++;
            ++sample;
            ++index;
            *sample++ = shadeEnd[-(source.bitmap.pixels + row)[pixelX]];
        }
    }

    Graph_FreeBitmap(&source.bitmap);
    return mask;
}

extern "C" void __fastcall PhaseEffect_LoadMaskBitmap(GraphBitmap *bitmap, int width,
    int height, const char *name) {
    phaseLoadMaskBitmap(bitmap, width, height, name);
}

static inline void drawSingleNode(const PhaseNode *node) {
    short size;
    const unsigned short *mask;
    if (node->large == 0) {
        size = g_phaseSmallSize;
        mask = g_phaseSmallMask;
    } else {
        size = g_phaseLargeSize;
        mask = g_phaseLargeMask;
    }
    short halfSize = size / 2;
    int x = node->x - halfSize - g_mapViewX;
    int y = node->y - halfSize - g_mapViewY + 32;
    GraphBitmap *bitmap = Graph_GetDrawBitmap();
    if (bitmap)
        Raster_DrawPhaseEffect(bitmap->pixels, mask, g_phaseScratch, x, y, size, 0, 32,
                               BattleSpanX() - 1, BattleSpan() + 31, bitmap->width);
}

extern "C" void __fastcall PhaseEffect_DrawNode(const PhaseNode *node) {
    drawSingleNode(node);
}

extern "C" void __fastcall PhaseEffect_Shutdown() {
    while (g_phaseNodes) {
        PhaseNode *next = g_phaseNodes->next;
        Game_FreeSlot(&g_phaseNodes);
        g_phaseNodes = next;
    }
    if (g_phaseScratch)
        Game_FreeSlot(&g_phaseScratch);
    if (g_phaseSmallMask)
        Game_FreeSlot(&g_phaseSmallMask);
    if (g_phaseLargeMask)
        Game_FreeSlot(&g_phaseLargeMask);
}

#include "phase_effect.h"

extern "C" void __fastcall PhaseEffect_DrawAll() {
    for (PhaseNode *node = g_phaseNodes; node; node = node->next) {
        if (g_viewTeam == node->team || Team_HasMutualRelationship(node->team, g_viewTeam, 4)) {
            drawNode(node);
        }
    }
}

extern "C" void __fastcall PhaseEffect_AddUnit(const SquadMember *unit) {
    PhaseNode *node = static_cast<PhaseNode *>(Game_Allocate(sizeof(PhaseNode)));
    if (node) {
        node->next = g_phaseNodes;
        g_phaseNodes = node;
        node->unitId = unit->id;
        node->team = unit->teamIndex;
        node->large = (unit->type->flags & 0x400) == 0;
        node->x = unit->x * 24;
        node->y = unit->y * 24;
    } else {
        g_errorFile = g_phaseNodeFile;
        g_errorLine = 202;
        Game_Error(3, g_phaseNodeFormat);
    }
}

extern "C" void __fastcall PhaseEffect_RemoveUnit(int unitId) {
    if (g_phaseNodes) {
        PhaseNode *node = g_phaseNodes;
        PhaseNode *previous = node;
        if (node->unitId == unitId) {
            g_phaseNodes = node->next;
            Game_FreeSlot(&previous);
            return;
        }
        while (node && node->unitId != unitId) {
            previous = node;
            node = node->next;
        }
        if (node) {
            previous->next = node->next;
            Game_FreeSlot(&node);
        }
    }
}
