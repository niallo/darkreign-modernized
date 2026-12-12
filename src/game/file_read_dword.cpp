#include <stdio.h>

extern "C" unsigned __fastcall File_ReadDword(FILE *stream)
{
    unsigned value;
    if (!fread(&value, 1, sizeof(value), stream))
        value = 0;
    return value;
}
