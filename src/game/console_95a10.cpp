// Retail RVA 0x95a10..0x95ac4 (GOG 2.1.0.46 DKREIGN.EXE)
// Provisional queue symbol: @provisional_sub_95a10@0 (also @credits_helper_10@0)
// Semantic name: Console_NextToken

extern "C" {
extern char g_consoleInput[];
extern int g_consoleInputLen;
extern char g_consoleToken[];
}

extern "C" void __fastcall Console_NextToken() {
    int tokenLen = 0;

    while (g_consoleInput[g_consoleInputLen] == ' ') {
        g_consoleInputLen++;
    }

    if (g_consoleInput[g_consoleInputLen] == '"') {
        g_consoleInputLen++;
        while (g_consoleInput[g_consoleInputLen] != '\0' &&
               g_consoleInput[g_consoleInputLen] != '"') {
            g_consoleToken[tokenLen] = g_consoleInput[g_consoleInputLen];
            g_consoleInputLen++;
            tokenLen++;
        }
        if (g_consoleInput[g_consoleInputLen] == '"') {
            g_consoleInputLen++;
        }
    } else {
        while (g_consoleInput[g_consoleInputLen] != '\0' &&
               g_consoleInput[g_consoleInputLen] != ' ') {
            g_consoleToken[tokenLen] = g_consoleInput[g_consoleInputLen];
            g_consoleInputLen++;
            tokenLen++;
        }
    }

    while (g_consoleInput[g_consoleInputLen] == ' ') {
        g_consoleInputLen++;
    }

    g_consoleToken[tokenLen] = '\0';
}
