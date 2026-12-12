struct OverlayListNode {
    unsigned char pad00[0x84];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_132_0[40];
#endif
    OverlayListNode* next;
};

extern "C" {
extern OverlayListNode* statsEntryHead;

void __fastcall Mapgrid_AddOverlay(OverlayListNode* overlay);
}

/* Retail RVA 0x77150 (30 B) */
extern "C" void __fastcall Ovl_LinkAllOverlays(void) {
    for (OverlayListNode* node = statsEntryHead; node != 0; node = node->next) {
        Mapgrid_AddOverlay(node);
    }
}
