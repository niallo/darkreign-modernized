#include "graph.h"
#include "game_report.h"

extern "C" {
extern char g_runLoadingRoot[];
char tiBitmapExtension[] = "";
char tiBitmapNamePart[] = "";
char tiBitmapReadError[] = "Error loading bitmap [%s] (%d)";
char tiBitmapDepthError[] = "Bitmap must be 8 bit [%s]";
char tiBitmapMemoryError[] = "Unable to alloc memory for [%s]";
extern char retail_source_path_00212d9c[], retail_source_path_00212dec[];
extern char retail_source_path_00212e38[];

void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
int __fastcall Bmp_Load(const char *, unsigned char **, void *, int *, int *, int *);

int __fastcall TiUtils_LoadBitmap(GraphBitmap *bitmap, const char *second, const char *first)
{
    char path[260];
    int width, height;
    unsigned char *pixels;
    int depth;

    Path_JoinParts(path, g_runLoadingRoot, first, second, tiBitmapNamePart, tiBitmapExtension);
    bitmap->pixels = 0;
    int error = Bmp_Load(path, &pixels, 0, &width, &height, &depth);
    if (error) {
        g_reportFile = retail_source_path_00212d9c;
        g_reportLine = 70;
        Game_Report(1, tiBitmapReadError, path, error);
        return 0;
    }
    if (depth != 8) {
        g_reportFile = retail_source_path_00212dec;
        g_reportLine = 77;
        Game_Report(1, tiBitmapDepthError, path);
        return 0;
    }
    if (!Graph_InitBitmap(bitmap, width, height, pixels)) {
        g_reportFile = retail_source_path_00212e38;
        g_reportLine = 84;
        Game_Report(1, tiBitmapMemoryError, path);
        return 0;
    }
    return 1;
}
}
