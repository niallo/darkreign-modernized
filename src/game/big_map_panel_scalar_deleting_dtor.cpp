// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1a08d0, 0x1a0920) (80 bytes)
// plus VC4.2 /GX EH handler and unwind thunk [0x1a0920, 0x1a0932) (18 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1a08d0; slot +0x00 of _g_bigMapPanelVtable (.rdata:0x1b3348).
// Semantic identity: BigMapPanel::`scalar deleting destructor'(unsigned int).

struct Panel {
    ~Panel(); // RVA 0xe6100 (??1Panel@@QAE@XZ)
};

struct BigMapPanel : Panel {
    ~BigMapPanel() {}
    void *ScalarDeletingDtor(unsigned int flags);
};

void *BigMapPanel::ScalarDeletingDtor(unsigned int flags)
{
    this->BigMapPanel::~BigMapPanel();
    if (flags & 1u) {
        ::operator delete(this);
    }
    return this;
}
