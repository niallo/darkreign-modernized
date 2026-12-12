// Retail RVA 0x945e0 (93 B, [0x945e0, 0x9463d)), profile vc42-squad.
// Legacy binding: @meterrain_helper_05@4.

struct ReloadableUnitType {
    unsigned char pad00[0x94];
    void *primarySprite;
    unsigned char pad98[0x10];
    void *secondarySprite;
};

typedef void (__fastcall *SpriteReloadProgressFn)(const char *label);

extern "C" {
extern const char g_emptyReloadProgressLabel[];

int __fastcall Units_UnitTypeCount(void);
ReloadableUnitType *__fastcall Units_GetUnitType(int index);
void __fastcall Textfile_ReloadSprite(void *sprite);
void __fastcall Parts_ReloadSprites(SpriteReloadProgressFn progressCallback);
}

extern "C" void __fastcall Units_ReloadAllSprites(SpriteReloadProgressFn progressCallback) {
    int count = Units_UnitTypeCount();
    for (int i = 0; i < count; ++i) {
        ReloadableUnitType *unitType = Units_GetUnitType(i);
        Textfile_ReloadSprite(unitType->primarySprite);
        if (unitType->secondarySprite != 0) {
            Textfile_ReloadSprite(unitType->secondarySprite);
        }
        if (progressCallback != 0) {
            progressCallback(g_emptyReloadProgressLabel);
        }
    }
    Parts_ReloadSprites(progressCallback);
}
