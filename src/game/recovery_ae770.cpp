// RVA 0xae770 (167 B, [0xae770, 0xae817))
// Queue symbol: provisional_sub_ae770

struct IgiAllianceSlot {
    int active;
    int teamId;
    int state;
};

extern "C" IgiAllianceSlot g_igiAllianceSlots[];
extern "C" int g_viewTeam;
extern "C" int __fastcall Team_GetRelationship(int teamA, int teamB);
extern "C" int __fastcall NetSession_IsActive(void);
extern "C" int __fastcall NetSlot_ForTeam(int teamId);
extern "C" int __fastcall NetSlot_IsPlayer(int netSlot);
extern "C" void __fastcall IgiZone_Invalidate(int zoneId);

extern "C" void __fastcall Igi_SetAllianceSlotsByRelation(int relation) {
    unsigned char slotIndex;

    for (slotIndex = 0; slotIndex < 7; ++slotIndex) {
        int state = (Team_GetRelationship(g_viewTeam, g_igiAllianceSlots[slotIndex].teamId) == relation);
        unsigned char clampedSlot = slotIndex;

        if (clampedSlot >= 6) {
            clampedSlot = 6;
        }
        if (g_igiAllianceSlots[clampedSlot].active) {
            if (!NetSession_IsActive() ||
                !NetSlot_IsPlayer(NetSlot_ForTeam(g_igiAllianceSlots[clampedSlot].teamId))) {
                state = 0;
            }
            if (g_igiAllianceSlots[clampedSlot].state != state) {
                g_igiAllianceSlots[clampedSlot].state = state;
                IgiZone_Invalidate(0x45);
            }
        }
    }
}
