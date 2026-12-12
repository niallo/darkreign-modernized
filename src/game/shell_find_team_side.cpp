// Dark Reign (GOG 2.1.0.46 DKREIGN.EXE) reconstruction
// Target span: RVA [0x17ba00, 0x17bac4) (196 bytes), queue symbol: provisional_sub_17ba00.
// Resides in the Shell TU (Shell\shell.c); scans a scenario .scn file for a
// "SetTeamSide(" token, extracts the single-digit team side, and writes it to
// *outSide.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retail_strings.h"

extern "C" {

// Retail .data string literals (verified via `./dr clues 0x17ba00 196`)
extern const char g_shellReadTextMode[];          // RVA 0x20d820: "r"
extern const char g_shellScnTokenFmt[];           // RVA 0x20d824: "%255s"
extern const char g_shellSetTeamSidePrefix[];     // RVA 0x20d82c: "SetTeamSide("

int __fastcall Shell_FindTeamSide(const char *path, int *outSide) {
    int found = 0;
    FILE *file = fopen(path, DR_STR(g_shellReadTextMode, "r"));
    if (!file) {
        return -1;
    }

    char sideDigit[10];
    sideDigit[1] = '\0';

    do {
        char token[256];
        if (feof(file)) {
            return -1;
        }
        fscanf(file, DR_STR(g_shellScnTokenFmt, "%255s"), token);
        sideDigit[0] = token[12];
        token[12] = '\0';
        if (memcmp(token, DR_STR(g_shellSetTeamSidePrefix, "SetTeamSide("), 13) == 0) {
            found = 1;
        }
    } while (!found);

    // Retail does not close `file` on either path; preserved intentionally.
    if (!found) {
        return -1;
    }

    *outSide = atoi(sideDigit);
    return 0;
}

} // extern "C"
