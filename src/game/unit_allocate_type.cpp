// This caller discards the report return. A caller-specific void-return alias
// preserves the pinned VC4.2 context; it does not assert the global return type.
#include <string.h>
#include "unit_type.h"
// Provisional reconstruction, GOG decoded RVA 0x72790..0x72802.
// No incoming argument is consumed; caller RVA 0x91103 uses EAX as a pointer.
// The signed capacity test and dword index store support int for the counter.
// Shared UnitType supplies the independently recovered 0xfc8 stride; original
// names/types remain unknown. Callee 0x723d0 consumes ECX, caller cleans the
// three report stack arguments. Fastcall with no arguments is provisional.
extern "C" {
extern int g_unitTypeCount;
extern UnitType g_unitTypes[200];
extern const char *g_reportFile;
extern int g_reportLine;
extern char retail_source_path_001e7174[];
extern char message_1e719c[];
void __cdecl Game_Report(int, const char *, ...);
void __fastcall provisional_Unitinit_c_routine_at_0x723d0(unsigned char *);
}
static inline UnitType *allocateSlot() {
    int index = g_unitTypeCount;
    if (index >= 200) {
        g_reportFile = retail_source_path_001e7174;
        g_reportLine = 242;
        Game_Report(1, message_1e719c, index);
        return 0;
    }
    UnitType *p = &g_unitTypes[index];
    memset(p, 0, sizeof(*p));
    p->index = index;
    g_unitTypeCount = index + 1;
    return p;
}
extern "C" UnitType *__fastcall provisional_Unitinit_c_routine_at_0x72790() {
    UnitType *p = allocateSlot();
    if (!p) return 0;
    provisional_Unitinit_c_routine_at_0x723d0(reinterpret_cast<unsigned char *>(p));
    return p;
}
