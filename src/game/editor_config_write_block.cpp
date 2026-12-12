// GOG 2.1.0.46 DKREIGN.EXE [0x1a4d10, 0x1a4e3b) (299 bytes)
// Queue symbol: provisional_sub_1a4d10
// EditorConfig::WriteBlock(FILE *file, EditorConfigNode *node, int indent)
//
// Recursively serializes an editor configuration tree to a text stream.
// Subtree nodes with children are written as "<indent><name>(...)\n";
// leaf nodes whose value differs from defaultValue (case-insensitive) have
// spaces in value replaced with '_' and are written aligned at column 23.
// Returns the number of entries written at the current level.

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
extern const char g_editorConfigBlockNewline[];
extern const char g_editorConfigBlockOpenIndent[];
extern const char g_editorConfigBlockOpenFormat[];
extern const char g_editorConfigBlockCloseIndent[];
extern const char g_editorConfigBlockCloseIndentedFormat[];
extern const char g_editorConfigBlockCloseInlineFormat[];
extern const char g_editorConfigLeafNewline[];
extern const char g_editorConfigLeafPadEmpty[];
extern const char g_editorConfigLeafIndentEmpty[];
extern const char g_editorConfigLeafEntryFormat[];
}

struct EditorString {
    char *text;
    unsigned int capacity;
    unsigned int length;

    int CompareICase(const EditorString &other) const;
    void ReplaceSpacesWithUnderscores();
};

struct EditorConfigNode {
    void *vtable;
    EditorConfigNode *nextSibling;
    EditorConfigNode *firstChild;
    EditorConfigNode *parent;
    EditorString name;
    EditorString value;
    EditorString defaultValue;
};

struct EditorConfig {
    int WriteBlock(FILE *file, EditorConfigNode *node, int indent);
};

int EditorConfig::WriteBlock(FILE *file, EditorConfigNode *node, int indent)
{
    int written = 0;

    while (node != 0) {
        if (node->firstChild != 0) {
            if (written == 0) {
                fprintf(file, DR_STR(g_editorConfigBlockNewline, "\n"));
            }
            written++;
            fprintf(file,
                    DR_STR(g_editorConfigBlockOpenFormat, "%*s%s("),
                    indent * 2,
                    DR_STR(g_editorConfigBlockOpenIndent, ""),
                    node->name.text);
            if (WriteBlock(file, node->firstChild, indent + 1) != 0) {
                fprintf(file,
                        DR_STR(g_editorConfigBlockCloseIndentedFormat, "%*s)\n"),
                        indent * 2,
                        DR_STR(g_editorConfigBlockCloseIndent, ""));
            } else {
                fprintf(file, DR_STR(g_editorConfigBlockCloseInlineFormat, ")\n"));
            }
        } else if (node->value.CompareICase(node->defaultValue) != 1) {
            if (written == 0) {
                fprintf(file, DR_STR(g_editorConfigLeafNewline, "\n"));
            }
            written++;
            int padding = 23 - (int)node->name.length - indent * 2;
            node->value.ReplaceSpacesWithUnderscores();
            fprintf(file,
                    DR_STR(g_editorConfigLeafEntryFormat, "%*s%s%*s= %s\n"),
                    indent * 2,
                    DR_STR(g_editorConfigLeafIndentEmpty, ""),
                    node->name.text,
                    padding,
                    DR_STR(g_editorConfigLeafPadEmpty, ""),
                    node->value.text);
        }
        node = node->nextSibling;
    }

    return written;
}
