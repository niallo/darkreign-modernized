// Recovered from GOG 2.1.0.46 DKREIGN.EXE RVA 0x38050 (109 bytes)
// Queue symbol: provisional_sub_38050

extern "C" {
int __fastcall Tfparse_ExpectOpenParen(void *parser);
int __fastcall Tfparse_ReadStringToken(void *parser, char *buffer, int maxLen);
void __fastcall Tfparse_ReportExpected(void *parser, const char *expected, const char *actual);
int __fastcall Tfparse_ExpectCloseParen(void *parser);
void *__fastcall provisional_sub_638b0(const char *name);

int __fastcall Tfparse_ParseGameMsgDefinition(void *parser, void **outDefinition) {
    char token[64];

    if (!Tfparse_ExpectOpenParen(parser)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(parser, token, sizeof(token))) {
        Tfparse_ReportExpected(parser, "", token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(parser)) {
        return 0;
    }

    *outDefinition = provisional_sub_638b0(token);
    return 1;
}
}
