// Clean-room recovery of TiModalList::~TiModalList()
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ac840, size 92 bytes (??1TiModalList@@QAE@XZ).

struct TiModalNode {
    virtual ~TiModalNode();
    TiModalNode *next;
    TiModalNode *prev;
};

class TiModalList {
public:
    ~TiModalList();

private:
    TiModalNode *head;
    TiModalNode *tail;
    int count;
};

TiModalList::~TiModalList() {
    while (head != 0) {
        TiModalNode *node = head;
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
