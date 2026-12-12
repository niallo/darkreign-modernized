#include "building_id.h"

// Provisional name. ECX carries an eight-byte BuildId; EAX returns 0 or 1.
extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_buildIdValidCondition[];
extern const char g_buildIdValidFile[];
extern const char g_buildIdClearCondition[];
extern const char g_buildIdClearFile[];
}

extern "C" int __fastcall provisional_sub_64100(BuildId *ref) {
    if (!ref)
        Game_Assert(43, g_buildIdValidFile, g_buildIdValidCondition);
    if (ref->building && ref->building->id == ref->id && ref->building->id != -1)
        return 1;
    if (!ref)
        Game_Assert(15, g_buildIdClearFile, g_buildIdClearCondition);
    ref->building = 0;
    ref->id = -1;
    return 0;
}
