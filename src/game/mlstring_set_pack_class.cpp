// Reconstructed from the decoded GOG 2.1.0.46 DKREIGN.EXE image at RVA 0x40570.
//
// The retail routine asserts a non-null pack-class pointer with the Mlstring.c
// source path and line 35, then stores the pointer into the pack-class slot
// observed at RVA 0x332fbc. The original routine name, parameter name and the
// PackClass layout are not retained; they remain provisional.
//
// The storage slot is already admitted under the shared symbol
// _g_tfparsePackClass, and the same slot is written by the Tfparse.c setter at
// RVA 0x46c10. It is therefore an external shared object rather than a new
// Mlstring.c allocation, so this TU only declares it.
//
// The two assertion strings are ordinary Mlstring.c literals: an unnamed
// source-path copy and the "pclass" condition. Their retail addresses are
// recorded as binding proposals because config/ currently has no usable VC4.2
// spelling for either symbol.

struct PackClass;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern PackClass *g_tfparsePackClass;
extern const char retail_source_path_001d48d0[] = "D:\\Dev\\Projects\\DarkReign\\Mlstring.c";
extern const char g_mlstringPackClassCondition[] = "pclass";
}

extern "C" void __fastcall sub_40570(PackClass *pclass) {
    if (!pclass)
        Game_Assert(35, retail_source_path_001d48d0, g_mlstringPackClassCondition);
    g_tfparsePackClass = pclass;
}
