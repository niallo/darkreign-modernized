#include "unit.h"
#include "unit_id.h"
#include "unit_type.h"
#include "game_report.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Game_ReportStack();
extern const char g_unitIdClearCondition[] = "uid";
extern const char g_unitIdClearFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitid.c";
extern const char g_unitIdSetCondition[] = "uid";
extern const char g_unitIdSetFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitid.c";
extern const char g_unitIdInvalidFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitid.c";
extern const char g_unitIdInvalidFormat[] = "Passed a unit with id of -1 [%s]";
extern const char g_unitIdValidCondition[] = "uid";
extern const char g_unitIdValidFile[] = "D:\\Dev\\Projects\\DarkReign\\Unitid.c";
}

static inline void clearUnitId(UnitId *uid) {
    if (!uid)
        Game_Assert(14, g_unitIdClearFile, g_unitIdClearCondition);
    uid->unit = 0;
    uid->id = -1;
}

extern "C" void __fastcall UnitId_Clear(UnitId *uid) {
    clearUnitId(uid);
}

extern "C" void __fastcall UnitId_Set(UnitId *uid, SquadMember *unit) {
    if (!uid)
        Game_Assert(22, g_unitIdSetFile, g_unitIdSetCondition);
    if (unit && unit->id != -1) {
        uid->id = unit->id;
        uid->unit = unit;
    } else {
        if (unit) {
            g_reportFile = g_unitIdInvalidFile;
            g_reportLine = 33;
            Game_Report(2, g_unitIdInvalidFormat, unit->type->symbol);
            Game_ReportStack();
        }
        clearUnitId(uid);
    }
}

static inline int isValidUnitId(UnitId *uid) {
    if (!uid)
        Game_Assert(43, g_unitIdValidFile, g_unitIdValidCondition);
    if (!(uid->unit && uid->unit->id == uid->id && uid->unit->id != -1)) {
        clearUnitId(uid);
        return 0;
    }
    return 1;
}

extern "C" int __fastcall UnitId_IsValid(UnitId *uid) {
    return isValidUnitId(uid);
}

extern "C" SquadMember *__fastcall UnitId_GetUnit(UnitId *uid) {
    isValidUnitId(uid);
    return uid->unit;
}

extern "C" int __fastcall UnitId_GetId(UnitId *uid) {
    isValidUnitId(uid);
    return uid->id;
}
