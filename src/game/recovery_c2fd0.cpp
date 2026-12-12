// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xc2fd0, 0xc3037) (103 bytes).
// Queue symbol: provisional_sub_c2fd0 (Prereq.c).
// Returns the display name pointer for a prerequisite record (unit or building type).
#include "retail_strings.h"

struct PrereqRecord {
    unsigned char kind;
    unsigned char pad01[3];
    unsigned char *typePtr;
    unsigned char pad08[0x5c];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern PrereqRecord *g_prereqRecords;          // RVA 0x317a78
extern const char g_prereqIdGt0Condition[];    // RVA 0x1fa7ec
extern const char g_prereqGetNameFile[];       // RVA 0x1fa7f4
}

extern "C" const char *__fastcall Prereq_GetName(unsigned short id)
{
    const char *name;
    PrereqRecord *record;

    if (id == 0) {
        DR_ASSERT_AT(1288, g_prereqGetNameFile, g_prereqIdGt0Condition, "id>0");
    }

    record = &g_prereqRecords[id];
    switch (record->kind) {
    case 0:
        return reinterpret_cast<const char *>(record->typePtr + 0x44);
    case 1:
        return reinterpret_cast<const char *>(record->typePtr + 0xc8);
    }
    return name;
}
