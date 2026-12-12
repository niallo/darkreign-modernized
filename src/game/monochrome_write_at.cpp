// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xd6c90, 0xd6cc4) (52 bytes).
// Existing binding symbol: _Monochrome_WriteAt (also legacy _provisional_sub_d6c90).
// Retail body is hand-written x86 assembly (enter 0,0; mul dl; lodsb; stosw)
// writing a NUL-terminated string with monochrome text attribute 0x07 to MDA
// text memory at 0xb0000 + rowOffset + x * 2. Reconstructed in ordinary C++
// for behavioral admission.

extern "C" void __cdecl Monochrome_WriteAt(int x, int y, const char *text) {
    unsigned int rowBits = static_cast<unsigned int>(y);
    unsigned int rowOffset = (rowBits & 0xffff0000u) | ((rowBits & 0xffu) * 160u);
    unsigned int addr = 0xb0000u + rowOffset + static_cast<unsigned int>(x) * 2u;
    unsigned short *dst = reinterpret_cast<unsigned short *>(addr);
    const unsigned char *src = reinterpret_cast<const unsigned char *>(text);
    while (*src != 0) {
        *dst++ = static_cast<unsigned short>(0x0700u | *src++);
    }
}
