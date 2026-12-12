// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x4aff0, 0x4b005) (21 bytes)
// Bound symbol: @AIBuild_ReleaseReservation@8
// Compiler profile: vc42-squad (Visual C++ 4.2)
//
// Releases a build-slot reservation for the given team and slot index [0, 32)
// in g_buildReservationUsed (RVA 0x21ab88, 32 bytes per team).

extern "C" {
extern unsigned char g_buildReservationUsed[9][32]; // RVA 0x21ab88 (_g_buildReservationUsed)

void __fastcall AIBuild_ReleaseReservation(int teamId, int slotIndex);
}

void __fastcall AIBuild_ReleaseReservation(int teamId, int slotIndex) {
    if (slotIndex >= 0 && slotIndex < 32) {
        g_buildReservationUsed[teamId][slotIndex] = 0;
    }
}
