// LP64 override for src/path_check_void_checksum.cpp (RVA 0x90020).
// Replaces i386 16-byte stride traversal (counts += 4) across
// g_saveTypeDescriptors[0..153] with indexed access so LP64 24-byte
// SaveTypeDescriptor entries are zeroed without clobbering adjacent fields or
// reading past the 154-entry array.
#include "header_settings.h"
#include "save_type_descriptor.h"

extern "C" {
extern SaveHeader g_saveHeader;
extern unsigned g_saveFlags;
extern int g_hasExpansionCd;
extern int g_hasOriginalCd;
void *__fastcall provisional_sub_325a0();                                    // RVA 0x325a0
void __fastcall provisional_sub_32610(void *file);                             // RVA 0x32610
int __fastcall CFile_OpenRead(void *file, const char *path);        // RVA 0x32670
int __fastcall CFile_Close(void *file);                             // RVA 0x326b0
int __fastcall CFile_ReadData(void *file, void *buffer, int size);  // RVA 0x32a30
unsigned __fastcall ReadWord(void *file);                           // RVA 0x32940
unsigned __fastcall BlockChecksum(const void *data, unsigned size); // RVA 0x153d0
}

extern "C" int __fastcall Save_IsValidFile(const char *path) {
    int isValid = 0;
    for (int i = 0; i < 0x9a; ++i) {
        g_saveTypeDescriptors[i].counts[0] = 0;
        g_saveTypeDescriptors[i].counts[1] = 0;
    }
    g_saveFlags |= 2;
    g_saveFlags &= ~4u;
    g_saveFlags &= ~8u;

    void *file = provisional_sub_325a0();
    if (file) {
        if (CFile_OpenRead(file, path)) {
            CFile_ReadData(file, &g_saveHeader, sizeof(g_saveHeader));
            unsigned checksum = ReadWord(file);
            int headerStatus;
            if (BlockChecksum(&g_saveHeader, sizeof(g_saveHeader)) != checksum) {
                headerStatus = 1;
            } else if ((g_saveHeader.expansion && !g_hasExpansionCd) ||
                       (!g_saveHeader.expansion && !g_hasOriginalCd) ||
                       g_saveHeader.major != 3 || g_saveHeader.minor != 7) {
                headerStatus = 3;
            } else {
                if (g_saveHeader.settings.gameType == 0xe7 &&
                    g_saveHeader.settings.missionFlag != 0)
                    g_saveHeader.settings.gameType = 0xeb;
                if (g_saveHeader.settings.gameType < 0xeb ||
                    g_saveHeader.settings.gameType > 0xee)
                    headerStatus = 3;
                else
                    headerStatus = 0;
            }
            isValid = (headerStatus == 0);
            CFile_Close(file);
        }
        provisional_sub_32610(file);
    }
    return isValid;
}
