// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x85b60 (22 bytes), queue symbol provisional_sub_85b60

struct RingQueue {
    unsigned char padding[0x700];
    int headIndex;
    int field704;
    int field708;
    int tailIndex;
};

extern "C" int __fastcall RingQueue_IsEmpty(const RingQueue *queue) {
    return queue->tailIndex == queue->headIndex;
}
