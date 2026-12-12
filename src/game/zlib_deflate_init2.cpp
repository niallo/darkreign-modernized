// GOG 2.1.0.46 DKREIGN.EXE decoded [0x196080, 0x1963b8) (824 bytes).
// Retail routine: _zlib_deflateInit2_ (zlib 1.0.4 deflate.c deflateInit2_, __cdecl).
//
// Validates the caller's zlib version string and z_stream size, installs default
// allocator/deallocator callbacks when null, normalizes compression level and
// negative windowBits (raw deflate / noheader mode), validates all parameter
// ranges, allocates ZlibDeflateState (0x16b8 bytes) and its four working buffers
// (window, prev, head, overlay/pendingBuf), handles allocation failure via
// Zlib_DeflateEnd, partitions overlay into dBuf/lBuf, stores level/strategy/method,
// and finishes initialization via Zlib_DeflateReset.
//
// Direct callees:
//   - RVA 0x196cda: _Zlib_DeflateEnd (claimed in src/zlib_deflate_196cda.cpp)
//   - RVA 0x196577: _Zlib_DeflateReset (zlib 1.0.4 deflateReset, __cdecl)
// Referenced code addresses (stored into stream->zalloc / stream->zfree):
//   - RVA 0x198b95: _Zlib_DefaultAlloc (zlib 1.0.4 zcalloc, __cdecl)
//   - RVA 0x198bc8: _Zlib_DefaultFree (zlib 1.0.4 zcfree, __cdecl)
// Data references:
//   - RVA 0x211db8: _g_zlibVersionString (.data string "1.0.4")
//   - RVA 0x211e50: _g_zlibMemErrorMsg (.data const char * -> "insufficient memory")

#include "retail_strings.h"

enum {
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_MEM_ERROR = -4,
    ZLIB_VERSION_ERROR = -6,
    ZLIB_DEFAULT_COMPRESSION = -1,
    ZLIB_HUFFMAN_ONLY = 2,
    ZLIB_DEFLATED = 8,
    ZLIB_MAX_MEM_LEVEL = 9,
    ZLIB_MIN_MATCH = 3,
    ZLIB_HEAP_SIZE = 573,
    ZLIB_D_CODES = 30,
    ZLIB_BL_CODES = 19,
    ZLIB_MAX_BITS = 15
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

struct ZlibCtData {
    unsigned short freqOrCode;
    unsigned short dadOrLen;
};

struct ZlibTreeDesc {
    ZlibCtData *dynTree;
    int maxCode;
    const void *statDesc;
};

struct ZlibDeflateState {
    ZlibStream *stream;                 // +0x0000
    int status;                         // +0x0004
    unsigned char *pendingBuf;          // +0x0008
    unsigned char *pendingOut;          // +0x000c
    int pending;                        // +0x0010
    int noheader;                       // +0x0014
    unsigned char dataType;             // +0x0018
    unsigned char method;               // +0x0019
    int lastFlush;                      // +0x001c
    unsigned int wSize;                 // +0x0020
    unsigned int wBits;                 // +0x0024
    unsigned int wMask;                 // +0x0028
    unsigned char *window;              // +0x002c
    unsigned long windowSize;           // +0x0030
    unsigned short *prev;               // +0x0034
    unsigned short *head;               // +0x0038
    unsigned int insH;                  // +0x003c
    unsigned int hashSize;              // +0x0040
    unsigned int hashBits;              // +0x0044
    unsigned int hashMask;              // +0x0048
    unsigned int hashShift;             // +0x004c
    long blockStart;                    // +0x0050
    unsigned int matchLength;           // +0x0054
    unsigned int prevMatch;             // +0x0058
    int matchAvailable;                 // +0x005c
    unsigned int strStart;              // +0x0060
    unsigned int matchStart;            // +0x0064
    unsigned int lookahead;             // +0x0068
    unsigned int prevLength;            // +0x006c
    unsigned int maxChainLength;        // +0x0070
    unsigned int maxLazyMatch;          // +0x0074
    int level;                          // +0x0078
    int strategy;                       // +0x007c
    unsigned int goodMatch;             // +0x0080
    int niceMatch;                      // +0x0084
    ZlibCtData dynLtree[ZLIB_HEAP_SIZE];              // +0x0088
    ZlibCtData dynDtree[2 * ZLIB_D_CODES + 1];        // +0x097c
    ZlibCtData blTree[2 * ZLIB_BL_CODES + 1];         // +0x0a70
    ZlibTreeDesc lDesc;                 // +0x0b0c
    ZlibTreeDesc dDesc;                 // +0x0b18
    ZlibTreeDesc blDesc;                // +0x0b24
    unsigned short blCount[ZLIB_MAX_BITS + 1];        // +0x0b30
    int heap[ZLIB_HEAP_SIZE];           // +0x0b50
    int heapLen;                        // +0x1444
    int heapMax;                        // +0x1448
    unsigned char depth[ZLIB_HEAP_SIZE];              // +0x144c
    unsigned char *lBuf;                // +0x168c
    unsigned int litBufSize;            // +0x1690
    unsigned int lastLit;               // +0x1694
    unsigned short *dBuf;               // +0x1698
    unsigned long optLen;               // +0x169c
    unsigned long staticLen;            // +0x16a0
    unsigned long compressedLen;        // +0x16a4
    unsigned int matches;               // +0x16a8
    int lastEobLen;                     // +0x16ac
    unsigned short biBuf;               // +0x16b0
    int biValid;                        // +0x16b4
};

extern "C" {
extern const char g_zlibVersionString[];  // RVA 0x211db8 ("1.0.4")
extern const char *g_zlibMemErrorMsg;     // RVA 0x211e50 (z_errmsg[2 - Z_MEM_ERROR])
void *__cdecl Zlib_DefaultAlloc(void *opaque, unsigned int items, unsigned int size); // RVA 0x198b95
void __cdecl Zlib_DefaultFree(void *opaque, void *address);                           // RVA 0x198bc8
int __cdecl Zlib_DeflateEnd(ZlibStream *stream);                                      // RVA 0x196cda
int __cdecl Zlib_DeflateReset(ZlibStream *stream);                                    // RVA 0x196577
}

extern "C" int __cdecl zlib_deflateInit2_(
    ZlibStream *stream,
    int level,
    int method,
    int windowBits,
    int memLevel,
    int strategy,
    const char *version,
    int streamSize)
{
    ZlibDeflateState *state;
    int noheader = 0;
    unsigned short *overlay;

    if (version == 0 ||
        version[0] != DR_STR(g_zlibVersionString, "1.0.4")[0] ||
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

    if (level == ZLIB_DEFAULT_COMPRESSION) {
        level = 6;
    }

    if (windowBits < 0) {
        noheader = 1;
        windowBits = -windowBits;
    }

    if (memLevel < 1 || memLevel > ZLIB_MAX_MEM_LEVEL ||
        method != ZLIB_DEFLATED ||
        windowBits < 8 || windowBits > 15 ||
        level < 0 || level > 9 ||
        strategy < 0 || strategy > ZLIB_HUFFMAN_ONLY) {
        return ZLIB_STREAM_ERROR;
    }

    state = (ZlibDeflateState *)stream->zalloc(stream->opaque, 1, sizeof(ZlibDeflateState));
    if (state == 0) {
        return ZLIB_MEM_ERROR;
    }

    stream->state = state;
    state->stream = stream;
    state->noheader = noheader;
    state->wBits = (unsigned int)windowBits;
    state->wSize = 1u << state->wBits;
    state->wMask = state->wSize - 1;

    state->hashBits = (unsigned int)(memLevel + 7);
    state->hashSize = 1u << state->hashBits;
    state->hashMask = state->hashSize - 1;
    state->hashShift = (state->hashBits + ZLIB_MIN_MATCH - 1) / ZLIB_MIN_MATCH;

    state->window = (unsigned char *)stream->zalloc(stream->opaque, state->wSize, 2 * sizeof(unsigned char));
    state->prev = (unsigned short *)stream->zalloc(stream->opaque, state->wSize, sizeof(unsigned short));
    state->head = (unsigned short *)stream->zalloc(stream->opaque, state->hashSize, sizeof(unsigned short));

    state->litBufSize = 1u << (memLevel + 6);

    overlay = (unsigned short *)stream->zalloc(stream->opaque, state->litBufSize, sizeof(unsigned short) + 2);
    state->pendingBuf = (unsigned char *)overlay;

    if (state->window == 0 || state->prev == 0 || state->head == 0 || state->pendingBuf == 0) {
        stream->msg = g_zlibMemErrorMsg;
        Zlib_DeflateEnd(stream);
        return ZLIB_MEM_ERROR;
    }

    state->dBuf = overlay + state->litBufSize / sizeof(unsigned short);
    state->lBuf = state->pendingBuf + (1 + sizeof(unsigned short)) * state->litBufSize;

    state->level = level;
    state->strategy = strategy;
    state->method = (unsigned char)method;

    return Zlib_DeflateReset(stream);
}
