// Retail RVA 0x66dc0 (41 B), provisional symbol provisional_sub_66dc0.
// Clears link pointers for all 98 IGI zones and resets the active zone list.

struct IgiZoneEntry {
#ifdef DR_PORT_LP64
    unsigned char pad0[32];
    IgiZoneEntry *next;
    IgiZoneEntry *prev;
    unsigned char pad1[88];
#else
    unsigned char pad0[0x1c];
    IgiZoneEntry *next;
    IgiZoneEntry *prev;
    unsigned char pad1[0x50];
#endif
};

extern "C" {

extern IgiZoneEntry zones[98];
extern IgiZoneEntry *activeHead;
extern IgiZoneEntry *activeTail;
extern int zoneCount;

void __fastcall IgiZone_ClearAll(void)
{
    int i;
    for (i = 0; i < 98; i++) {
        zones[i].prev = 0;
        zones[i].next = 0;
    }
    activeHead = 0;
    activeTail = 0;
    zoneCount = 0;
}

}
