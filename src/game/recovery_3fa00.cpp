#include <string.h>
#include <time.h>

// GOG 2.1.0.46 DKREIGN.EXE RVA [0x3fa00, 0x3fa5f), size 95 B.
// Queue symbol: provisional_sub_3fa00.
extern "C" void __fastcall Utils_FormatCurrentTime(char *dest) {
    time_t now;
    time(&now);
    strcpy(dest, ctime(&now));
    dest[strlen(dest) - 1] = '\0';
}
