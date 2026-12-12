// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x57a20, 0x57a94) (116 B).
// Queue @Damage_ParseOffenseCode@4.
// Retain repeated toupper calls (including digit conversion) and unsigned bytes.
#include <string.h>
#include <ctype.h>

extern "C" int __fastcall Damage_ParseOffenseCode(const char *code)
{
    if (strlen(code) == 2 && toupper((unsigned char)code[0]) >= 'A' &&
        toupper((unsigned char)code[0]) <= 'Z') {
        unsigned char digit = code[1];
        if (digit >= '0' && digit <= '9') {
            return (toupper((unsigned char)code[0]) - 'A') * 10 + toupper(digit) - '0';
        }
    }
    return -1;
}
