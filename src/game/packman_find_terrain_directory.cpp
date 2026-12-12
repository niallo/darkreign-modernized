#include <string.h>

#include "retail_strings.h"

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
void __fastcall Packman_ResolveArchivePath(const char *root, const char *name,
                                           char *destination, unsigned capacity);
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char *, const char *, const char *, char *, unsigned long, const char *);

// Retail .data string literals owned by 0x87b40 (0x1eb788..0x1eb7b4), pending binding registration.
extern char g_pmTerrainExtension[] = "";
extern char g_pmTerrainSecond[] = "";
extern char g_pmTerrainFirst[] = "";
extern char g_pmTerrainKeysDefault[] = "";
extern char g_pmTerrainKeysSection[] = "terrains";
extern char g_pmTerrainValueDefault[] = "";
extern char g_pmTerrainValueSection[] = "terrains";
extern char g_pmTerrainResolveRoot[] = "";
}

// Recovery of GOG 2.1.0.46 DKREIGN.EXE RVA 0x87b40 (260 bytes, @FindTerrainDirectory@20).
// Looks up `name` (case-insensitively) among the keys of the [terrains] section in
// `root/config`, resolves its archive/directory path via Packman_ResolveArchivePath,
// and strips a trailing backslash if present.
extern "C" int __fastcall FindTerrainDirectory(const char *root, const char *config,
                                               const char *name, char *directory,
                                               unsigned capacity) {
    char path[0x104];
    char value[0x400];
    char keys[0x1000];

    Path_JoinParts(path, root,
                   DR_STR(g_pmTerrainFirst, ""),
                   DR_STR(g_pmTerrainSecond, ""),
                   config,
                   DR_STR(g_pmTerrainExtension, ""));
    if ((int)GetPrivateProfileStringA(DR_STR(g_pmTerrainKeysSection, "terrains"),
                                      0,
                                      DR_STR(g_pmTerrainKeysDefault, ""),
                                      keys, sizeof(keys), path) > 0) {
        const char *entry = keys;
        do {
            if (_stricmp(name, entry) == 0) {
                if ((int)GetPrivateProfileStringA(DR_STR(g_pmTerrainValueSection, "terrains"),
                                                  entry,
                                                  DR_STR(g_pmTerrainValueDefault, ""),
                                                  value, sizeof(value), path) > 0) {
                    Packman_ResolveArchivePath(DR_STR(g_pmTerrainResolveRoot, ""),
                                               value, directory, capacity);
                    if (directory[strlen(directory) - 1] == '\\') {
                        directory[strlen(directory) - 1] = '\0';
                    }
                    return 1;
                }
            }
            entry += strlen(entry) + 1;
        } while (*entry != '\0');
    }
    return 0;
}
