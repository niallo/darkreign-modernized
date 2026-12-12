// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8fc30,0x8fd6d).
// Queue provenance: provisional_sub_8fc30. Semantic name inferred from effects.
#include <string.h>
#include "save_type_descriptor.h"
#include "header_settings.h"
static_assert(sizeof(SaveHeader) == 0x3d4);
extern "C" {
SaveHeader g_saveHeader = {};
extern unsigned g_saveFlags;
extern int g_hasExpansionCd, g_hasOriginalCd;
void *__fastcall provisional_sub_325a0(); // semantic alias proposal for RVA 0x325a0
void __fastcall provisional_sub_32610(void *file); // alias proposal for RVA 0x32610
int __fastcall CFile_Close(void *file); // alias proposal for RVA 0x326b0
int __fastcall CFile_OpenRead(void *file, const char *path);
int __fastcall CFile_ReadData(void *file, void *buffer, int size);
unsigned __fastcall ReadWord(void *file);
unsigned __fastcall BlockChecksum(const void *data, unsigned size);
}
extern "C" int __fastcall Save_ReadSettings(const char *path, SaveHeaderSettings *settings) {
    int result = 1;
    Save_ResetTypeCounts();
    void *file = provisional_sub_325a0();
    if (file) {
        if (CFile_OpenRead(file, path)) {
            CFile_ReadData(file, &g_saveHeader, sizeof(g_saveHeader));
            unsigned checksum = ReadWord(file);
            if (BlockChecksum(&g_saveHeader, sizeof(g_saveHeader)) != checksum)
                result = 1;
            else if ((g_saveHeader.expansion && !g_hasExpansionCd) ||
                     (!g_saveHeader.expansion && !g_hasOriginalCd) ||
                     g_saveHeader.major != 3 || g_saveHeader.minor != 7)
                result = 3;
            else {
                if (g_saveHeader.settings.gameType == 0xe7 &&
                    g_saveHeader.settings.missionFlag != 0)
                    g_saveHeader.settings.gameType = 0xeb;
                if (g_saveHeader.settings.gameType < 0xeb ||
                    g_saveHeader.settings.gameType > 0xee)
                    result = 3;
                else result = 0;
            }
            if (result == 0)
                memcpy(settings, &g_saveHeader.settings, sizeof(*settings));
            CFile_Close(file);
        }
        provisional_sub_32610(file);
    }
    return result;
}
