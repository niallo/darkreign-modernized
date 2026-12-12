// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xb7e40, 0xb7ee8).
#include <string.h>
#include "retail_strings.h"

#include "igievnt_button_callbacks.h"

extern "C" void __fastcall IgiEvnt_OnTrailDeselectButton(int event)
{
    if (IgiEvnt_HandleButtonEvent(0x43, event, 0) == 1) {
        ListBox_SetSelectedIndex(g_igiTrailListBox, -1);
        g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
            g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
        if (g_igiSelectedTrailIndex == -1) {
            // This is a mutable pointer global, not an external string literal.
            strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
        } else {
            char *selectedTrailName;
            if (ListBox_GetSelectedItem(g_igiTrailListBox,
                                       &selectedTrailName, 0, 0) != -1) {
                strcpy(g_igiTrailNameBuf, selectedTrailName);
            }
        }
        IgiZone_Invalidate(0x42);
        IgiEvnt_SetMode(0);
    }
}
