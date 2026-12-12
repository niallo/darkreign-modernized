// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x196050, 0x196080) (48 bytes).
// Existing binding: _zlib_deflateInit_ (zlib 1.0.4 deflate.c deflateInit_, __cdecl).
// Forwards to _zlib_deflateInit2_(strm, level, Z_DEFLATED=8, MAX_WBITS=15,
// DEF_MEM_LEVEL=8, Z_DEFAULT_STRATEGY=0, version, stream_size) at RVA 0x196080.

extern "C" {
int __cdecl zlib_deflateInit2_(
    void *strm,
    int level,
    int method,
    int windowBits,
    int memLevel,
    int strategy,
    const char *version,
    int stream_size);

int __cdecl zlib_deflateInit_(void *strm, int level, const char *version, int stream_size) {
    return zlib_deflateInit2_(strm, level, 8, 15, 8, 0, version, stream_size);
}
}
