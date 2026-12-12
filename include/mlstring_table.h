#pragma once
#include <cstdint>

// Parser, sorter and lookup must agree on the stride on LP64 and LLP64.
struct MlstringEntry {
    int line;
    uint32_t hash;
    unsigned char *text;
};

struct MlstringTable {
    int tag;
    int count;
    unsigned char *storage;
    MlstringEntry *entries;
    MlstringTable *next;
};
