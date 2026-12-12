// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xa73e0, 0xa73e6) (6 bytes).
// Symbol: @Orders_GetSnapshotValue@0.
// Profile: vc42-squad.

extern "C" {
extern int g_ordersSnapshotTick;

int __fastcall Orders_GetSnapshotValue() {
    return g_ordersSnapshotTick;
}
}
