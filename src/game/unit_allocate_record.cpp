// LP64 override for src/unit_allocate_record.cpp (Unit_CreateDefault, RVA 0x72860).
// Matches canonical LP64 SquadMember allocation size (1024 B) and teamNext link offset (736).
#include <string.h>
namespace {
struct ProvisionalRecord {
    unsigned char unknown_before_link[736];
    ProvisionalRecord *next;
    unsigned char unknown_after_link[1408 - 744];
};
}
extern "C" {
extern ProvisionalRecord *free_units;
extern int allocated_units;
extern const char *g_errorFile;
extern int g_errorLine;
extern char literal_1e71bc[];
extern char literal_1e71e4[];
void *__fastcall Game_Allocate(unsigned int);
void __cdecl Game_Error(int, const char *, ...);
void __fastcall provisional_initialize(ProvisionalRecord *, void *, int, int);
ProvisionalRecord *__fastcall provisional_Unitinit_c_routine_at_0x72860(void *definition, int owner, int index) {
    ProvisionalRecord *record;
    if (free_units) {
        record = free_units;
        free_units = record->next;
    } else {
        record = (ProvisionalRecord *)Game_Allocate(sizeof(ProvisionalRecord));
        if (!record) {
            g_errorFile = literal_1e71bc;
            g_errorLine = 303;
            Game_Error(3, literal_1e71e4);
        }
        ++allocated_units;
    }
    memset(record, 0, sizeof(ProvisionalRecord));
    provisional_initialize(record, definition, owner, index);
    return record;
}
}
