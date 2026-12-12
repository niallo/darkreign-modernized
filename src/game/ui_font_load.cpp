// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a6740, 0x1a678d) (77 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1a6740.
// Semantic name: UiFont::Load (?Load@UiFont@@QAEXHPBD@Z).
// Callers at 0x11ff9f..0x120065 load each UI font slot by joining
// g_interfaceDirectory + g_uiResourceDir + fileName + "" + "" into a 260-byte
// path buffer and calling Font_LoadBitmapSlot(path, this->fontIndex).
// Compiler profile: vc42-squad.

#include "retail_strings.h"

struct UiFont {
    const unsigned char *remapBase; // +0x00
    int remapOffset;                // +0x04
    int fontIndex;                  // +0x08

    void Load(int slot, const char *fileName);
};

extern "C" {
extern char g_runLoadingRoot[];     // RVA 0x34e404 (bound)
extern const char *g_uiResourceDir;     // RVA 0x212bb4 (bound)
extern const char g_uiFontEmptyExt[];   // RVA 0x212bbc ("")
extern const char g_uiFontEmptySuffix[];// RVA 0x212bc0 ("")

void __fastcall Path_JoinParts(
    char *dest,
    const char *root,
    const char *dir,
    const char *name,
    const char *ext,
    const char *suffix);

void __fastcall Font_LoadBitmapSlot(const char *path, int fontIndex);
}

void UiFont::Load(int slot, const char *fileName) {
    char fullPath[260];
    fontIndex = slot;
    Path_JoinParts(
        fullPath,
        g_runLoadingRoot,
        g_uiResourceDir,
        fileName,
        DR_STR(g_uiFontEmptySuffix, ""),
        DR_STR(g_uiFontEmptyExt, ""));
    Font_LoadBitmapSlot(fullPath, fontIndex);
}
