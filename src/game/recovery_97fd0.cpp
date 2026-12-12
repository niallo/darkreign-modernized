// Retail RVA 0x97fd0 (43 B, [0x97fd0, 0x97ffb)), profile vc42-squad.
// Legacy binding: @routine_97fd0@8.

struct SquadPartnerListSource {
    unsigned char pad00[0x1c];
    void *listHead;
    unsigned char pad20[0x4];
    int count;
};

extern "C" {
void *__fastcall List_At(void *list, int index);
void __fastcall Squad_MoveToPartner(void *targetSquad, void *member);
}

extern "C" void __fastcall Squad_MoveAllToPartner(
    void *targetSquad,
    SquadPartnerListSource *source
) {
    int index = source->count - 1;
    while (index >= 0) {
        void *member = List_At(&source->listHead, index);
        if (member != 0) {
            Squad_MoveToPartner(targetSquad, member);
        }
        --index;
    }
}
