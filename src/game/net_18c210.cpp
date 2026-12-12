#include <stdint.h>
#include "dr_types.h"
// LP64 override for src/net_18c210.cpp (RVA 0x18c210, Redwin_LoadResource).
// Uses fixed-width uint32_t for the on-disk RedwinResourceIndex/Entry header fields.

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

extern "C" {
void * __fastcall Game_Allocate(unsigned int size);                // RVA 0x26220 (@Game_Allocate@4)

extern RedwinResourceIndex *g_redwinResourceIndex;                 // RVA 0x20f4d8
extern unsigned char *g_redwinResourceData;                        // RVA 0x20f4e8
}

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

static inline RedwinResourceEntry *Redwin_FindResourceEntry(const char *name,
                                                            uint32_t extTag) {
    RedwinResourceIndex *index = g_redwinResourceIndex;
    if (index == 0) {
        return 0;
    }

    uint32_t count = index->count;
    if (count == 0) {
        return 0;
    }

    RedwinResourceEntry *entry = index->entries;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        if (entry->extTag == extTag &&
            Redwin_CompareResourceName(name, entry->name) == 0) {
            return &g_redwinResourceIndex->entries[i];
        }
    }

    return 0;
}

extern "C" void * __fastcall Redwin_LoadResource(const char *name,
                                                 unsigned long extTag,
                                                 void *destBuffer) {
    RedwinResourceEntry *entry = Redwin_FindResourceEntry(name, static_cast<uint32_t>(extTag));
    if (entry == 0) {
        return 0;
    }

    if (destBuffer == 0) {
        destBuffer = Game_Allocate(entry->uncompressedSize);
        if (destBuffer == 0) {
            return 0;
        }
    }

    unsigned char *dst = (unsigned char *)destBuffer;
    unsigned char *src = g_redwinResourceData + entry->dataOffset;
    unsigned char *srcEnd = src + entry->compressedSize;
    unsigned int flags = 1;

    while (src != srcEnd) {
        if (flags == 1) {
            flags = (unsigned int)(*src++) | 0x100u;
        }
        if ((flags & 1u) != 0) {
            *dst++ = *src++;
        } else {
            unsigned int b0 = src[0];
            int b1 = src[1];
            src += 2;
            int offset = (int)((b0 | 0xfffff000u) | (unsigned int)(b1 << 8));
            unsigned char *match = dst + offset;
            unsigned char *matchEnd = match + (b1 >> 4) + 3;
            do {
                *dst++ = *match++;
            } while (match != matchEnd);
        }
        flags >>= 1;
    }

    return destBuffer;
}
