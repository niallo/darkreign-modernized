#pragma once

#include <cstddef>
#include <cstdint>

enum DrUpnpState {
    DR_UPNP_IDLE = 0,
    DR_UPNP_DISCOVERING = 1,
    DR_UPNP_OPEN = 2,
    DR_UPNP_UNAVAILABLE = 3,
};

struct DrNetStatus {
    bool active;
    bool isHost;
    bool connected;
    bool sessionLost;
    uint16_t port;
    uint16_t localPlayerId;
    int peerCount;
    DrUpnpState upnpState;
    char joinAddress[128];   // e.g. "<public_ip>:26214 (UPnP Open)" or "<local_ip>:26214 (LAN)"
    char statusText[128];
    char lastError[128];
};

// Configure whether the next dpOpen() will host (listen) or join (connect).
void dr_net_configure_host(uint16_t port, bool enableUpnp);
// Test hosts listen only on IPv4 loopback. Port zero requests an ephemeral port.
void dr_net_configure_loopback(uint16_t port);
void dr_net_configure_join(const char *host, uint16_t port);

// Query current transport + UPnP status (safe to call from UI / tests on main thread).
void dr_net_get_status(DrNetStatus *out);

// Parse "host[:port]" string into host buffer and port (defaultPort if omitted).
bool dr_net_parse_host_port(const char *spec, char *hostOut, size_t hostOutLen,
                            uint16_t *portOut, uint16_t defaultPort = 26214);

// Query measured round-trip time (ms) for a specific player or worst across all peers (0 if unknown).
uint32_t dr_net_get_player_rtt_ms(uint16_t playerId);
uint32_t dr_net_get_worst_rtt_ms(void);

// Pump non-blocking sockets / flush main-thread join callbacks (also called by dpReceive).
void dr_net_poll_transport(void);

// Force-remove any active UPnP mapping and tear down transport state.
void dr_net_shutdown_all(void);
