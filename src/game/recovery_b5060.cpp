// Retail RVA 0xb5060 (43 bytes), queue symbol: @IgiEvnt_OnTopBarButton0@4

extern "C" {
extern int g_igiInputEventType;

void __fastcall Igidisp_DrawTopBarButton(int buttonId);
void __fastcall IgiEvnt_SetMode(int mode);
}

extern "C" void __fastcall IgiEvnt_OnTopBarButton0(int eventType) {
    if (eventType == 0) {
        Igidisp_DrawTopBarButton(0x17);
    } else if (eventType == 2) {
        if (g_igiInputEventType == 0x200) {
            IgiEvnt_SetMode(0xb);
        }
    }
}
