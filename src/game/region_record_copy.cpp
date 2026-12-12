#include "dr_types.h"
#include "genllist_types.h"
#include "game_error.h"
#include <string.h>

// GOG 2.1.0.46: 60-byte copy; field semantics and original type unknown.
struct RegionRecord56010 { unsigned char bytes[60]; };
extern "C" {
extern GenList *regions_330334;
extern const char condition_1db4ec[];
extern const char assert_file_1db4f4[];
extern const char error_file_1db518[];
extern const char error_text_1db53c[];
extern int __fastcall provisional_sub_6ad60(GenList *list);

RegionRecord56010 *__fastcall provisional_sub_56010(const RegionRecord56010 *source)
{
    if (!regions_330334)
        Game_Assert(40, assert_file_1db4f4, condition_1db4ec);
    RegionRecord56010 *region = (RegionRecord56010 *)Game_Allocate(sizeof(RegionRecord56010));
    if (!region) {
        g_errorFile = error_file_1db518;
        g_errorLine = 43;
        Game_Error(3, error_text_1db53c);
    }
    memcpy(region, source, sizeof(RegionRecord56010));
    provisional_sub_6ad60(regions_330334);
    GLL_Insert(regions_330334, (dr_iptr)region);
    return region;
}
}
