/*
 * Retail RVA: 0x559a0, size 50 bytes (queue symbol: provisional_sub_559a0).
 * Frees all nodes in the radar blip linked list and resets the list head to null.
 */
struct RadarBlipNode {
    unsigned char pad000[0x14];
    RadarBlipNode *next;
};

extern "C" {

extern RadarBlipNode *provisional_blip_head; /* 0x1db274 */

void __fastcall Game_FreeSlot(void *slotPtr); /* 0x262e0 */

void __fastcall Radar_FreeAllBlips(void)
{
    RadarBlipNode *node = provisional_blip_head;
    RadarBlipNode *current;

    provisional_blip_head = 0;
    while (node != 0) {
        current = node;
        node = node->next;
        Game_FreeSlot(&current);
    }
}

}
