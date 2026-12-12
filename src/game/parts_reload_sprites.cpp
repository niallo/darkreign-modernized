// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x6a150, 0x6a187) (55 bytes).
// Semantic name: Parts_ReloadSprites (@Parts_ReloadSprites@4).
// LP64 override: PartSlot stride is 128 bytes (matching parts_release_all.cpp).

#include "retail_strings.h"

struct Sprite;

struct PartSlot {
    Sprite *sprite;     // +0x00 (UnitPartType::sprite at +16 from base)
#ifdef DR_PORT_LP64
    char unknown[120];  // total 128B stride on LP64
#else
    char unknown[0x60]; // +0x04..+0x63 (total size 0x64)
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(PartSlot) == 128, "PartSlot LP64 stride");
#endif

typedef void (__fastcall *PartsLoadProgress)(const char *message);

extern "C" {

extern int parts_count;                       // RVA 0x1e3c08 (_parts_count)
extern PartSlot parts_slots[];                // RVA 0x235758 (_parts_slots)
extern const char g_partsReloadProgress[];    // RVA 0x1e4e34 ("")

void __fastcall Textfile_ReloadSprite(Sprite *sprite); // RVA 0x4b60

void __fastcall Parts_ReloadSprites(PartsLoadProgress progress) {
    for (int index = 0; index < parts_count; ++index) {
        Textfile_ReloadSprite(parts_slots[index].sprite);
        if (progress) {
            progress(DR_STR(g_partsReloadProgress, ""));
        }
    }
}

} // extern "C"
