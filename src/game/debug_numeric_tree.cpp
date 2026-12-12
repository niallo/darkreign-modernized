#include <stdlib.h>
#include "game_error.h"

struct DebugNumericTreeNode {
    unsigned key;
    unsigned value;
    DebugNumericTreeNode *left;
    DebugNumericTreeNode *right;
};

extern "C" const char g_gameAssertFormat[];

extern "C" void __fastcall Debug_InsertNumericTreeValue(DebugNumericTreeNode **link, unsigned key, unsigned value)
{
    DebugNumericTreeNode *node;
    DebugNumericTreeNode *added;
    for (;;) {
        node = *link;
        if (!node)
            break;
        if (key < node->key) {
            if (node->left && node->left->key < key)
                goto spliceLeft;
            link = &node->left;
        } else if (key > node->key) {
            if (node->right && node->right->key > key)
                goto spliceRight;
            link = &node->right;
        } else {
            goto duplicate;
        }
    }

    added = static_cast<DebugNumericTreeNode *>(malloc(sizeof(DebugNumericTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 815;
        Game_Error(3, "");
    }
    added->key = key;
    added->value = value;
    added->left = 0;
    added->right = 0;
    *link = added;
    return;

spliceLeft:
    added = static_cast<DebugNumericTreeNode *>(malloc(sizeof(DebugNumericTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 839;
        Game_Error(3, "");
    }
    added->key = key;
    added->value = value;
    added->left = node->left;
    added->right = 0;
    node->left = added;
    return;

spliceRight:
    added = static_cast<DebugNumericTreeNode *>(malloc(sizeof(DebugNumericTreeNode)));
    if (!added) {
        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 867;
        Game_Error(3, "");
    }
    added->key = key;
    added->value = value;
    added->right = node->right;
    added->left = 0;
    node->right = added;
    return;

duplicate:
    const char *condition = "1 == 0";
    g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
    g_errorLine = 887;
    Game_Error(4, g_gameAssertFormat, condition);
}

extern "C" unsigned __fastcall Debug_FindNumericTreeValue(const DebugNumericTreeNode *node, unsigned key)
{
    for (;;) {
        if (!node)
            return 0;
        if (key < node->key)
            node = node->left;
        else if (key > node->key)
            node = node->right;
        else
            return node->value;
    }
}

typedef void (__fastcall *DebugNumericTreeCallback)(unsigned key, unsigned value);

extern "C" void __fastcall Debug_WalkNumericTree(const DebugNumericTreeNode *node, DebugNumericTreeCallback callback)
{
    while (node) {
        Debug_WalkNumericTree(node->left, callback);
        callback(node->key, node->value);
        node = node->right;
    }
}
