// Retail RVA: 0x1794d0 (101 B), profile: vc42-squad
// Queue symbol: provisional_sub_1794d0 -> @Shell_ReadSaveHeader@8

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
FILE* __fastcall Game_FOpen(const char* path, const char* mode);
extern char g_shellReadBinaryMode[];

void __fastcall Shell_ReadSaveHeader(const char* path, unsigned short* outHeader) {
    int extraField1;
    int extraField2;
    FILE* file = Game_FOpen(path, DR_STR(g_shellReadBinaryMode, "rb"));
    if (file == 0) {
        *outHeader = 0;
        return;
    }
    fread(outHeader, 0x240, 1, file);
    fread(&extraField1, 4, 1, file);
    fread(&extraField2, 4, 1, file);
    fclose(file);
}
}
