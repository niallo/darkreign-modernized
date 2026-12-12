struct MlstringKey {
    const char *key;
    unsigned long hash;
};

extern "C" int __cdecl Mlstring_CompareHash(const void *search, const void *item) {
    const unsigned long lhs = static_cast<const MlstringKey *>(search)->hash;
    const unsigned long rhs = static_cast<const MlstringKey *>(item)->hash;
    if (lhs < rhs)
        return -1;
    return lhs > rhs;
}
