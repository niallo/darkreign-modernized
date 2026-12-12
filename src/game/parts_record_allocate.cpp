// LP64 override for src/parts_record_allocate.cpp (provisional_sub_673a0).
// Matches LP64 UnitPartType (128 bytes, align 8) from src/tfunit_93f10.cpp.

#include <string.h>

struct PartEntry {
    void *value;
    int enabled;
    int other;
};
struct PartRecord {
    char label[16];
    void *field10;
    int field14;
    int field18;
    int field1c;
    PartEntry entries[4];
    int field50;
    int field54;
    int field58;
    int field5c;
    void *field60;
};
static_assert(sizeof(PartRecord) == 128, "PartRecord LP64 size");

extern "C" {
extern int parts_count;
extern PartRecord provisional_parts[600];
extern const char retail_source_path_001e3c14[];
extern const char provisional_partLimitMessage[];
extern const char *g_reportFile;
extern int g_reportLine;
void __cdecl Game_Report(int, const char *, ...);
PartRecord *provisional_sub_673a0() {
    if (parts_count >= 600) {
        g_reportFile = retail_source_path_001e3c14;
        g_reportLine = 57;
        Game_Report(4, provisional_partLimitMessage);
        return 0;
    }
    PartRecord *part = &provisional_parts[parts_count++];
    memset(part, 0, sizeof(*part));
    part->label[0] = 0;
    part->field10 = 0;
    part->field14 = 0;
    part->field18 = -1;
    part->field1c = 1;
    part->field50 = 0;
    for (int i = 0; i < 4; ++i) {
        part->entries[i].value = 0;
        part->entries[i].enabled = 1;
        part->entries[i].other = 0;
    }
    part->field54 = 0x1000000;
    part->field58 = 0x800000;
    part->field5c = 0;
    part->field60 = 0;
    return part;
}
}
