#include "win32_shims/io.h"
#include <string.h>

#include "retail_strings.h"

struct Slist {
    void *items;
};

extern "C" {

extern const char *g_reportFile;
extern int g_reportLine;

extern const char g_slistWildcardSuffix[];
extern const char g_slistSourcePath[];
extern const char g_slistReadDirErrorFormat[];
extern const char g_slistCurrentDirName[];
extern const char g_slistParentDirName[];
extern const char g_slistSubdirEmptyPart1[];
extern const char g_slistSubdirEmptyPart2[];
extern const char g_slistSubdirEmptyPart3[];
extern const char g_slistFileEmptyPart1[];
extern const char g_slistFileEmptyPart2[];
extern const char g_slistFileEmptyPart3[];

char *__fastcall String_CopyBounded(char *dst, const char *src, unsigned int maxLen);
char *__fastcall String_AppendBounded(char *dst, const char *src, unsigned int maxLen);
void __fastcall provisional_sub_6ac30(void *list);
void __cdecl Game_Report(int level, const char *format, ...);
void __fastcall Path_JoinParts(char *output, const char *root, const char *part1,
                               const char *part2, const char *part3, const char *part4);
void __fastcall Slist_AddItem(Slist *list, int key, const char *text,
                              const char *data, int value, int maxLen);

// Retail RVA 0x35190 (364 B, D:\Dev\Projects\DarkReign\Slist.c, formerly provisional_sub_35190)
int __fastcall Slist_AddDirectoryEntries(Slist *list, const char *directory, int flags) {
    char path[260];
    struct _finddata_t findData;
    intptr_t handle;

    String_CopyBounded(path, directory, sizeof(path));
    String_AppendBounded(path, DR_STR(g_slistWildcardSuffix, "\\*.*"), sizeof(path));
    provisional_sub_6ac30(list->items);

    handle = _findfirst(path, &findData);
    if (handle == -1) {
        g_reportFile = DR_STR(g_slistSourcePath, "D:\\Dev\\Projects\\DarkReign\\Slist.c");
        g_reportLine = 328;
        Game_Report(2, DR_STR(g_slistReadDirErrorFormat, "Unable to read directory [%s]"), directory);
        return 0;
    }

    do {
        if (memcmp(findData.name, DR_STR(g_slistCurrentDirName, "."), 2) != 0 &&
            memcmp(findData.name, DR_STR(g_slistParentDirName, ".."), 3) != 0) {
            if (findData.attrib == _A_SUBDIR && (flags & 1)) {
                Path_JoinParts(path, directory, findData.name,
                               DR_STR(g_slistSubdirEmptyPart3, ""),
                               DR_STR(g_slistSubdirEmptyPart2, ""),
                               DR_STR(g_slistSubdirEmptyPart1, ""));
                Slist_AddItem(list, -6, findData.name, path, 0, 0);
            } else if (findData.attrib != _A_SUBDIR && (flags & 2)) {
                Path_JoinParts(path, directory, findData.name,
                               DR_STR(g_slistFileEmptyPart3, ""),
                               DR_STR(g_slistFileEmptyPart2, ""),
                               DR_STR(g_slistFileEmptyPart1, ""));
                Slist_AddItem(list, -6, findData.name, path, 0, 0);
            }
        }
    } while (_findnext(handle, &findData) == 0);

    _findclose(handle);
    return 1;
}

} // extern "C"
