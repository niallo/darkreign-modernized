#include "dr_types.h"
// Contains reviewed behavioral reconstructions; see config/match-evidence.json
// and docs/drive/behavioral-backlog-admission.md. These are complete, not byte-exact.
// Independent reconstruction of GOG 2.1.0.46 decoded RVA [0x15680,0x158e5).
// Names and callback signatures remain provisional; layout comes from shared GenList.
#include "genllist_types.h"
#include "game_report.h"
#include <stdio.h>
#include "win32_shims/io.h"
#include <string.h>
extern "C" {
extern unsigned long g_crcTable[256];
extern const char g_crcFileMode[], g_crcSourcePath[], g_crcFileFormat[];
extern const char crc_pattern[], crc_pass1[], crc_pass2[];
GenList *__fastcall GLL_Create();
void __fastcall GLL_Destroy(GenList *, void (__fastcall *)(void *));
void __fastcall GLL_InsertSorted(GenList *, void *, int (__fastcall *)(const void *, const void *));
void __fastcall provisional_sub_6ac30(GenList *);
void __fastcall provisional_sub_6ae90(GenList *);
void __fastcall crc_cleanup(void *);
int __fastcall crc_order(const void *, const void *);
void __fastcall Game_FreeSlot(void **);
void __fastcall String_CopyBounded(char *, const char *, unsigned);
}
static inline unsigned long update_bytes(unsigned long crc, const unsigned char *data, unsigned count)
{
    if (count) do {
        crc = (crc << 8) ^ g_crcTable[(crc >> 24) ^ *data++];
    } while (--count);
    return crc;
}
static inline unsigned long update(unsigned long seed, const unsigned char *data, unsigned count)
{
    return ~update_bytes(~seed, data, count);
}
static inline unsigned long read_crc(unsigned long seed, FILE *stream, const char *name)
{
    unsigned long crc = ~seed;
    unsigned char *buffer = (unsigned char *)Game_Allocate(65536);
    unsigned total = 0;
    unsigned count;
    do {
        crc = ~crc;
        count = fread(buffer, 1, 65536, stream);
        total += count;
        crc = ~update_bytes(crc, buffer, count);
    } while (count == 65536);
    Game_FreeSlot((void **)&buffer);
    fclose(stream);
    g_reportFile = g_crcSourcePath;
    g_reportLine = 234;
    Game_Report(4096, g_crcFileFormat, crc, total, name);
    return ~crc;
}
extern "C" unsigned long __fastcall provisional_sub_15680(unsigned long seed, const char *directory, const char *pattern)
{
    char path[256];
    struct _finddata_t entry;
    sprintf(path, crc_pattern, directory, pattern);
    intptr_t search = _findfirst(path, &entry);
    if (search == -1) return 0;
    GenList *list = GLL_Create();
    do {
        if (!(entry.attrib & 16)) {
            char *name = (char *)Game_Allocate(260);
            String_CopyBounded(name, entry.name, 260);
            _strlwr(name);
            GLL_InsertSorted(list, name, crc_order);
        }
    } while (_findnext(search, &entry) == 0);
    _findclose(search);
    provisional_sub_6ac30(list);
    while (list->count >= list->pos && list->count) {
        sprintf(path, crc_pass1, directory, (const char *)(dr_iptr)list->curr->data);
        provisional_sub_6ae90(list);
    }
    provisional_sub_6ac30(list);
    while (list->count >= list->pos && list->count) {
        sprintf(path, crc_pass2, directory, (const char *)(dr_iptr)list->curr->data);
        FILE *stream = fopen(path, g_crcFileMode);
        if (!stream) seed = 0;
        else seed = read_crc(seed, stream, path);
        provisional_sub_6ae90(list);
    }
    GLL_Destroy(list, crc_cleanup);
    return seed;
}
