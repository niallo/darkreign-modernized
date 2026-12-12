/*
 * Retail RVA: 0x3f950, size 40 bytes (queue symbol: provisional_sub_3f950).
 * Truncates a backslash-delimited path string right after the previous
 * backslash, stripping the trailing component.
 */
#include <string.h>

extern "C" {

void __fastcall File_StripLastPathComponent(char *path)
{
    int index = (int)strlen(path) - 2;

    while (index >= 0) {
        if (path[index] == '\\') {
            path[index + 1] = '\0';
            return;
        }
        index--;
    }
}

}
