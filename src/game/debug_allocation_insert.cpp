#include <string.h>
#include <stdlib.h>
#include "game_error.h"
#include "debug_allocation_insert.h"
extern "C" const char g_gameAssertFormat[];
extern "C" void __fastcall Debug_InsertAllocation(AllocationTreeNode **link, const char *name,
                                                  AllocationTotals *totals)
{
    AllocationTreeNode *node;
    AllocationTreeNode *added;
    for (;;) {
        node = *link;
        if (!node)
            break;
        const int relation = _stricmp(name, node->name);
        if (relation < 0) {
            if (node->left && _stricmp(name, node->left->name) > 0)
                goto spliceLeft;
            link = &node->left;
        } else if (relation > 0) {
            if (node->right && _stricmp(name, node->right->name) < 0)
                goto spliceRight;
            link = &node->right;
        } else {
            goto duplicate;
        }
    }

    added = static_cast<AllocationTreeNode *>(malloc(sizeof(AllocationTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 609;
        Game_Error(3, "");
    }
    added->name = name;
    added->totals = totals;
    added->left = 0;
    added->right = 0;
    *link = added;
    return;

spliceLeft:
    added = static_cast<AllocationTreeNode *>(malloc(sizeof(AllocationTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 637;
        Game_Error(3, "");
    }
    added->name = name;
    added->totals = totals;
    added->left = node->left;
    added->right = 0;
    node->left = added;
    return;

spliceRight:
    added = static_cast<AllocationTreeNode *>(malloc(sizeof(AllocationTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 666;
        Game_Error(3, "");
    }
    added->name = name;
    added->totals = totals;
    added->right = node->right;
    added->left = 0;
    node->right = added;
    return;

duplicate:
    const char *condition = "1 == 0";
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
    g_errorLine = 686;
    Game_Error(4, g_gameAssertFormat, condition);
}
