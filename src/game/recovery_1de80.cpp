/*
 * Recovery unit for retail RVA 0x1de80 (size 102 bytes).
 * Queue symbol: provisional_sub_1de80
 * Semantic name: Fog_NotifyUnitMoved
 */

extern "C" {
void __fastcall Fog_NotifyUnitAdded(void *unit, int x, int y);
void __fastcall Fog_NotifyUnitRemoved(void *unit, int x, int y);
}

extern "C" void __fastcall Fog_NotifyUnitMoved(
    void *unit,
    int newX,
    int newY,
    int oldX,
    int oldY) {
    if (newX / 16 != oldX / 16 || oldY / 16 != newY / 16) {
        Fog_NotifyUnitRemoved(unit, oldX, oldY);
        Fog_NotifyUnitAdded(unit, newX, newY);
    }
}
