// Retail RVA 0xb3d90 (48 bytes), queue symbol: @IgiEvnt_OnPowerGaugeZone@4

extern "C" {
extern int g_igiInputEventType;

void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall Igidisp_DrawZone(int zoneId);
void __fastcall IgiEvnt_HandleBuildingShiftL(void);
}

extern "C" void __fastcall IgiEvnt_OnPowerGaugeZone(int eventType) {
    if (eventType == 0) {
        IgiZone_Invalidate(0x27);
        Igidisp_DrawZone(0x27);
    } else if (eventType == 2) {
        if (g_igiInputEventType == 0x200) {
            IgiEvnt_HandleBuildingShiftL();
        }
    }
}
