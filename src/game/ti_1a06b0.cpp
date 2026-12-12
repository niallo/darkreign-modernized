// GOG 2.1.0.46 DKREIGN.EXE [0x1a06b0, 0x1a0740) (144 bytes)
// Queue provisional symbol: provisional_sub_1a06b0
// Semantic symbol: EditorString::CompareNoCase(const char *other) const
// Mangled: ?CompareNoCase@EditorString@@QBEHPBD@Z
//
// Case-insensitive 3-way comparison of EditorString against a C string.
// Matches include/editor_string.h layout (text, capacity, length).
// Returns:
//   0 : *this < other
//   1 : *this == other
//   2 : *this > other
// Null text compares less than any non-null C string and equal to null.

#include <string.h>

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    int CompareNoCase(const char *other) const;
};

int EditorString::CompareNoCase(const char *other) const {
    if (text == 0) {
        return (other == 0) ? 1 : 0;
    }
    if (other == 0) {
        return 2;
    }

    unsigned int otherLength = strlen(other);
    unsigned int compareLength = length;
    if (otherLength < length) {
        compareLength = otherLength;
    }
    int cmp = _strnicmp(text, other, compareLength);
    if (cmp < 0) {
        return 0;
    }
    if (cmp > 0) {
        return 2;
    }
    if (length < otherLength) {
        return 0;
    }
    if (length > otherLength) {
        return 2;
    }
    return 1;
}
