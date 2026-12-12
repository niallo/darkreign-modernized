// Clean-room reconstruction of retail routine at RVA 0x196df9 (_zlib_deflateCopy)
// Extent: [0x196df9, 0x196e46) (77 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 deflateCopy (deflate.c), compiled __cdecl.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).
//
// In zlib 1.0.4, deflateCopy validates inputs, copies the 56-byte ZlibStream
// header (*dest = *source), and returns ZLIB_STREAM_ERROR (-2) (unimplemented).
//
// Direct callees: none (inline struct copy / rep movsd).
// Data references: none.

#include "zlib_internal.h"

extern "C" int __cdecl zlib_deflateCopy(ZlibStream *dest, ZlibStream *source) {
    if (source == 0 || dest == 0 || source->state == 0) {
        return ZLIB_STREAM_ERROR;
    }

    *dest = *source;

    return ZLIB_STREAM_ERROR;
}
