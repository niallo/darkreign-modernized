#include "win32_shims/io.h"
#include <string.h>
#include "game_report.h"
// Provisional routine and helper names. ECX/EDX and RET evidence supports
// fastcall; concrete list layout and original source-level types remain open.
struct ProvisionalList { void *head; };
extern "C" {
char *__fastcall String_CopyBounded(char *, const char *, unsigned);
char *__fastcall String_AppendBounded(char *, const char *, unsigned);
void __fastcall provisional_sub_6ac30(void *);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
int __fastcall Save_HasHeaderArgument(char *);
int __fastcall Save_IsValidFile(char *);
void __fastcall Slist_AddItem(ProvisionalList *, int, char *, char *, int, int);
extern char retail_source_path_001d25f4[];
char wildcard_1d25ec[] = "\\*.*";
char failure_1d2618[] = "Unable to read directory [%s]";
char dot_1d2638[] = ".";
char parent_1d263c[] = "..";
char suffix_1d2640[] = ".sav";
char empty_1d2648[] = "";
char empty_1d264c[] = "";
int __fastcall provisional_Slist_c_routine_at_0x34fe0(ProvisionalList *list, const char *directory) {
    _finddata_t entry;
    char pattern[260];
    char path[260];
    String_CopyBounded(pattern, directory, sizeof(pattern));
    String_AppendBounded(pattern, wildcard_1d25ec, sizeof(pattern));
    provisional_sub_6ac30(list->head);
    intptr_t handle = _findfirst(pattern, &entry);
    if (handle == -1) {
        g_reportFile = retail_source_path_001d25f4;
        g_reportLine = 252;
        Game_Report(2, failure_1d2618, directory);
        return 0;
    }
    do {
        if (!memcmp(entry.name, dot_1d2638, 2) || !memcmp(entry.name, parent_1d263c, 3) || entry.attrib == _A_SUBDIR)
            continue;
        char *extension = entry.name;
        int done = 0;
        while (!done) {
            if (*extension == '.' || !*extension) done = 1;
            else ++extension;
        }
        if (*extension == '.' &&
            (extension[1] == 's' || extension[1] == 'S') &&
            (extension[2] == 'a' || extension[2] == 'A') &&
            (extension[3] == 'v' || extension[3] == 'V')) {
            *extension = 0;
            Path_JoinParts(path, directory, entry.name, empty_1d264c, empty_1d2648, suffix_1d2640);
            if (!Save_HasHeaderArgument(path) && Save_IsValidFile(path))
                Slist_AddItem(list, -6, entry.name, pattern, 0, 0);
        }
    } while (_findnext(handle, &entry) == 0);
    _findclose(handle);
    return 1;
}
}
