// GOG 2.1.0.46 DKREIGN.EXE decoded [0x195f70, 0x19604a) (218 bytes).
// Queue symbol: _uncompress (zlib 1.0.4 uncompr.c uncompress, __cdecl).
//
// Decompresses source[0..sourceLen) into dest[0..*destLen) using a local
// ZlibStream:
//   - Initializes stream.nextIn, stream.availIn, stream.nextOut, stream.availOut
//     and checks for 32-bit truncation against sourceLen and *destLen
//     (returning ZLIB_BUF_ERROR = -5 on mismatch).
//   - Clears stream.zalloc and stream.zfree (leaving stream.opaque to
//     Zlib_InflateInit2's default-allocator path, matching retail).
//   - Calls Zlib_InflateInit(&stream, "1.0.4", sizeof(ZlibStream)); returns
//     the error code immediately if != ZLIB_OK (0).
//   - Calls Zlib_Inflate(&stream, ZLIB_FINISH (4)). If the result is not
//     ZLIB_STREAM_END (1), calls Zlib_InflateEnd(&stream) and returns err.
//   - Otherwise writes *destLen = stream.totalOut and returns
//     Zlib_InflateEnd(&stream).
//
// Direct callees:
//   - RVA 0x1982ea: _Zlib_InflateInit (unbound; zlib 1.0.4 inflateInit_, __cdecl)
//   - RVA 0x198310: _Zlib_Inflate (unbound; zlib 1.0.4 inflate, __cdecl)
//   - RVA 0x1980bd: _Zlib_InflateEnd (claimed in src/zlib_1980bd.cpp)
// Data references:
//   - RVA 0x211cfc: _g_zlibUncompressVersionString (unbound; .data string "1.0.4")
//
// Retail code at [0x195f70, 0x19604a) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

#include "retail_strings.h"

enum ZlibStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_BUF_ERROR = -5
};

enum ZlibFlush {
    ZLIB_FINISH = 4
};

struct ZlibInflateState;

// Layout of zlib 1.0.4 z_stream (0x38 bytes):
//   +0x00 nextIn, +0x04 availIn, +0x08 totalIn,
//   +0x0c nextOut, +0x10 availOut, +0x14 totalOut,
//   +0x18 msg, +0x1c state, +0x20 zalloc, +0x24 zfree,
//   +0x28 opaque, +0x2c dataType, +0x30 adler, +0x34 reserved.
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    ZlibInflateState *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
    int dataType;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" {
extern const char g_zlibUncompressVersionString[]; // RVA 0x211cfc ("1.0.4")
int __cdecl Zlib_InflateInit(
    ZlibStream *stream,
    const char *version,
    int streamSize);                               // RVA 0x1982ea
int __cdecl Zlib_Inflate(
    ZlibStream *stream,
    int flush);                                    // RVA 0x198310
int __cdecl Zlib_InflateEnd(ZlibStream *stream);   // RVA 0x1980bd
}

extern "C" int __cdecl uncompress(
    unsigned char *dest,
    unsigned long *destLen,
    const unsigned char *source,
    unsigned long sourceLen)
{
    ZlibStream stream;
    int err;

    stream.nextIn = const_cast<unsigned char *>(source);
    stream.availIn = static_cast<unsigned int>(sourceLen);
    if (static_cast<unsigned long>(stream.availIn) != sourceLen) {
        return ZLIB_BUF_ERROR;
    }

    stream.nextOut = dest;
    stream.availOut = static_cast<unsigned int>(*destLen);
    if (static_cast<unsigned long>(stream.availOut) != *destLen) {
        return ZLIB_BUF_ERROR;
    }

    stream.zalloc = 0;
    stream.zfree = 0;

    err = Zlib_InflateInit(
        &stream,
        DR_STR(g_zlibUncompressVersionString, "1.0.4"),
        static_cast<int>(sizeof(stream)));
    if (err != ZLIB_OK) {
        return err;
    }

    err = Zlib_Inflate(&stream, ZLIB_FINISH);
    if (err != ZLIB_STREAM_END) {
        Zlib_InflateEnd(&stream);
        return err;
    }

    *destLen = stream.totalOut;
    err = Zlib_InflateEnd(&stream);
    return err;
}
