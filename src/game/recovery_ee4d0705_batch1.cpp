// Retail RVAs (GOG 2.1.0.46 DKREIGN.EXE):
//   0x1a6e30 (75 bytes, [0x1a6e30, 0x1a6e7b)):
//     ?LoadConfig@UiBitmapConfig@@QAEHPAVUiConfigTree@@PBD@Z
//     Provenance: provisional_sub_1a6e30
//     Semantic role: Loads a UiBitmapConfig (base UiRect + EditorString file)
//     from a UiConfigTree section (default "Bitmap").
//   0x1a6e80 (75 bytes, [0x1a6e80, 0x1a6ecb)):
//     ?SaveConfig@UiBitmapConfig@@QAEHPAVUiConfigTree@@PBD@Z
//     Provenance: provisional_sub_1a6e80
//     Semantic role: Saves a UiBitmapConfig (base UiRect + EditorString file)
//     to a UiConfigTree section (default "Bitmap").

#include "retail_strings.h"
#include "ui_config_tree.h"

class UiConfigTree {
public:
    void EnterSection(const char *sectionName);
    void LeaveSection();
    void FindOrAddEntry(const char *key, EditorString &value);
    void SetValue(const char *key, const EditorString &value);
};

class UiRect {
public:
    void *vtable;
    int x;
    int y;
    int w;
    int h;

    int LoadConfig(UiConfigTree *config, const char *sectionName);
    int SaveConfig(UiConfigTree *config, const char *sectionName);
};

class UiBitmapConfig : public UiRect {
public:
    EditorString file;

    int LoadConfig(UiConfigTree *config, const char *sectionName);
    int SaveConfig(UiConfigTree *config, const char *sectionName);
};

int UiBitmapConfig::LoadConfig(UiConfigTree *config, const char *sectionName) {
    if (!sectionName) {
        sectionName = DR_STR(g_uiBitmapConfigLoadSection, "Bitmap");
    }
    config->EnterSection(sectionName);
    UiRect::LoadConfig(config, 0);
    config->LeaveSection();
    config->FindOrAddEntry(DR_STR(g_uiBitmapConfigLoadKeyFile, "File"), this->file);
    return 1;
}

int UiBitmapConfig::SaveConfig(UiConfigTree *config, const char *sectionName) {
    if (!sectionName) {
        sectionName = DR_STR(g_uiBitmapConfigSaveSection, "Bitmap");
    }
    config->EnterSection(sectionName);
    UiRect::SaveConfig(config, 0);
    config->LeaveSection();
    config->SetValue(DR_STR(g_uiBitmapConfigSaveKeyFile, "File"), this->file);
    return 1;
}
