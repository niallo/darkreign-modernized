// Retail target: GOG 2.1.0.46 DKREIGN.EXE [0x183cf0, 0x183e0b) (283 bytes)
// Queue provenance: sub_183cf0 (branch codex/drain-fdfbeffc-183cf0)
// Profile: vc42-squad

extern "C" {
int __fastcall Font_MeasureText(const unsigned char *text, int fontIndex); // RVA 0x5a6b0 (@Font_MeasureText@8)

extern int g_creditsTitleFont;    // RVA 0x20bfe0 (.data, value 2, provisional _data_20bfe0)
extern int g_creditsNameFont;     // RVA 0x20bfe4 (.data, value 1, provisional _data_20bfe4)
extern int g_creditsSubtextFont;  // RVA 0x20bfe8 (.data, value 0, provisional _data_20bfe8)
}

extern "C" int __fastcall Shell_ReadCreditsLine_183cf0(const unsigned char **cursorPtr,
                                                char *outLine,
                                                int *outWidth,
                                                int *outFont) {
    int outLen = 0;
    unsigned char glyph[3];

    glyph[2] = 0;
    *outWidth = 0;

    const unsigned char *src = *cursorPtr;
    glyph[0] = *src++;
    if (glyph[0] == '~') {
        glyph[0] = *src++;
        switch (glyph[0]) {
        case 'N':
        case 'n':
            *outFont = g_creditsNameFont;
            break;
        case 'S':
        case 's':
            *outFont = g_creditsSubtextFont;
            break;
        case 'T':
        case 't':
            *outFont = g_creditsTitleFont;
            break;
        }
        glyph[0] = *src++;
    }

    while (glyph[0] != '\0' && glyph[0] != '\n' && outLen < 254) {
        outLine[outLen++] = glyph[0];
        if (glyph[0] > 0x7f && (glyph[0] < 0xa0 || glyph[0] > 0xdf)) {
            unsigned char trail = *src++;
            outLine[outLen++] = trail;
            glyph[1] = trail;
        } else {
            glyph[1] = '\0';
        }
        *outWidth += Font_MeasureText(glyph, *outFont);
        glyph[0] = *src++;
    }

    outLine[outLen] = '\0';
    *cursorPtr = src;
    return glyph[0] != '\0';
}
