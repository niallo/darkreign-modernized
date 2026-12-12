// LP64 override for src/redwin_find_chunk.cpp (RVA 0x18c360).
// On-disk RedWin resource chunk header has 4-byte tag + 4-byte size.
#include <stdint.h>

struct RedwinChunk {
    uint32_t tag;  // +0x00
    uint32_t size; // +0x04
};

extern "C" {

RedwinChunk *__fastcall Redwin_FindChunk(RedwinChunk *container, unsigned long chunkTag) {
    RedwinChunk *cursor = container;
    if (cursor) {
        uint32_t wantTag = static_cast<uint32_t>(chunkTag);
        unsigned char *end = (unsigned char *)cursor + cursor->size;
        cursor++;
        while (end > (unsigned char *)cursor) {
            if (cursor->tag == wantTag) {
                return cursor;
            }
            if (cursor->size == 0) {
                break;
            }
            cursor = (RedwinChunk *)((unsigned char *)cursor + cursor->size);
        }
        cursor = 0;
    }
    return cursor;
}

}
