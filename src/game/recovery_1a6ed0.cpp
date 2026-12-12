#include "game_report.h"
#include "retail_strings.h"

/*
 * Source unit: IfTactics/TiBmpLst.cpp (RVA 0x1a6ed0, 282 bytes)
 * Provisional queue symbol: provisional_sub_1a6ed0
 *
 * Resolves the bitmap for a UI bitmap list entry from g_uiBitmapCache when
 * enabled, then validates the sub-rectangle (x, y, w, h) against the loaded
 * bitmap dimensions and non-negative origin.
 */

struct UiBitmapSurface {
    int reserved0;
    int reserved4;
    int xsize;
    int ysize;
};

struct UiBitmapCache {
    UiBitmapSurface *LoadBitmap(const char *filename);
};

extern "C" {
extern UiBitmapCache *g_uiBitmapCache;               // RVA 0x212bc4 (.data)
extern const char g_tiBmpLstFileLine84[];            // RVA 0x212c20 (.data)
extern const char g_tiBmpLstErrXBounds[];            // RVA 0x212c54 (.data)
extern const char g_tiBmpLstFileLine89[];            // RVA 0x212c70 (.data)
extern const char g_tiBmpLstErrYBounds[];            // RVA 0x212ca4 (.data)
extern const char g_tiBmpLstFileLine96[];            // RVA 0x212cc0 (.data)
extern const char g_tiBmpLstErrNegOrigin[];          // RVA 0x212cf4 (.data)
}

struct TiBmpListEntry {
    int reserved0;
    int x;
    int y;
    int w;
    int h;
    const char *name;
    int reserved18;
    int loadFromCache;
    UiBitmapSurface *bitmap;

    void LoadAndValidate();
};

void TiBmpListEntry::LoadAndValidate() {
    if (g_uiBitmapCache != 0 && this->loadFromCache != 0) {
        this->bitmap = g_uiBitmapCache->LoadBitmap(this->name);
    }

    if (this->bitmap != 0) {
        if (this->x + this->w > this->bitmap->xsize) {
            g_reportFile = DR_STR(g_tiBmpLstFileLine84, "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiBmpLst.cpp");
            g_reportLine = 84;
            Game_Report(0x80, DR_STR(g_tiBmpLstErrXBounds, "x+w > xsize (%s,%d,%d,%d)"),
                        this->name, this->x, this->w, this->bitmap->xsize);
            this->bitmap = 0;
        }
        if (this->y + this->h > this->bitmap->ysize) {
            g_reportFile = DR_STR(g_tiBmpLstFileLine89, "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiBmpLst.cpp");
            g_reportLine = 89;
            Game_Report(0x80, DR_STR(g_tiBmpLstErrYBounds, "y+h > ysize (%s,%d,%d,%d)"),
                        this->name, this->y, this->h, this->bitmap->ysize);
            this->bitmap = 0;
        }
    }

    if (this->x < 0 || this->y < 0) {
        g_reportFile = DR_STR(g_tiBmpLstFileLine96, "D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiBmpLst.cpp");
        g_reportLine = 96;
        Game_Report(0x80, DR_STR(g_tiBmpLstErrNegOrigin, "(x || y) < 0 (%s,%d,%d)"),
                    this->name, this->x, this->y);
        this->bitmap = 0;
    }
}
