// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x19bf1a, 0x19bf58) (62 bytes).
// Identified as zlib 1.0.4 bi_reverse (trees.c), compiled __cdecl.
// Existing binding: _zlib_bi_reverse -> 0x19bf1a.
// Direct callers: RVA 0x199102, RVA 0x1992c4.
// Leaf routine: no external calls or data references.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

extern "C" unsigned __cdecl zlib_bi_reverse(unsigned code, int len) {
    unsigned res = 0;
    do {
        res |= code & 1;
        code >>= 1;
        res <<= 1;
    } while (--len > 0);
    return res >> 1;
}
