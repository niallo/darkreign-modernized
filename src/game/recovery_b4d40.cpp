// Retail RVA 0xb4d40 (25 bytes), queue symbol: @IgiEvnt_OnKickListZone@4

extern "C" {
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall Igidisp_DrawZone(int zoneId);
}

extern "C" void __fastcall IgiEvnt_OnKickListZone(int eventType) {
    if (eventType == 0) {
        IgiZone_Invalidate(0x12);
        Igidisp_DrawZone(0x12);
    }
}
