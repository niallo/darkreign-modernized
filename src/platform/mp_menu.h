#pragma once

#include <cstdint>
#include <string>

struct DrMpCliConfig {
    bool enabled = false;
    bool isHost = false;
    uint16_t port = 26214;
    int waitPeers = 2;
    bool testOrders = false;
    bool loopback = false;
    bool disableUpnp = false;
    std::string hostAddr = "127.0.0.1";
    std::string mapName = "2ALASKA";
    std::string playerName;
    std::string dumpStatePath;
};

void dr_mp_configure_cli(const DrMpCliConfig &cfg);
bool dr_mp_is_cli_mode(void);
void dr_mp_on_tick(void);
void dr_mp_on_shutdown(void);
