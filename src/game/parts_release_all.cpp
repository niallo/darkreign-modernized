// LP64 override for src/parts_release_all.cpp (provisional_sub_68420 / Parts_Shutdown).
// Matches LP64 UnitPartType (128B stride, sprite @ +0 of parts_slots, healthExplosions @ +104)
// and UnitPart from unit_part.h.

#include "unit_part.h"

struct PartSlot {
    void *resource;            // UnitPartType::sprite (+16 from UnitPartType base)
    char unknown[104 - 8];
    void *list;                // UnitPartType::healthExplosions (+120 from UnitPartType base)
    char tail[16];             // next element's spriteFilename[16] -> total 128B stride
};
static_assert(sizeof(PartSlot) == 128, "PartSlot stride");

extern "C" {
extern int parts_count;
extern PartSlot parts_slots[];
UnitPart *g_freePart = {};
extern int g_allocatedPartCount;
extern const char parts_file[], parts_message[];
extern const char *g_reportFile;
extern int g_reportLine;
void __fastcall Sprite_Release(void *);
void __fastcall HealthExplosions_Clear(void *);
void __fastcall Game_FreeSlot(void *);
void __cdecl Game_Report(int, const char *, ...);
void __fastcall provisional_sub_68420() {
    int i = 0;
    if (i < parts_count) {
      PartSlot *slot = parts_slots;
      do {
        if (slot->resource)
            Sprite_Release(slot->resource);
        HealthExplosions_Clear(&slot->list);
        ++slot;
        ++i;
      } while (i < parts_count);
    }
    parts_count = 0;
    while (g_freePart) {
        UnitPart *next = g_freePart->next;
        Game_FreeSlot(&g_freePart);
        g_freePart = next;
        --g_allocatedPartCount;
    }
    if (g_allocatedPartCount) {
        g_reportFile = parts_file;
        g_reportLine = 638;
        Game_Report(4, parts_message, g_allocatedPartCount);
    }
}
}
