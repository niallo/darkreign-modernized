// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb4ba0, 0xb4bde) (62 bytes).
// Bound symbol: @IgiEvnt_OnConfirmYesButton@4 (Igievnt.c).
// Handles events for the Confirm dialog Yes button (zone 0xf): invalidates the
// button, dispatches button input, and on click closes zone 0x11 and invokes
// the confirm dialog callback with 1 (confirmed).

extern "C" {
typedef void (__fastcall *IgiConfirmDialogCallback)(int confirmed);
extern IgiConfirmDialogCallback g_igiConfirmDialogCallback;               // RVA 0x347910

void __fastcall IgiZone_Invalidate(int zoneId);                           // RVA 0x28e80
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int arg); // RVA 0xb2330
void __fastcall IgiZone_SetStatus(int zoneId, int status);                // RVA 0x66ad0
}

extern "C" void __fastcall IgiEvnt_OnConfirmYesButton(int eventType)
{
    IgiZone_Invalidate(0xf);
    if (IgiEvnt_HandleButtonEvent(0xf, eventType, 0) == 1) {
        IgiZone_SetStatus(0x11, 0);
        if (g_igiConfirmDialogCallback != 0) {
            g_igiConfirmDialogCallback(1);
        }
    }
}
