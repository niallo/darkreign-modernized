// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb52a0, 0xb52d6) (54 bytes).
// Queue symbol: @IgiEvnt_OnModeTab0Button@4.

extern "C" {
extern int g_igiInputEventType; // RVA 0x346fc0
extern void *g_msgSfxMenuToggle;  // RVA 0x31844c

void __fastcall Igidisp_DrawMainPanelButton(int buttonId); // RVA 0x2c9c0
void __fastcall Gamemsg_Play(void *msgId);                   // RVA 0x63940
void __fastcall IgiEvnt_SetMfdMode(int mode);              // RVA 0xae2f0

void __fastcall IgiEvnt_OnModeTab0Button(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawMainPanelButton(0x1e);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            Gamemsg_Play(g_msgSfxMenuToggle);
            IgiEvnt_SetMfdMode(1);
        }
        break;
    }
}
}
