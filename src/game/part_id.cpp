#include "unit_part_id.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char g_partIdClearCondition[] = "pid";
extern const char g_partIdClearFile[] = "D:\\Dev\\Projects\\DarkReign\\Partid.c";
extern const char g_partIdSetCondition[] = "pid";
extern const char g_partIdSetFile[] = "D:\\Dev\\Projects\\DarkReign\\Partid.c";
extern const char g_partIdValidateCondition[] = "pid";
extern const char g_partIdValidateFile[] = "D:\\Dev\\Projects\\DarkReign\\Partid.c";
}

static inline void clearPartId(UnitPartId *ref) {
    if (!ref)
        Game_Assert(14, g_partIdClearFile, g_partIdClearCondition);
    ref->id = -1;
    ref->part = 0;
}

extern "C" int __fastcall PartId_Validate(UnitPartId *ref) {
    if (!ref)
        Game_Assert(30, g_partIdValidateFile, g_partIdValidateCondition);
    if (unitPartIdMatches(ref))
        return 1;
    clearPartId(ref);
    return 0;
}

extern "C" UnitPart *__fastcall PartId_Get(UnitPartId *ref) {
    if (!ref)
        Game_Assert(30, g_partIdValidateFile, g_partIdValidateCondition);
    if (!unitPartIdMatches(ref))
        clearPartId(ref);
    return ref->part;
}

extern "C" void __fastcall PartId_Clear(UnitPartId *ref) {
    clearPartId(ref);
}

extern "C" void __fastcall PartId_Set(UnitPartId *ref, UnitPart *part) {
    if (!ref)
        Game_Assert(22, g_partIdSetFile, g_partIdSetCondition);
    ref->id = part->id;
    ref->part = part;
}

// Provisional identity: return the validated reference ID, or -1 after invalidation.
extern "C" int __fastcall provisional_Partid_c_routine_at_0x258d0(UnitPartId *ref) {
    if (!ref)
        Game_Assert(30, g_partIdValidateFile, g_partIdValidateCondition);
    if (!unitPartIdMatches(ref))
        clearPartId(ref);
    return ref->id;
}
