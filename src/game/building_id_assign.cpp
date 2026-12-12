// LP64 override for src/building_id_assign.cpp (provisional_sub_64070 / BuildId_Set).
// Uses canonical LP64 Building::id layout from building_id.h so BuildId_Set
// matches BuildId_IsValid (building_id_validate.cpp).

#include "building_id.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __cdecl Game_Report(int, const char *, ...);
void __fastcall Game_ReportStack();
extern const char condition_1e2eac[], file_1e2eb0[], file_1e2ed4[];
extern const char format_1e2ef8[], g_buildIdClearCondition[], g_buildIdClearFile[];
extern const char *g_reportFile;
extern int g_reportLine;
}

static inline void clear64070(BuildId *ref) {
    if (!ref) Game_Assert(15, g_buildIdClearFile, g_buildIdClearCondition);
    ref->building = 0;
    ref->id = -1;
}

extern "C" void __fastcall provisional_sub_64070(BuildId *ref, Building *object) {
    if (!ref) Game_Assert(23, file_1e2eb0, condition_1e2eac);
    if (object) {
        int id = object->id;
        if (id != -1) {
            ref->id = id;
            ref->building = object;
            return;
        }
        g_reportFile = file_1e2ed4;
        g_reportLine = 33;
        const char *typePtr = *reinterpret_cast<const char *const *>(object);
        Game_Report(2, format_1e2ef8, typePtr ? typePtr + 200 : "");
        Game_ReportStack();
    }
    clear64070(ref);
}
