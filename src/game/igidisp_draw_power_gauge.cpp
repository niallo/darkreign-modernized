// LP64 override for src/igidisp_draw_power_gauge.cpp (RVA 0x2b420).
// Uses canonical Building / BuildingType from building_full.h and LP64 TeamData building list head.

#include <string.h>
#include "building_full.h"
#include "graph_blit.h"
#include "igizone.h"
#include "retail_strings.h"
#include "team_data_full.h"

extern "C" {
extern unsigned char g_igiViewTeamByte;
extern int g_igiPowerGaugePeakLevel;
extern int g_igiPowerGaugePeakLimit;
extern int igi_347070;
extern int igi_347074;
extern int igi_34707c;
extern int g_igiPowerGaugeScaleStep;
extern unsigned int g_tacticsDisplayCycle;
extern GraphBitmap g_igiPowerGaugeBitmap;

extern const char g_igiAssertMaxvalPositive[];
extern const char g_igiAssertMaxvalFile[];
extern const char g_igiAssertGapsPositive[];
extern const char g_igiAssertGapsFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Graph_FillBitmapRect(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x, int y, int width, int height, int color);
void __fastcall Graph_DrawLine(GraphBitmap *bitmap, const GraphClipRect *clip,
    GraphDirtyGrid *dirtyGrid, int x1, int y1, int x2, int y2, int color);
void __fastcall Igidisp_DrawVerticalBar(int x, int y, int width, int height,
    int level, int limit, int color, const struct GraphClipRect *clip);
}

static inline int MaxInt(int a, int b) {
    return a > b ? a : b;
}

static inline void SmoothToward(int target, int &displayed) {
    if (target != displayed) {
        int delta = target - displayed;
        int step = delta >> 4;
        if (!step) {
            step = delta > 0 ? 1 : -1;
        }
        displayed += step;
    }
}

static inline void DrawGaugeTickLine(int rightX, int y, int color) {
    Graph_DrawLine(Graph_GetDrawBitmap(), 0, 0, 596, y, rightX, y, color);
}

extern "C" void __fastcall Igidisp_DrawPowerGauge() {
    int teamIndex = g_igiViewTeamByte;
    g_igiPowerGaugePeakLevel = g_igiPowerGaugePeakLimit = 0;
    Building *building = 0;
    memcpy(&building, g_teamData[teamIndex].unknownE0 + 48, sizeof(building));
    for (; building; building = building->nextTeam) {
        if (building->type && !building->type->resources[0].rateFlag) {
            g_igiPowerGaugePeakLevel = MaxInt(building->resources[0].amount, g_igiPowerGaugePeakLevel);
            g_igiPowerGaugePeakLimit = MaxInt(building->type->resources[0].unknown08[0], g_igiPowerGaugePeakLimit);
        }
    }

    SmoothToward(g_teamData[teamIndex].powerDemand, igi_347070);
    SmoothToward(g_teamData[teamIndex].powerSupply, igi_347074);
    SmoothToward(g_igiPowerGaugePeakLevel, igi_34707c);

    int scaleStep = g_igiPowerGaugeScaleStep > 0 ? g_igiPowerGaugeScaleStep : 10;
    int gaps = 5;
    int maxval = gaps * scaleStep;
    while (maxval < igi_347070 || maxval < igi_347074) {
        gaps += 5;
        maxval = gaps * scaleStep;
    }
    if (maxval <= 0) {
        DR_ASSERT_FILE_AT(2083, g_igiAssertMaxvalFile,
            "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
            g_igiAssertMaxvalPositive, "maxval > 0");
    }
    if (gaps <= 0) {
        DR_ASSERT_FILE_AT(2084, g_igiAssertGapsFile,
            "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
            g_igiAssertGapsPositive, "gaps > 0");
    }

    int barColor;
    if (igi_347070 > igi_347074) {
        barColor = (igi_347070 / 100) * 70 < igi_347074 ? 24 : 22;
    } else {
        barColor = 138;
    }

    int y = 473 - MaxInt(igi_347074 * 81 / maxval, 1);
    int frameX = 0;
    if (igi_347070 > 0 && y == 472 && barColor == 22 && g_tacticsDisplayCycle % 40 < 10) {
        frameX = 52;
    }

    Graph_BlitBitmap(Graph_GetDrawBitmap(), 0, 0, zones[39].lx, zones[39].ly,
        &g_igiPowerGaugeBitmap, frameX, 0, 52, 104);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 596, 392, 17, 81, 14);
    Graph_FillBitmapRect(Graph_GetDrawBitmap(), 0, 0, 596, y, 17, 473 - y, barColor);

    int interval = maxval / gaps;
    if (interval * 81 / maxval >= 4) {
        for (int i = 1; i < gaps; ++i) {
            y = 473 - MaxInt(i * interval * 81 / maxval, 1);
            DrawGaugeTickLine(599, y, 93);
            if (y < 472) {
                DrawGaugeTickLine(599, y + 1, 0);
            }
        }
    }

    y = 473 - MaxInt(igi_347070 * 81 / maxval, 1);
    DrawGaugeTickLine(612, y, 15);
    if (y < 472) {
        DrawGaugeTickLine(612, y + 1, 0);
    }

    Igidisp_DrawVerticalBar(624, 391, 11, 83, igi_34707c, g_igiPowerGaugePeakLimit, 26, 0);
}
