// GOG 2.1.0.46 DKREIGN.EXE RVA 0xaad30, formerly provisional_sub_aad30.
// Raw character-buffer helper: no object fields are accessed. ECX is the
// destination, EDX its capacity; the two stack arguments are index and text.
#include <string.h>

extern "C" void __fastcall String_InsertBounded(char *buffer, unsigned capacity,
                                               unsigned index, const char *text)
{
    if (!*text)
        return;
    unsigned length = strlen(buffer);
    if (length <= index) {
        // Retail uses strcat here, including its unbounded append semantics.
        strcat(buffer, text);
        return;
    }
    unsigned count = strlen(text);
    if (length + count >= capacity)
        count = capacity - length - 1;
    char *insertion = buffer + index;
    memmove(insertion + count, insertion, length - index + 1);
    memmove(insertion, text, count);
}
