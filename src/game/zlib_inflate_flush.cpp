// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19f0b0, 0x19f2a1) (497 bytes).
// Queue symbol: provisional_sub_19f0b0 (zlib 1.0.4 infutil.c inflate_flush).
// Flushes as much pending output as possible from the inflate blocks sliding
// window to the z_stream output buffer, updating availOut, totalOut, optional
// running checksum (checkFn / check / adler), and wrapping the window read
// pointer at windowEnd to flush any wrapped prefix.
//
// Retail code at [0x19f0b0, 0x19f2a1) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

#include <string.h>

enum {
    ZLIB_OK = 0,
    ZLIB_BUF_ERROR = -5
};

typedef unsigned long (__cdecl *ZlibCheckFn)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

// Partial layout of zlib 1.0.4 inflate_blocks_statef (offsets +0x24, +0x28,
// +0x2c, +0x30, +0x34, +0x38 directly observed in [0x19f0b0, 0x19f2a1)).
struct ZlibInflateBlocksState {
    unsigned char stateHeader[0x24];
    unsigned char *window;
    unsigned char *windowEnd;
    unsigned char *read;
    unsigned char *write;
    ZlibCheckFn checkFn;
    unsigned long check;
};

// Partial layout of zlib 1.0.4 z_stream (offsets +0x0c, +0x10, +0x14, +0x30
// directly observed in [0x19f0b0, 0x19f2a1)).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    void *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
    int dataType;
    unsigned long adler;
};

extern "C" int __cdecl Zlib_InflateFlush(
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream,
    int status) {
    unsigned int copyLen;
    unsigned char *dst;
    unsigned char *src;

    dst = stream->nextOut;
    src = blocksState->read;

    copyLen = (unsigned int)((src <= blocksState->write
                                  ? blocksState->write
                                  : blocksState->windowEnd) -
                             src);
    if (copyLen > stream->availOut) {
        copyLen = stream->availOut;
    }
    if (copyLen != 0 && status == ZLIB_BUF_ERROR) {
        status = ZLIB_OK;
    }

    stream->availOut -= copyLen;
    stream->totalOut += copyLen;

    if (blocksState->checkFn != 0) {
        blocksState->check = blocksState->checkFn(blocksState->check, src, copyLen);
        stream->adler = blocksState->check;
    }

    memcpy(dst, src, copyLen);
    dst += copyLen;
    src += copyLen;

    if (src == blocksState->windowEnd) {
        src = blocksState->window;
        if (blocksState->write == blocksState->windowEnd) {
            blocksState->write = blocksState->window;
        }

        copyLen = (unsigned int)(blocksState->write - src);
        if (copyLen > stream->availOut) {
            copyLen = stream->availOut;
        }
        if (copyLen != 0 && status == ZLIB_BUF_ERROR) {
            status = ZLIB_OK;
        }

        stream->availOut -= copyLen;
        stream->totalOut += copyLen;

        if (blocksState->checkFn != 0) {
            blocksState->check = blocksState->checkFn(blocksState->check, src, copyLen);
            stream->adler = blocksState->check;
        }

        memcpy(dst, src, copyLen);
        dst += copyLen;
        src += copyLen;
    }

    stream->nextOut = dst;
    blocksState->read = src;

    return status;
}
