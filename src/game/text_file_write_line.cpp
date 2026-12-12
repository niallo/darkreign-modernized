#include <stdio.h>
#include <string.h>

// Retail RVA 0x3f0c0 (131 B), provisional_sub_3f0c0
extern "C" void *__fastcall Game_Allocate(unsigned int size);
extern "C" void __fastcall Game_FreeSlot(void **slot);

extern "C" int __fastcall TextFile_WriteLine(const char *line, FILE *stream)
{
    unsigned int length;
    char *buffer;
    int result;

    length = strlen(line);
    buffer = (char *)Game_Allocate(length + 2);
    strcpy(buffer, line);
    buffer[length] = '\n';
    buffer[length + 1] = '\0';
    result = fputs(buffer, stream);
    Game_FreeSlot((void **)&buffer);
    return (result == EOF) ? -1 : 0;
}
