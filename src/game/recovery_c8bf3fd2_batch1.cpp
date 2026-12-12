// Retail RVAs (decoded GOG 2.1.0.46 DKREIGN.EXE):
// - TiWindow::LoadRepeatDelayConfig: [0x1afee0, 0x1aff27) (71 bytes, queue symbol provisional_sub_1afee0)
// - TiWindow::SaveRepeatDelayConfig: [0x1aff30, 0x1aff77) (71 bytes, queue symbol provisional_sub_1aff30)

#include "retail_strings.h"
#include "ti_desktop.h"
#include "ui_config_tree.h"

struct UiConfigTree {
    void Load(void);                                    // RVA 0x1a49b0
    void EnterSection(const char *sectionName);         // RVA 0x1a4ea0
    void ExchangeInt(const char *key, int *value);      // RVA 0x1a50c0
    void WriteInt(const char *key, int *value);         // RVA 0x1a5300
    void LeaveSection(void);                            // RVA 0x1a5060
};

struct EditorConfig {
    void Save(void);                                    // RVA 0x1a4e40
};

void TiWindow::LoadRepeatDelayConfig(void) {
    if (this->configTree != 0) {
        ((UiConfigTree *)this->configTree)->Load();
        ((UiConfigTree *)this->configTree)->EnterSection(this->windowName);
        ((UiConfigTree *)this->configTree)->ExchangeInt(
            DR_STR(g_strUiRepeatDelayInitialLoad, "RepeatDelayInitial"),
            &this->repeatDelayInitial);
        ((UiConfigTree *)this->configTree)->ExchangeInt(
            DR_STR(g_strUiRepeatDelayLoad, "RepeatDelay"),
            &this->repeatDelay);
        ((UiConfigTree *)this->configTree)->LeaveSection();
    }
}

void TiWindow::SaveRepeatDelayConfig(void) {
    if (this->configTree != 0) {
        ((UiConfigTree *)this->configTree)->EnterSection(this->windowName);
        ((UiConfigTree *)this->configTree)->WriteInt(
            DR_STR(g_strUiRepeatDelayInitialSave, "RepeatDelayInitial"),
            &this->repeatDelayInitial);
        ((UiConfigTree *)this->configTree)->WriteInt(
            DR_STR(g_strUiRepeatDelaySave, "RepeatDelay"),
            &this->repeatDelay);
        ((UiConfigTree *)this->configTree)->LeaveSection();
        ((EditorConfig *)this->configTree)->Save();
    }
}
