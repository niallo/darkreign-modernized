/*
 * Retail RVA: 0x31c70, size 17 bytes (queue symbol: provisional_sub_31c70).
 * Releases a single in-game interface bitmap slot and its underlying bitmap.
 */
extern "C" {

void __fastcall Game_FreeSlot(void *slot);      /* 0x262e0 */
void __fastcall Graph_FreeBitmap(void *bitmap); /* 0xa02f0 */

void __fastcall Igi_FreeInterfaceBitmap(void *bitmapSlot)
{
    Game_FreeSlot(bitmapSlot);
    Graph_FreeBitmap(bitmapSlot);
}

}
