// Retail RVA 0x66c60 (25 B), symbol @IgiZone_MarkAllActiveDirty@0.
// Marks every active IGI interface zone in the active linked list as dirty.

struct IgiZoneNode {
    unsigned char pad0[0x16];
    unsigned char dirty;
    unsigned char pad1[5];
    IgiZoneNode *next;
};

extern "C" {

extern IgiZoneNode *activeHead;

void __fastcall IgiZone_MarkAllActiveDirty(void)
{
    IgiZoneNode *zone = activeHead;
    while (zone != 0) {
        zone->dirty = 1;
        zone = zone->next;
    }
}

}
