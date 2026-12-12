// GOG 2.1.0.46 DKREIGN.EXE, decoded RVA 0xa79b0..0xa7a5f (175 bytes).
// Provisional symbol: provisional_sub_a79b0
// Reconstructed Tfscen.c routine: Tfscen_ParseEndCondFile (lines 315..334).

#include "game_error.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int capacity);
char *__fastcall Game_DuplicateString(const char *text);
void __fastcall Game_Assert(int line, const char *file, const char *expr);

// Bound retail .data global:
extern char *endcond_paths[9]; // 0x317a90 (_endcond_paths)

// Unbound retail .data strings (recorded in proposed_bindings):
extern const char text_1f6b80[];     // 0x1f6b80: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
extern const char text_1f6ba4[];      // 0x1f6ba4: "Cannot have two end condition files per team in scenario file."
extern const char text_1f6be4[];    // 0x1f6be4: ""
extern const char text_1f6be8[];        // 0x1f6be8: "endcond_name[team]"
extern const char text_1f6bfc[];        // 0x1f6bfc: "D:\\Dev\\Projects\\DarkReign\\Tfscen.c"
}

extern "C" int __fastcall Tfscen_ParseEndCondFile(TextReader *reader, int team) {
    char token[64];

    if (endcond_paths[team] != 0) {
        g_errorFile = DR_STR(text_1f6b80, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_errorLine = 315;
        Game_Error(4, DR_STR(text_1f6ba4, "Cannot have two end condition files per team in scenario file."));
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, token, 64)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1f6be4, ""), token);
        return 0;
    }

    endcond_paths[team] = Game_DuplicateString(token);
    if (!endcond_paths[team]) {
        DR_ASSERT_FILE_AT(
            334,
            text_1f6bfc,
            "D:\\Dev\\Projects\\DarkReign\\Tfscen.c",
            text_1f6be8,
            "endcond_name[team]");
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
