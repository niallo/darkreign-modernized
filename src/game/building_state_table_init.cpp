// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcd120, 0xcd243) (291 bytes).
// Queue provenance: provisional_sub_cd120.
// Semantic symbol: Building_InitStateTable (@Building_InitStateTable@0).
//
// Initializes the 20x14 building-state capability matrix at .data RVA 0x317940
// (_g_buildingStateCanInteract), clearing all entries and setting the allowed
// capability/state pairs.

extern "C" {

// Retail .data 20x14 building-state capability table at RVA 0x317940
// (bound as _g_buildingStateCanInteract).
extern unsigned char g_buildingStateCanInteract[20][14];

void __fastcall Building_InitStateTable(void) {
    int i;
    int j;

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 14; j++) {
            g_buildingStateCanInteract[i][j] = 0;
        }
    }

    for (i = 0; i < 20; i++) {
        g_buildingStateCanInteract[i][0] = 1;
    }

    g_buildingStateCanInteract[2][1] = 1;
    g_buildingStateCanInteract[4][1] = 1;
    g_buildingStateCanInteract[16][1] = 1;
    g_buildingStateCanInteract[17][1] = 1;

    for (i = 2; i <= 5; i++) {
        g_buildingStateCanInteract[4][i] = 1;
        g_buildingStateCanInteract[16][i] = 1;
    }

    g_buildingStateCanInteract[5][3] = 1;
    g_buildingStateCanInteract[5][4] = 1;
    g_buildingStateCanInteract[6][3] = 1;
    g_buildingStateCanInteract[6][4] = 1;
    g_buildingStateCanInteract[7][3] = 1;
    g_buildingStateCanInteract[7][4] = 1;

    g_buildingStateCanInteract[0][7] = 1;
    g_buildingStateCanInteract[1][7] = 1;
    g_buildingStateCanInteract[1][6] = 1;
    g_buildingStateCanInteract[2][7] = 1;
    g_buildingStateCanInteract[3][7] = 1;
    g_buildingStateCanInteract[3][6] = 1;
    g_buildingStateCanInteract[4][7] = 1;

    for (i = 5; i <= 9; i++) {
        g_buildingStateCanInteract[i][6] = 1;
        g_buildingStateCanInteract[i][7] = 1;
    }

    for (i = 16; i <= 19; i++) {
        g_buildingStateCanInteract[i][6] = 1;
        g_buildingStateCanInteract[i][7] = 1;
    }

    for (i = 2; i <= 6; i++) {
        for (j = 8; j <= 11; j++) {
            g_buildingStateCanInteract[i][j] = 1;
        }
    }

    for (i = 8; i <= 11; i++) {
        g_buildingStateCanInteract[16][i] = 1;
        g_buildingStateCanInteract[17][i] = 1;
    }
}

} // extern "C"
