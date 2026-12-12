// LP64 override for src/recovery_b51a0.cpp (IgiEvnt_OnTopBarButton5, RVA 0xb51a0).
// Fixes g_igiCurrentSelection to void * (64-bit pointer).

enum {
    IGI_ZONE_TOP_BAR_BUTTON_5 = 0x1c,
    IGI_EVENT_DRAW = 0,
    IGI_EVENT_INPUT = 2,
    IGI_INPUT_MOUSE_CLICK = 0x200
};

extern "C" {
extern int g_igiInputEventType;
extern void *g_igiSelectedUnit;

void __fastcall Igidisp_DrawTopBarButton(int zoneId);
void __fastcall IgiEvnt_SetMode(int mode);

void __fastcall IgiEvnt_OnTopBarButton5(int eventType) {
    switch (eventType) {
    case IGI_EVENT_DRAW:
        Igidisp_DrawTopBarButton(IGI_ZONE_TOP_BAR_BUTTON_5);
        break;
    case IGI_EVENT_INPUT:
        if (g_igiInputEventType == IGI_INPUT_MOUSE_CLICK) {
            IgiEvnt_SetMode(g_igiSelectedUnit != 0 ? 4 : 0);
        }
        break;
    }
}
}
