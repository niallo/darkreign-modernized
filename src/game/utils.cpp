// Provisional Utils.c reconstruction, decoded GOG 2.1.0.46.
// The observed successful rmdir return is zero; preserve that value rather
// than inventing a Boolean success convention. Names remain inferred.
#include <string.h>
#include "win32_shims/io.h"
#include "win32_shims/direct.h"
#include "game_report.h"
extern "C" {
char * __fastcall String_CopyBounded(char *, const char *, unsigned);
char * __fastcall String_AppendBounded(char *, const char *, unsigned);
extern char proposed_mask[];
extern char proposed_dot_directory[2], proposed_dotdot_directory[3];
extern char proposed_dot_file[2], proposed_dotdot_file[3];
extern char proposed_file_path[];
extern char proposed_dir_path[];
extern char proposed_unlink_format[];
extern char proposed_rmdir_format[];
}

extern "C" int __fastcall provisional_sub_3fea0(const char *directory) {
    char path[260];
    struct _finddata_t data;
    intptr_t handle;
    String_CopyBounded(path, directory, sizeof(path));
    String_AppendBounded(path, proposed_mask, sizeof(path));
    handle = _findfirst(path, &data);
    if (handle != -1) {
        do {
            if (memcmp(data.name, proposed_dot_directory, 2) && memcmp(data.name, proposed_dotdot_directory, 3) && data.attrib == 0x10) {
                strrchr(path, '\\')[1] = 0;
                strcat(path, data.name);
                if (!provisional_sub_3fea0(path))
                    return 0;
            }
        } while (_findnext(handle, &data) == 0);
        _findclose(handle);
    }
    handle = _findfirst(path, &data);
    if (handle != -1) {
        do {
            if (memcmp(data.name, proposed_dot_file, 2) && memcmp(data.name, proposed_dotdot_file, 3) && data.attrib != 0x10) {
                strrchr(path, '\\')[1] = 0;
                strcat(path, data.name);
                if (_unlink(path)) {
                    g_reportFile = proposed_file_path;
                    g_reportLine = 1397;
                    Game_Report(2, proposed_unlink_format, path);
                    return 0;
                }
            }
        } while (_findnext(handle, &data) == 0);
        _findclose(handle);
    }
    *strrchr(path, '\\') = 0;
    int result = _rmdir(path);
    if (result) {
        g_reportFile = proposed_dir_path;
        g_reportLine = 1412;
        Game_Report(2, proposed_rmdir_format, path);
        return 0;
    }
    return result;
}

// Retained admitted neighbour controls, copied without changing src/utils.cpp.
#include "utils.h"

#include <string.h>

extern "C" void __fastcall Path_CopyBasename(char *destination, const char *path) {
    const char *separator = strrchr(path, '\\');
    if (!separator)
        separator = strrchr(path, ':');
    if (!separator)
        strcpy(destination, path);
    else
        strcpy(destination, separator + 1);
}

extern "C" void __fastcall Path_CopyDirectory(char *destination, const char *path) {
    strcpy(destination, path);
    char *separator = strrchr(destination, '\\');
    if (!separator)
        separator = strrchr(destination, ':');
    if (!separator)
        destination[0] = '\0';
    else
        *separator = '\0';
}
