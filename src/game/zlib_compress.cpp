// GOG 2.1.0.46 DKREIGN.EXE decoded [0x195e80, 0x195f61) (225 bytes).
// Existing binding: _zlib_compress -> 0x195e80.
// Retail routine: _zlib_compress (zlib 1.0.4 compress.c compress, __cdecl).
//
// Compresses `sourceLen` bytes from `source` into `dest` using a stack-local
// ZlibStream (0x38 bytes) and default compression (-1). Initializes the stream
// with zlib_deflateInit_, runs a single zlib_deflate(..., ZLIB_FINISH) pass,
// cleans up via Zlib_DeflateEnd, updates *destLen with stream.totalOut on
// ZLIB_STREAM_END, and maps an unfinished ZLIB_OK return to ZLIB_BUF_ERROR (-5).
//
// Caller:
//   - RVA 0x195210 (net_trans_package_files.cpp)
// Direct callees:
//   - RVA 0x196050: _zlib_deflateInit_ (zlib 1.0.4 deflate.c deflateInit_, __cdecl)
//   - RVA 0x1967c9: _zlib_deflate (claimed in src/zlib_deflate.cpp)
//   - RVA 0x196cda: _Zlib_DeflateEnd (claimed in src/zlib_deflate_196cda.cpp)
// Data references:
//   - RVA 0x211cf4: _g_zlibCompressVersionString (.data string "1.0.4")

#include "retail_strings.h"

enum {
    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_BUF_ERROR = -5,
    ZLIB_FINISH = 4,
    ZLIB_DEFAULT_COMPRESSION = -1
};

struct ZlibDeflateState;

struct ZlibStream {
    unsigned char *nextIn;      // +0x00
    unsigned int availIn;       // +0x04
    unsigned long totalIn;      // +0x08
    unsigned char *nextOut;     // +0x0c
    unsigned int availOut;      // +0x10
    unsigned long totalOut;     // +0x14
    const char *msg;            // +0x18
    ZlibDeflateState *state;    // +0x1c
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size); // +0x20
    void (__cdecl *zfree)(void *opaque, void *address);                           // +0x24
    void *opaque;               // +0x28
    int dataType;               // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

extern "C" {
extern const char g_zlibCompressVersionString[]; // RVA 0x211cf4 ("1.0.4")
int __cdecl zlib_deflateInit_(ZlibStream *stream, int level, const char *version, int streamSize); // RVA 0x196050
int __cdecl zlib_deflate(ZlibStream *stream, int flush);                                           // RVA 0x1967c9
int __cdecl Zlib_DeflateEnd(ZlibStream *stream);                                                   // RVA 0x196cda
}

extern "C" int __cdecl zlib_compress(
    unsigned char *dest,
    unsigned long *destLen,
    const unsigned char *source,
    unsigned long sourceLen)
{
    ZlibStream stream;
    int err;

    stream.nextIn = (unsigned char *)source;
    stream.availIn = (unsigned int)sourceLen;
    stream.nextOut = dest;
    stream.availOut = (unsigned int)*destLen;
    if ((unsigned long)stream.availOut != *destLen) {
        return ZLIB_BUF_ERROR;
    }

    stream.zalloc = 0;
    stream.zfree = 0;
    stream.opaque = 0;

    err = zlib_deflateInit_(
        &stream,
        ZLIB_DEFAULT_COMPRESSION,
        DR_STR(g_zlibCompressVersionString, "1.0.4"),
        (int)sizeof(ZlibStream));
    if (err != ZLIB_OK) {
        return err;
    }

    err = zlib_deflate(&stream, ZLIB_FINISH);
    if (err != ZLIB_STREAM_END) {
        Zlib_DeflateEnd(&stream);
        return err == ZLIB_OK ? ZLIB_BUF_ERROR : err;
    }
    *destLen = stream.totalOut;

    err = Zlib_DeflateEnd(&stream);
    return err;
}
