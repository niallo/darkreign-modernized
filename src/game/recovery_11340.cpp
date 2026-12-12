// Clean-room recovery of GOG 2.1.0.46 DKREIGN.EXE [0x11340, 0x113c9) (137 B)
// Queue symbol: provisional_sub_11340
// Source clue: D:\Dev\Projects\DarkReign\Tactics.c lines 3268-3269
//   asserts: "entry", "*ab"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *cond);
extern char addressEntryCondition[];
extern char retail_source_path_001c6a30[];
extern char addressHeadCondition[];
extern char retail_source_path_001c6a58[];
}

struct TacticsAddressEntry {
    unsigned char reserved[0x80];
    TacticsAddressEntry *next; // +0x80
    TacticsAddressEntry *prev; // +0x84
};

extern "C" void __fastcall Tactics_UnlinkAddressEntry(
    TacticsAddressEntry *entry, TacticsAddressEntry **ab) {
    if (!entry) {
        DR_ASSERT_FILE_AT(3268, retail_source_path_001c6a30,
                          "D:\\Dev\\Projects\\DarkReign\\Tactics.c",
                          addressEntryCondition, "entry");
    }
    if (!*ab) {
        DR_ASSERT_FILE_AT(3269, retail_source_path_001c6a58,
                          "D:\\Dev\\Projects\\DarkReign\\Tactics.c",
                          addressHeadCondition, "*ab");
    }

    if (entry->prev) {
        entry->prev->next = entry->next;
    }
    if (entry->next) {
        entry->next->prev = entry->prev;
    }
    if (*ab == entry) {
        *ab = entry->next;
    }
    entry->next = 0;
    entry->prev = 0;
}
