#include <string.h>

extern "C" const char *__fastcall Debug_GetPathBasename(const char *path)
{
    int atBase = 0;
    const char *basename = path + strlen(path);
    do {
        if (basename == path) {
            atBase = 1;
        } else {
            const char ch = *--basename;
            if (ch == '\\' || ch == ':') {
                atBase = 1;
                ++basename;
            }
        }
    } while (!atBase);
    return basename;
}
