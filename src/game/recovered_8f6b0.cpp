// LP64 override for src/recovered_8f6b0.cpp (Save_WriteGame / provisional_Save_c_routine_at_0x8f6b0).
// Fixes g_saveTypeDescriptors count reset loop for LP64 24-byte SaveTypeDescriptor stride.
#include <string.h>
#include "game_report.h"
#include "save_type_descriptor.h"
extern "C" {
__declspec(dllimport) unsigned long __stdcall timeGetTime();
__declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(dllimport) int __stdcall GetDiskFreeSpaceA(const char *, unsigned long *, unsigned long *, unsigned long *, unsigned long *);
__declspec(dllimport) int __cdecl _unlink(const char *);
extern char g_saveDirectory;
extern unsigned g_saveFlags;
extern int g_hasExpansionCd;
extern unsigned g_scenarioDirectoryKind;
extern char g_scenarioBaseName[];
extern char headerSettings[952];
extern const char diskFile[], diskError[], savingFile[], savingMessage[];
extern const char headerComment[], endComment[], timingFile[], timingMessage[], completedFile[], completedMessage[];
int __fastcall Debug_ValidateTrackedAllocations();
void *__fastcall provisional_sub_325a0();
int __fastcall CFile_OpenWrite(void *, const char *, int);
int __fastcall CFile_Close(void *);
void __fastcall provisional_sub_32610(void *);
void __cdecl WriteComment(void *, const char *, ...);
void __fastcall WriteWord(void *, unsigned);
void __fastcall WriteSizedData(void *, void *, unsigned);
unsigned __fastcall BlockChecksum(void *, unsigned);
int __fastcall provisional_SaveBody_8ee60(void *);
}
struct ProvisionalHeader {
    unsigned short major, minor, argument, expansion;
    unsigned directory;
    char name[16];
    char settings[952];
};
extern "C" int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int argument) {
    unsigned long start = timeGetTime();
    int success = 0;
    {
        unsigned long sectors = 0, bytes = 0, freeClusters = 0, totalClusters = 0;
        char root[4];
        root[0] = g_saveDirectory; root[1] = ':'; root[2] = '\\'; root[3] = 0;
        if (!GetDiskFreeSpaceA(root, &sectors, &bytes, &freeClusters, &totalClusters)) {
            g_reportFile = diskFile; g_reportLine = 1447;
            Game_Report(1, diskError, root, GetLastError());
        }
        if (bytes * sectors * freeClusters < 65536) return 0;
    }
    g_reportFile = savingFile; g_reportLine = 1696;
    Game_Report(4, savingMessage);
    Debug_ValidateTrackedAllocations();
    for (int i = 0; i < 154; ++i) {
        g_saveTypeDescriptors[i].counts[0] = 0;
        g_saveTypeDescriptors[i].counts[1] = 0;
    }
    g_saveFlags |= 2; g_saveFlags &= ~4u; g_saveFlags &= ~8u;
    void *out = provisional_sub_325a0();
    if (out) {
        if (CFile_OpenWrite(out, path, 0)) {
            ProvisionalHeader header;
            memset(&header, 0, sizeof(header));
            header.major = 3; header.minor = 7;
            header.argument = (unsigned short)argument;
            header.expansion = (unsigned short)g_hasExpansionCd;
            memcpy(header.settings, headerSettings, sizeof(header.settings));
            // When launched via -launch=single (bypassing shell), gameType (+0x0c) may be 0;
            // default to single-player skirmish (0xeb) so Save_LoadGame accepts the header.
            {
                int gameType = 0;
                memcpy(&gameType, header.settings + 0x0c, sizeof(gameType));
                if (gameType == 0) {
                    gameType = 0xeb;
                    memcpy(header.settings + 0x0c, &gameType, sizeof(gameType));
                }
            }
            header.directory = g_scenarioDirectoryKind;
            strcpy(header.name, g_scenarioBaseName);
            WriteComment(out, headerComment, header.major, header.minor);
            WriteSizedData(out, &header, sizeof(header));
            WriteWord(out, BlockChecksum(&header, sizeof(header)));
            if (*(unsigned short *)(headerSettings + 16) || provisional_SaveBody_8ee60(out)) success = 1;
            WriteComment(out, endComment);
            CFile_Close(out);
        }
        provisional_sub_32610(out);
    }
    unsigned long elapsed = timeGetTime() - start;
    g_reportFile = timingFile; g_reportLine = 1729;
    Game_Report(128, timingMessage, elapsed * 0.001f);
    Debug_ValidateTrackedAllocations();
    g_reportFile = completedFile; g_reportLine = 1731;
    Game_Report(4, completedMessage);
    if (!success) _unlink(path);
    return success;
}
