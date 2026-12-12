// RVA 0xae700 (103 B, [0xae700, 0xae767))
// Queue symbol: @Igi_SetAllianceSlotState@8

struct IgiAllianceSlot {
    int active;
    int teamId;
    int state;
};

extern "C" IgiAllianceSlot g_igiAllianceSlots[];
extern "C" int __fastcall NetSession_IsActive(void);
extern "C" int __fastcall NetSlot_ForTeam(int teamId);
extern "C" int __fastcall NetSlot_IsPlayer(int netSlot);
extern "C" void __fastcall IgiZone_Invalidate(int zoneId);

extern "C" void __fastcall Igi_SetAllianceSlotState(int slotIndex, int state) {
    if (slotIndex >= 6) {
        slotIndex = 6;
    }
    if (slotIndex <= 0) {
        slotIndex = 0;
    }

    if (g_igiAllianceSlots[slotIndex].active) {
        if (!NetSession_IsActive() || !NetSlot_IsPlayer(NetSlot_ForTeam(g_igiAllianceSlots[slotIndex].teamId))) {
            state = 0;
        }
        if (g_igiAllianceSlots[slotIndex].state != state) {
            g_igiAllianceSlots[slotIndex].state = state;
            IgiZone_Invalidate(0x45);
        }
    }
}
