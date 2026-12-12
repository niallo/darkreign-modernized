// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x3f150 (124 bytes)
// Queue symbol: provisional_sub_3f150

#include <string.h>

extern "C" {
void __fastcall String_CopyBounded(char *dest, const char *src, int maxLen);

int __fastcall CmdLine_FindOptionValue(int argc, const char *const *argv, const char *prefix, char *outValue, int outSize) {
    int prefixLen = (int)strlen(prefix);
    for (int i = 1; i < argc; ++i) {
        if (_strnicmp(argv[i], prefix, prefixLen) == 0) {
            String_CopyBounded(outValue, argv[i] + prefixLen, outSize);
            return 1;
        }
    }
    return 0;
}
}
