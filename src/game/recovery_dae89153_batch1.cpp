#include "dr_types.h"
// Retail RVAs (GOG 2.1.0.46 DKREIGN.EXE):
//   0x19f8a0 (74 bytes, [0x19f8a0, 0x19f8ea)): UiPoint::LoadConfig(UiConfigTree *, const char *)
//     Provisional queue symbol: provisional_sub_19f8a0
//   0x19f8f0 (74 bytes, [0x19f8f0, 0x19f93a)): UiPoint::SaveConfig(UiConfigTree *, const char *)
//     Provisional queue symbol: provisional_sub_19f8f0
// Semantic role: Loads and saves UiPoint (x, y) coordinates via a UiConfigTree section (default "Point").

#include "retail_strings.h"
#include "ui_point_layout.h"

class UiConfigTree {
public:
    void EnterSection(const char *name);
    void ExchangeInt(const char *key, int *value);
    void WriteInt(const char *key, int *value);
};

struct UiPoint {
    const void *vtable;
    int x;
    int y;

    int LoadConfig(UiConfigTree *config, const char *sectionName);
    int SaveConfig(UiConfigTree *config, const char *sectionName);
};

DR_I386_SIZE_CHECK(DrUiPointLocalSizeCheck, sizeof(UiPoint) == sizeof(UiPointLayout));

int UiPoint::LoadConfig(UiConfigTree *config, const char *sectionName)
{
    if (!sectionName) {
        sectionName = DR_STR(g_uiPointLoadSection, "Point");
    }
    config->EnterSection(sectionName);
    config->ExchangeInt(DR_STR(g_uiPointLoadKeyX, "x"), &this->x);
    config->ExchangeInt(DR_STR(g_uiPointLoadKeyY, "y"), &this->y);
    return 1;
}

int UiPoint::SaveConfig(UiConfigTree *config, const char *sectionName)
{
    if (!sectionName) {
        sectionName = DR_STR(g_uiPointSaveSection, "Point");
    }
    config->EnterSection(sectionName);
    config->WriteInt(DR_STR(g_uiPointSaveKeyX, "x"), &this->x);
    config->WriteInt(DR_STR(g_uiPointSaveKeyY, "y"), &this->y);
    return 1;
}
