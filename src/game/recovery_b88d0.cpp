// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb88d0, 0xb88ee) (30 bytes).
// Bound symbol: @IgiEvnt_OnCommMoneyEditBox@4 (Igievnt.c).
// Draws or handles input for the communications money edit box (zone 0x49).

enum {
    IGI_ZONE_COMM_MONEY_EDIT_BOX = 0x49,
    IGI_EVENT_DRAW = 0,
    IGI_EVENT_INPUT = 2
};

extern "C" {
void __fastcall IgiDisp_DrawEditBoxZone(int zoneId);    // RVA 0x2e690
void __fastcall IgiEvnt_HandleEditBoxEvent(int zoneId); // RVA 0xb25b0
}

extern "C" void __fastcall IgiEvnt_OnCommMoneyEditBox(int eventType)
{
    switch (eventType) {
    case IGI_EVENT_DRAW:
        IgiDisp_DrawEditBoxZone(IGI_ZONE_COMM_MONEY_EDIT_BOX);
        break;
    case IGI_EVENT_INPUT:
        IgiEvnt_HandleEditBoxEvent(IGI_ZONE_COMM_MONEY_EDIT_BOX);
        break;
    }
}
