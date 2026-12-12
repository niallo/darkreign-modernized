#include "game_report.h"
#include "text_reader.h"

extern "C" {
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_source_path_001d72b8[];
extern const char g_tfparseFileLine[];

}

// Provisional name: ECX carries the reader; no original identifier is established.
extern "C" void __fastcall provisional_Tfparse_04a2b0(TextReader *reader) {
    g_reportFile = retail_source_path_001d72b8;
    g_reportLine = 1026;
    Game_Report(1, g_tfparseFileLine, reader->name, reader->line);
}
