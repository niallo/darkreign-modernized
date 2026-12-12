#include <string.h>

extern "C" void *__fastcall Debug_AllocateTracked(int size, const char *tag, const char *file, int line);

static char allocationTag[] = "MALLOC";
static char zeroedAllocationTag[] = "CALLOC";

extern "C" void *__fastcall Debug_AllocateWithSource(int size, const char *file, int line)
{
    return Debug_AllocateTracked(size, allocationTag, file, line);
}

extern "C" void *__fastcall Debug_AllocateZeroedWithSource(int size, const char *file, int line)
{
    void *block = Debug_AllocateTracked(size, zeroedAllocationTag, file, line);
    memset(block, 0, size);
    return block;
}

extern "C" char *__fastcall Debug_DuplicateTrackedString(const char *source, const char *file, int line)
{
    const int size = static_cast<int>(strlen(source) + 1);
    char *copy = static_cast<char *>(Debug_AllocateTracked(size, allocationTag, file, line));
    if (copy)
        strcpy(copy, source);
    return copy;
}
