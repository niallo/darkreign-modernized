// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8f5c0, 0x8f681).
// Queue provenance: provisional_sub_8f5c0. Semantic name is descriptive.
#include "header_settings.h"

extern "C" {
extern SaveHeader g_saveHeader;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
int __fastcall CFile_ReadData(void *file, void *buffer, int size);
unsigned __fastcall ReadWord(void *file);
unsigned __fastcall BlockChecksum(const void *data, unsigned size);
}

extern "C" int __fastcall Save_ReadAndValidateHeader(void *file)
{
    // Retail deliberately ignores the block-read result, then reads checksum.
    CFile_ReadData(file, &g_saveHeader, sizeof(g_saveHeader));
    unsigned checksum = ReadWord(file);
    if (BlockChecksum(&g_saveHeader, sizeof(g_saveHeader)) != checksum)
        return 1;
    if ((g_saveHeader.expansion && !g_hasExpansionCd) ||
        (!g_saveHeader.expansion && !g_hasOriginalCd))
        return 3;
    if (g_saveHeader.major == 3 && g_saveHeader.minor == 7) {
        if (g_saveHeader.settings.gameType == 0xe7 &&
            g_saveHeader.settings.missionFlag != 0)
            g_saveHeader.settings.gameType = 0xeb;
        if (g_saveHeader.settings.gameType >= 0xeb &&
            g_saveHeader.settings.gameType <= 0xee)
            return 0;
        return 3;
    }
    return 3;
}
