// LP64 override for src/tfbuild_parse_action_overlay.cpp (Tfbuild_ParseActionOverlay).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "retail_strings.h"
#include "tfparse.h"

enum {
    BUILDACTION_MAX = 5
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);
int __fastcall OverlayType_FindIndex(const char *name);

extern char g_tfbuildActionOverlayTypeMinCond[];
extern char g_tfbuildActionOverlaySourcePath1854[];
extern char g_tfbuildActionOverlayTypeMaxCond[];
extern char g_tfbuildActionOverlaySourcePath1855[];
extern char g_tfbuildActionOverlayExpectedToken[];
extern char g_tfbuildActionOverlayExpectedType[];
}

extern "C" unsigned __fastcall Tfbuild_ParseActionOverlay(
    BuildingType *building, TextReader *reader, int type) {
    char token[64];
    int overlayIndex;

    if (type < 0) {
        DR_ASSERT_FILE_AT(
            1854,
            g_tfbuildActionOverlaySourcePath1854,
            "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c",
            g_tfbuildActionOverlayTypeMinCond,
            "type>=0");
    }
    if (type >= BUILDACTION_MAX) {
        DR_ASSERT_FILE_AT(
            1855,
            g_tfbuildActionOverlaySourcePath1855,
            "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c",
            g_tfbuildActionOverlayTypeMaxCond,
            "type<BUILDACTION_MAX");
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildActionOverlayExpectedToken, ""),
            token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    overlayIndex = OverlayType_FindIndex(token);
    if (overlayIndex == -1) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfbuildActionOverlayExpectedType, ""),
            "OverlayType");
        return 0;
    }

    building->actionIndicators[type] = overlayIndex;
    return 1;
}
