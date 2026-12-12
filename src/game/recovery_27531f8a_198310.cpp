// GOG 2.1.0.46 DKREIGN.EXE decoded [0x198310, 0x19892b) (1563 bytes).
// Existing binding: _Zlib_Inflate (zlib 1.0.4 inflate.c inflate, __cdecl).
//
// Note on assigned span [0x198310, 0x198b7a) (2154 bytes):
//   Retail [0x198310, 0x198b7a) contains three distinct __cdecl functions from
//   zlib 1.0.4 inflate.c:
//     - [0x198310, 0x19892b) (1563 bytes): _Zlib_Inflate (inflate)
//     - [0x19892b, 0x198a04) (217 bytes):  inflateSetDictionary (separate function)
//     - [0x198a04, 0x198b7a) (374 bytes):  inflateSync (separate function)
//   This file implements _Zlib_Inflate at [0x198310, 0x19892b).
//
// Direct callees:
//   - RVA 0x19c345: _Zlib_InflateBlocks (claimed in src/zlib_inflate_blocks.cpp)
//   - RVA 0x19c190: _Zlib_InflateBlocksReset (claimed in src/zlib_19c190.cpp)
// Data references (all existing bindings in config/bindings.json):
//   - RVA 0x211dc8: _g_zlibUnknownCompressionMethodMsg ("unknown compression method")
//   - RVA 0x211de4: _g_zlibInvalidWindowSizeMsg ("invalid window size")
//   - RVA 0x211df8: _g_zlibIncorrectHeaderCheckMsg ("incorrect header check")
//   - RVA 0x211e10: _g_zlibNeedDictionaryMsg ("need dictionary")
//   - RVA 0x211e20: _g_zlibIncorrectDataCheckMsg ("incorrect data check")
//
// Retail code at [0x198310, 0x19892b) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

#include "retail_strings.h"

enum ZlibStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_NEED_DICT = 2,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_DATA_ERROR = -3,
    ZLIB_BUF_ERROR = -5
};

enum ZlibInflateMode {
    ZLIB_INFLATE_METHOD = 0,
    ZLIB_INFLATE_FLAG = 1,
    ZLIB_INFLATE_DICT4 = 2,
    ZLIB_INFLATE_DICT3 = 3,
    ZLIB_INFLATE_DICT2 = 4,
    ZLIB_INFLATE_DICT1 = 5,
    ZLIB_INFLATE_DICT0 = 6,
    ZLIB_INFLATE_BLOCKS = 7,
    ZLIB_INFLATE_CHECK4 = 8,
    ZLIB_INFLATE_CHECK3 = 9,
    ZLIB_INFLATE_CHECK2 = 10,
    ZLIB_INFLATE_CHECK1 = 11,
    ZLIB_INFLATE_DONE = 12,
    ZLIB_INFLATE_BAD = 13
};

struct ZlibInflateBlocksState;
struct ZlibStream;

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

// Layout of zlib 1.0.4 z_stream (0x38 bytes).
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
extern const char g_zlibUnknownCompressionMethodMsg[]; // RVA 0x211dc8
extern const char g_zlibInvalidWindowSizeMsg[];        // RVA 0x211de4
extern const char g_zlibIncorrectHeaderCheckMsg[];     // RVA 0x211df8
extern const char g_zlibNeedDictionaryMsg[];           // RVA 0x211e10
extern const char g_zlibIncorrectDataCheckMsg[];       // RVA 0x211e20

int __cdecl Zlib_InflateBlocks(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    int status);                                       // RVA 0x19c345
void __cdecl Zlib_InflateBlocksReset(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    unsigned long *checkOut);                          // RVA 0x19c190
}

#define ZLIB_DEFLATED 8
#define ZLIB_PRESET_DICT 0x20

#define ZLIB_NEED_BYTE \
    do { \
        if (stream->availIn == 0) { \
            return status; \
        } \
        status = ZLIB_OK; \
    } while (0)

#define ZLIB_NEXT_BYTE \
    (stream->availIn--, stream->totalIn++, *stream->nextIn++)

extern "C" int __cdecl Zlib_Inflate(ZlibStream *stream, int flush) {
    int status;
    unsigned int byteVal;

    if (stream == 0 || stream->state == 0 || stream->nextIn == 0 || flush < 0) {
        return ZLIB_STREAM_ERROR;
    }

    status = ZLIB_BUF_ERROR;
    for (;;) {
        switch (stream->state->mode) {
        case ZLIB_INFLATE_METHOD:
            ZLIB_NEED_BYTE;
            stream->state->sub.method = ZLIB_NEXT_BYTE;
            if ((stream->state->sub.method & 0xf) != ZLIB_DEFLATED) {
                stream->state->mode = ZLIB_INFLATE_BAD;
                stream->msg = DR_STR(
                    g_zlibUnknownCompressionMethodMsg,
                    "unknown compression method");
                stream->state->sub.marker = 5;
                break;
            }
            if ((stream->state->sub.method >> 4) + 8 > stream->state->wbits) {
                stream->state->mode = ZLIB_INFLATE_BAD;
                stream->msg = DR_STR(
                    g_zlibInvalidWindowSizeMsg,
                    "invalid window size");
                stream->state->sub.marker = 5;
                break;
            }
            stream->state->mode = ZLIB_INFLATE_FLAG;
            // fall through
        case ZLIB_INFLATE_FLAG:
            ZLIB_NEED_BYTE;
            byteVal = ZLIB_NEXT_BYTE;
            if (((stream->state->sub.method << 8) + byteVal) % 31 != 0) {
                stream->state->mode = ZLIB_INFLATE_BAD;
                stream->msg = DR_STR(
                    g_zlibIncorrectHeaderCheckMsg,
                    "incorrect header check");
                stream->state->sub.marker = 5;
                break;
            }
            if ((byteVal & ZLIB_PRESET_DICT) == 0) {
                stream->state->mode = ZLIB_INFLATE_BLOCKS;
                break;
            }
            stream->state->mode = ZLIB_INFLATE_DICT4;
            // fall through
        case ZLIB_INFLATE_DICT4:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need = ((unsigned long)ZLIB_NEXT_BYTE) << 24;
            stream->state->mode = ZLIB_INFLATE_DICT3;
            // fall through
        case ZLIB_INFLATE_DICT3:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += ((unsigned long)ZLIB_NEXT_BYTE) << 16;
            stream->state->mode = ZLIB_INFLATE_DICT2;
            // fall through
        case ZLIB_INFLATE_DICT2:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += ((unsigned long)ZLIB_NEXT_BYTE) << 8;
            stream->state->mode = ZLIB_INFLATE_DICT1;
            // fall through
        case ZLIB_INFLATE_DICT1:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += (unsigned long)ZLIB_NEXT_BYTE;
            stream->adler = stream->state->sub.check.need;
            stream->state->mode = ZLIB_INFLATE_DICT0;
            return ZLIB_NEED_DICT;
        case ZLIB_INFLATE_DICT0:
            stream->state->mode = ZLIB_INFLATE_BAD;
            stream->msg = DR_STR(
                g_zlibNeedDictionaryMsg,
                "need dictionary");
            stream->state->sub.marker = 0;
            return ZLIB_STREAM_ERROR;
        case ZLIB_INFLATE_BLOCKS:
            status = Zlib_InflateBlocks(stream->state->blocks, stream, status);
            if (status == ZLIB_DATA_ERROR) {
                stream->state->mode = ZLIB_INFLATE_BAD;
                stream->state->sub.marker = 0;
                break;
            }
            if (status != ZLIB_STREAM_END) {
                return status;
            }
            status = ZLIB_OK;
            Zlib_InflateBlocksReset(
                stream->state->blocks,
                stream,
                &stream->state->sub.check.was);
            if (stream->state->nowrap != 0) {
                stream->state->mode = ZLIB_INFLATE_DONE;
                break;
            }
            stream->state->mode = ZLIB_INFLATE_CHECK4;
            // fall through
        case ZLIB_INFLATE_CHECK4:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need = ((unsigned long)ZLIB_NEXT_BYTE) << 24;
            stream->state->mode = ZLIB_INFLATE_CHECK3;
            // fall through
        case ZLIB_INFLATE_CHECK3:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += ((unsigned long)ZLIB_NEXT_BYTE) << 16;
            stream->state->mode = ZLIB_INFLATE_CHECK2;
            // fall through
        case ZLIB_INFLATE_CHECK2:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += ((unsigned long)ZLIB_NEXT_BYTE) << 8;
            stream->state->mode = ZLIB_INFLATE_CHECK1;
            // fall through
        case ZLIB_INFLATE_CHECK1:
            ZLIB_NEED_BYTE;
            stream->state->sub.check.need += (unsigned long)ZLIB_NEXT_BYTE;
            if (stream->state->sub.check.was != stream->state->sub.check.need) {
                stream->state->mode = ZLIB_INFLATE_BAD;
                stream->msg = DR_STR(
                    g_zlibIncorrectDataCheckMsg,
                    "incorrect data check");
                stream->state->sub.marker = 5;
                break;
            }
            stream->state->mode = ZLIB_INFLATE_DONE;
            // fall through
        case ZLIB_INFLATE_DONE:
            return ZLIB_STREAM_END;
        case ZLIB_INFLATE_BAD:
            return ZLIB_DATA_ERROR;
        default:
            return ZLIB_STREAM_ERROR;
        }
    }
}
