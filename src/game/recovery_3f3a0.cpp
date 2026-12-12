#include <stdlib.h>

extern "C" {
int __fastcall Config_ReadSectionString(const char *path, const char *section,
                                        const char *key, char *output,
                                        unsigned capacity);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3f3a0, 0x3f3e5), size 69 B.
// Queue symbol: provisional_sub_3f3a0.
extern "C" int __fastcall Config_ReadSectionInt(const char *path,
                                                const char *section,
                                                const char *key,
                                                long *outValue) {
    char buffer[32];

    if (Config_ReadSectionString(path, section, key, buffer, sizeof(buffer))) {
        *outValue = strtol(buffer, 0, 0);
        return 1;
    }

    return 0;
}
