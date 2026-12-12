// GOG 2.1.0.46 DKREIGN.EXE [0x1a0740, 0x1a07c8) (136 bytes)
// Queue symbol: provisional_sub_1a0740
// EditorString::CompareICase(const EditorString &other) const
//
// Case-insensitive three-way comparison of two EditorString instances.
// Matches include/editor_string.h layout (text, capacity, length).
// Returns:
//   0  if *this < other
//   1  if *this == other
//   2  if *this > other

#include <string.h>

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    int CompareICase(const EditorString &other) const;
};

int EditorString::CompareICase(const EditorString &other) const {
    if (text == 0) {
        if (other.text == 0) {
            return 1;
        }
        return 0;
    }
    if (other.text == 0) {
        return 2;
    }

    unsigned int minLength = length;
    if (minLength > other.length) {
        minLength = other.length;
    }

    int cmp = _strnicmp(text, other.text, minLength);
    if (cmp < 0) {
        return 0;
    }
    if (cmp > 0) {
        return 2;
    }
    if (other.length > length) {
        return 0;
    }
    if (other.length < length) {
        return 2;
    }
    return 1;
}
