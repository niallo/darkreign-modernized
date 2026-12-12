// LP64 override for src/tfbuild_read_build_animation.cpp (Tfbuild_ReadBuildAnimation).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"
#include "retail_strings.h"
#include "tfparse.h"

enum {
    BUILDANIM_MAX = 8
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);

extern const char retail_source_path_001d36ec[];
extern const char retail_source_path_001d3724[];
extern const char g_tfbuildAssertTypeNonNegative[];
extern const char g_tfbuildAssertTypeBelowMax[];
}

extern "C" unsigned __fastcall Tfbuild_ReadBuildAnimation(
    BuildingType *building, TextReader *reader, int type) {
    int spriteSection;
    char token[64];

    if (type < 0) {
        DR_ASSERT_AT(1832, retail_source_path_001d36ec, g_tfbuildAssertTypeNonNegative, "type>=0");
    }
    if (type >= BUILDANIM_MAX) {
        DR_ASSERT_AT(1833, retail_source_path_001d3724, g_tfbuildAssertTypeBelowMax, "type<BUILDANIM_MAX");
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &spriteSection)) {
        Tfparse_ReportExpected(reader, "SpriteSection", token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }
    building->animations[type] = spriteSection;
    return 1;
}
