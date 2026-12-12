// LP64 override for src/recovered_6b7d0.cpp (UnitListIterator_Init / provisional_sub_6b7d0).
// Copies full 64-bit UnitList::head pointer at offset 8 instead of 32-bit unsigned at offset 4.

struct ProvisionalWords_6b7d0 {
    unsigned kind;
    void *current;
};

extern "C" void __fastcall provisional_sub_6b7d0(
    ProvisionalWords_6b7d0 *destination,
    const ProvisionalWords_6b7d0 *source)
{
    destination->kind = 1;
    destination->current = source->current;
}
