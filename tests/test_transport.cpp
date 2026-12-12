// Exercise the shared worker on ephemeral loopback ports without game assets.
#include "sdl_net_dp.h"
#include <SDL3/SDL.h>
#include <cassert>
#include <cstdio>
#include <cstring>

extern "C" {
char g_netSessionLocalPlayerName[32] = "Local";
int dpCreate(void **, const char *, void *, const char *);
int dpOpen(void *, void *, void *, void *);
int dpClose(void *);
int dpDestroy(void *, int);
int dpCreatePlayer(void *, void *, void *, const char *);
int dpSend(void *, uint32_t, uint32_t, uint32_t, void *, uint32_t);
int dpReceive(void *, void *, void *, uint32_t, void *, uint32_t *);
}

static void waitUntil(auto condition) {
    const auto deadline = SDL_GetTicks() + 4000;
    while (!condition()) {
        assert(SDL_GetTicks() < deadline);
        SDL_Delay(2);
    }
}

static void exchange(void *sender, void *receiver, uint16_t from, uint16_t to, int round) {
    int packet[] = {0x4452, round};
    assert(dpSend(sender, from, to, 0, packet, sizeof(packet)) == 0);
    waitUntil([&] {
        unsigned char bytes[4096];
        uint32_t size = sizeof(bytes);
        uint16_t source = 0, target = 0;
        int result = dpReceive(receiver, &source, &target, 0, bytes, &size);
        assert(result == 0 || result == 2);
        // Player arrival and departure notifications also use this queue.
        if (result || size != sizeof(packet) || std::memcmp(bytes, packet, size)) return false;
        assert(source == from && target == to);
        return true;
    });
}

static void session() {
    void *host = nullptr, *client = nullptr;
    DrNetStatus status{};
    dr_net_configure_loopback(0);
    assert(dpCreate(&host, nullptr, nullptr, nullptr) == 0);
    assert(dpOpen(host, nullptr, nullptr, nullptr) == 0);
    assert(dpCreatePlayer(host, nullptr, nullptr, "Host") == 0);
    dr_net_get_status(&status);
    assert(status.connected && status.port && status.isHost);
    dr_net_configure_join("127.0.0.1", status.port);
    assert(dpCreate(&client, nullptr, nullptr, nullptr) == 0);
    for (int round = 0; round < 2; ++round) {
        assert(dpOpen(client, nullptr, nullptr, nullptr) == 0);
        waitUntil([&] { dr_net_get_status(&status); return status.connected; });
        assert(!status.sessionLost && status.localPlayerId > 1);
        exchange(client, host, status.localPlayerId, 1, round);
        exchange(host, client, 1, status.localPlayerId, round);
        if (round == 0) assert(dpClose(client) == 0);
    }
    assert(dpDestroy(host, 0) == 0);
    waitUntil([&] { dr_net_get_status(&status); return status.sessionLost; });
    assert(!status.connected);
    assert(dpDestroy(client, 0) == 0);
    dr_net_shutdown_all();
}

int main() {
    assert(SDL_Init(0));
    session();
    session();  // Reinitialize the resolver and worker after complete shutdown.
    SDL_Quit();
    std::puts("PASS: transport exchange, reconnect, host loss and restart");
}
