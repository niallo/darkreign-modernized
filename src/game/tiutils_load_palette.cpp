// Provisional names only. ABI follows decoded retail and caller at RVA 0x1abdf1.
extern "C" {
extern char provisional_212d3c[], provisional_212d40[], provisional_212d44[], provisional_212d74[];
extern char g_runLoadingRoot[];
extern const char *g_reportFile;
extern int g_reportLine;
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
int __fastcall Bmp_Load(char *, unsigned char **, unsigned char **, int *, int *, int *);
void __fastcall Game_FreeSlot(unsigned char **);
void __cdecl Game_Report(int, const char *, ...);
int __fastcall provisional_sub_1a87b0(unsigned char **output, const char *name, const char *part)
{
    unsigned char *temporary;
    int a, b, c;
    char path[260];
    Path_JoinParts(path, g_runLoadingRoot, part, name, provisional_212d40, provisional_212d3c);
    int error = Bmp_Load(path, &temporary, output, &a, &b, &c);
    if (error) {
        g_reportFile = provisional_212d44;
        g_reportLine = 44;
        Game_Report(1, provisional_212d74, path, error);
        return 0;
    }
    Game_FreeSlot(&temporary);
    temporary = *output;
    if (temporary) {
        for (int i = 0; i < 768; ++i) {
            *temporary >>= 2;
            ++temporary;
        }
    }
    return 1;
}
}
