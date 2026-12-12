// Clean-room reconstruction of RVA 0x1b0b30 (size 56 B)
// Queue symbol: provisional_sub_1b0b30
// Semantic symbol: TiWindow::RunModal (?RunModal@TiWindow@@QAEHXZ)

struct TiWindow {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6(int a, int b);
    virtual void Slot7(int a);
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15(int a, int b);
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();

    unsigned char padding[0x130];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_308_0[52];
#endif
    int modalResult;

    int RunModal();
};

int TiWindow::RunModal() {
    Slot7(0);
    Slot13();
    Slot35();
    Slot6(0, 0);
    Slot15(0, 0);
    Slot16();
    return modalResult;
}
