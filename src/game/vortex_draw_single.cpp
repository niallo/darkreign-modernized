#include "battle_camera.h"
#include <math.h>
#include "graph_draw.h"

// Reconstruction of retail routine at RVA 0x8cef0..0x8d184 (660 bytes),
// @Vortex_DrawSingle@8, belonging to D:\Dev\Projects\DarkReign\Vortex.c.
//
// Advances vortex->angle by spinRate, computes the rotated and scaled 256x256
// bounding box clipped to the 448x448 gameplay viewport (x in [0, 448),
// y in [32, 480)), converts texture coordinates and step vectors to 16.16
// fixed point, and blits the vortex sprite into the active draw bitmap via
// Vortex_BlitRotated (RVA 0xd6a50).

struct Vortex {
    void *owner;        // +0x00
    int posX;           // +0x04: world pixel X
    int posY;           // +0x08: world pixel Y
    int life;           // +0x0c: remaining ticks
    float spinRate;     // +0x10: per-frame angular increment
    float maxScale;     // +0x14: peak vortex scale
    float angle;        // +0x18: current rotation angle
    float scale;        // +0x1c: current vortex scale
};

#define VORTEX_MIN(a, b) ((a) < (b) ? (a) : (b))
#define VORTEX_MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" {
// Bound retail data (config/bindings.json):
extern int g_mapViewX;                  // RVA 0x1d3df0 (.data)
extern int g_mapViewY;                  // RVA 0x1d3df4 (.data)

// Unbound retail data (proposed bindings):
GraphBitmap g_vortexBitmap = {};      // RVA 0x318a40 (.data)
extern const double g_vortexUnitScale;  // RVA 0x1b2348 (.rdata, 1.0)
extern const double g_vortexNegHalf;    // RVA 0x1b2350 (.rdata, -127.5)
extern const double g_vortexHalf;       // RVA 0x1b2358 (.rdata, 127.5)
extern const double g_vortexFixedScale; // RVA 0x1b2360 (.rdata, 65536.0)

// Unbound retail callee (proposed binding):
extern void __cdecl Vortex_BlitRotated(
    unsigned char *dst,
    const unsigned char *src,
    int uStart,
    int vStart,
    int du,
    int dv,
    int yMin,
    int yMax,
    int xMin,
    int xMax);                          // RVA 0xd6a50 (.text)

void __fastcall Vortex_DrawSingle(Vortex *vortex, float spinRate)
{
    int screenX = vortex->posX - g_mapViewX;
    int screenY = vortex->posY - g_mapViewY + 32;

    double sinAngle = sin(vortex->angle);
    double cosAngle = cos(vortex->angle);
    double scale = vortex->scale;
    double invScale = g_vortexUnitScale / scale;

    vortex->angle += spinRate;

    double du = cosAngle * invScale;
    double dv = sinAngle * invScale;

    double halfCos = g_vortexNegHalf * cosAngle;
    double halfSin = g_vortexHalf * sinAngle;
    double rotA = halfCos + halfSin;
    double rotB = halfCos - halfSin;

    double u0 = rotA * invScale + g_vortexHalf;
    double v0 = rotB * invScale + g_vortexHalf;

    double scaledA = rotA * scale;
    double scaledB = rotB * scale;

    int corner0 = (int)(g_vortexHalf + scaledA);
    int corner1 = (int)(g_vortexHalf + scaledB);
    int corner2 = (int)(g_vortexHalf - scaledB);
    int corner3 = (int)(g_vortexHalf - scaledA);

    int xMin = VORTEX_MIN(VORTEX_MIN(corner2, corner0), VORTEX_MIN(corner1, corner3));
    xMin = VORTEX_MAX(xMin, VORTEX_MAX(-screenX, 0));

    int xMax = VORTEX_MAX(VORTEX_MAX(corner2, corner0), VORTEX_MAX(corner1, corner3));
    xMax = VORTEX_MIN(xMax, VORTEX_MIN(BattleSpanX() - screenX, 256));

    int yMin = VORTEX_MIN(VORTEX_MIN(corner1, corner0), VORTEX_MIN(corner3, corner2));
    yMin = VORTEX_MAX(yMin, VORTEX_MAX(32 - screenY, 0));

    int yMax = VORTEX_MAX(VORTEX_MAX(corner1, corner0), VORTEX_MAX(corner3, corner2));
    yMax = VORTEX_MIN(yMax, VORTEX_MIN(BattleSpan() + 32 - screenY, 256));

    if (xMax + screenX < 0 ||
        screenY + yMax < 32 ||
        xMin + screenX >= BattleSpanX() - 1 ||
        screenY + yMin >= BattleSpan() + 31 ||
        xMax <= xMin ||
        yMax <= yMin) {
        return;
    }

    int duFixed = (int)(du * g_vortexFixedScale);
    int dvFixed = (int)(dv * g_vortexFixedScale);
    int uStart = (int)(u0 * g_vortexFixedScale + (-yMin) * dvFixed);
    int vStart = (int)(v0 * g_vortexFixedScale + yMin * duFixed);

    unsigned char *srcPixels = g_vortexBitmap.pixels;
    GraphBitmap *drawBitmap = Graph_GetDrawBitmap();
    if (drawBitmap != 0) {
        unsigned char *dst = drawBitmap->pixels + drawBitmap->width * (screenY + yMin) + screenX;
        Vortex_BlitRotated(dst, srcPixels, uStart, vStart, duFixed, dvFixed, yMin, yMax, xMin, xMax);
    }
}
}
