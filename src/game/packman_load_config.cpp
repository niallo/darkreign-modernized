#include <string.h>

#include "game_report.h"
#include "packman.h"
#include "retail_strings.h"

#include "packman_internal.h"

extern "C" {
void __fastcall Path_JoinParts(char *destination, const char *root, const char *first,
                               const char *second, const char *name, const char *extension);
unsigned __fastcall Packman_LoadArchive(const char *root, const char *name, const PackClass *packClass);
unsigned __fastcall Packman_ExecuteSetup(const char *root, const char *name);
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char *, const char *, const char *, char *, unsigned long, const char *);

// Already bound in config/bindings.json (0x1eb5c0, 0x1eb5e4) from inlined Packman_LoadArchiveByClassName (0x87640).
extern const char g_pm87640File[];
extern const char g_pm87640Format[];

// Retail .data string literals owned by 0x86f80 (0x1eb3d8..0x1eb400), pending binding registration.
extern char g_pmCfgExtension[] = "";
extern char g_pmCfgSecond[] = "";
extern char g_pmCfgFirst[] = "";
extern char g_pmCfgSectionsDefault[] = "";
extern char g_pmCfgSetupSection[] = "setup";
extern char g_pmCfgPackDefault[] = "";
extern char g_pmCfgPackKey[] = "pack";
extern char g_pmCfgDelimiterFirst[] = ",";
extern char g_pmCfgDelimiterNext[] = ",";
}

static inline unsigned loadArchiveByClassName(const char *root, const char *name, const char *className) {
    for (int i = 0; i < 20; ++i) {
        if (_stricmp(className, g_packClassSlots[i].name) == 0) {
            PackClass packClass;
            packClass.handle = i;
            return Packman_LoadArchive(root, name, &packClass);
        }
    }
    g_reportFile = DR_STR(g_pm87640File, "D:\\Dev\\Projects\\DarkReign\\packman.c");
    g_reportLine = 423;
    Game_Report(2, DR_STR(g_pm87640Format, "Pack class [%s] not registered"), className);
    return 0;
}

// Independent recovery of GOG 2.1.0.46 DKREIGN.EXE RVA 0x86f80 (352 bytes, provisional_sub_86f80).
// Loads packman INI configuration: executes [setup] via Packman_ExecuteSetup and mounts comma-separated
// pack archives listed under each registered class section's `pack` key.
extern "C" unsigned __fastcall Packman_LoadConfig(const char *root, const char *name) {
    char path[0x104];
    char sections[0x400];
    char packs[0x1000];

    Path_JoinParts(path, root,
                   DR_STR(g_pmCfgFirst, ""),
                   DR_STR(g_pmCfgSecond, ""),
                   name,
                   DR_STR(g_pmCfgExtension, ""));
    if ((int)GetPrivateProfileStringA(0, 0, DR_STR(g_pmCfgSectionsDefault, ""),
                                      sections, sizeof(sections), path) > 0) {
        const char *section = sections;
        do {
            if (_stricmp(section, DR_STR(g_pmCfgSetupSection, "setup")) == 0) {
                Packman_ExecuteSetup(root, name);
            } else if ((int)GetPrivateProfileStringA(section,
                                                     DR_STR(g_pmCfgPackKey, "pack"),
                                                     DR_STR(g_pmCfgPackDefault, ""),
                                                     packs, sizeof(packs), path) > 0) {
                char *token = strtok(packs, DR_STR(g_pmCfgDelimiterFirst, ","));
                while (token) {
                    loadArchiveByClassName(root, token, section);
                    token = strtok(0, DR_STR(g_pmCfgDelimiterNext, ","));
                }
            }
            section += strlen(section) + 1;
        } while (*section != '\0');
    }
    return 1;
}
