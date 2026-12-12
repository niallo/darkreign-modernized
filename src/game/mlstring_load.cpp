#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_report.h"
#include "packman.h"

// The parser writes line numbers while loading. Lookup consumes the hash and text.
struct MlstringEntry {
    union { const char *key; int line; };
    unsigned long hash;
    unsigned char *text;
};

struct MlstringTable {
    int tag;
    int count;
    unsigned char *storage;
    MlstringEntry *entries;
    MlstringTable *next;
};

extern "C" {
extern MlstringTable *g_mlstringTables;
extern PackClass *g_tfparsePackClass;
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void **slot);
__declspec(dllimport) unsigned long __stdcall timeGetTime();
int __fastcall provisional_sub_40930(MlstringTable *, unsigned char *, int);
int __cdecl Mlstring_CompareHash(const void *, const void *);

extern const char retail_source_path_001d49a4[], retail_source_path_001d49f0[];
extern const char retail_source_path_001d48fc[], retail_source_path_001d4948[];
extern const char retail_source_path_001d4c24[];
extern const char mlPackReadError[], mlPackAllocError[], mlFileReadError[], mlFileAllocError[];
extern const char mlBinaryMode[], mlDuplicate[];
}

static inline unsigned char *readPacked(const char *path, int &outSize) {
    int size;
    PackEntry entry;
    unsigned char *bytes = 0;
    if (Packman_FindEntry(path, g_tfparsePackClass, &entry)) {
        size = entry.size;
        bytes = (unsigned char *)Game_Allocate(size + 1);
        if (bytes) {
            if (!Packman_ReadEntry(bytes, &entry)) {
                Game_FreeSlot((void **)&bytes);
                bytes = 0;
                g_reportFile = retail_source_path_001d49a4;
                g_reportLine = 121;
                Game_Report(1, mlPackReadError, path);
            } else {
                bytes[size] = 0;
            }
        } else {
            g_reportFile = retail_source_path_001d49f0;
            g_reportLine = 129;
            Game_Report(1, mlPackAllocError);
        }
    } else {
        size = 0;
    }
    outSize = size;
    return bytes;
}

static inline unsigned char *readLoose(const char *path, int &outSize) {
    int size;
    unsigned char *bytes = 0;
    FILE *stream = fopen(path, mlBinaryMode);
    if (stream) {
        fseek(stream, 0, SEEK_END);
        size = ftell(stream);
        fseek(stream, 0, SEEK_SET);
        bytes = (unsigned char *)Game_Allocate(size + 1);
        if (bytes) {
            if (fread(bytes, size, 1, stream) != 1) {
                Game_FreeSlot((void **)&bytes);
                bytes = 0;
                g_reportFile = retail_source_path_001d48fc;
                g_reportLine = 86;
                Game_Report(1, mlFileReadError, path);
            } else {
                bytes[size] = 0;
            }
        } else {
            g_reportFile = retail_source_path_001d4948;
            g_reportLine = 94;
            Game_Report(1, mlFileAllocError);
        }
        fclose(stream);
    } else {
        size = 0;
    }
    outSize = size;
    return bytes;
}

static inline int countMarkers(unsigned char *start, int size) {
    int count = 0;
    unsigned char *marker = (unsigned char *)memchr(start, '#', size);
    while (marker) {
        ++count;
        marker = (unsigned char *)memchr(marker + 1, '#', size - (marker - start) - 1);
    }
    return count;
}

extern "C" MlstringTable *__fastcall sub_40610(const char *path, int packed, int tag) {
    MlstringTable *table = 0;
    timeGetTime();
    int size;
    unsigned char *bytes = packed ? readPacked(path, size) : readLoose(path, size);
    if (bytes) {
        table = (MlstringTable *)Game_Allocate(sizeof(MlstringTable));
        table->next = g_mlstringTables;
        g_mlstringTables = table;
        table->tag = tag;
        table->count = 0;
        table->storage = 0;
        table->entries = 0;

        int count = countMarkers(bytes, size);
        if (count) {
            table->entries = (MlstringEntry *)Game_Allocate(sizeof(MlstringEntry) * count);
            table->count = count;
            int used = provisional_sub_40930(table, bytes, size);
            table->storage = (unsigned char *)Game_Allocate(used);
            memcpy(table->storage, bytes, used);
            // Rebase parser pointers using VC4.2's flat 32-bit address arithmetic.
            long delta = (long)table->storage - (long)bytes;
            MlstringEntry *entry = table->entries;
            for (int i = 0; i < table->count; ++i, ++entry)
                entry->text += delta;
            qsort(table->entries, table->count, sizeof(MlstringEntry), Mlstring_CompareHash);
        }
        MlstringEntry *entry = table->entries;
        for (int i = 0; i < table->count - 1; ++i, ++entry) {
            if (entry[0].hash == entry[1].hash) {
                g_reportFile = retail_source_path_001d4c24;
                g_reportLine = 367;
                Game_Report(1, mlDuplicate, entry[0].line, entry[1].line);
            }
        }
        Game_FreeSlot((void **)&bytes);
    }
    return table;
}
