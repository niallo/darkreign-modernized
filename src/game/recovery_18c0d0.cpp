#include <stdint.h>
#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x18c0d0, 168 bytes.
// Queue provenance: provisional_sub_18c0d0. Name describes observed lookup.
// Layout mirrors src/net_18c210.cpp; shared-header promotion is outside lane scope.
struct RedwinResourceEntry {
    char name[12];
    uint32_t extTag;
    uint32_t reserved;
    uint32_t dataOffset;
    uint32_t compressedSize;
    uint32_t uncompressedSize;
};

DR_I386_SIZE_CHECK(RedwinResourceEntrySizeCheck, sizeof(RedwinResourceEntry) == 0x20);

struct RedwinResourceIndex {
    uint32_t tag;
    uint32_t headerSize;
    uint32_t count;
    RedwinResourceEntry entries[1];
};

extern "C" { RedwinResourceIndex *g_redwinResourceIndex = {}; } // RVA 0x20f4d8

static inline int Redwin_CompareResourceName(const char *lhs, const char *rhs) {
    const unsigned char *a = (const unsigned char *)lhs;
    const unsigned char *b = (const unsigned char *)rhs;
    int diff;
    unsigned char ca;
    do {
        unsigned char cb = *b++;
        ca = *a;
        diff = (int)ca - (int)cb;
        if (diff != 0) {
            break;
        }
        ++a;
    } while (ca != 0);
    return diff;
}

extern "C" RedwinResourceEntry * __fastcall Redwin_FindResourceEntry(const char *name,
                                                            unsigned long extTag) {
    RedwinResourceIndex *index = g_redwinResourceIndex;
    if (index == 0) {
        return 0;
    }

    uint32_t wantTag = static_cast<uint32_t>(extTag);
    uint32_t count = index->count;
    if (count == 0) {
        return 0;
    }

    RedwinResourceEntry *entry = index->entries;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        if (entry->extTag == wantTag &&
            Redwin_CompareResourceName(name, entry->name) == 0) {
            return &g_redwinResourceIndex->entries[i];
        }
    }

    return 0;
}

