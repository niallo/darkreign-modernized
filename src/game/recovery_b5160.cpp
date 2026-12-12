// LP64 override for src/recovery_b5160.cpp (IgiEvnt_OnTopBarButton4, RVA 0xb5160).
// Fixes g_igiCurrentSelection to void * (64-bit pointer).

enum {
    IGI_ZONE_TOP_BAR_BUTTON_4 = 0x1b,
    IGI_EVENT_DRAW = 0,
    IGI_EVENT_INPUT = 2,
    IGI_INPUT_MOUSE_CLICK = 0x200
};

extern "C" {
extern int g_igiInputEventType;
extern void *g_igiSelectedUnit;

void __fastcall Igidisp_DrawTopBarButton(int zoneId);
void __fastcall IgiEvnt_SetMode(int mode);

void __fastcall IgiEvnt_OnTopBarButton4(int eventType) {
    switch (eventType) {
    case IGI_EVENT_DRAW:
        Igidisp_DrawTopBarButton(IGI_ZONE_TOP_BAR_BUTTON_4);
        break;
    case IGI_EVENT_INPUT:
        if (g_igiInputEventType == IGI_INPUT_MOUSE_CLICK) {
            IgiEvnt_SetMode(g_igiSelectedUnit != 0 ? 3 : 0);
        }
        break;
    }
}
}
