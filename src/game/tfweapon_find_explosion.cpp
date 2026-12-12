#include "tfparse.h"
#include "game_report.h"
#include "explosion.h"

// Provisional function name; the buffer and capacity ABI is established by callers.
extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *, char *, int);
ExplosionType *__fastcall ExplosionType_Find(const char *);
extern char text_1df6e0[];
extern char retail_source_path_001df6e4[];
extern char text_1df70c[];
}

extern "C" ExplosionType *__fastcall provisional_sub_5c080(
    TextReader *reader, char *name, int capacity) {
    if (!Tfparse_ReadStringToken(reader, name, capacity)) {
        Tfparse_ReportExpected(reader, text_1df6e0, name);
        return 0;
    }
    ExplosionType *result = ExplosionType_Find(name);
    if (!result) {
        g_reportFile = retail_source_path_001df6e4;
        g_reportLine = 303;
        Game_Report(1, text_1df70c, name);
        return 0;
    }
    return result;
}
