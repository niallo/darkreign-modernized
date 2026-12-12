#include "map_element.h"
// GOG decoded DKREIGN.EXE RVA 0x41620. Original name/types unknown.
// Provisional ABI: caller RVA 0xa3804 passes ECX; plain RET, EAX boolean.
// Fastcall free pointer argument is sufficient; member-function identity unknown.
// Observed dword fields +0xc/+0x18/+0x12c/+0x130 accessed without
// asserting an original aggregate layout. Map helper RET 8 supports four args.
extern "C" {
extern const char condition_1d5788[], path_1d578c[], path_1d57b4[];
void __fastcall Game_Assert(int, const char *, const char *);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
int __fastcall provisional_41620(unsigned char *u) {
    if (!u) Game_Assert(426, path_1d578c, condition_1d5788);
    if ((*reinterpret_cast<unsigned *>(u + 0x18) & 2) &&
        *reinterpret_cast<int *>(u + 0xc) == 1) {
        unsigned short v = Line_MapElementAt(*reinterpret_cast<int *>(u + 0x12c),
            *reinterpret_cast<int *>(u + 0x130), path_1d57b4, 429)->words[6];
        v &= 0x3e0;
        v >>= 5;
        int category = v;
        if (category == 5 || category == 2) return 1;
    }
    return 0;
}
}
