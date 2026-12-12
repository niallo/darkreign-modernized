#include "retail_strings.h"

extern "C" {
void * __fastcall Game_Allocate(unsigned int size);
void __fastcall Game_FreeSlot(void **slot);
void __fastcall Game_Assert(int line, const char *file, const char *expr);

__declspec(dllimport) int __stdcall UnmapViewOfFile(const void *baseAddress);
__declspec(dllimport) int __stdcall CloseHandle(void *handle);
__declspec(dllimport) int __cdecl _stricmp(const char *lhs, const char *rhs);

extern void *g_redwinControlClasses;
extern void *g_redwinResourceIndexFile;
extern void *g_redwinResourceIndexMapping;
extern void *g_redwinResourceIndex;
extern void *g_redwinResourceDataFile;
extern void *g_redwinResourceDataMapping;
extern void *g_redwinResourceData;

extern const char retail_source_path_00211ca4[];
extern const char g_activListInitIteratorListAssert[];
extern const char g_activListIteratorAssertExpr[];
extern const char g_activListIteratorListAssertExpr[];
extern const char g_activListCurrentAssertExpr[];

extern char terrainName[];
}

/* RVA 0x18aa10 (97 B), queue symbol @sub_18aa10@12 */
struct RedwinControlClass {
    RedwinControlClass *next;
    const void *classId;
    void *windowProc;
    unsigned int instanceSize;
};

extern "C" int __fastcall Redwin_RegisterControlClass(
    const void *classId, void *windowProc, unsigned int extraDwords) {
    RedwinControlClass *entry;

    if (!classId || !windowProc) {
        return -2;
    }

    entry = (RedwinControlClass *)Game_Allocate(sizeof(RedwinControlClass));
    if (!entry) {
        return -3;
    }

    entry->next = (RedwinControlClass *)g_redwinControlClasses;
    entry->classId = classId;
    entry->windowProc = windowProc;
    entry->instanceSize = extraDwords * 4 + 0x68;
    g_redwinControlClasses = entry;
    return 0;
}

/* RVA 0x18c060 (109 B), queue symbol @Shell_FreeGraphicsObjects@0 */
extern "C" void __fastcall Shell_FreeGraphicsObjects(void) {
    if (g_redwinResourceIndex) {
        UnmapViewOfFile(g_redwinResourceIndex);
        CloseHandle(g_redwinResourceIndexMapping);
        CloseHandle(g_redwinResourceIndexFile);
        g_redwinResourceIndex = 0;
    }
    if (g_redwinResourceData) {
        UnmapViewOfFile(g_redwinResourceData);
        CloseHandle(g_redwinResourceDataMapping);
        CloseHandle(g_redwinResourceDataFile);
        g_redwinResourceData = 0;
    }
}

/* ActivList structures for D:\Dev\Projects\DarkReign\ActivLink\List.c */
struct ActivListNode {
    void *data;
    ActivListNode *prev;
    ActivListNode *next;
};

struct ActivList {
    int count;
    ActivListNode *head;
    ActivListNode *tail;
};

struct ActivListIterator {
    ActivList *list;
    ActivListNode *current;
    ActivListNode *next;
    ActivListNode *prev;
};

/* RVA 0x195c40 (94 B), queue symbol @ActivList_Append@8 */
extern "C" void __fastcall ActivList_Append(ActivList *list, void *data) {
    ActivListNode *node;

    if (!list) {
        DR_ASSERT_FILE_AT(
            68,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListInitIteratorListAssert,
            "list");
    }

    node = (ActivListNode *)Game_Allocate(sizeof(ActivListNode));
    node->next = 0;
    node->prev = 0;
    node->data = data;

    if (list->tail) {
        node->prev = list->tail;
        list->tail->next = node;
        list->tail = node;
        list->count++;
    } else {
        list->head = node;
        list->tail = node;
        list->count++;
    }
}

/* RVA 0x195cf0 (91 B), queue symbol @ActivList_First@4 */
extern "C" void * __fastcall ActivList_First(ActivListIterator *it) {
    ActivListNode *node;

    if (!it) {
        DR_ASSERT_FILE_AT(
            135,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListIteratorAssertExpr,
            "it");
    }
    if (!it->list) {
        DR_ASSERT_FILE_AT(
            136,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListIteratorListAssertExpr,
            "it->list");
    }

    node = it->list->head;
    it->current = node;
    if (node) {
        it->next = node->next;
        it->prev = node->prev;
        return node->data;
    }

    it->next = 0;
    it->prev = 0;
    return 0;
}

/* RVA 0x195da0 (119 B), queue symbol provisional_sub_195da0 (binding @ActivList_UnlinkCurrent@4) */
extern "C" void __fastcall ActivList_UnlinkCurrent(ActivListIterator *it) {
    if (!it) {
        DR_ASSERT_FILE_AT(
            229,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListIteratorAssertExpr,
            "it");
    }
    if (!it->current) {
        DR_ASSERT_FILE_AT(
            230,
            retail_source_path_00211ca4,
            "D:\\Dev\\Projects\\DarkReign\\ActivLink\\List.c",
            g_activListCurrentAssertExpr,
            "it->current");
    }

    if (it->current->prev) {
        it->current->prev->next = it->current->next;
    } else {
        it->list->head = it->current->next;
    }

    if (it->current->next) {
        it->current->next->prev = it->current->prev;
    } else {
        it->list->tail = it->current->prev;
    }

    it->list->count--;
    Game_FreeSlot((void **)&it->current);
}

/* RVA 0xdba00 (103 B), queue symbol ?ResetSelectionControls@MapEditor@@QAEXXZ */
struct EditorSelectionControl {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void SetSelection(int index);
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Refresh();

    unsigned char padding04[0x20];
    unsigned int flags;
};

class MapEditor {
public:
    unsigned char padding00[0x34];
    EditorSelectionControl *primaryList;
    EditorSelectionControl *secondaryList;
    EditorSelectionControl *tertiaryList;

    void ResetSelectionControls();
};

void MapEditor::ResetSelectionControls() {
    primaryList->SetSelection(-1);
    primaryList->flags |= 0x200;
    primaryList->Refresh();

    secondaryList->SetSelection(-1);
    secondaryList->flags |= 0x200;
    secondaryList->Refresh();

    tertiaryList->SetSelection(-1);
    tertiaryList->flags |= 0x200;
    tertiaryList->Refresh();
}

/* RVA 0xe33e0 (87 B), queue symbol ?sub_e33e0@EditorDbd60@@QAEXXZ */
struct EditorTerrainNode {
    void *prev;
    EditorTerrainNode *next;
    void *data;
    const char *name;
};

struct EditorTerrainList {
    EditorTerrainNode *head;
};

class EditorDbd60 {
public:
    unsigned char padding00[0x28];
    EditorTerrainList *terrainList;
    EditorTerrainNode *selectedTerrain;

    void SelectTerrainByName();
};

void EditorDbd60::SelectTerrainByName() {
    EditorTerrainNode *node = terrainList->head;
    int found = 0;

    while (node && !found) {
        if (_stricmp(node->name, terrainName) == 0) {
            found = 1;
        } else {
            node = node ? node->next : 0;
        }
    }

    if (found) {
        selectedTerrain = node;
    } else {
        selectedTerrain = terrainList->head;
    }
}
