// GOG 2.1.0.46 decoded DKREIGN.EXE RVA 0x19c345..0x19d673.
// Queue provenance: provisional_sub_19c345; zlib 1.0.4 inflate_blocks.
// __cdecl ABI, 0x3c blocks state; layout shared with sibling zlib TUs.
#include <string.h>
#include "retail_strings.h"
struct ZlibInflateHuft;
struct ZlibInflateCodesState;
struct ZlibStream;

typedef unsigned long (__cdecl *ZlibCheckFn)(
    unsigned long check,
    const unsigned char *buf,
    unsigned int len);

// Layout of zlib 1.0.4 inflate_blocks_statef (0x3c bytes) matching retail
// offsets observed in [0x19c28a, 0x19c345) and src/zlib_19c190.cpp.
struct ZlibInflateBlocksState {
    int mode;                   // +0x00
    union {
        unsigned int left;
        struct {
            unsigned int table;
            unsigned int index;
            unsigned int *blens;
            unsigned int bb;
            ZlibInflateHuft *tb;
        } trees;
        struct {
            ZlibInflateHuft *tl;
            ZlibInflateHuft *td;
            ZlibInflateCodesState *codes;
        } decode;
    } sub;                      // +0x04
    unsigned int last;          // +0x18
    unsigned int bitCount;      // +0x1c
    unsigned long bitBuffer;    // +0x20
    unsigned char *window;      // +0x24
    unsigned char *windowEnd;   // +0x28
    unsigned char *read;        // +0x2c
    unsigned char *write;       // +0x30
    ZlibCheckFn checkFn;        // +0x34
    unsigned long check;        // +0x38
};

// Partial layout of zlib 1.0.4 z_stream (zalloc at +0x20, zfree at +0x24,
// opaque at +0x28 directly observed in [0x19c28a, 0x19c345)).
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

struct ZlibInflateHuft {
    unsigned char operation;
    unsigned char bits;
    unsigned short reserved;
    union { unsigned int value; ZlibInflateHuft *next; } base;
};
enum ZlibBlockMode { TYPE, LENS, STORED, TABLE, BTREE, DTREE, CODES, DRY, DONE, BAD };
extern "C" {
int __cdecl Zlib_InflateTreesBits(unsigned int *, unsigned int *, ZlibInflateHuft **, ZlibStream *);
int __cdecl Zlib_InflateTreesDynamic(unsigned int, unsigned int, unsigned int *, unsigned int *, unsigned int *, ZlibInflateHuft **, ZlibInflateHuft **, ZlibStream *);
int __cdecl Zlib_InflateTreesFixed(unsigned int *, unsigned int *, ZlibInflateHuft **, ZlibInflateHuft **);
int __cdecl Zlib_InflateTreesFree(ZlibInflateHuft *, ZlibStream *);
ZlibInflateCodesState *__cdecl Zlib_InflateCodesNew(unsigned int, unsigned int, ZlibInflateHuft *, ZlibInflateHuft *, ZlibStream *);
int __cdecl Zlib_InflateCodes(ZlibInflateBlocksState *, ZlibStream *, int);
void __cdecl Zlib_InflateCodesFree(ZlibInflateCodesState *, ZlibStream *);
int __cdecl Zlib_InflateFlush(ZlibInflateBlocksState *, ZlibStream *, int);
extern unsigned int g_zlibInflateMask[17];
// infblock.c border[19], retail .data RVA 0x212090.
extern unsigned int g_zlibBitLengthOrder[19];
extern char g_zlibInvalidBlockTypeMsg[];
extern char g_zlibInvalidStoredLengthsMsg[];
extern char g_zlibTooManyTreeSymbolsMsg[];
extern char g_zlibInvalidBitLengthRepeatMsg[];
}
// These operations retain the retail suspend/resume ordering. In particular,
// input totals are committed before calls to the codes decoder and flush.
#define ZLIB_SAVE() { blocks->bitBuffer = bits; blocks->bitCount = bitCount; \
 stream->availIn = available; stream->totalIn += input - stream->nextIn; \
 stream->nextIn = input; blocks->write = output; }
#define ZLIB_LOAD() { input = stream->nextIn; available = stream->availIn; \
 bits = blocks->bitBuffer; bitCount = blocks->bitCount; output = blocks->write; \
 room = (unsigned int)(output < blocks->read ? blocks->read-output-1 : blocks->windowEnd-output); }
#define ZLIB_LEAVE() { ZLIB_SAVE(); return Zlib_InflateFlush(blocks, stream, status); }
#define ZLIB_NEED(count) while (bitCount < (unsigned int)(count)) { \
 if (available) status = 0; else ZLIB_LEAVE(); \
 --available; bits |= (unsigned long)(*input++) << bitCount; bitCount += 8; }
#define ZLIB_DROP(count) { bits >>= (count); bitCount -= (count); }
#define ZLIB_ROOM() { \
 if (output == blocks->windowEnd && blocks->read != blocks->window) { \
 output = blocks->window; room = (unsigned int)(output < blocks->read ? blocks->read-output-1 : blocks->windowEnd-output); } \
 if (!room) { blocks->write = output; status = Zlib_InflateFlush(blocks, stream, status); \
 output = blocks->write; room = (unsigned int)(output < blocks->read ? blocks->read-output-1 : blocks->windowEnd-output); \
 if (output == blocks->windowEnd && blocks->read != blocks->window) { \
 output = blocks->window; room = (unsigned int)(output < blocks->read ? blocks->read-output-1 : blocks->windowEnd-output); } \
 if (!room) ZLIB_LEAVE(); } }
extern "C" int __cdecl Zlib_InflateBlocks(ZlibInflateBlocksState *blocks, ZlibStream *stream, int status)
{
    unsigned int count, available, bitCount, room;
    unsigned long bits;
    unsigned char *input, *output;
    ZlibInflateHuft *entry;
    ZLIB_LOAD();
    for (;;) switch (blocks->mode) {
    case TYPE:
        ZLIB_NEED(3);
        count = (unsigned int)bits & 7;
        blocks->last = count & 1;
        switch (count >> 1) {
        case 0:
            ZLIB_DROP(3);
            count = bitCount & 7;
            ZLIB_DROP(count);
            blocks->mode = LENS;
            break;
        case 1: {
            unsigned int literalBits, distanceBits;
            ZlibInflateHuft *literalTree, *distanceTree;
            Zlib_InflateTreesFixed(&literalBits, &distanceBits, &literalTree, &distanceTree);
            blocks->sub.decode.codes = Zlib_InflateCodesNew(literalBits, distanceBits, literalTree, distanceTree, stream);
            if (!blocks->sub.decode.codes) { status = -4; ZLIB_LEAVE(); }
            blocks->sub.decode.tl = 0;
            blocks->sub.decode.td = 0;
            ZLIB_DROP(3);
            blocks->mode = CODES;
            break;
        }
        case 2:
            ZLIB_DROP(3);
            blocks->mode = TABLE;
            break;
        case 3:
            ZLIB_DROP(3);
            blocks->mode = BAD;
            stream->msg = DR_STR(g_zlibInvalidBlockTypeMsg, "invalid block type");
            status = -3; ZLIB_LEAVE();
        }
        break;
    case LENS:
        ZLIB_NEED(32);
        if ((((~bits) >> 16) ^ (bits & 0xffff)) & 0xffff) {
            blocks->mode = BAD;
            stream->msg = DR_STR(g_zlibInvalidStoredLengthsMsg, "invalid stored block lengths");
            status = -3; ZLIB_LEAVE();
        }
        blocks->sub.left = (unsigned int)bits & 0xffff;
        bitCount = 0; bits = 0;
        blocks->mode = blocks->sub.left ? STORED : (blocks->last ? DRY : TYPE);
        break;
    case STORED:
        if (!available) ZLIB_LEAVE();
        ZLIB_ROOM();
        status = 0;
        count = blocks->sub.left;
        if (count > available) count = available;
        if (count > room) count = room;
        memcpy(output, input, count);
        input += count; available -= count; output += count; room -= count;
        if ((blocks->sub.left -= count) != 0) break;
        blocks->mode = blocks->last ? DRY : TYPE;
        break;
    case TABLE:
        ZLIB_NEED(14);
        blocks->sub.trees.table = count = (unsigned int)bits & 0x3fff;
        if ((count & 0x1f) > 29 || ((count >> 5) & 0x1f) > 29) {
            blocks->mode = BAD;
            stream->msg = DR_STR(g_zlibTooManyTreeSymbolsMsg, "too many length or distance symbols");
            status = -3; ZLIB_LEAVE();
        }
        count = 258 + (count & 0x1f) + ((count >> 5) & 0x1f);
        if (count < 19) count = 19; // Retail allocation lower bound.
        blocks->sub.trees.blens = (unsigned int *)stream->zalloc(stream->opaque, count, sizeof(unsigned int));
        if (!blocks->sub.trees.blens) { status = -4; ZLIB_LEAVE(); }
        ZLIB_DROP(14);
        blocks->sub.trees.index = 0;
        blocks->mode = BTREE;
        // fall through
    case BTREE:
        while (blocks->sub.trees.index < 4 + (blocks->sub.trees.table >> 10)) {
            ZLIB_NEED(3);
            blocks->sub.trees.blens[g_zlibBitLengthOrder[blocks->sub.trees.index++]] = (unsigned int)bits & 7;
            ZLIB_DROP(3);
        }
        while (blocks->sub.trees.index < 19)
            blocks->sub.trees.blens[g_zlibBitLengthOrder[blocks->sub.trees.index++]] = 0;
        blocks->sub.trees.bb = 7;
        count = Zlib_InflateTreesBits(blocks->sub.trees.blens, &blocks->sub.trees.bb, &blocks->sub.trees.tb, stream);
        if (count != 0) {
            if (count == (unsigned int)-3) blocks->mode = BAD;
            status = count; ZLIB_LEAVE();
        }
        blocks->sub.trees.index = 0;
        blocks->mode = DTREE;
        // fall through
    case DTREE:
        while ((count = blocks->sub.trees.table,
                blocks->sub.trees.index < 258 + (count & 0x1f) + ((count >> 5) & 0x1f))) {
            unsigned int code, extra, repeat;
            count = blocks->sub.trees.bb;
            ZLIB_NEED(count);
            entry = blocks->sub.trees.tb + ((unsigned int)bits & g_zlibInflateMask[count]);
            count = entry->bits;
            code = entry->base.value;
            if (code < 16) {
                ZLIB_DROP(count);
                blocks->sub.trees.blens[blocks->sub.trees.index++] = code;
            } else {
                extra = code == 18 ? 7 : code - 14;
                repeat = code == 18 ? 11 : 3;
                ZLIB_NEED(count + extra);
                ZLIB_DROP(count);
                repeat += (unsigned int)bits & g_zlibInflateMask[extra];
                ZLIB_DROP(extra);
                extra = blocks->sub.trees.index;
                count = blocks->sub.trees.table;
                if (extra + repeat > 258 + (count & 0x1f) + ((count >> 5) & 0x1f) || (code == 16 && extra < 1)) {
                    blocks->mode = BAD;
                    stream->msg = DR_STR(g_zlibInvalidBitLengthRepeatMsg, "invalid bit length repeat");
                    status = -3; ZLIB_LEAVE();
                }
                code = code == 16 ? blocks->sub.trees.blens[extra - 1] : 0;
                do { blocks->sub.trees.blens[extra++] = code; } while (--repeat);
                blocks->sub.trees.index = extra;
            }
        }
        Zlib_InflateTreesFree(blocks->sub.trees.tb, stream);
        blocks->sub.trees.tb = 0;
        {
            unsigned int literalBits = 9, distanceBits = 6;
            ZlibInflateHuft *literalTree, *distanceTree;
            ZlibInflateCodesState *codes;
            count = blocks->sub.trees.table;
            count = Zlib_InflateTreesDynamic(257 + (count & 0x1f), 1 + ((count >> 5) & 0x1f), blocks->sub.trees.blens, &literalBits, &distanceBits, &literalTree, &distanceTree, stream);
            if (count != 0) {
                if (count == (unsigned int)-3) blocks->mode = BAD;
                status = count; ZLIB_LEAVE();
            }
            codes = Zlib_InflateCodesNew(literalBits, distanceBits, literalTree, distanceTree, stream);
            if (!codes) {
                Zlib_InflateTreesFree(distanceTree, stream);
                Zlib_InflateTreesFree(literalTree, stream);
                status = -4; ZLIB_LEAVE();
            }
            stream->zfree(stream->opaque, blocks->sub.trees.blens);
            blocks->sub.decode.codes = codes;
            blocks->sub.decode.tl = literalTree;
            blocks->sub.decode.td = distanceTree;
        }
        blocks->mode = CODES;
        // fall through
    case CODES:
        ZLIB_SAVE();
        if ((status = Zlib_InflateCodes(blocks, stream, status)) != 1)
            return Zlib_InflateFlush(blocks, stream, status);
        status = 0;
        Zlib_InflateCodesFree(blocks->sub.decode.codes, stream);
        Zlib_InflateTreesFree(blocks->sub.decode.td, stream);
        Zlib_InflateTreesFree(blocks->sub.decode.tl, stream);
        ZLIB_LOAD();
        if (!blocks->last) { blocks->mode = TYPE; break; }
        if (bitCount > 7) { bitCount -= 8; ++available; --input; }
        blocks->mode = DRY;
        // fall through
    case DRY:
        blocks->write = output;
        status = Zlib_InflateFlush(blocks, stream, status);
        output = blocks->write;
        room = (unsigned int)(output < blocks->read ? blocks->read-output-1 : blocks->windowEnd-output);
        if (blocks->read != blocks->write) ZLIB_LEAVE();
        blocks->mode = DONE;
        // fall through
    case DONE:
        status = 1; ZLIB_LEAVE();
    case BAD:
        status = -3; ZLIB_LEAVE();
    default:
        status = -2; ZLIB_LEAVE();
    }
}
