// Retail RVA: 0x1958f0 (55 bytes, [0x1958f0, 0x195927))
// Provisional queue symbol: provisional_sub_1958f0
// Semantic role: Iterates g_netServerList using an ActivListIterator and invokes
// a __fastcall callback for each entry.

struct ActivListIterator {
    void* data[4];
};

typedef void (__fastcall *NetServerEnumCallback)(void* entry);

extern "C" {
extern unsigned char g_netServerList[]; // 0x315ae0
void __fastcall ActivList_InitIterator(ActivListIterator* iter, void* list); // 0x195ca0
void* __fastcall ActivList_First(ActivListIterator* iter); // 0x195cf0
void* __fastcall ActivList_Next(ActivListIterator* iter); // 0x195d50

void __fastcall NetServer_ForEach(NetServerEnumCallback callback) {
    ActivListIterator iter;
    ActivList_InitIterator(&iter, g_netServerList);
    void* entry = ActivList_First(&iter);
    while (entry) {
        callback(entry);
        entry = ActivList_Next(&iter);
    }
}
}
