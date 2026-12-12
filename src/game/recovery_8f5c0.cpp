// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8f5c0, 0x8f681).
// Queue provenance: provisional_sub_8f5c0. Semantic name is descriptive.
#include "header_settings.h"
#include <string.h>

extern "C" {
extern SaveHeader g_saveHeader;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
int __fastcall CFile_ReadData(void *file, void *buffer, int size);
int __fastcall ReadData(void *file, void *buffer, int size);
unsigned __fastcall BlockChecksum(const void *data, unsigned size);
}

static int validateHeader(void *file, SaveHeader &header) {
    if (!CFile_ReadData(file, &header, sizeof(header)) ||
        header.directory >= 4 || !memchr(header.name, 0, sizeof(header.name)) ||
        strpbrk(header.name, "\\/:") || !strcmp(header.name, ".."))
        return 1;
    unsigned checksum;
    if (ReadData(file, &checksum, sizeof(checksum)) != sizeof(checksum) ||
        BlockChecksum(&header, sizeof(header)) != checksum)
        return 1;
    if ((header.expansion && !g_hasExpansionCd) ||
        (!header.expansion && !g_hasOriginalCd) ||
        header.major != 3 || header.minor != 7)
        return 3;
    if (header.settings.gameType == 0xe7 && header.settings.missionFlag != 0)
        header.settings.gameType = 0xeb;
    if (header.settings.gameType < 0xeb || header.settings.gameType > 0xee)
        return 3;
    return 0;
}

extern "C" {
void *__fastcall provisional_sub_325a0();
void __fastcall provisional_sub_32610(void *file);
int __fastcall CFile_OpenRead(void *file, const char *path);
int __fastcall CFile_Close(void *file);
int __fastcall Save_LoadBody(void *file, bool validateOnly);

int __fastcall Save_ReadAndValidateHeader(void *file) {
    SaveHeader header;
    int result = validateHeader(file, header);
    if (!result) g_saveHeader = header;
    return result;
}
}

// Listing a slot must not change a pending load or the live game settings.
// Campaign progression files contain only a header.
int readSaveMetadata(const char *path, SaveHeader &header) {
    void *file = provisional_sub_325a0();
    if (!file) return 1;
    int result = 1;
    if (CFile_OpenRead(file, path)) {
        result = validateHeader(file, header);
        if (!result && !header.argument && !header.settings.missionFlag &&
            !Save_LoadBody(file, true))
            result = 1;
        CFile_Close(file);
    }
    provisional_sub_32610(file);
    return result;
}
