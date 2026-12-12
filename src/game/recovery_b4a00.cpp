// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb4a00, 0xb4a39) (57 bytes).
// Bound symbol: @IgiEvnt_OnOkButton@4 (Igievnt.c).
// Handles events for the OK dialog button (zone 0xd): invalidates the button,
// dispatches button input, and on click closes zone 0xe and invokes the dialog
// confirm callback if set.

extern "C" {
typedef void (__fastcall *IgiDialogConfirmCallback)(void);
IgiDialogConfirmCallback g_igiDialogConfirmCallback = {};               // RVA 0x34780c

void __fastcall IgiZone_Invalidate(int zoneId);                           // RVA 0x28e80
int __fastcall IgiEvnt_HandleButtonEvent(int zoneId, int event, int arg); // RVA 0xb2330
void __fastcall IgiZone_SetStatus(int zoneId, int status);                // RVA 0x66ad0
}

extern "C" void __fastcall IgiEvnt_OnOkButton(int eventType)
{
    IgiZone_Invalidate(0xd);
    if (IgiEvnt_HandleButtonEvent(0xd, eventType, 0) == 1) {
        IgiZone_SetStatus(0xe, 0);
        if (g_igiDialogConfirmCallback != 0) {
            g_igiDialogConfirmCallback();
        }
    }
}
