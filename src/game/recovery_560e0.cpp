// Retail RVA 0x560e0 (27 B), provisional symbol @provisional_sub_560e0@0.
// Destroys the global region linked list and clears its head pointer.

extern "C" {

extern void *regions_330334;

void __fastcall GLL_Destroy(void *list, int deleteItems);

void __fastcall Region_Shutdown(void)
{
    GLL_Destroy(regions_330334, -1);
    regions_330334 = 0;
}

}
