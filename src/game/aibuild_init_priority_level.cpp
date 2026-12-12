// Provisional reconstruction for GOG 2.1.0.46 DKREIGN.EXE [0x4fc50, 0x4fd6d).
// Aibuild.c routine (lines 5409-5423); original function name and complete struct layouts remain provisional.
// Account / PriorityLevel / AccountNode views agree with src/aibuild_allocate_program.cpp
// and src/aibuild_set_account_node.cpp.

struct AccountNode {
    unsigned short item;
    int amount;
    int unknown08;
};

struct PriorityLevel {
    int priority;
    int build_type;
    int number_of_nodes;
    AccountNode *node;
};

struct Account {
    int priority_levels;
    PriorityLevel *priority_level;
};

extern "C" {
void * __fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char retail_assert_condition_001d9118[];
extern const char retail_source_path_001d9120[];
extern const char retail_assert_condition_001d9144[];
extern const char retail_source_path_001d918c[];
extern const char retail_assert_condition_001d91b0[];
extern const char retail_source_path_001d91c4[];
extern const char retail_assert_condition_001d91e8[];
extern const char retail_source_path_001d9220[];
extern const char retail_assert_condition_001d9244[];
extern const char retail_source_path_001d926c[];
extern const char retail_assert_condition_001d9290[];
extern const char retail_source_path_001d92c0[];

void __fastcall provisional_sub_4fc50(Account *account,
                                      int priority_level,
                                      int priority,
                                      int number_of_nodes,
                                      int build_type)
{
    if (!account)
        Game_Assert(5409, retail_source_path_001d9120, retail_assert_condition_001d9118);
    if (priority_level < 0 || priority_level >= account->priority_levels)
        Game_Assert(5410, retail_source_path_001d918c, retail_assert_condition_001d9144);
    if (number_of_nodes <= 0)
        Game_Assert(5411, retail_source_path_001d91c4, retail_assert_condition_001d91b0);
    if (priority < 0 || priority > 255)
        Game_Assert(5412, retail_source_path_001d9220, retail_assert_condition_001d91e8);
    if (build_type < 0 || build_type > 3)
        Game_Assert(5413, retail_source_path_001d926c, retail_assert_condition_001d9244);

    account->priority_level[priority_level].number_of_nodes = number_of_nodes;
    account->priority_level[priority_level].build_type = build_type;
    account->priority_level[priority_level].priority = priority;
    account->priority_level[priority_level].node =
        (AccountNode *)Game_Allocate(number_of_nodes * sizeof(AccountNode));

    if (!account->priority_level[priority_level].node)
        Game_Assert(5423, retail_source_path_001d92c0, retail_assert_condition_001d9290);

    for (int i = 0; i < number_of_nodes; ++i) {
        account->priority_level[priority_level].node[i].item = 0;
        account->priority_level[priority_level].node[i].amount = 0;
    }
}
}
