// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb4be0, 0xb4c1b) (59 bytes).
// Bound symbol: @IgiEvnt_OnConfirmNoButton@4 (Igievnt.c).
// Handles events for the Confirm dialog No button (zone 0x10): invalidates the
// button, dispatches button input, and on click closes zone 0x11 and invokes
// the confirm dialog callback with 0 (cancelled).

extern "C" {
typedef void (__fastcall *IgiConfirmDialogCallback)(int confirmed);
IgiConfirmDialogCallback g_igiConfirmDialogCallback = {};               // RVA 0x347910

void __fastcall IgiZone_Invalidate(int zoneId);                           // RVA 0x28e80
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int arg); // RVA 0xb2330
void __fastcall IgiZone_SetStatus(int zoneId, int status);                // RVA 0x66ad0
}

extern "C" void __fastcall IgiEvnt_OnConfirmNoButton(int eventType)
{
    IgiZone_Invalidate(0x10);
    if (IgiEvnt_HandleButtonEvent(0x10, eventType, 0) == 1) {
        IgiZone_SetStatus(0x11, 0);
        if (g_igiConfirmDialogCallback != 0) {
            g_igiConfirmDialogCallback(0);
        }
    }
}
