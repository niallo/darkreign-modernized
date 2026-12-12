// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ac3f0 (107 bytes).
// Queue symbol: provisional_sub_1ac3f0.
// Pre-order traverses a UI region tree and fills each positive-sized node rect
// with color 0 on the current draw bitmap.

extern "C" void* __fastcall Graph_GetDrawBitmap();
extern "C" void __fastcall Graph_FillBitmapRect(
    void* bitmap,
    int flags,
    int unused0,
    int x,
    int y,
    int width,
    int height,
    int color);

struct UiRegionNode {
    int unused00;
    UiRegionNode* nextSibling; // +0x04
    UiRegionNode* firstChild;  // +0x08
    UiRegionNode* parent;      // +0x0c
    int unused10;
    int x;                     // +0x14
    int y;                     // +0x18
    int width;                 // +0x1c
    int height;                // +0x20
};

struct UiRegionTree {
    int unused00;
    UiRegionNode* root; // +0x04

    void ClearAllRegions();
};

void UiRegionTree::ClearAllRegions() {
    UiRegionNode* node = root;
    while (node != 0) {
        if (node->width > 0 && node->height > 0) {
            Graph_FillBitmapRect(
                Graph_GetDrawBitmap(),
                0,
                0,
                node->x,
                node->y,
                node->width,
                node->height,
                0);
        }
        if (node->firstChild != 0) {
            node = node->firstChild;
        } else if (node->nextSibling != 0) {
            node = node->nextSibling;
        } else {
            do {
                node = node->parent;
            } while (node != 0 && node->nextSibling == 0);
            if (node != 0) {
                node = node->nextSibling;
            }
        }
    }
}
