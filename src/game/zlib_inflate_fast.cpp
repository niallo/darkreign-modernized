// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19f2b0, 0x19f7f5) (1349 bytes).
// Queue symbol: provisional_sub_19f2b0 (zlib 1.0.4 inffast.c inflate_fast, __cdecl).
// Fast Huffman decode loop for literal/length and distance codes when at least
// 258 bytes of output window space and 10 bytes of input remain.
//
// Retail code at [0x19f2b0, 0x19f7f5) was compiled unoptimized (/Od) in the
// linked zlib 1.0.4 library; this TU builds with vc42-squad (/O2) and is
// verified behaviorally equivalent via differential x86 execution.

#include "retail_strings.h"

enum {
    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_DATA_ERROR = -3
};

struct ZlibInflateHuft {
    unsigned char exop;
    unsigned char bits;
    unsigned short pad;
    union {
        unsigned int base;
        ZlibInflateHuft *next;
    } value;
};

// Partial layout of zlib 1.0.4 inflate_blocks_statef (offsets +0x1c, +0x20,
// +0x24, +0x28, +0x2c, +0x30 directly observed in [0x19f2b0, 0x19f7f5)).
struct ZlibInflateBlocksState {
    unsigned char stateHeader[0x1c];
    unsigned int bitCount;
    unsigned long bitBuffer;
    unsigned char *window;
    unsigned char *windowEnd;
    unsigned char *read;
    unsigned char *write;
};

// Partial layout of zlib 1.0.4 z_stream (offsets +0x00, +0x04, +0x08, +0x18
// directly observed in [0x19f2b0, 0x19f7f5)).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
};

extern "C" {
extern unsigned int g_zlibInflateMask[17];
extern char g_zlibInvalidDistanceCodeMsg[];
extern char g_zlibInvalidLiteralLengthCodeMsg[];
}

extern "C" int __cdecl Zlib_InflateFast(
    unsigned int litLenBits,
    unsigned int distBits,
    ZlibInflateHuft *litLenTable,
    ZlibInflateHuft *distTable,
    ZlibInflateBlocksState *blocksState,
    ZlibStream *stream) {
    ZlibInflateHuft *entry;
    unsigned int extra;
    unsigned int litLenMask;
    unsigned int distMask;
    unsigned char *inputPtr;
    unsigned int availIn;
    unsigned long bitBuffer;
    unsigned int bitCount;
    unsigned char *writePtr;
    unsigned int outSpace;
    unsigned int copyLen;
    unsigned int dist;
    unsigned char *copySrc;

    inputPtr = stream->nextIn;
    availIn = stream->availIn;
    bitBuffer = blocksState->bitBuffer;
    bitCount = blocksState->bitCount;
    writePtr = blocksState->write;
    outSpace = (unsigned int)(writePtr < blocksState->read
                                  ? blocksState->read - writePtr - 1
                                  : blocksState->windowEnd - writePtr);
    litLenMask = g_zlibInflateMask[litLenBits];
    distMask = g_zlibInflateMask[distBits];

    do {
        while (bitCount < 20) {
            availIn--;
            bitBuffer |= (unsigned long)(*inputPtr++) << bitCount;
            bitCount += 8;
        }

        entry = litLenTable + ((unsigned int)bitBuffer & litLenMask);
        extra = entry->exop;
        if (extra == 0) {
            bitBuffer >>= entry->bits;
            bitCount -= entry->bits;
            *writePtr++ = (unsigned char)entry->value.base;
            outSpace--;
            continue;
        }

        for (;;) {
            bitBuffer >>= entry->bits;
            bitCount -= entry->bits;

            if (extra & 16) {
                extra &= 15;
                copyLen = entry->value.base + ((unsigned int)bitBuffer & g_zlibInflateMask[extra]);
                bitBuffer >>= extra;
                bitCount -= extra;

                while (bitCount < 15) {
                    availIn--;
                    bitBuffer |= (unsigned long)(*inputPtr++) << bitCount;
                    bitCount += 8;
                }

                entry = distTable + ((unsigned int)bitBuffer & distMask);
                extra = entry->exop;
                for (;;) {
                    bitBuffer >>= entry->bits;
                    bitCount -= entry->bits;

                    if (extra & 16) {
                        extra &= 15;
                        while (bitCount < extra) {
                            availIn--;
                            bitBuffer |= (unsigned long)(*inputPtr++) << bitCount;
                            bitCount += 8;
                        }
                        dist = entry->value.base + ((unsigned int)bitBuffer & g_zlibInflateMask[extra]);
                        bitBuffer >>= extra;
                        bitCount -= extra;

                        outSpace -= copyLen;
                        if ((unsigned int)(writePtr - blocksState->window) >= dist) {
                            copySrc = writePtr - dist;
                            *writePtr++ = *copySrc++;
                            copyLen--;
                            *writePtr++ = *copySrc++;
                            copyLen--;
                        } else {
                            extra = dist - (unsigned int)(writePtr - blocksState->window);
                            copySrc = blocksState->windowEnd - extra;
                            if (copyLen > extra) {
                                copyLen -= extra;
                                do {
                                    *writePtr++ = *copySrc++;
                                } while (--extra);
                                copySrc = blocksState->window;
                            }
                        }
                        do {
                            *writePtr++ = *copySrc++;
                        } while (--copyLen);
                        break;
                    } else if ((extra & 64) == 0) {
                        entry = entry->value.next + ((unsigned int)bitBuffer & g_zlibInflateMask[extra]);
                        extra = entry->exop;
                    } else {
                        stream->msg = DR_STR(g_zlibInvalidDistanceCodeMsg, "invalid distance code");
                        copyLen = bitCount >> 3;
                        availIn += copyLen;
                        inputPtr -= copyLen;
                        bitCount &= 7;
                        blocksState->bitBuffer = bitBuffer;
                        blocksState->bitCount = bitCount;
                        stream->availIn = availIn;
                        stream->totalIn += (unsigned long)(inputPtr - stream->nextIn);
                        stream->nextIn = inputPtr;
                        blocksState->write = writePtr;
                        return ZLIB_DATA_ERROR;
                    }
                }
                break;
            } else if ((extra & 64) == 0) {
                entry = entry->value.next + ((unsigned int)bitBuffer & g_zlibInflateMask[extra]);
                extra = entry->exop;
                if (extra == 0) {
                    bitBuffer >>= entry->bits;
                    bitCount -= entry->bits;
                    *writePtr++ = (unsigned char)entry->value.base;
                    outSpace--;
                    break;
                }
            } else if (extra & 32) {
                copyLen = bitCount >> 3;
                availIn += copyLen;
                inputPtr -= copyLen;
                bitCount &= 7;
                blocksState->bitBuffer = bitBuffer;
                blocksState->bitCount = bitCount;
                stream->availIn = availIn;
                stream->totalIn += (unsigned long)(inputPtr - stream->nextIn);
                stream->nextIn = inputPtr;
                blocksState->write = writePtr;
                return ZLIB_STREAM_END;
            } else {
                stream->msg = DR_STR(g_zlibInvalidLiteralLengthCodeMsg, "invalid literal/length code");
                copyLen = bitCount >> 3;
                availIn += copyLen;
                inputPtr -= copyLen;
                bitCount &= 7;
                blocksState->bitBuffer = bitBuffer;
                blocksState->bitCount = bitCount;
                stream->availIn = availIn;
                stream->totalIn += (unsigned long)(inputPtr - stream->nextIn);
                stream->nextIn = inputPtr;
                blocksState->write = writePtr;
                return ZLIB_DATA_ERROR;
            }
        }
    } while (outSpace >= 258 && availIn >= 10);

    copyLen = bitCount >> 3;
    availIn += copyLen;
    inputPtr -= copyLen;
    bitCount &= 7;
    blocksState->bitBuffer = bitBuffer;
    blocksState->bitCount = bitCount;
    stream->availIn = availIn;
    stream->totalIn += (unsigned long)(inputPtr - stream->nextIn);
    stream->nextIn = inputPtr;
    blocksState->write = writePtr;
    return ZLIB_OK;
}
