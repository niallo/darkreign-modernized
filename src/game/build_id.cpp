// LP64 override for src/build_id.cpp (BuildId_Get, provisional_Buildid_064040, BuildId_GetId).
// Uses memcpy for unaligned BuildId union slots (e.g. SquadMember::destinationX) on LP64.

#include "building_id.h"
#include <string.h>

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_buildIdClearCondition[] = "bid";
extern const char g_buildIdClearFile[] = "D:\\Dev\\Projects\\DarkReign\\Buildid.c";
extern const char g_buildIdValidCondition[] = "bid";
extern const char g_buildIdValidFile[] = "D:\\Dev\\Projects\\DarkReign\\Buildid.c";
}

static inline BuildId loadBuildId(const void *ref) {
    BuildId v;
    memcpy(&v, ref, sizeof(v));
    return v;
}

static inline void storeBuildId(void *ref, const BuildId &v) {
    memcpy(ref, &v, sizeof(v));
}

static inline void clearBuildId(BuildId *ref) {
    if (!ref)
        Game_Assert(15, g_buildIdClearFile, g_buildIdClearCondition);
    BuildId v;
    v.building = 0;
    v.id = -1;
    storeBuildId(ref, v);
}

extern "C" Building *__fastcall BuildId_Get(BuildId *ref) {
    if (!ref)
        Game_Assert(43, g_buildIdValidFile, g_buildIdValidCondition);
    BuildId v = loadBuildId(ref);
    if (!(v.building && v.building->id == v.id && v.building->id != -1)) {
        clearBuildId(ref);
        return 0;
    }
    return v.building;
}

extern "C" void __fastcall provisional_Buildid_064040(BuildId *ref) {
    clearBuildId(ref);
}

extern "C" int __fastcall BuildId_GetId(BuildId *ref) {
    if (!ref)
        Game_Assert(43, g_buildIdValidFile, g_buildIdValidCondition);
    BuildId v = loadBuildId(ref);
    if (!(v.building && v.building->id == v.id && v.building->id != -1)) {
        clearBuildId(ref);
        return -1;
    }
    return v.id;
}
