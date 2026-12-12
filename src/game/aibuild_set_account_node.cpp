// Independent complete TU for GOG 2.1.0.46 DKREIGN.EXE [0x4fd70,0x4fe45).
// Provisional names and partial views; no original symbol or full layout claimed.
// Account/level/entry views agree with src/aibuild_install_account.cpp and
// retained 0x4fc50 account.cpp (a2be7c9); caller 0x11d95 passes five arguments.
struct AccountNode { unsigned short item; int amount; int unknown08; };
struct PriorityLevel { int priority; int build_type; int number_of_nodes; AccountNode *node; };
struct Account { int priority_levels; PriorityLevel *priority_level; };
extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
// Callee 0xc3160 reads CX, returns AL, and RET: ushort predicate ABI.
unsigned char __fastcall Prereq_IsValidId(unsigned short);
extern const char retail_string_001d92e4[] = "account";
extern const char retail_string_001d92ec[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d9310[] = "(priority_level >= 0) && (priority_level < account->priority_levels)";
extern const char retail_string_001d9358[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d937c[] = "(node_number >= 0) && (node_number < account->priority_level[priority_level].nodes)";
extern const char retail_string_001d93d0[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d93f4[] = "PREREQ_IsValid (object_type)";
extern const char retail_string_001d9414[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d9438[] = "number > 0";
extern const char retail_string_001d9444[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";

}

// GOG target [0x4fe50,0x4ff09); original name UNKNOWN.
extern "C" {
extern const char retail_string_001d9468[] = "account";
extern const char retail_string_001d9470[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d9494[] = "(priority_level >= 0) && (priority_level < account->priority_levels)";
extern const char retail_string_001d94dc[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d9500[] = "account->priority_level[priority_level].build_type == NUMBER_TO_HAVE";
extern const char retail_string_001d9548[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d956c[] = "(node_number >= 0) && (node_number < account->priority_level[priority_level].nodes)";
extern const char retail_string_001d95c0[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char retail_string_001d95e4[] = "number_to_have > 0";
extern const char retail_string_001d95f8[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
void __fastcall provisional_sub_4fe50(Account *account, int priority_level,
                                      int node_number, int number_to_have)
{
    if (!account)
        Game_Assert(5458, retail_string_001d9470, retail_string_001d9468);
    if (priority_level < 0 || priority_level >= account->priority_levels)
        Game_Assert(5459, retail_string_001d94dc, retail_string_001d9494);
    if (account->priority_level[priority_level].build_type != 0)
        Game_Assert(5460, retail_string_001d9548, retail_string_001d9500);
    if (node_number < 0 || node_number >= account->priority_level[priority_level].number_of_nodes)
        Game_Assert(5461, retail_string_001d95c0, retail_string_001d956c);
    if (number_to_have <= 0)
        Game_Assert(5462, retail_string_001d95f8, retail_string_001d95e4);
    account->priority_level[priority_level].node[node_number].amount = number_to_have;
}
}

extern "C" {
void __fastcall provisional_sub_4fd70(Account *account, int priority_level,
                                      int node, int item, int amount)
{
    if (!account)
        Game_Assert(5443, retail_string_001d92ec, retail_string_001d92e4);
    if (priority_level < 0 || priority_level >= account->priority_levels)
        Game_Assert(5444, retail_string_001d9358, retail_string_001d9310);
    if (node < 0 || node >= account->priority_level[priority_level].number_of_nodes)
        Game_Assert(5445, retail_string_001d93d0, retail_string_001d937c);
    if (!Prereq_IsValidId((unsigned short)item))
        Game_Assert(5446, retail_string_001d9414, retail_string_001d93f4);
    if (amount <= 0)
        Game_Assert(5447, retail_string_001d9444, retail_string_001d9438);
    account->priority_level[priority_level].node[node].item = (unsigned short)item;
    account->priority_level[priority_level].node[node].amount = amount;
}
}
