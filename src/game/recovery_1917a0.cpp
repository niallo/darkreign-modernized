// GOG 2.1.0.46 decoded DKREIGN.EXE (SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// ActivLink/Net_session.c: NetSession_ForEachEnumPlayer [0x1917a0, 0x1917d7) (55 B)
// Queue symbol: provisional_sub_1917a0
// Profile: vc42-omit-frame-pointer

struct ActivList;

struct ActivListIterator {
    unsigned int words[4];
};

typedef void (__fastcall *NetEnumPlayerCallback)(void *player);

extern "C" {

extern ActivList g_netSessionEnumPlayerList; // RVA 0x314108 (.data)

void __fastcall ActivList_InitIterator(ActivListIterator *iter, ActivList *list); // RVA 0x195ca0
void * __fastcall ActivList_First(ActivListIterator *iter);                       // RVA 0x195cf0
void * __fastcall ActivList_Next(ActivListIterator *iter);                        // RVA 0x195d50

void __fastcall NetSession_ForEachEnumPlayer(NetEnumPlayerCallback callback) {
    ActivListIterator iter;
    void *player;

    ActivList_InitIterator(&iter, &g_netSessionEnumPlayerList);
    player = ActivList_First(&iter);
    while (player != 0) {
        callback(player);
        player = ActivList_Next(&iter);
    }
}

}
