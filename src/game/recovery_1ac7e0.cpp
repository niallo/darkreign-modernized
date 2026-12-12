// Clean-room recovery of TiPanelList::~TiPanelList()
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ac7e0, size 92 bytes (??1TiPanelList@@QAE@XZ).

struct TiPanelNode {
    virtual ~TiPanelNode();
    TiPanelNode *next;
    TiPanelNode *prev;
};

class TiPanelList {
public:
    ~TiPanelList();

private:
    TiPanelNode *head;
    TiPanelNode *tail;
    int count;
};

TiPanelList::~TiPanelList() {
    while (head != 0) {
        TiPanelNode *node = head;
        if (node->prev != 0) {
            node->prev->next = node->next;
        } else {
            head = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
        } else {
            tail = node->prev;
        }
        node->next = 0;
        node->prev = 0;
        count--;
        delete node;
    }
}
