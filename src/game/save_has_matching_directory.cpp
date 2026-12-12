#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x8fdb0,0x8feed).
// Queue provenance: provisional_sub_8fdb0. Semantic name inferred from effects.
#include "save_type_descriptor.h"
#include "header_settings.h"

extern "C" {
extern SaveHeader g_saveHeader;
extern unsigned g_saveFlags;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
void *__fastcall provisional_sub_325a0();             // RVA 0x325a0
void __fastcall provisional_sub_32610(void *file);       // RVA 0x32610
int __fastcall CFile_OpenRead(void *file, const char *path); // RVA 0x32670
int __fastcall CFile_Close(void *file);       // RVA 0x326b0
int __fastcall CFile_ReadData(void *file, void *buffer, int size); // RVA 0x32a30
unsigned __fastcall ReadWord(void *file);     // RVA 0x32940; reads four bytes
unsigned __fastcall BlockChecksum(const void *data, unsigned size); // RVA 0x153d0
}

DR_I386_SIZE_CHECK(SaveHeaderSizeCheck, sizeof(SaveHeader) == 980);
DR_I386_SIZE_CHECK(SaveDescriptorSizeCheck, sizeof(SaveTypeDescriptor) == 16);

extern "C" int __fastcall Save_HasMatchingDirectory(const char *path, unsigned directory) {
    int matches = 0;
    for (SaveTypeDescriptor *descriptor = g_saveTypeDescriptors;
         descriptor < g_saveTypeDescriptors + 154; ++descriptor) {
        descriptor->counts[0] = 0;
        descriptor->counts[1] = 0;
    }
    g_saveFlags |= 2;
    g_saveFlags &= ~4u;
    g_saveFlags &= ~8u;

    void *file = provisional_sub_325a0();
    if (file) {
        if (CFile_OpenRead(file, path)) {
            CFile_ReadData(file, &g_saveHeader, sizeof(g_saveHeader));
            unsigned checksum = ReadWord(file);
            int headerError;
            if (BlockChecksum(&g_saveHeader, sizeof(g_saveHeader)) != checksum) {
                headerError = 1;
            } else if ((g_saveHeader.expansion && !g_hasExpansionCd) ||
                       (!g_saveHeader.expansion && !g_hasOriginalCd) ||
                       g_saveHeader.major != 3 || g_saveHeader.minor != 7) {
                headerError = 3;
            } else {
                if (g_saveHeader.settings.gameType == 0xe7 &&
                    g_saveHeader.settings.missionFlag != 0)
                    g_saveHeader.settings.gameType = 0xeb;
                if (g_saveHeader.settings.gameType < 0xeb ||
                    g_saveHeader.settings.gameType > 0xee)
                    headerError = 3;
                else
                    headerError = 0;
            }
            matches = headerError;
            if (matches == 0) {
                if (g_saveHeader.directory == directory ||
                    (directory == 0 && g_saveHeader.directory == 2 &&
                     g_saveHeader.settings.gameType == 0xee && !g_saveHeader.argument))
                    matches = 1;
            } else {
                matches = 0;
            }
            CFile_Close(file);
        }
        provisional_sub_32610(file);
    }
    return matches;
}
