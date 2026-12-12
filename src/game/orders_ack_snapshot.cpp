// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0xa72e0, 0xa7327) (71 bytes)
// Queue symbol: @Orders_AckSnapshot@4 (bound at RVA 0xa72e0)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)

#include "team_data.h"

extern "C" {
extern int g_ordersSnapshotActive;       // RVA 0x30dae0
extern int g_ordersSnapshotAckFlags[8];  // RVA 0x30daf0

void __fastcall Orders_AckSnapshot(int teamIndex) {
    g_ordersSnapshotAckFlags[teamIndex] = 1;
    g_ordersSnapshotActive = 0;

    for (int i = 0; i < 8; ++i) {
        if (g_teamData[i].type == 1 && !g_ordersSnapshotAckFlags[i]) {
            g_ordersSnapshotActive = 1;
            return;
        }
    }
}
}
