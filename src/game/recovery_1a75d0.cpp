// Retail provenance: RVA 0x1a75d0, size 92 B (queue symbol: ??1UiBitmapList@@QAE@XZ)

struct UiBitmapNode {
    virtual ~UiBitmapNode();
    UiBitmapNode* next; // +0x4
    UiBitmapNode* prev; // +0x8
};

class UiBitmapList {
public:
    UiBitmapNode* head; // +0x0
    UiBitmapNode* tail; // +0x4
    int count;          // +0x8

    ~UiBitmapList();
};

UiBitmapList::~UiBitmapList()
{
    while (head != 0) {
        UiBitmapNode* node = head;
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
