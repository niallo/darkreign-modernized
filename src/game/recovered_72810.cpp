// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x72810, length 80.
// Provisional duplicate registry lookup; original name remains unknown.
// Shared UnitType establishes name at +4 and sizeof(UnitType) == 0xfc8.
// ECX holds the search string, EAX returns a record pointer, plain RET.
#include <string.h>
#include "unit_type.h"
extern "C" {
extern int g_unitTypeCount;
extern UnitType g_unitTypes[200];
UnitType *__fastcall provisional_Unitinit_c_routine_at_0x72810(const char *name) {
    int i = 0;
    if (g_unitTypeCount > 0) {
        do {
            if (_stricmp(name, g_unitTypes[i].name) == 0)
                return &g_unitTypes[i];
        } while (++i < g_unitTypeCount);
    }
    return 0;
}
}
