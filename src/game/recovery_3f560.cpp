#include <stdlib.h>

extern "C" {
int __fastcall Config_ReadSectionString(const char *path, const char *section,
                                        const char *key, char *output,
                                        unsigned capacity);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3f560, 0x3f5a5), size 69 B.
// Queue symbol: provisional_sub_3f560.
extern "C" int __fastcall Config_ReadSectionUint(const char *path,
                                                 const char *section,
                                                 const char *key,
                                                 unsigned long *outValue) {
    char buffer[32];

    if (Config_ReadSectionString(path, section, key, buffer, sizeof(buffer))) {
        *outValue = strtoul(buffer, 0, 0);
        return 1;
    }

    return 0;
}
