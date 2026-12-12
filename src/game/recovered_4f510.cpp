// GOG 2.1.0.46 DKREIGN.EXE [0x4f510,0x4f6a5). Provisional names.
// Partial views agree with aibuild_install_account.cpp; unobserved bytes
// in the team view express the independently observed +0xf0 field offset.
// No direct caller was found. ECX is tested/dereferenced, EDX indexes the
// program pointer array, and all returns are RET: two-register fastcall view.
struct EntryView { int unknown; int initial; int current; };
struct NodeView { int priority; int kind; int count; EntryView *entries; };
struct AccountView { int count; NodeView *nodes; };
struct TeamView { int id; char unknown04[0xec]; AccountView **program; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
unsigned char __cdecl Game_Report(int, const char *, ...);
extern const char *g_reportFile;
extern int g_reportLine;
extern const char *provisional_build_type_names[];
extern const char text_1d8a5c[] = "the_team";
extern const char text_1d8a68[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8a8c[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8ab0[] = "AIBuild AccountDump Team %d Account %d\n";
extern const char text_1d8ad8[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8afc[] = "  No construction program\n";
extern const char text_1d8b18[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8b3c[] = "  No account\n";
extern const char text_1d8b4c[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8b70[] = "  Priority level %d priority %d nodes %d [%s]\n";
extern const char text_1d8ba0[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8bc4[] = "  #%d num %d, internal %d\n";
void __fastcall provisional_Aibuild_c_routine_at_0x4f510(TeamView *the_team, int account_number)
{
    int i, j;
    NodeView *node;
    if (!the_team) Game_Assert(5065, text_1d8a68, text_1d8a5c);
    g_reportFile = text_1d8a8c;
    g_reportLine = 5067;
    Game_Report(256, text_1d8ab0, the_team->id, account_number);
    if (!the_team->program) {
        g_reportFile = text_1d8ad8;
        g_reportLine = 5070;
        Game_Report(256, text_1d8afc);
        return;
    }
    if (!the_team->program[account_number]) {
        g_reportFile = text_1d8b18;
        g_reportLine = 5075;
        Game_Report(256, text_1d8b3c);
        return;
    }
    i = 0;
    do {
        node = &the_team->program[account_number]->nodes[i];
        g_reportFile = text_1d8b4c;
        g_reportLine = 5091;
        Game_Report(256, text_1d8b70, i, node->priority, node->count,
                    provisional_build_type_names[node->kind]);
        j = 0;
        do {
            g_reportFile = text_1d8ba0;
            g_reportLine = 5100;
            Game_Report(256, text_1d8bc4, j, node->entries[j].initial, node->entries[j].current);
            ++j;
        } while (j < node->count);
        ++i;
    } while (i < the_team->program[account_number]->count);
}
}
