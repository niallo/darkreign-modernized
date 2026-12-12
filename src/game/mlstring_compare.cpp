#include "mlstring_table.h"

extern "C" int __cdecl Mlstring_CompareHash(const void *search, const void *item) {
    const uint32_t lhs = static_cast<const MlstringEntry *>(search)->hash;
    const uint32_t rhs = static_cast<const MlstringEntry *>(item)->hash;
    if (lhs < rhs)
        return -1;
    return lhs > rhs;
}
