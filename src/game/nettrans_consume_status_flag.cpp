// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0x194950..0x19496c (28 bytes).
// Provisional symbol: provisional_sub_194950
// Reconstructed ActivLink/Net_trans.c routine: NetTrans_ConsumeRecvFlag.
// Checks the file-transfer RECV flag (g_netTransRecvFlag at RVA 0x315a6c,
// set to 1 after Game_Report(..., "RECV Flag set") at RVA 0x194c5f..0x194c78
// and cleared during init at RVA 0x194899); clears it and returns 1 if
// nonzero, otherwise returns 0.

extern "C" {
extern int g_netTransRecvFlag; // 0x315a6c (.data): set to 1 on "RECV Flag set" (0x194c71)
}

extern "C" int __fastcall NetTrans_ConsumeRecvFlag(void) {
    if (g_netTransRecvFlag) {
        g_netTransRecvFlag = 0;
        return 1;
    }
    return 0;
}
