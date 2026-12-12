// Reconstructed Tile.c corner-tag color blender at GOG 2.1.0.46 DKREIGN.EXE
// decoded RVA [0x19310, 0x19431) (289 bytes; queue provisional_sub_19310).
//
// Extracts the four 4-bit corner texture indices, 2-bit mask set and 3-bit
// variant from the packed tile corner descriptor (produced by Map.c helpers at
// 0x3cbf0 and 0x3cd80), resolves each corner's average palette tag from
// g_textureTags[variant][corner], substitutes the non-standard transition tag
// from g_nsTags[(variant & 3) * 16 + mask] for zero corners when the tile is
// neither uniform nor all-zero, and blends the four palette tags with the
// four mask weight bytes at g_maskTags[maskSet * 16 + mask] via the assembly
// palette blender at RVA 0xd817a (unbound; proposed _Tile_BlendTagColors).
// Function, struct and callee names are semantic reconstructions (original
// Tile.c names not present in retail strings).

extern "C" {
extern unsigned char g_textureTags[8][16];
extern unsigned char g_nsTags[4][16];
extern unsigned g_maskTags[4][16];

// Unbound retail assembly routine at RVA 0xd817a (cdecl, 5 args):
// blends four 8-bit palette indices weighted by the 4 bytes of *maskWeights
// through the 64 KiB RGB weight table (0x798100) and 32 KiB 15-bit RGB-to-
// palette table (0x790100), returning the resulting 8-bit palette index.
int __cdecl Tile_BlendTagColors(const unsigned *maskWeights,
                                int tag0, int tag1, int tag2, int tag3);

struct TileCornerCode {
    unsigned topLeft : 4;
    unsigned topRight : 4;
    unsigned bottomRight : 4;
    unsigned bottomLeft : 4;
    unsigned maskSet : 2;
    unsigned variant : 3;
    unsigned reserved : 11;
};

int __stdcall Tile_GetCornerColor(TileCornerCode code) {
    unsigned char tag0, tag1, tag2, tag3;
    unsigned maskSet = code.maskSet;
    unsigned topLeft = code.topLeft;
    unsigned variant = code.variant;
    unsigned topRight = code.topRight;
    unsigned bottomRight = code.bottomRight;
    unsigned bottomLeft = code.bottomLeft;

    tag0 = g_textureTags[variant][topLeft];
    tag1 = g_textureTags[variant][topRight];
    tag2 = g_textureTags[variant][bottomRight];
    tag3 = g_textureTags[variant][bottomLeft];

    int mask = 0;
    if (topLeft == 0)
        mask += 1;
    if (topRight == 0)
        mask += 2;
    if (bottomRight == 0)
        mask += 4;
    if (bottomLeft == 0)
        mask += 8;

    if (!(topRight == topLeft && bottomRight == topLeft && bottomLeft == topLeft) &&
        mask != 0 && mask != 15) {
        unsigned char nsTag = g_nsTags[variant & 3][mask];
        if (mask & 1)
            tag0 = nsTag;
        if (mask & 2)
            tag1 = nsTag;
        if (mask & 4)
            tag2 = nsTag;
        if (mask & 8)
            tag3 = nsTag;
    }

    return Tile_BlendTagColors(&g_maskTags[maskSet][mask], tag0, tag1, tag2, tag3);
}
}
