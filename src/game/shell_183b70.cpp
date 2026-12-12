// Recovered from GOG 2.1.0.46 DKREIGN.EXE
// Span: [0x183b70, 0x183ce3) (371 bytes), queue symbol: sub_183b70
// Profile: vc42-squad
//
// Reads one line from the credits text buffer, handling optional leading font
// directive tags (~N/~n name font, ~S/~s subtext font, ~T/~t title font),
// copying up to 254 characters until NUL or '\n', accumulating the rendered
// pixel width from the active RedwinFont glyph table, updating the text cursor,
// and returning non-zero while the terminator was not NUL.

struct RedwinFont {
    int loaded;
    unsigned char *pixels;
    unsigned short width;
    unsigned short height;
    unsigned short glyphWidths[256];
    unsigned short glyphOffsets[256];
};

extern "C" {
extern RedwinFont g_redwinFonts[];   // RVA 0x362810 (_g_redwinFonts)
extern int g_creditsTitleFont;       // RVA 0x20bfe0 (CREDITS_TITLE_FONT, alias of _data_20bfe0)
extern int g_creditsNameFont;        // RVA 0x20bfe4 (CREDITS_NAME_FONT, alias of _data_20bfe4)
extern int g_creditsSubtextFont;     // RVA 0x20bfe8 (CREDITS_SUBTEXT_FONT, alias of _data_20bfe8)
}

extern "C" int __fastcall Shell_ReadCreditsLine(const unsigned char **cursor,
                                                char *line,
                                                int *width,
                                                RedwinFont **font,
                                                int *fontIndex) {
    int length = 0;
    *width = 0;
    const unsigned char *src = *cursor;
    unsigned char ch = *src++;

    if (ch == '~') {
        ch = *src++;
        switch (ch) {
        case 'N':
        case 'n':
            *font = &g_redwinFonts[g_creditsNameFont];
            *fontIndex = g_creditsNameFont;
            break;
        case 'S':
        case 's':
            *font = &g_redwinFonts[g_creditsSubtextFont];
            *fontIndex = g_creditsSubtextFont;
            break;
        case 'T':
        case 't':
            *font = &g_redwinFonts[g_creditsTitleFont];
            *fontIndex = g_creditsTitleFont;
            break;
        }
        ch = *src++;
    }

    while (ch != '\0' && ch != '\n' && length < 254) {
        line[length++] = static_cast<char>(ch);
        *width += (*font)->glyphWidths[ch];
        ch = *src++;
    }

    line[length] = '\0';
    *cursor = src;
    return ch != '\0';
}
