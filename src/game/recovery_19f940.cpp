// Retail RVA: 0x19f940 (106 bytes, [0x19f940, 0x19f9aa))
// Provisional queue symbol: provisional_sub_19f940
// Semantic role: Loads UiRect (x, y, w, h) from a UiConfigTree section (default "Rect").

#include "retail_strings.h"

class UiConfigTree {
public:
    void EnterSection(const char* name);
    void ExchangeInt(const char* key, int* value);
};

extern "C" {
extern char g_uiControlKeyRect[];
extern char g_uiControlKeyX[];
extern char g_uiControlKeyY[];
extern char g_uiControlKeyW[];
extern char g_uiControlKeyH[];
}

class UiRect {
public:
    void* vtable;
    int x;
    int y;
    int w;
    int h;

    int LoadConfig(UiConfigTree* config, const char* sectionName);
};

int UiRect::LoadConfig(UiConfigTree* config, const char* sectionName) {
    if (!sectionName) {
        sectionName = DR_STR(g_uiControlKeyRect, "Rect");
    }
    config->EnterSection(sectionName);
    config->ExchangeInt(DR_STR(g_uiControlKeyX, "x"), &this->x);
    config->ExchangeInt(DR_STR(g_uiControlKeyY, "y"), &this->y);
    config->ExchangeInt(DR_STR(g_uiControlKeyW, "w"), &this->w);
    config->ExchangeInt(DR_STR(g_uiControlKeyH, "h"), &this->h);
    return 1;
}
