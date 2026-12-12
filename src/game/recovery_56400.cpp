// Retail RVA 0x56400 (87 B), symbol @EditorRecord_Next@4.
// Advances or resets the region list iterator and returns the current node, or NULL.

struct RegionList {
    int reserved[3];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_12_0[12];
#endif
    int count;
    int currentIndex;
};

extern "C" {

extern RegionList *regions_330334;

void __fastcall provisional_sub_6ac30(RegionList *list);
void __fastcall provisional_sub_6ae90(RegionList *list);
void * __fastcall GLL_GetCurrentReference(RegionList *list);

void * __fastcall EditorRecord_Next(int reset)
{
    if (reset) {
        provisional_sub_6ac30(regions_330334);
        if (regions_330334->currentIndex > regions_330334->count ||
            regions_330334->count == 0) {
            return 0;
        }
    } else {
        provisional_sub_6ae90(regions_330334);
        if (regions_330334->currentIndex > regions_330334->count ||
            regions_330334->count == 0) {
            return 0;
        }
    }
    return GLL_GetCurrentReference(regions_330334);
}

}
