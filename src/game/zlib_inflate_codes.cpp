// GOG 2.1.0.46 DKREIGN.EXE RVA [0x19e3e4,0x19f085).
// Queue provenance: provisional_sub_19e3e4; zlib 1.0.x infcodes state machine.
// cdecl confirmed by caller RVA 0x19d357 and caller stack cleanup.
// Private zlib layouts mirror sibling TUs; no shared zlib header exists.
// Behavioral candidate under VC4.2 /MD /Gr /G5 /O2 /Oy- (explicit cdecl ABI).
// Retail uses an unoptimized frame; optimized body and jump-table placement differ.
// codes: mode +0, length +4, sub +8, bits +16/+17, trees +20/+24.
// blocks: codes +12, bitCount +28, bitBuffer +32, window/end/read/write +36..48.
// Separate infcodes error literals live at RVA 0x212448 and 0x212464;
// the inffast literals with identical text have different address identities.
// Verified by targeted differential x86 fixtures: 128 normal-return cases with
// helper stubs (205 calls), and 128 with real retail flush/fast helpers. The
// generic 32-seed harness alone faults on uninitialized nested state and is
// insufficient; retained fixture recipe and negative control are in the handoff.
#include "retail_strings.h"
struct ZlibInflateHuft {
    unsigned char exop, bits;
    unsigned short pad;
    union { unsigned int base; ZlibInflateHuft *next; } value;
};
enum ZlibCodesMode { CodesStart, CodesLength, CodesLengthExtra, CodesDistance,
    CodesDistanceExtra, CodesCopy, CodesLiteral, CodesWash, CodesEnd, CodesBad };
struct ZlibInflateCodesState {
    ZlibCodesMode mode;
    unsigned int length;
    union {
        struct { ZlibInflateHuft *tree; unsigned int need; } code;
        unsigned int literal;
        struct { unsigned int extra, distance; } copy;
    } sub;
    unsigned char lengthBits, distanceBits;
    ZlibInflateHuft *lengthTree, *distanceTree;
};
struct ZlibInflateBlocksState {
    int mode;
    union {
        struct { unsigned int table, index; unsigned int *lengths;
                 unsigned int bitTreeBits; ZlibInflateHuft *bitTree; } trees;
        struct { ZlibInflateHuft *lengthTree, *distanceTree;
                 ZlibInflateCodesState *codes; } decode;
        unsigned int left;
    } sub;
    int last;
    unsigned int bitCount;
    unsigned long bitBuffer;
    unsigned char *window, *windowEnd, *read, *write;
};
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
extern char g_zlibCodesInvalidDistanceMsg[], g_zlibCodesInvalidLiteralLengthMsg[];
int __cdecl Zlib_InflateFlush(ZlibInflateBlocksState *, ZlibStream *, int);
int __cdecl Zlib_InflateFast(unsigned int, unsigned int, ZlibInflateHuft *,
    ZlibInflateHuft *, ZlibInflateBlocksState *, ZlibStream *);
}
// These operations preserve the retail save/reload boundaries around helpers.
#define ZLIB_SPACE() (unsigned int)(writePtr < blocks->read ? blocks->read-writePtr-1 : blocks->windowEnd-writePtr)
#define ZLIB_LOAD() { inputPtr=stream->nextIn; available=stream->availIn; buffer=blocks->bitBuffer; bits=blocks->bitCount; writePtr=blocks->write; space=ZLIB_SPACE(); }
#define ZLIB_SAVE() { blocks->bitBuffer=buffer; blocks->bitCount=bits; stream->availIn=available; stream->totalIn+=(unsigned long)(inputPtr-stream->nextIn); stream->nextIn=inputPtr; blocks->write=writePtr; }
#define ZLIB_RETURN() { ZLIB_SAVE(); return Zlib_InflateFlush(blocks,stream,status); }
#define ZLIB_NEED_BITS() while(bits<need) { if(available) status=0; else ZLIB_RETURN(); --available; buffer|=(unsigned long)(*inputPtr++)<<bits; bits+=8; }
#define ZLIB_DROP_BITS(count) { buffer>>=(count); bits-=(count); }
#define ZLIB_WRAP() if(writePtr==blocks->windowEnd && blocks->read!=blocks->window) { writePtr=blocks->window; space=ZLIB_SPACE(); }
#define ZLIB_NEED_OUTPUT() if(space==0) { ZLIB_WRAP(); if(space==0) { blocks->write=writePtr; status=Zlib_InflateFlush(blocks,stream,status); writePtr=blocks->write; space=ZLIB_SPACE(); ZLIB_WRAP(); if(space==0) ZLIB_RETURN(); } }
extern "C" int __cdecl Zlib_InflateCodes(ZlibInflateBlocksState *blocks,
    ZlibStream *stream, int status) {
    ZlibInflateCodesState *codes=blocks->sub.decode.codes;
    unsigned char *inputPtr, *writePtr, *copySource;
    unsigned int available, bits, space, need, extra;
    unsigned long buffer;
    ZlibInflateHuft *entry;
    ZLIB_LOAD();
    for (;;) switch(codes->mode) {
    case CodesStart:
        if(space>=258 && available>=10) {
            ZLIB_SAVE();
            status=Zlib_InflateFast(codes->lengthBits,codes->distanceBits,
                codes->lengthTree,codes->distanceTree,blocks,stream);
            ZLIB_LOAD();
            if(status!=0) { codes->mode=status==1 ? CodesWash : CodesBad; break; }
        }
        codes->sub.code.need=codes->lengthBits;
        codes->sub.code.tree=codes->lengthTree;
        codes->mode=CodesLength;
    case CodesLength:
        need=codes->sub.code.need;
        ZLIB_NEED_BITS();
        entry=codes->sub.code.tree+(buffer & g_zlibInflateMask[need]);
        ZLIB_DROP_BITS(entry->bits);
        extra=entry->exop;
        if(extra==0) { codes->sub.literal=entry->value.base; codes->mode=CodesLiteral; break; }
        if(extra & 16) { codes->sub.copy.extra=extra & 15; codes->length=entry->value.base; codes->mode=CodesLengthExtra; break; }
        if((extra & 64)==0) { codes->sub.code.need=extra; codes->sub.code.tree=entry->value.next; break; }
        if(extra & 32) { codes->mode=CodesWash; break; }
        codes->mode=CodesBad;
        stream->msg=DR_STR(g_zlibCodesInvalidLiteralLengthMsg,"invalid literal/length code");
        status=-3; ZLIB_RETURN();
    case CodesLengthExtra:
        need=codes->sub.copy.extra;
        ZLIB_NEED_BITS();
        codes->length+=buffer & g_zlibInflateMask[need];
        ZLIB_DROP_BITS(need);
        codes->sub.code.need=codes->distanceBits;
        codes->sub.code.tree=codes->distanceTree;
        codes->mode=CodesDistance;
    case CodesDistance:
        need=codes->sub.code.need;
        ZLIB_NEED_BITS();
        entry=codes->sub.code.tree+(buffer & g_zlibInflateMask[need]);
        ZLIB_DROP_BITS(entry->bits);
        extra=entry->exop;
        if(extra & 16) { codes->sub.copy.extra=extra & 15; codes->sub.copy.distance=entry->value.base; codes->mode=CodesDistanceExtra; break; }
        if((extra & 64)==0) { codes->sub.code.need=extra; codes->sub.code.tree=entry->value.next; break; }
        codes->mode=CodesBad;
        stream->msg=DR_STR(g_zlibCodesInvalidDistanceMsg,"invalid distance code");
        status=-3; ZLIB_RETURN();
    case CodesDistanceExtra:
        need=codes->sub.copy.extra;
        ZLIB_NEED_BITS();
        codes->sub.copy.distance+=buffer & g_zlibInflateMask[need];
        ZLIB_DROP_BITS(need);
        codes->mode=CodesCopy;
    case CodesCopy:
        copySource=(unsigned int)(writePtr-blocks->window)>=codes->sub.copy.distance
            ? writePtr-codes->sub.copy.distance
            : blocks->windowEnd-(codes->sub.copy.distance-(unsigned int)(writePtr-blocks->window));
        while(codes->length) {
            ZLIB_NEED_OUTPUT();
            status=0;
            *writePtr++=*copySource++;
            --space;
            if(copySource==blocks->windowEnd) copySource=blocks->window;
            --codes->length;
        }
        codes->mode=CodesStart; break;
    case CodesLiteral:
        ZLIB_NEED_OUTPUT();
        status=0;
        *writePtr++=(unsigned char)codes->sub.literal;
        --space;
        codes->mode=CodesStart; break;
    case CodesWash:
        blocks->write=writePtr;
        status=Zlib_InflateFlush(blocks,stream,status);
        writePtr=blocks->write; space=ZLIB_SPACE();
        if(blocks->read!=blocks->write) ZLIB_RETURN();
        codes->mode=CodesEnd;
    case CodesEnd:
        status=1; ZLIB_RETURN();
    case CodesBad:
        status=-3; ZLIB_RETURN();
    default:
        status=-2; ZLIB_RETURN();
    }
}
