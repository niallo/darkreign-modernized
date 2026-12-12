// GOG DKREIGN.EXE RVA 0x62390. Provisional identities and nominal types.
extern "C" {
extern int g_grassfireInitialised;
extern char condition_1e1a40[], file_1e1a58[];
extern int g_grassfireRows, g_grassfireColumns;
extern void *g_grassfireGrid, *g_grassfireScratch, *g_grassfireThis, *g_grassfireOther;
void __fastcall Game_Assert(int, const char *, const char *);
void * __fastcall Game_Allocate(unsigned int);
void * __fastcall NR_Imatrix(int, int, int, int);
void __fastcall provisional_sub_62390(int width, int height)
{
    if (g_grassfireInitialised) Game_Assert(78, file_1e1a58, condition_1e1a40);
    g_grassfireInitialised = 1;
    g_grassfireRows = width;
    g_grassfireColumns = height;
    g_grassfireGrid = NR_Imatrix(0, width - 1, 0, height - 1);
    g_grassfireScratch = Game_Allocate(height * 4);
    g_grassfireThis = Game_Allocate((height + 2) * 4);
    g_grassfireOther = Game_Allocate((height + 2) * 4);
}
}
