/*
 * RVA 0xd6c63 (45 B), profile vc42-squad
 * Queue symbol: provisional_sub_d6c63
 * Retail body is hand-written x86 assembly (enter 0,0 / leave / ret) writing
 * a character with bright-white attribute (0x0f) to MDA monochrome text VRAM
 * at physical address 0xb0000 + ((y & 0xffff0000) | ((y & 0xff) * 160)) + 2*x.
 */

#include "dr_types.h"

extern "C" void __cdecl Mono_PutChar(int x, int y, int ch)
{
    unsigned int rowOffset = ((unsigned int)y & 0xffff0000u) | ((unsigned int)(unsigned char)y * 160u);
    unsigned int addr = rowOffset + (unsigned int)x * 2u + 0xb0000u;
    *(unsigned short *)(dr_uptr)addr = (unsigned short)(0x0f00u | (unsigned char)ch);
}
