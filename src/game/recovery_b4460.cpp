// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb4460, 0xb4499) (57 bytes).
// Queue provisional symbol: provisional_sub_b4460 (Igievnt.c).
// Sends the selected chat message when confirmed and closes the chat zone (4).

extern "C" {
extern void *g_igiChatTargetListBox;                                              // RVA 0x343fa0
int __fastcall ListBox_GetSelectedItem(void *listBox, char **outText, int a, int b); // RVA 0x35700
void __fastcall IgiEvent_SendChatMessage(char *message);                          // RVA 0xb4360
void __fastcall IgiZone_SetStatus(int zoneId, int status);                        // RVA 0x66ad0
}

extern "C" void __fastcall IgiEvnt_OnChatSend(int send)
{
    char *selectedText;
    if (send != 0) {
        if (ListBox_GetSelectedItem(g_igiChatTargetListBox, &selectedText, 0, 0) != -1) {
            IgiEvent_SendChatMessage(selectedText);
        }
    }
    IgiZone_SetStatus(4, 0);
}
