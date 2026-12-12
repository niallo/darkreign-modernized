// Reconstruction of Mp_SetDefinitionNames (legacy binding: @tfmap_helper_10@12).
// Target: GOG 2.1.0.46 decoded DKREIGN.EXE [0x55620, 0x556b1), 145 bytes.
// Compiler profile: vc42-squad.
//
// Retail allocates strlen(names[i]) bytes via Game_Allocate and copies the
// NUL-terminated string into the buffer via strcpy; this reconstruction
// preserves the exact retail allocation size and copy behavior.

#include <stddef.h>
#include <string.h>

struct MpDefinitionOwner {
    unsigned char unknown00[624];
    int index; // arm64: 624 (i386 +0x230)
};

extern "C" {
extern char *mpDefinitionNames[200][6]; // RVA 0x330340
extern int mpEnd[200];                  // RVA 0x3328f0

void *__fastcall Game_Allocate(unsigned int size);

void __fastcall Mp_SetDefinitionNames(MpDefinitionOwner *owner, char (*names)[64], int count)
{
    mpEnd[owner->index] = count;
    for (int i = 0; i < count; ++i) {
        char *copy = static_cast<char *>(Game_Allocate(strlen(names[i]) + 1));
        strcpy(copy, names[i]);
        mpDefinitionNames[owner->index][i] = copy;
    }
}
}
