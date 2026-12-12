// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81c40, 0x81c4a).
// Save type 0x5b (CRITNODE_BOOLEAN) pointer registration callback.
extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterCritnodeBoolean(void **listSlot)
{
    Save_RegisterPointer(listSlot, *listSlot, 0x65);
}
