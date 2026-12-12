// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8f4e0 (213 B, [0x8f4e0, 0x8f5b5)).
// Save.c header writer (provisional_sub_8f4e0 -> Save_WriteHeader):
// builds a 0x3d4-byte SaveHeader (version 3.7, caller-supplied argument/type,
// expansion flag, scenario directory kind, scenario base name, and 952-byte
// headerSettings snapshot), writes the version comment, serialized header, and
// header checksum to the output stream, and returns 1.
#include <string.h>
#include "retail_strings.h"
#include "header_settings.h"

extern "C" {
extern int g_hasExpansionCd;               // RVA 0x34d6f8 (_g_hasExpansionCd)
extern unsigned g_scenarioDirectoryKind;   // RVA 0x34e714 (_g_scenarioDirectoryKind)
extern char g_scenarioBaseName[];          // RVA 0x34e718 (_g_scenarioBaseName)
extern SaveHeaderSettings headerSettings;           // RVA 0x20c220 (_headerSettings)
extern const char headerComment[];         // RVA 0x1ef304 (_headerComment)

void __cdecl WriteComment(void *out, const char *fmt, ...); // RVA 0x32860 (_WriteComment)
void __fastcall WriteWord(void *out, unsigned value);       // RVA 0x32810 (@WriteWord@8)
size_t __fastcall WriteSizedData(void *out, const void *data, int size); // RVA 0x32990 (@WriteSizedData@12)
unsigned __fastcall BlockChecksum(void *data, unsigned size);         // RVA 0x153d0 (@BlockChecksum@8)
}

extern "C" int __fastcall Save_WriteHeader(void *out, int argument) {
    SaveHeader header{};
    if (strlen(g_scenarioBaseName) >= sizeof(header.name)) return 0;
    header.major = 3;
    header.minor = 7;
    header.argument = (unsigned short)argument;
    header.expansion = (unsigned short)g_hasExpansionCd;
    header.settings = headerSettings;
    // Direct launches skip the shell that normally sets the game type.
    if (!header.settings.gameType) header.settings.gameType = 0xeb;
    header.directory = g_scenarioDirectoryKind;
    strcpy(header.name, g_scenarioBaseName);
    WriteComment(out, DR_STR(headerComment, "Header:\n- Version%d.%d\n"), header.major, header.minor);
    if (WriteSizedData(out, &header, sizeof(header)) != sizeof(header)) return 0;
    WriteWord(out, BlockChecksum(&header, sizeof(header)));
    return 1;
}
