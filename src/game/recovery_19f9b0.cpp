// Retail RVA: 0x19f9b0 (106 bytes, [0x19f9b0, 0x19fa1a))
// Provisional queue symbol: provisional_sub_19f9b0
// Semantic role: Saves UiRect (x, y, w, h) to a UiConfigTree section (default "Rect").

#include "retail_strings.h"

class UiConfigTree {
public:
    void EnterSection(const char* name);
    void WriteInt(const char* key, int* value);
};

extern "C" {
extern char g_uiControlSaveKeyRect[];
extern char g_uiControlSaveKeyX[];
extern char g_uiControlSaveKeyY[];
extern char g_uiControlSaveKeyW[];
extern char g_uiControlSaveKeyH[];
}

class UiRect {
public:
    void* vtable;
    int x;
    int y;
    int w;
    int h;

    int SaveConfig(UiConfigTree* config, const char* sectionName);
};

int UiRect::SaveConfig(UiConfigTree* config, const char* sectionName) {
    if (!sectionName) {
        sectionName = DR_STR(g_uiControlSaveKeyRect, "Rect");
    }
    config->EnterSection(sectionName);
    config->WriteInt(DR_STR(g_uiControlSaveKeyX, "x"), &this->x);
    config->WriteInt(DR_STR(g_uiControlSaveKeyY, "y"), &this->y);
    config->WriteInt(DR_STR(g_uiControlSaveKeyW, "w"), &this->w);
    config->WriteInt(DR_STR(g_uiControlSaveKeyH, "h"), &this->h);
    return 1;
}
