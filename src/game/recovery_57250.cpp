// Retail RVA: 0x57250 (18 B, [0x57250, 0x57262))
// Profile: vc42-squad
// Legacy binding: @provisional_sub_57250@0 -> @Seemap_Reset@0

struct BitmapBlock;

extern BitmapBlock *seemap_head;
extern unsigned int seemap_count;
extern unsigned int seemap_serial;

extern "C" void __fastcall Seemap_Reset(void) {
    seemap_head = 0;
    seemap_count = 0;
    seemap_serial = 0;
}
