// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19814b, 0x1982ea) (415 bytes).
// Queue symbol: provisional_sub_19814b (zlib 1.0.4 inflate.c inflateInit2_, __cdecl).
//
// Validates the caller's zlib version string and z_stream size (0x38 bytes),
// checks for a non-null stream, clears stream->msg, installs default allocator
// and deallocator callbacks when null, allocates ZlibInflateState (0x18 bytes),
// handles negative windowBits (raw inflate / nowrap mode), validates windowBits
// in [8, 15], allocates the inflate blocks state via Zlib_InflateBlocksNew
// (passing zlib_adler32 when nowrap == 0, or null when nowrap != 0), cleans up
// via Zlib_InflateEnd on failure, resets inflate state via Zlib_InflateReset,
// and returns ZLIB_OK (0).
//
// Direct callees:
//   - RVA 0x1980bd: _Zlib_InflateEnd (claimed in src/zlib_1980bd.cpp)
//   - RVA 0x198020: _Zlib_InflateReset (unbound; zlib 1.0.4 inflateReset, __cdecl)
//   - RVA 0x19c28a: _Zlib_InflateBlocksNew (unbound; zlib 1.0.4 inflate_blocks_new, __cdecl)
// Referenced code addresses:
//   - RVA 0x198b95: _Zlib_DefaultAlloc (bound; zlib 1.0.4 zcalloc, __cdecl)
//   - RVA 0x198bc8: _Zlib_DefaultFree (bound; zlib 1.0.4 zcfree, __cdecl)
//   - RVA 0x198bf0: _zlib_adler32 (claimed in src/zlib_compress_helper.cpp)
// Data references:
//   - RVA 0x211dc0: _g_zlibInflateVersionString (unbound; .data string "1.0.4")
//
// Retail code at [0x19814b, 0x1982ea) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

#include "retail_strings.h"

enum ZlibStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_MEM_ERROR = -4,
    ZLIB_VERSION_ERROR = -6
};

struct ZlibInflateBlocksState;
struct ZlibStream;

typedef unsigned long (__cdecl *ZlibCheckFunc)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

// Layout of zlib 1.0.4 inflate.c internal_state (0x18 bytes):
//   +0x00 mode, +0x04 sub, +0x0c nowrap, +0x10 wbits, +0x14 blocks.
struct ZlibInflateState {
    int mode;
    union {
        unsigned int method;
        struct {
            unsigned long was;
            unsigned long need;
        } check;
        unsigned int marker;
    } sub;
    int nowrap;
    unsigned int wbits;
    ZlibInflateBlocksState *blocks;
};

// Layout of zlib 1.0.4 z_stream (0x38 bytes):
//   +0x18 msg, +0x1c state, +0x20 zalloc, +0x24 zfree, +0x28 opaque.
struct ZlibStream {
    unsigned char *nextIn;      // +0x00
    unsigned int availIn;       // +0x04
    unsigned long totalIn;      // +0x08
    unsigned char *nextOut;     // +0x0c
    unsigned int availOut;      // +0x10
    unsigned long totalOut;     // +0x14
    const char *msg;            // +0x18
    ZlibInflateState *state;    // +0x1c
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size); // +0x20
    void (__cdecl *zfree)(void *opaque, void *address);                           // +0x24
    void *opaque;               // +0x28
    int dataType;               // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

extern "C" {
extern const char g_zlibInflateVersionString[]; // RVA 0x211dc0 ("1.0.4")
void *__cdecl Zlib_DefaultAlloc(void *opaque, unsigned int items, unsigned int size); // RVA 0x198b95
void __cdecl Zlib_DefaultFree(void *opaque, void *address);                           // RVA 0x198bc8
unsigned long __cdecl zlib_adler32(
    unsigned long adler,
    const unsigned char *buf,
    unsigned int len);                                                                // RVA 0x198bf0
int __cdecl Zlib_InflateReset(ZlibStream *stream);                                    // RVA 0x198020
int __cdecl Zlib_InflateEnd(ZlibStream *stream);                                      // RVA 0x1980bd
ZlibInflateBlocksState *__cdecl Zlib_InflateBlocksNew(
    ZlibStream *stream,
    ZlibCheckFunc checkFn,
    unsigned int windowSize);                                                         // RVA 0x19c28a
}

extern "C" int __cdecl Zlib_InflateInit2(
    ZlibStream *stream,
    int windowBits,
    const char *version,
    int streamSize)
{
    if (version == 0 ||
        version[0] != DR_STR(g_zlibInflateVersionString, "1.0.4")[0] ||
        streamSize != (int)sizeof(ZlibStream)) {
        return ZLIB_VERSION_ERROR;
    }

    if (stream == 0) {
        return ZLIB_STREAM_ERROR;
    }

    stream->msg = 0;
    if (stream->zalloc == 0) {
        stream->zalloc = Zlib_DefaultAlloc;
        stream->opaque = 0;
    }
    if (stream->zfree == 0) {
        stream->zfree = Zlib_DefaultFree;
    }

    stream->state = (ZlibInflateState *)stream->zalloc(
        stream->opaque,
        1,
        sizeof(ZlibInflateState));
    if (stream->state == 0) {
        return ZLIB_MEM_ERROR;
    }

    stream->state->blocks = 0;
    stream->state->nowrap = 0;
    if (windowBits < 0) {
        windowBits = -windowBits;
        stream->state->nowrap = 1;
    }

    if (windowBits < 8 || windowBits > 15) {
        Zlib_InflateEnd(stream);
        return ZLIB_STREAM_ERROR;
    }

    stream->state->wbits = (unsigned int)windowBits;

    stream->state->blocks = Zlib_InflateBlocksNew(
        stream,
        stream->state->nowrap ? (ZlibCheckFunc)0 : zlib_adler32,
        1u << windowBits);
    if (stream->state->blocks == 0) {
        Zlib_InflateEnd(stream);
        return ZLIB_MEM_ERROR;
    }

    Zlib_InflateReset(stream);
    return ZLIB_OK;
}
