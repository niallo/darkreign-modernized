extern "C" void __fastcall Debug_FreeTracked(void *block, const char *file, int line);

extern "C" void __fastcall Debug_FreeTrackedSlot(void **slot, const char *file, int line)
{
    Debug_FreeTracked(*slot, file, line);
    *slot = 0;
}
