#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ArchiveNode {
    unsigned char type;
    unsigned char pad_01[3];
    char *menuItems[32];
    long textStartPos;
    long textLength;
    char *text;
    int itemCount;
    ArchiveNode *children[32];
    ArchiveNode *parent;
};

extern "C" {
void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
ArchiveNode *__fastcall Archive_CreateTextNode(long startPos, long length, const char *text);

extern char g_gameDirectory[];
extern int g_singleByteText;
extern char data_312ec0[];

extern const char data_20e4a0[];
extern const char data_20e4ac[];
extern const char data_20e4b8[];
extern const char data_20e4bc[];
extern const char data_20e4c0[];
extern const char data_20e4c4[];
extern const char data_20e4c8[];
}

static inline ArchiveNode *insertArchiveNode(ArchiveNode *root, ArchiveNode *node, const char *tag) {
    if (!root) {
        return node;
    }
    int len = (int)strlen(tag);
    ArchiveNode *cur = root;
    for (int i = 2; i < len; i += 2) {
        char pair[3];
        pair[0] = tag[i];
        pair[1] = tag[i + 1];
        pair[2] = '\0';
        int childIdx = atoi(pair);
        if (i >= len - 2) {
            cur->children[childIdx] = node;
            node->parent = cur;
            break;
        }
        cur = cur->children[childIdx];
    }
    return root;
}

extern "C" ArchiveNode *__fastcall sub_182da0(void) {
    unsigned char mode = 3;
    ArchiveNode *root = 0;
    int menuItemCount = 0;
    int inTag = 0;
    long textStartPos;
    unsigned char tagBuf[32];
    char *menuItems[32];
    char path[260];

    sprintf(path, data_20e4ac, g_gameDirectory, data_20e4a0);
    FILE *fp = fopen(path, data_20e4b8);
    if (!fp) {
        return 0;
    }

    char *textBuf = (char *)Game_Allocate(500000);
    int idx = 0;
    tagBuf[0] = (unsigned char)data_20e4bc[0];
    textBuf[0] = data_20e4c0[0];
    data_312ec0[0] = data_20e4c4[0];

    while (!feof(fp)) {
        unsigned char ch = (unsigned char)fgetc(fp);
        unsigned char ch2;
        if (!g_singleByteText && ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
            ch2 = (unsigned char)fgetc(fp);
        } else {
            ch2 = 0;
        }

        if (feof(fp)) {
            goto flush_section;
        }

        switch (ch) {
        case '\n':
            switch (mode) {
            case 1:
                textBuf[idx] = ' ';
                break;
            case 2:
                data_312ec0[idx] = '\0';
                if (strlen(data_312ec0) != 0) {
                    menuItems[menuItemCount++] = _strdup(data_312ec0);
                    data_312ec0[0] = data_20e4c8[0];
                    idx = 0;
                }
                break;
            }
            break;

        case '[':
            inTag = 1;
        flush_section:
            {
                long curPos = ftell(fp);
                switch (mode) {
                case 1:
                    {
                        textBuf[idx] = '\0';
                        ArchiveNode *node = Archive_CreateTextNode(textStartPos, (curPos - textStartPos) + 1, textBuf);
                        root = insertArchiveNode(root, node, (const char *)tagBuf);
                    }
                    break;
                case 2:
                    {
                        ArchiveNode *node = (ArchiveNode *)Game_Allocate(sizeof(ArchiveNode));
                        if (node) {
                            memset(node->children, 0, sizeof(node->children));
                            node->itemCount = menuItemCount;
                            node->parent = 0;
                            for (int i = 0; i < menuItemCount; i++) {
                                node->type = 2;
                                node->textStartPos = -1;
                                node->text = 0;
                                node->textLength = -1;
                                node->menuItems[i] = menuItems[i];
                            }
                        }
                        root = insertArchiveNode(root, node, (const char *)tagBuf);
                    }
                    break;
                }
                idx = 0;
            }
            break;

        case ']':
            inTag = 0;
            switch (tagBuf[idx - 1]) {
            case 'M':
                menuItemCount = 0;
                mode = 2;
                break;
            case 'T':
                mode = 1;
                textStartPos = ftell(fp);
                break;
            default:
                mode = 3;
                break;
            }
            tagBuf[idx - 1] = '\0';
            idx = 0;
            break;

        default:
            if (inTag != 1) {
                switch (mode) {
                case 1:
                    textBuf[idx++] = ch;
                    if (ch2 != 0) {
                        textBuf[idx++] = ch2;
                    }
                    break;
                case 2:
                    data_312ec0[idx++] = ch;
                    if (ch2 != 0) {
                        data_312ec0[idx++] = ch2;
                    }
                    break;
                }
            } else {
                tagBuf[idx++] = ch;
                if (ch2 != 0) {
                    tagBuf[idx++] = ch2;
                }
            }
            break;
        }
    }

    fclose(fp);
    Game_FreeSlot(&textBuf);
    return root;
}
