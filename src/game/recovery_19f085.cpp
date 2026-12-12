// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x19f085, 0x19f0a4) (31 bytes).
// Existing binding: _Zlib_InflateCodesFree (zlib 1.0.4 infcodes.c inflate_codes_free, __cdecl).
// Calls z->zfree(z->opaque, codes) using z_stream::zfree (+0x24) and z_stream::opaque (+0x28).

typedef void (__cdecl *ZlibFreeFunc)(void *opaque, void *address);

struct ZlibStream {
    unsigned char pad[0x24];
    ZlibFreeFunc zfree; // +0x24
    void *opaque;       // +0x28
};

extern "C" {
void __cdecl Zlib_InflateCodesFree(void *codes, ZlibStream *z) {
    z->zfree(z->opaque, codes);
}
}
