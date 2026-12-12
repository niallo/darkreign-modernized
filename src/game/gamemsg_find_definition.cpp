// LP64 override for src/gamemsg_find_definition.cpp (RVA 0x638b0).
// Matches LP64 MessageDefinition::next at offset 368 (0x170) from src/gamemsg_create_definition.cpp.
#include <string.h>
struct Definition638b0 {
#ifdef DR_PORT_LP64
    char name[368];
#else
    char name[0x160];
#endif
    Definition638b0 *next;
};
extern "C" {
extern Definition638b0 *g_gamemsgDefinitions;
extern const char condition638b0[], file638b0[], reportFile638b0[], format638b0[];
extern const char *g_reportFile;
extern int g_reportLine;
void __fastcall Game_Assert(int, const char *, const char *);
void __cdecl Game_Report(int, const char *, ...);
Definition638b0 *__fastcall provisional_sub_638b0(const char *name)
{
    if (!name) Game_Assert(638, file638b0, condition638b0);
    Definition638b0 *p = g_gamemsgDefinitions;
    while (p) {
        if (!strcmp(name, p->name)) return p;
        p = p->next;
    }
    g_reportFile = reportFile638b0;
    g_reportLine = 651;
    Game_Report(2, format638b0, name);
    return 0;
}
}
