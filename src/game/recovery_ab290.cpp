// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xab290, 0xab32d) (157 bytes), profile vc42-squad.
// Queue symbol: provisional_sub_ab290.
// Copies a C string from src to dst and trims trailing whitespace characters.

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

extern "C" void __fastcall String_CopyTrimTrailingSpace(char *dst, const char *src)
{
    strcpy(dst, src);
    int i = static_cast<int>(strlen(dst));
    while (i-- >= 0) {
        if (!(MB_CUR_MAX > 1
                  ? _isctype(static_cast<unsigned char>(dst[i]), _SPACE)
                  : (_pctype[static_cast<unsigned char>(dst[i])] & _SPACE))) {
            dst[i + 1] = '\0';
            return;
        }
    }
    dst[0] = '\0';
}
