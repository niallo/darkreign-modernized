// Clean-room reconstruction of GOG 2.1.0.46 DKREIGN.EXE [0xa73f0, 0xa73ff) (15 bytes).
// Symbol: @OrdersSync_TerminateFormatBuffer@0
// Profile: vc42-squad
//
// Retail provenance:
//   Split from merged [0xa73e0, 0xa73ff) following admitted @Orders_GetSnapshotValue@0
//   ([0xa73e0, 0xa73e6), 6 B) and 10 bytes of alignment padding; immediately precedes
//   admitted @OrdersSync_FormatInt@4 ([0xa7400, 0xa7469), 105 B).
//   Captures the current g_ordersSyncFormatCursor (RVA 0x3182c8), writes a NUL byte
//   at that location, advances g_ordersSyncFormatCursor by one byte, and returns the
//   pointer to the written NUL terminator.

extern "C" {
extern char *g_ordersSyncFormatCursor; // RVA 0x3182c8

char *__fastcall OrdersSync_TerminateFormatBuffer() {
    char *cursor = g_ordersSyncFormatCursor;
    *cursor = '\0';
    g_ordersSyncFormatCursor++;
    return cursor;
}
}
