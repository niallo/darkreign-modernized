// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a49b0, 0x1a4cba) (778 bytes body)
// plus 80-byte VC4.2 /GX EH unwind thunks and frame handler [0x1a4cba, 0x1a4d0a).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Provisional queue symbol: provisional_sub_1a49b0.
// Symbol: ?Load@UiConfigTree@@QAEXXZ (UiConfigTree::Load()).
//
// Parses a hierarchical UI configuration file into UiConfigNode entries
// (derived from PanelLink, 0x34 bytes each) using UiConfigTree::NextToken()
// (0x1a4850). Sections use `key ( ... )` syntax and leaf properties use
// `key = value` syntax (treating "(null)" case-insensitively as empty).

#include <stdio.h>
#include <string.h>

#include "editor_string.h"
#include "retail_strings.h"

extern "C" {
extern const void *g_panelLinkVtable[];    // RVA 0x1b27e8 (bound: _g_panelLinkVtable)
extern const void *g_uiConfigNodeVtable[]; // RVA 0x1b34dc (unbound .rdata)
extern char g_uiConfigReadMode[];          // RVA 0x212b58 (unbound .data: "r")
extern char g_uiConfigEmptyString[];       // RVA 0x212b5c (unbound .data: "")
extern char g_uiConfigNullToken[];         // RVA 0x212b60 (unbound .data: "(null)")
}

inline EditorString::EditorString() {
    text = 0;
    length = 0;
    capacity = 0;
}

struct PanelLink {
    const void **vtable;     // +0x00
    PanelLink *nextSibling;  // +0x04
    PanelLink *firstChild;   // +0x08
    PanelLink *parent;       // +0x0c

    PanelLink() {
        vtable = g_panelLinkVtable;
        parent = 0;
        firstChild = 0;
        nextSibling = 0;
    }

    ~PanelLink();            // RVA 0xe6180 (bound: ??1PanelLink@@QAE@XZ)
};

struct UiConfigNode : PanelLink {
    EditorString key;        // +0x10..+0x1b
    EditorString value;      // +0x1c..+0x27
    EditorString comment;    // +0x28..+0x33

    UiConfigNode(const char *keyText)
        : PanelLink(),
          key(),
          value(),
          comment()
    {
        vtable = g_uiConfigNodeVtable;
        key = keyText;
    }
};

class UiConfigTree {
public:
    void Load();
    char *NextToken();       // RVA 0x1a4850 (claimed: ?NextToken@UiConfigTree@@QAEPADXZ)

    const void **vtable;       // +0x00
    UiConfigNode *rootNode;    // +0x04
    int nodeCount;             // +0x08
    UiConfigNode *currentNode; // +0x0c
    EditorString filename;     // +0x10..+0x1b
    char *lineBuf;             // +0x1c
    char *cursor;              // +0x20
    char *tokenBuf;            // +0x24
    FILE *file;                // +0x28

private:
    void AttachNode(UiConfigNode *node) {
        node->parent = currentNode;
        if (!currentNode) {
            node->nextSibling = rootNode;
            rootNode = node;
        } else if (currentNode->firstChild) {
            PanelLink *tail = currentNode->firstChild;
            while (tail->nextSibling) {
                tail = tail->nextSibling;
            }
            tail->nextSibling = node;
        } else {
            currentNode->firstChild = node;
        }
    }
};



void UiConfigTree::Load() {
    currentNode = 0;
    file = fopen(filename.text, DR_STR(g_uiConfigReadMode, "r"));
    if (!file) {
        return;
    }

    lineBuf = new char[512];
    tokenBuf = new char[256];
    strcpy(lineBuf, DR_STR(g_uiConfigEmptyString, ""));
    cursor = lineBuf;

    while (NextToken()) {
        if (tokenBuf[0] == ')') {
            if (currentNode) {
                currentNode = (UiConfigNode *)currentNode->parent;
            }
        } else if (tokenBuf[0] == '(') {
            break;
        } else {
            UiConfigNode *node = new UiConfigNode(tokenBuf);
            NextToken();
            if (tokenBuf[0] == '(') {
                AttachNode(node);
                currentNode = node;
                nodeCount++;
            } else if (tokenBuf[0] == '=') {
                NextToken();
                if (_strcmpi(tokenBuf, DR_STR(g_uiConfigNullToken, "(null)")) != 0) {
                    node->value = tokenBuf;
                }
                AttachNode(node);
                nodeCount++;
            } else {
                delete node;
            }
        }
    }

    delete[] lineBuf;
    delete[] tokenBuf;
    fclose(file);
    currentNode = 0;
}
