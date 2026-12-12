#include <string.h>

extern "C" void __fastcall String_DeleteRange(char *text, unsigned offset, unsigned count) {
    unsigned length = strlen(text);
    if (offset < length)
        memmove(text + offset, text + (count + offset), length - count - offset + 1);
}

extern "C" char *__fastcall String_GetSuffix(char *text, int count, char *destination) {
    int length = strlen(text);
    if (count > length)
        count = length;
    text += length - count;
    char *suffix = text;
    if (destination)
        strcpy(destination, suffix);
    return suffix;
}

extern "C" char *__fastcall String_AppendBounded(char *destination, const char *source, unsigned capacity) {
    unsigned length = strlen(destination);
    unsigned sourceLength = strlen(source);
    if (length + sourceLength >= capacity) {
        capacity -= length;
        strncpy(destination + length, source, capacity);
        capacity += length;
        --capacity;
        destination[capacity] = '\0';
        return destination + length;
    }
    return strcat(destination, source);
}

extern "C" char *__fastcall String_CopyCounted(char *destination, const char *source, unsigned count) {
    strncpy(destination, source, count);
    destination[count] = '\0';
    return destination;
}

extern "C" char *__fastcall String_CopyBounded(char *destination, const char *source, unsigned capacity) {
    strncpy(destination, source, capacity);
    destination[capacity - 1] = '\0';
    return destination;
}

#include <ctype.h>
#include <stdlib.h>

// Provisional identity: decoded GOG 2.1.0.46 RVA 0xaae80.
// Unsigned byte classification is established by the zero-extending loads.
extern "C" void __fastcall provisional_String_SkipLeadingSpace(char *destination, const char *source) {
    int found = 0;
    while (!found) {
        if (!*source) {
            *destination = '\0';
            return;
        }
        if (MB_CUR_MAX > 1 ? _isctype((unsigned char)*source, _SPACE)
                          : _pctype[(unsigned char)*source] & _SPACE)
            ++source;
        else
            found = 1;
    }
    strcpy(destination, source);
}
