/*
 * Retail RVA 0x19ff50 (55 bytes), queue symbol provisional_sub_19ff50.
 * Virtual dispatch helper: forwards through *slot if non-null, otherwise
 * invokes the fallback virtual method on this.
 */
struct DispatchTarget {
    virtual int Slot0(void);
    virtual int InvokeFallback(void *arg2, void *arg3);
    virtual int Slot2(void);
    virtual int Slot3(void);
    virtual int Slot4(void);
    virtual int ForwardCall(DispatchTarget **prevSlot, void *arg2, void *arg3);
};

struct DispatchRouter {
    virtual int Slot0(void);
    virtual int InvokeFallback(void *arg2, void *arg3);
    int DispatchOrFallback(DispatchTarget **slot, void *arg2, void *arg3);
};

int DispatchRouter::DispatchOrFallback(
    DispatchTarget **slot,
    void *arg2,
    void *arg3) {
    DispatchTarget *target = *slot;
    if (target != 0) {
        return target->ForwardCall(slot - 1, arg2, arg3);
    }
    return InvokeFallback(arg2, arg3);
}
