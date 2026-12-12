// Clean-room recovery of UiPaletteSelector::OnChildNotify
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1adfb0, size 96 bytes (queue provisional_sub_1adfb0).
// External data:
//   g_uiManager -> RVA 0x2124fc (existing binding _g_uiManager)
//   g_uiPaletteTable -> RVA 0x2130dc (proposed binding, unbound in config/bindings.json)

struct UiManagerState {
    int reserved00[78];
    int selectedPaletteValue; // +0x138
    int reserved13c;          // +0x13c
    unsigned int managerFlags; // +0x140
};

extern "C" {
extern UiManagerState *g_uiManager;
extern int g_uiPaletteTable[];
}

class UiPaletteSelector {
public:
    void OnChildNotify(void *senderControl, int notificationCode, int unusedParam);

private:
    int reserved00[41];
    void *choiceButtons[5]; // +0xa4
};

void UiPaletteSelector::OnChildNotify(void *senderControl, int notificationCode, int unusedParam) {
    (void)unusedParam;
    if (notificationCode == 0x12) {
        int found = 0;
        int index = 0;
        while (!found && index < 5) {
            if (choiceButtons[index] == senderControl) {
                found = 1;
            }
            index++;
        }
        if (found) {
            int value = g_uiPaletteTable[index];
            UiManagerState *manager = g_uiManager;
            manager->managerFlags &= ~0x2;
            manager->selectedPaletteValue = value;
        }
    }
}
