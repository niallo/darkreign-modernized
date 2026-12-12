// GOG 2.1.0.46 DKREIGN.EXE RVA 0xcde90. Names and views provisional.
// Unknown regions describe observed offsets, not a recovered complete class.
struct Mask { const char *spriteName; short width, height; unsigned char *cells; };
struct Building {
    char unknown00[24]; char name[612 - 24];
    unsigned int unknown224:16;
    signed int width:4;
    signed int height:4;
    unsigned int unknown227:8;
    char unknown228[700 - 616]; unsigned int flags;
};
struct Unit;
struct UnitRef { Unit *unit; int id; };
struct Excluded { char unknown00[48]; UnitRef refs[4]; UnitRef last; };
#include "map_element.h"
extern "C" {
extern char *g_reportFile; extern int g_reportLine;
extern char path_1fbb7c[], path_1fbbb4[], format_1fbba0[], format_1fbbd8[];
extern char path_1fbbf0[], path_1fbc14[];
Mask *__fastcall provisional_overlay_lookup_at_16510(const char *);
int __cdecl Game_Report(int, const char *, ...);
int __fastcall Map_IsInteriorTile(int, int);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
Unit *__fastcall Unit_AtTile(int, int, int);
int __fastcall UnitId_IsValid(UnitRef *);
int __fastcall provisional_Build_c_routine_at_0xcde90(Building *b, int x, int y, unsigned char *out, Excluded *excluded)
{
    Mask *mask = provisional_overlay_lookup_at_16510(b->name);
    if (!mask) {
        g_reportFile = path_1fbb7c; g_reportLine = 0x19fb;
        Game_Report(1, format_1fbba0, b->name);
        return 0;
    }
    if (mask->width != b->width || mask->height != b->height) {
        g_reportFile = path_1fbbb4; g_reportLine = 0x1a01;
        Game_Report(1, format_1fbbd8, b->name);
        return 0;
    }
    unsigned char *p = mask->cells;
    int valid = 1;
    int outside = 0;
    for (int row = y; row < y + b->height; ++row) {
        for (int col = x; col < x + b->width; ++col) {
            if (!out && !valid) return 0;
            unsigned char code = *p; p += 2;
            unsigned char *result;
            if (out) result = (row-y)*b->width - x + out + col;
            if (!outside && !Map_IsInteriorTile(col,row)) outside = 1;
            if (code == 31) { if (out) *result = 0; }
            else if (outside) { if (out) *result = 2; }
            else if (!(b->flags & 0x100) && !(Line_MapElementAt(col,row,path_1fbbf0,0x1a35)->words[2] & 15) && code != 2) {
                valid = 0; if (out) *result = 6;
            } else if ((Line_MapElementAt(col,row,path_1fbc14,0x1a41)->words[6] & 0x3e0) != 0x3e0) {
                valid = 0; if (out) *result = 8;
            } else {
                Unit *unit = Unit_AtTile(1,col,row);
                if (excluded) {
                    if (UnitId_IsValid(&excluded->last) && excluded->last.unit == unit) unit = 0;
                    for (int i=0; unit && i<4; ++i) {
                        if (UnitId_IsValid(&excluded->refs[i]) && excluded->refs[i].unit == unit) unit = 0;
                    }
                }
                if (unit && code != 2) { valid = 0; if (out) *result = 6; }
                else if (out) *result = 1;
            }
        }
    }
    if (outside) valid = 0;
    return valid;
}
}
