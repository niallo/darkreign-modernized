#include <stdlib.h>

extern "C" {
int __fastcall Config_ReadSectionString(const char *path, const char *section,
                                        const char *key, char *output,
                                        unsigned capacity);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3f340, 0x3f391), size 81 B.
// Queue symbol: provisional_sub_3f340.
extern "C" int __fastcall Config_ReadSectionIntPreserve(const char *path,
                                                        const char *section,
                                                        const char *key,
                                                        long *outValue) {
    char buffer[32];
    long value = *outValue;

    if (Config_ReadSectionString(path, section, key, buffer, sizeof(buffer))) {
        value = strtol(buffer, 0, 0);
        *outValue = value;
        return 1;
    }

    *outValue = value;
    return 0;
}
