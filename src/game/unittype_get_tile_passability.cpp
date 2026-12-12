#include "unit_type.h"
#include "map_element.h"
#include "region_effects.h"
#include "game_report.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_ReportStack();
int __fastcall Map_IsInteriorTile(int x, int y);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
extern const char g_tilePassabilityTypeCondition[];
extern const char g_tilePassabilityAssertFile[];
extern const char g_tilePassabilityRangeFile[];
extern const char g_tilePassabilityRangeFormat[];
extern const char g_tilePassabilityLookupFile[];
}

// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x6cfa0, formerly
// provisional_sub_6cfa0. Diagnostic candidate only: NOT verified behavioral.
// Shared UnitType::effects and EffectRecord::speed own the accessed storage.
// EffectType versus EffectRecord identity still requires parent reconciliation.
extern "C" int __fastcall UnitType_GetTilePassability(UnitType *type, int x,
    int y, int *speed, int *maxSlope) {
    unsigned int terrainState; // Retail reads uninitialized [ebp-4] at RVA 0x6d08f.
    if (!type)
        DR_ASSERT_AT(417, g_tilePassabilityAssertFile,
            g_tilePassabilityTypeCondition, "ut");
    if (!Map_IsInteriorTile(x, y)) {
        g_reportFile = DR_STR(g_tilePassabilityRangeFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c");
        g_reportLine = 421;
        Game_Report(1, DR_STR(g_tilePassabilityRangeFormat, "Range error %d %d"), x, y);
        Game_ReportStack();
        if (maxSlope) *maxSlope = 1;
        if (speed) *speed = 100;
        return 100;
    }
    EffectRecord *effects = reinterpret_cast<EffectRecord *>(type->effects);
    if (!effects) {
        if (maxSlope) *maxSlope = 1;
        if (speed) *speed = 100;
        return 100;
    }
    MapElement *tile = Line_MapElementAt(x, y,
        DR_STR(g_tilePassabilityLookupFile, "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c"), 435);
    unsigned int variant = (unsigned short)((tile->words[6] & 0x3e0) >> 5);
    unsigned int terrain;
    if (variant != 31) {
        terrain = 16;
    } else {
        terrain = tile->words[2] & 15;
        // Do not repair this to tile->words or zero: there is no such store
        // in retail. Compiler-specific undefined behavior is a closure blocker.
        variant = (terrainState & 0x1c0000) >> 18;
    }
    // The shared owner exposes 288 bytes at +0x40; observed slope table starts
    // at +0xd0, i.e. 144 bytes into that storage. Indexing is unsigned byte.
    if (maxSlope) *maxSlope = effects->speed[144 + terrain * 8 + variant];
    if (speed) *speed = effects->speed[terrain * 8 + variant];
    return effects->speed[terrain * 8 + variant];
}
