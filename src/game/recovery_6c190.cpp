/*
 * Recovery unit for retail RVA 0x6c190 (19 bytes, [0x6c190, 0x6c1a3)).
 * Queue symbol: @Part_ReserveId@4
 */

extern "C" {
extern int g_nextPartId;

int __fastcall Part_ReserveId(int partId);
}

int __fastcall Part_ReserveId(int partId) {
    if (partId >= g_nextPartId) {
        g_nextPartId = partId + 1;
    }
    return partId;
}
