// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x1982ea, 0x198310) (38 bytes).
// Existing binding: _Zlib_InflateInit (zlib 1.0.4 inflate.c inflateInit_, __cdecl).
// Forwards to _Zlib_InflateInit2(z, DEF_WBITS=15, version, stream_size) at RVA 0x19814b.

extern "C" {
int __cdecl Zlib_InflateInit2(void *z, int windowBits, const char *version, int stream_size);

int __cdecl Zlib_InflateInit(void *z, const char *version, int stream_size) {
    return Zlib_InflateInit2(z, 15, version, stream_size);
}
}
