#include "state_views.h"
#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "mp_menu.h"
#include "vfs.h"
#include "header_settings.h"
#include "sdl_net_dp.h"

#include "aibuild_team_lp64.h"
#include "building_full.h"
#include "linklist.h"
#include "team_data_full.h"
#include "unit.h"
#include "unit_type.h"
#include "unitlist.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

#pragma pack(push, 1)
struct DrNetSlotInfo {
    uint16_t playerId;
    uint8_t state : 3;
    uint8_t flags : 5;
    uint8_t colorBits;
    uint8_t startLocationBits;
    uint8_t relations[8];
    int8_t side : 4;
    int8_t team : 4;
    int8_t group : 5;
    int8_t groupHigh : 3;
    uint8_t reserved;
};
#pragma pack(pop)

static_assert(sizeof(DrNetSlotInfo) == 16, "DrNetSlotInfo must be 16 bytes");

#pragma pack(push, 1)
struct DrNetSessionDescriptor {
    uint8_t header[0x0d];
    uint16_t sessionType;
    uint16_t currentPlayers;
    uint16_t maxPlayers;
    uint16_t karma;
    uint16_t flags;
    char sessionName[0x20];
    uint8_t reservedAfterName[0x0a];
    uint32_t passwordChecksum;
    uint8_t reservedMid[0x0a];
    uint32_t extraFlags;
    uint8_t tail[0x0c];
};
#pragma pack(pop)

static_assert(sizeof(DrNetSessionDescriptor) == 95, "DrNetSessionDescriptor must be 95 bytes");

extern "C" {
extern int g_runMode;
extern int g_tacticsUsePrimarySession;
extern int g_viewTeam;
extern unsigned g_gameTick;
extern unsigned g_drHeadlessMaxTicks;
extern unsigned char g_runSkipFrontend0;
extern int g_fileRecordFlag1fbc40;
extern int g_scenarioDirectoryKind;
extern char g_scenarioRoot[];
extern char g_scenarioTypeDirectory[260];
extern char g_scenarioBaseName[260];
extern const char g_scenarioKindNames[4][13];

extern unsigned char g_mpFogOfWarDisabled;
extern unsigned char g_mpShroudDisabled;
extern unsigned char g_mpCratesDisabled;
extern unsigned char g_mpOptionDisabled;
extern unsigned char g_teamLockRelationships;
extern unsigned char g_mpUseThreeRigs;
extern unsigned char teamsConfigured;
extern unsigned char slot_34f179;
extern int g_mpUnitLimit;

extern char g_netSessionLocalPlayerName[];
extern DrNetSlotInfo g_netSlots[8];
extern int g_netActive;

int __fastcall Net_Init(int topology);
void __fastcall Net_Done(void);
void __fastcall Net_Pump(void);
void __fastcall Net_BroadcastSlots(void);
int __fastcall NetSession_IsActive(void);
int __fastcall NetSession_Create(const char *sessionName, int isHost, int isLobbySession, const char *password);
int __fastcall NetSession_Join(void *sessionDesc, const char *password);
void __fastcall Timer_SetRate(unsigned int intervalMs);
int __fastcall NetSession_Launch(void);
void __fastcall NetSession_Leave(void);
int __fastcall NetSession_GetState(void);
int __fastcall NetSession_ConsoleIsHost(void);
char *__fastcall NetSession_GetMapName(void);
void __fastcall NetSession_SetMapName(const char *mapName);
int __fastcall NetSlot_IsOpen(int slot);
int __fastcall NetSlot_IsPlayer(int slot);
int __fastcall NetSlot_GetConsoleSlot(void);
signed char __fastcall NetSlot_GetTeam(int slot);
signed char __fastcall NetSlot_GetSide(int slot);
signed char __fastcall NetSlot_GetLocalTeam(void);
void __fastcall Tactics_ConfigureMultiplayerLaunch(void);
void __fastcall Tactics_ConfigureSinglePlayerLaunch(void);
void __fastcall Tactics_SetScenarioPaths(const char *name);
void __fastcall Ai_SetTeamFsmVariation(int teamIndex, int variation);
void __fastcall Path_JoinParts(char *, const char *, const char *, const char *, const char *, const char *);
void __fastcall Team_SetFunds(int team, int funds);
void __fastcall provisional_Team_c_routine_at_0x2000(int team, int selection);
const char *__fastcall provisional_sub_23d0(int team);

// Orders for lockstep test
void __fastcall provisional_ListInsert(UnitList *list, SquadMember *unit, unsigned long id, int team);
void __fastcall provisional_Orders_c_routine_at_0xd2270(int team, void *list, int x, int y, int flag);
void __fastcall provisional_Orders_c_routine_at_0xd2e90(int team, void *list, unsigned long unitId, int attackMode);
void __fastcall Orders_QueueConstructUnit(int team, int unitTypeIndex, void *building);
void __fastcall Orders_QueueConstructBuilding(int team, unsigned long unitId, int buildingIndex, int x, int y);

// Native Dark Reign Shell / RedWin UI toolkit
void __fastcall provisional_shell_c_routine_at_0x186480(void);  // Shell_InitializeResources
void __fastcall Shell_ShutdownResources(void);
void __fastcall Redwin_RestorePalette(void);
int __fastcall Shell_BaseWindowProc(void *window, dr_uptr msg,
                                    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
int __fastcall Redwin_SendMessage(void *control, dr_uptr msg,
                                  dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
void *__fastcall RedWin_CreateControl(dr_uptr classTag, void *parent, int style,
                                      int x, int y, int width, int height,
                                      dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);
int __fastcall Redwin_RunModalLoop(void *rootControl);
int __fastcall NetSlot_BroadcastLocalPlayerInfo(void);
int __fastcall dpGetPlayerName(void *dp, uint32_t playerId, char *nameBuf, uint32_t bufLen);
extern void *net_context_20f4f0;
extern char g_tacticsPlayerName[];
extern void **creditTeams;
extern int g_aiActiveTeamFlags[9];
unsigned char __fastcall Prereq_CanBuild(unsigned short id, unsigned char team);
}

DrMpCliConfig g_cli;
int g_mpOrdersIssuedMask = 0;
bool g_mpStateDumped = false;

static Building *teamBuildingHead(int team) {
    Building *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + 48, sizeof(ptr));
    return ptr;
}

static std::vector<Building *> collectBuildings(int team) {
    std::vector<Building *> out;
    Building *b = teamBuildingHead(team);
    int guard = 0;
    while (b && guard++ < 512) {
        if (b->type && b->health > 0 && b->id >= 0) out.push_back(b);
        b = b->nextTeam;
    }
    return out;
}

static SquadMember *teamUnitHead(int team, int cls) {
    SquadMember *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + cls * sizeof(void *), sizeof(ptr));
    return ptr;
}

static SquadMember *unitTeamNext(const SquadMember *u) {
    SquadMember *next = nullptr;
    std::memcpy(&next, reinterpret_cast<const unsigned char *>(u) + 736, sizeof(next));
    return next;
}

static std::vector<SquadMember *> collectUnits(int team) {
    std::vector<SquadMember *> out;
    for (int cls = 1; cls < 6; ++cls) {
        SquadMember *u = teamUnitHead(team, cls);
        int guard = 0;
        while (u && guard++ < 2048) {
            if (u->type && u->health > 0 && u->id >= 0 && u->x >= 0 && u->y >= 0) out.push_back(u);
            u = unitTeamNext(u);
        }
    }
    return out;
}

static int countActivePlayerSlots() {
    int n = 0;
    for (int i = 0; i < 8; ++i) {
        if (NetSlot_IsPlayer(i)) ++n;
    }
    return n;
}

static std::filesystem::path scenarioDirectory(int kind) {
    char path[260] = {};
    Path_JoinParts(path, g_scenarioRoot, g_scenarioKindNames[kind], "", "", "");
    return dr_vfs_resolve_read(path);
}

// The two menus use the same directory, filename limits and map ordering.
static std::vector<std::filesystem::path> installedMaps() {
    std::vector<std::filesystem::path> maps;
    std::error_code ec;
    for (std::filesystem::directory_iterator it(scenarioDirectory(2), ec), end;
         !ec && it != end; it.increment(ec)) {
        if (!it->is_directory(ec)) continue;
        const auto name = it->path().filename().string();
        if (name.size() >= sizeof(SaveHeader::name)) continue;
        const auto base = it->path() / name;
        if (std::filesystem::is_regular_file(dr_vfs_resolve_read(base.string() + ".scn"), ec) &&
            std::filesystem::is_regular_file(dr_vfs_resolve_read(base.string() + ".map"), ec))
            maps.push_back(it->path());
    }
    std::sort(maps.begin(), maps.end());
    return maps;
}

static void setupScenarioForMap(const char *mapName) {
    std::error_code ec;
    int kind = 2;
    if (!std::filesystem::is_directory(scenarioDirectory(2) / mapName, ec) &&
        std::filesystem::is_directory(scenarioDirectory(0) / mapName, ec))
        kind = 0;
    g_scenarioDirectoryKind = kind;
    Path_JoinParts(g_scenarioTypeDirectory, g_scenarioRoot, g_scenarioKindNames[kind], "", "", "");
    Tactics_SetScenarioPaths(mapName);
}

static void applyMultiplayerGameSettings(int startingCredits) {
    for (int i = 0; i < 8; ++i) {
        g_teamData[i].value04 = 0;
        g_teamData[i].type = 0;
        g_teamData[i].unknown08[0] = 0;
    }

    g_mpFogOfWarDisabled = 0;
    g_mpShroudDisabled = 0;
    g_mpCratesDisabled = 0;
    g_mpOptionDisabled = 0;
    g_mpUseThreeRigs = 0;
    teamsConfigured = 1;
    g_teamLockRelationships = 0;
    g_mpUnitLimit = 100;

    int localSlot = NetSlot_GetConsoleSlot();
    if (localSlot < 0 || localSlot >= 8) localSlot = 0;
    int localTeam = g_netSlots[localSlot].team;
    if (localTeam < 0 || localTeam >= 8) localTeam = localSlot;
    g_viewTeam = localTeam;

    for (int slot = 0; slot < 8; ++slot) {
        if (!NetSlot_IsPlayer(slot)) continue;
        int start = g_netSlots[slot].team;
        if (start < 0 || start >= 8) start = slot;

        g_teamData[start].value04 = 1;
        g_teamData[start].type = 1;
        std::snprintf(reinterpret_cast<char *>(g_teamData[start].unknown08), 16, "%s",
                      provisional_sub_23d0(start));
        for (int other = 0; other < 8; ++other) {
            if (other == start) {
                g_teamData[start].relationships[other] = 4;  // Ally/self
            } else {
                g_teamData[start].relationships[other] = 1;  // Enemy
            }
        }
        provisional_Team_c_routine_at_0x2000(start, g_netSlots[slot].colorBits < 8 ? g_netSlots[slot].colorBits : slot);
        int funds = startingCredits > 0 ? startingCredits : 10000;
        std::memcpy(g_teamData[start].unknown90, &funds, sizeof(int));
        Team_SetFunds(start, funds);
        g_teamData[start].side = g_netSlots[slot].side;
    }

    std::fprintf(stderr, "[mp] Configured game: map=%s viewTeam=%d players=%d credits=%d\n",
                 g_scenarioBaseName, g_viewTeam, countActivePlayerSlots(), startingCredits);
}

static int runCliMultiplayer() {
    const std::string name = !g_cli.playerName.empty()
                                 ? g_cli.playerName
                                 : (g_cli.isHost ? "Host" : "Client");
    std::snprintf(g_netSessionLocalPlayerName, 32, "%s", name.c_str());

    if (g_cli.isHost) {
        if (g_cli.loopback) dr_net_configure_loopback(g_cli.port);
        else dr_net_configure_host(g_cli.port, !g_cli.disableUpnp);
    } else {
        dr_net_configure_join(g_cli.hostAddr.c_str(), g_cli.port);
    }

    if (!Net_Init(1)) {
        std::fprintf(stderr, "[mp-cli] Net_Init(1) failed\n");
        g_runMode = 6;
        return 0;
    }

    if (g_cli.isHost) {
        if (!NetSession_Create("DarkReignDirectIP", 1, 0, "")) {
            std::fprintf(stderr, "[mp-cli] NetSession_Create failed\n");
            Net_Done();
            g_runMode = 6;
            return 0;
        }
        NetSession_SetMapName(g_cli.mapName.c_str());
        // Host slot 0: team 0, Freedom Guard (side 0), color 0
        g_netSlots[0].team = 0;
        g_netSlots[0].side = 0;
        g_netSlots[0].colorBits = 0;
        Net_BroadcastSlots();

        std::fprintf(stderr, "[mp-cli] Host waiting for %d players on port %u (map=%s)...\n",
                     g_cli.waitPeers, static_cast<unsigned>(g_cli.port), g_cli.mapName.c_str());

        uint64_t startMs = SDL_GetTicks();
        int lastCount = 0;
        while (countActivePlayerSlots() < g_cli.waitPeers) {
            Net_Pump();
            int cur = countActivePlayerSlots();
            if (cur != lastCount) {
                lastCount = cur;
                for (int s = 0; s < 8; ++s) {
                    if (NetSlot_IsPlayer(s)) {
                        g_netSlots[s].team = static_cast<int8_t>(s);
                        g_netSlots[s].side = static_cast<int8_t>(s & 1);
                        g_netSlots[s].colorBits = static_cast<uint8_t>(s);
                    }
                }
                Net_BroadcastSlots();
                std::fprintf(stderr, "[mp-cli] Host lobby: %d/%d players connected\n", cur, g_cli.waitPeers);
            }
            if (SDL_GetTicks() - startMs > 20000) {
                std::fprintf(stderr, "[mp-cli] Host timed out waiting for peers\n");
                NetSession_Leave();
                Net_Done();
                g_runMode = 6;
                return 0;
            }
            SDL_Delay(5);
        }

        // Assign teams/sides cleanly before launch
        for (int s = 0; s < 8; ++s) {
            if (NetSlot_IsPlayer(s)) {
                g_netSlots[s].team = static_cast<int8_t>(s);
                g_netSlots[s].side = static_cast<int8_t>(s & 1);
                g_netSlots[s].colorBits = static_cast<uint8_t>(s);
            }
        }
        Net_BroadcastSlots();
        SDL_Delay(20);
        Net_Pump();

        uint32_t worstRtt = dr_net_get_worst_rtt_ms();
        uint32_t scaled = (worstRtt * 3u + 1u) / 2u;
        uint32_t intervalMs = ((scaled + 49u) / 50u) * 50u;
        if (intervalMs < 100u) intervalMs = 100u;
        if (intervalMs > 400u) intervalMs = 400u;
        Timer_SetRate(intervalMs);
        std::fprintf(stderr, "[mp-cli] Launching with roundInterval=%u ms (worstRtt=%u ms)\n",
                     intervalMs, worstRtt);
        if (!NetSession_Launch()) {
            std::fprintf(stderr, "[mp-cli] NetSession_Launch failed\n");
            NetSession_Leave();
            Net_Done();
            g_runMode = 6;
            return 0;
        }
        // Flush launch packet
        Net_Pump();
        SDL_Delay(30);
    } else {
        DrNetSessionDescriptor desc{};
        desc.sessionType = 0x29d;
        desc.maxPlayers = 8;
        desc.flags = 0;
        desc.passwordChecksum = 0;

        bool joined = false;
        for (int attempt = 0; attempt < 20 && !joined; ++attempt) {
            if (NetSession_Join(&desc, "")) {
                joined = true;
                break;
            }
            SDL_Delay(150);
        }
        if (!joined) {
            std::fprintf(stderr, "[mp-cli] Client failed to join %s:%u\n",
                         g_cli.hostAddr.c_str(), static_cast<unsigned>(g_cli.port));
            Net_Done();
            g_runMode = 6;
            return 0;
        }

        std::fprintf(stderr, "[mp-cli] Client joined %s:%u, waiting for Host launch...\n",
                     g_cli.hostAddr.c_str(), static_cast<unsigned>(g_cli.port));
        uint64_t startMs = SDL_GetTicks();
        while (NetSession_GetState() != 1) {
            Net_Pump();
            DrNetStatus st{};
            dr_net_get_status(&st);
            if (st.sessionLost || SDL_GetTicks() - startMs > 20000) {
                std::fprintf(stderr, "[mp-cli] Client lost session or timed out waiting for launch\n");
                NetSession_Leave();
                Net_Done();
                g_runMode = 6;
                return 0;
            }
            SDL_Delay(5);
        }
    }

    const char *mapName = NetSession_GetMapName();
    if (!mapName || !mapName[0]) {
        mapName = g_cli.mapName.c_str();
    }
    setupScenarioForMap(mapName);
    applyMultiplayerGameSettings(10000);
    Tactics_ConfigureMultiplayerLaunch();
    g_runSkipFrontend0 = 1;
    g_runMode = 2;
    return 1;
}

}  // namespace

static void writeMpStateDump();

void dr_mp_configure_cli(const DrMpCliConfig &cfg) {
    g_cli = cfg;
    g_mpOrdersIssuedMask = 0;
    g_mpStateDumped = false;
}

bool dr_mp_is_cli_mode(void) {
    return g_cli.enabled;
}

void dr_mp_on_tick(void) {
    if (!g_cli.dumpStatePath.empty() && !g_mpStateDumped &&
        g_drHeadlessMaxTicks > 0 && g_gameTick >= g_drHeadlessMaxTicks) {
        writeMpStateDump();
        g_mpStateDumped = true;
    }

    // Optional Instant Action / Skirmish telemetry for automated verification
    static int skirmTraceEnabled = -1;
    static unsigned skirmTraceMask = 0;
    if (skirmTraceEnabled < 0) {
        const char *env = std::getenv("DR_SKIRMISH_TRACE");
        skirmTraceEnabled = (env && env[0] == '1') ? 1 : 0;
    }
    if (skirmTraceEnabled) {
        unsigned bit = 0;
        if (g_gameTick >= 320 && !(skirmTraceMask & 4u)) bit = 4u;
        else if (g_gameTick >= 150 && !(skirmTraceMask & 2u)) bit = 2u;
        else if (g_gameTick >= 5 && !(skirmTraceMask & 1u)) bit = 1u;
        if (bit != 0) {
            skirmTraceMask |= bit;
            std::fprintf(stderr, "[skirmish-trace] tick=%u netActive=%d primary=%d shellMode=0x%x viewTeam=%d\n",
                         g_gameTick, NetSession_IsActive(), g_tacticsUsePrimarySession, g_shellMode, g_viewTeam);
            for (int t = 0; t < 8; ++t) {
                if (g_teamData[t].type == 0) continue;
                auto units = collectUnits(t);
                auto bldgs = collectBuildings(t);
                int activeOrders = 0;
                int harvTotal = 0;
                int harvScout = 0;
                for (SquadMember *u : units) {
                    if (u->order != 0) ++activeOrders;
                    if (u->type && u->type->name[0] &&
                        (std::strstr(u->type->name, "FREIGHT") || std::strstr(u->type->name, "freight") ||
                         std::strstr(u->type->name, "HARV") || std::strstr(u->type->name, "harv"))) {
                        ++harvTotal;
                        if (u->order == 18) ++harvScout;
                    }
                }
                void *aiPtr = creditTeams ? creditTeams[t] : nullptr;
                void **aiAccounts = nullptr;
                int baseX = -1, baseY = -1, ccCount = -1, reqCount = -1;
                int acc0Levels = -1, p0Kind = -1, p0Count = -1, e0Id = -1, e0Target = -1, e0Can = -1;
                if (aiPtr) {
                    const auto *raw = static_cast<const unsigned char *>(aiPtr);
                    std::memcpy(&aiAccounts, raw + 240, sizeof(aiAccounts));
                    std::memcpy(&baseX, raw + AITEAM_LP64_BASE_X, sizeof(baseX));
                    std::memcpy(&baseY, raw + AITEAM_LP64_BASE_Y, sizeof(baseY));
                    LinkList ccList{};
                    std::memcpy(&ccList, raw + AITEAM_LP64_UNASSIGNED_CCS, sizeof(ccList));
                    ccCount = ccList.count;
                    std::memcpy(&reqCount, raw + AITEAM_LP64_REQUEST_COUNT, sizeof(reqCount));
                    const char *aipName = "(null)";
                    void *aiProfile = nullptr;
                    std::memcpy(&aiProfile, raw + 136, sizeof(aiProfile));
                    if (aiProfile) {
                        // Aip::filename is at offset 5000+ (check first non-null account too)
                    }
                    int nonNullAcc = 0;
                    for (int ai = 0; ai < 32 && aiAccounts; ++ai) {
                        if (aiAccounts[ai]) ++nonNullAcc;
                    }
                    if (aiAccounts && aiAccounts[0]) {
                        struct AccView { int levelCount; void *levels; };
                        struct PlanView { int prio; int kind; int count; void *entries; };
                        struct EntryView { unsigned short id; unsigned short pad; int target; int cur; };
                        auto *a0 = static_cast<AccView *>(aiAccounts[0]);
                        acc0Levels = a0->levelCount;
                        if (a0->levelCount > 0 && a0->levels) {
                            auto *p0 = static_cast<PlanView *>(a0->levels);
                            p0Kind = p0->kind;
                            p0Count = p0->count;
                            if (p0->count > 0 && p0->entries) {
                                auto *e0 = static_cast<EntryView *>(p0->entries);
                                e0Id = e0->id;
                                e0Target = e0->target;
                                e0Can = Prereq_CanBuild(e0->id, static_cast<unsigned char>(t));
                            }
                        }
                    } else {
                        acc0Levels = -100 - nonNullAcc;
                    }
                    (void)aipName;
                }
                std::fprintf(stderr,
                             "[skirmish-trace]   team=%d type=%d side=%d funds=%d units=%zu bldgs=%zu activeOrders=%d harv=%d harvScout=%d aiFlag=%d aiEn=%d base=(%d,%d) cc=%d req=%d acc0=(lvl=%d,k=%d,n=%d,id=%d,tgt=%d,can=%d)\n",
                             t, g_teamData[t].type, g_teamData[t].side, g_teamData[t].funds,
                             units.size(), bldgs.size(), activeOrders, harvTotal, harvScout,
                             g_aiActiveTeamFlags[t], aiAccounts != nullptr ? 1 : 0, baseX, baseY, ccCount, reqCount,
                             acc0Levels, p0Kind, p0Count, e0Id, e0Target, e0Can);
            }
            std::fflush(stderr);
        }
    }

    if (!g_cli.testOrders || !NetSession_IsActive()) return;

    int myTeam = g_viewTeam;
    int enemyTeam = (myTeam == 0) ? 1 : 0;

    // Tick 60: Both Host (team 0) and Client (team 1) issue a deterministic MOVE order
    if (g_gameTick >= 60 && !(g_mpOrdersIssuedMask & 1)) {
        g_mpOrdersIssuedMask |= 1;
        auto units = collectUnits(myTeam);
        if (!units.empty()) {
            std::sort(units.begin(), units.end(), [](SquadMember *a, SquadMember *b) { return a->id < b->id; });
            UnitList list{};
            UnitList_Init(&list);
            int count = std::min<int>(static_cast<int>(units.size()), 3);
            for (int i = 0; i < count; ++i) {
                provisional_ListInsert(&list, units[i], static_cast<unsigned long>(units[i]->id), myTeam);
            }
            int tx = units[0]->x + (myTeam == 0 ? 4 : -4);
            int ty = units[0]->y + (myTeam == 0 ? 4 : -4);
            if (tx < 4) tx = 4;
            if (ty < 4) ty = 4;
            provisional_Orders_c_routine_at_0xd2270(myTeam, &list, tx, ty, 0);
            UnitList_Clear(&list);
            std::fprintf(stderr, "[mp-orders] tick=%u team=%d issued MOVE (%d units -> %d,%d)\n",
                         g_gameTick, myTeam, count, tx, ty);
        }
    }

    // Tick 140: Both peers issue a BUILD order (queue unit at HQ/factory or deploy rig)
    if (g_gameTick >= 140 && !(g_mpOrdersIssuedMask & 2)) {
        g_mpOrdersIssuedMask |= 2;
        auto buildings = collectBuildings(myTeam);
        if (!buildings.empty()) {
            std::sort(buildings.begin(), buildings.end(), [](Building *a, Building *b) { return a->id < b->id; });
            Orders_QueueConstructUnit(myTeam, 0, buildings[0]);
            std::fprintf(stderr, "[mp-orders] tick=%u team=%d issued BUILD unit at building id=%d\n",
                         g_gameTick, myTeam, buildings[0]->id);
        } else {
            // If map starts with 3 rigs (no buildings yet), deploy first rig as HQ
            auto units = collectUnits(myTeam);
            std::sort(units.begin(), units.end(), [](SquadMember *a, SquadMember *b) { return a->id < b->id; });
            for (SquadMember *u : units) {
                if (u->type && std::strstr(u->type->name, "RIG")) {
                    Orders_QueueConstructBuilding(myTeam, static_cast<unsigned long>(u->id), 0, u->x, u->y);
                    std::fprintf(stderr, "[mp-orders] tick=%u team=%d issued DEPLOY RIG id=%d at (%d,%d)\n",
                                 g_gameTick, myTeam, u->id, u->x, u->y);
                    break;
                }
            }
        }
    }

    // Tick 260: Both peers issue an ATTACK order targeting an enemy unit
    if (g_gameTick >= 260 && !(g_mpOrdersIssuedMask & 4)) {
        g_mpOrdersIssuedMask |= 4;
        auto myUnits = collectUnits(myTeam);
        auto enemyUnits = collectUnits(enemyTeam);
        if (!myUnits.empty() && !enemyUnits.empty()) {
            std::sort(myUnits.begin(), myUnits.end(), [](SquadMember *a, SquadMember *b) { return a->id < b->id; });
            std::sort(enemyUnits.begin(), enemyUnits.end(), [](SquadMember *a, SquadMember *b) { return a->id < b->id; });
            UnitList list{};
            UnitList_Init(&list);
            provisional_ListInsert(&list, myUnits[0], static_cast<unsigned long>(myUnits[0]->id), myTeam);
            provisional_Orders_c_routine_at_0xd2e90(myTeam, &list, static_cast<unsigned long>(enemyUnits[0]->id), 0);
            UnitList_Clear(&list);
            std::fprintf(stderr, "[mp-orders] tick=%u team=%d issued ATTACK unit %d -> enemy unit %d\n",
                         g_gameTick, myTeam, myUnits[0]->id, enemyUnits[0]->id);
        }
    }
}

static void writeMpStateDump() {
    if (g_cli.dumpStatePath.empty()) return;
    FILE *f = std::fopen(g_cli.dumpStatePath.c_str(), "w");
    if (!f) {
        std::perror(g_cli.dumpStatePath.c_str());
        return;
    }
    std::fprintf(f, "{\n");
    std::fprintf(f, "  \"gameTick\": %u,\n", g_gameTick);
    std::fprintf(f, "  \"viewTeam\": %d,\n", g_viewTeam);
    std::fprintf(f, "  \"foosDesync\": %d,\n", g_fileRecordFlag1fbc40);
    std::fprintf(f, "  \"ordersIssuedMask\": %d,\n", g_mpOrdersIssuedMask);
    std::fprintf(f, "  \"teams\": [\n");
    for (int t = 0; t < 2; ++t) {
        auto units = collectUnits(t);
        auto buildings = collectBuildings(t);
        std::sort(units.begin(), units.end(), [](SquadMember *a, SquadMember *b) { return a->id < b->id; });
        std::sort(buildings.begin(), buildings.end(), [](Building *a, Building *b) { return a->id < b->id; });
        std::fprintf(f, "    {\"team\": %d, \"funds\": %d, \"unitCount\": %zu, \"buildingCount\": %zu, \"units\": [",
                     t, g_teamData[t].funds, units.size(), buildings.size());
        for (size_t i = 0; i < units.size(); ++i) {
            if (i > 0) std::fprintf(f, ", ");
            std::fprintf(f, "{\"id\": %d, \"x\": %d, \"y\": %d, \"hp\": %d}",
                         units[i]->id, units[i]->x, units[i]->y, units[i]->health);
        }
        std::fprintf(f, "], \"buildings\": [");
        for (size_t i = 0; i < buildings.size(); ++i) {
            if (i > 0) std::fprintf(f, ", ");
            std::fprintf(f, "{\"id\": %d, \"hp\": %d}", buildings[i]->id, buildings[i]->health);
        }
        std::fprintf(f, "]}%s\n", (t == 0 ? "," : ""));
    }
    std::fprintf(f, "  ]\n}\n");
    std::fclose(f);
    std::fprintf(stderr, "[mp] Wrote state dump to %s (tick=%u foos=%d)\n",
                 g_cli.dumpStatePath.c_str(), g_gameTick, g_fileRecordFlag1fbc40);
}

void dr_mp_on_shutdown(void) {
    if (!g_mpStateDumped) {
        writeMpStateDump();
        g_mpStateDumped = true;
    }

    if (g_netActive) {
        Net_Done();
    }
    dr_net_shutdown_all();
}

// =========================================================================
// Native Dark Reign Shell / RedWin Multiplayer UI (Entry + Lobby)
// =========================================================================

struct DrShellDialogWindow {
    unsigned char pad00[0x88];
    int modalResult;
};

constexpr unsigned long DR_RW_MSG_CREATE   = 0x01;
constexpr unsigned long DR_RW_MSG_DESTROY  = 0x02;
constexpr unsigned long DR_RW_MSG_KEYPRESS = 0x2c;
constexpr unsigned long DR_RW_MSG_COMMAND  = 0x30;
constexpr unsigned long DR_RW_MSG_SBOX_ADD = 0x60;
constexpr unsigned long DR_RW_MSG_SBOX_CLR = 0x61;
constexpr unsigned long DR_RW_MSG_SET_TEXT = 0x70;
constexpr unsigned long DR_RW_MSG_IDLE     = 0x80000003UL;

constexpr unsigned long DR_RW_TAG_DIAL = 0x4449414cUL;  // 'DIAL'
constexpr unsigned long DR_RW_TAG_BTTN = 0x4254544eUL;  // 'BTTN'
constexpr unsigned long DR_RW_TAG_TEXT = 0x54455854UL;  // 'TEXT'
constexpr unsigned long DR_RW_TAG_SBOX = 0x53424f58UL;  // 'SBOX'

enum EntryControlId {
    ID_ENTRY_NAME_FIELD = 101,
    ID_ENTRY_HOST_BTN   = 102,
    ID_ENTRY_ADDR_FIELD = 103,
    ID_ENTRY_JOIN_BTN   = 104,
    ID_ENTRY_BACK_BTN   = 105,
};

enum LobbyControlId {
    ID_LOBBY_MAP_BTN     = 201,
    ID_LOBBY_FACTION_BTN = 202,
    ID_LOBBY_CREDITS_BTN = 203,
    ID_LOBBY_READY_BTN   = 204,
    ID_LOBBY_START_BTN   = 205,
    ID_LOBBY_LEAVE_BTN   = 206,
    ID_LOBBY_LATENCY_BTN = 207,
};

enum EntryModalResult {
    ENTRY_RES_BACK = 1,
    ENTRY_RES_HOST = 2,
    ENTRY_RES_JOIN = 3,
    ENTRY_RES_QUIT = 0xff,
};

enum LobbyModalResult {
    LOBBY_RES_LEAVE      = 1,
    LOBBY_RES_LAUNCH     = 2,
    LOBBY_RES_DISCONNECT = 3,
    LOBBY_RES_QUIT       = 0xff,
};

struct MpUiState {
    std::string playerName = "Commander";
    std::string joinAddr = "127.0.0.1:26214";
    std::string entryStatus;
    int focusedField = 0;  // 0 = playerName, 1 = joinAddr

    bool isHost = false;
    bool localReady = false;
    int localFaction = 0;  // 0 = Freedom Guard, 1 = Imperium
    int creditsIdx = 1;    // index into {5000, 10000, 15000, 25000}
    int latencyIdx = 0;    // 0=AUTO, 1=LAN(100ms), 2=INET(150ms), 3=HIGH(250ms)
    int mapIdx = 0;
    std::vector<std::string> maps;

    // Entry controls
    void *entryNameText = nullptr;
    void *entryAddrText = nullptr;
    void *entryStatusText = nullptr;

    // Lobby controls
    void *lobbyAddrText = nullptr;
    void *lobbyPlayerRowText[8] = {};
    void *lobbyMapText = nullptr;
    void *lobbyFactionText = nullptr;
    void *lobbyCreditsText = nullptr;
    void *lobbyLatencyText = nullptr;
    void *lobbyReadyText = nullptr;
    void *lobbyStatusText = nullptr;
    std::string lastLobbyAddr;
    std::string lastPlayersSig;
    uint64_t lastIdleMs = 0;
};

static const int kCreditChoices[4] = {5000, 10000, 15000, 25000};
static MpUiState g_ui;

static uint32_t computeLaunchRoundIntervalMs(int latencyIdx) {
    if (latencyIdx == 1) return 100u;
    if (latencyIdx == 2) return 150u;
    if (latencyIdx == 3) return 250u;
    uint32_t worstRtt = dr_net_get_worst_rtt_ms();
    uint32_t scaled = (worstRtt * 3u + 1u) / 2u;
    uint32_t intervalMs = ((scaled + 49u) / 50u) * 50u;
    if (intervalMs < 100u) intervalMs = 100u;
    if (intervalMs > 400u) intervalMs = 400u;
    return intervalMs;
}

static void *createNativeText(void *parent, int x, int y, int w, int h,
                              const char *text, int style = 0xa3, int font = 2) {
    return RedWin_CreateControl(DR_RW_TAG_TEXT, parent, style, x, y, w, h,
                                reinterpret_cast<dr_iptr>(text), font, font, font);
}

static void *createNativeButton(void *parent, int x, int y, int w, int h,
                                int controlId, const char *label, void **outTextCtrl = nullptr,
                                int style = 0xa3, int normalFont = 2, int hoverFont = 3,
                                int pressedFont = 4) {
    void *btn = RedWin_CreateControl(DR_RW_TAG_BTTN, parent, 0, x, y, w, h,
                                     controlId, 0, 0, 0);
    if (btn) {
        void *txt = RedWin_CreateControl(DR_RW_TAG_TEXT, btn, style, 0, 0, w, h,
                                         reinterpret_cast<dr_iptr>(label),
                                         normalFont, hoverFont, pressedFont);
        if (outTextCtrl) *outTextCtrl = txt;
    }
    return btn;
}

static void setNativeText(void *ctrl, const char *text) {
    if (ctrl && text) {
        Redwin_SendMessage(ctrl, DR_RW_MSG_SET_TEXT, reinterpret_cast<dr_iptr>(text), -1, -1, -1);
    }
}

static void setNativeTextWithFonts(void *ctrl, const char *text, int normalFont,
                                   int hoverFont, int pressedFont) {
    if (ctrl && text) {
        Redwin_SendMessage(ctrl, DR_RW_MSG_SET_TEXT, reinterpret_cast<dr_iptr>(text),
                           normalFont, hoverFont, pressedFont);
    }
}

static void discoverMultiMaps() {
    g_ui.maps.clear();
    for (const auto &dir : installedMaps())
        g_ui.maps.push_back(dir.filename().string());
    if (g_ui.maps.empty()) {
        g_ui.maps.push_back("2ALASKA");
        g_ui.maps.push_back("2FACEOFF");
        g_ui.maps.push_back("2CANYON");
    }
    if (g_ui.mapIdx >= static_cast<int>(g_ui.maps.size())) {
        g_ui.mapIdx = 0;
    }
}

static void refreshEntryFields() {
    std::string nameDisp = g_ui.playerName + (g_ui.focusedField == 0 ? "_" : "");
    std::string addrDisp = g_ui.joinAddr + (g_ui.focusedField == 1 ? "_" : "");
    setNativeText(g_ui.entryNameText, nameDisp.c_str());
    setNativeText(g_ui.entryAddrText, addrDisp.c_str());
    setNativeText(g_ui.entryStatusText, g_ui.entryStatus.c_str());
}

static int __fastcall MpEntryDialogProc(DrShellDialogWindow *window, dr_uptr msg,
                                        dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    switch (msg & 0xffffffffUL) {
    case DR_RW_MSG_CREATE: {
        // Aligned to "options" shell background frames:
        //   Top header strip inside frame: x=74..534, y=112..140
        //   Left dark panel (clear of scrollbar @ x=352..372): x=74..346, y=146..338
        //   Right column upper bands (above emblem @ y=230): x=382..534, y=146..228
        //   Bottom-right large hex button: x=296..536, y=416..466
        createNativeText(window, 60, 28, 520, 28, "MULTIPLAYER - DIRECT IP", 0xa3, 3);

        createNativeText(window, 80, 118, 126, 20, "PLAYER NAME:", 0x80, 0);
        createNativeButton(window, 210, 114, 320, 24, ID_ENTRY_NAME_FIELD, "",
                           &g_ui.entryNameText, 0x83, 2, 3, 4);

        createNativeText(window, 82, 154, 256, 18, "CREATE A SESSION", 0xa0, 0);
        createNativeButton(window, 86, 176, 248, 28, ID_ENTRY_HOST_BTN, "HOST GAME");

        createNativeText(window, 82, 218, 256, 18, "HOST IP:PORT", 0xa0, 0);
        createNativeButton(window, 86, 238, 248, 26, ID_ENTRY_ADDR_FIELD, "",
                           &g_ui.entryAddrText, 0xa3, 0, 2, 3);
        createNativeButton(window, 86, 272, 248, 28, ID_ENTRY_JOIN_BTN, "JOIN GAME");

        g_ui.entryStatusText = createNativeText(window, 80, 312, 260, 20, "", 0xa0, 0);

        createNativeText(window, 384, 150, 148, 18, "DIRECT TCP/IP", 0xa0, 0);
        createNativeText(window, 384, 178, 148, 18, "PORT 26214", 0xa0, 0);
        createNativeText(window, 384, 206, 148, 18, "LAN / TAILSCALE", 0xa0, 0);

        createNativeButton(window, 316, 426, 200, 30, ID_ENTRY_BACK_BTN, "BACK");
        refreshEntryFields();
        return 0;
    }
    case DR_RW_MSG_COMMAND: {
        switch (static_cast<int>(p1)) {
        case ID_ENTRY_NAME_FIELD:
            g_ui.focusedField = 0;
            refreshEntryFields();
            return 0;
        case ID_ENTRY_ADDR_FIELD:
            g_ui.focusedField = 1;
            refreshEntryFields();
            return 0;
        case ID_ENTRY_HOST_BTN:
            window->modalResult = ENTRY_RES_HOST;
            return 0;
        case ID_ENTRY_JOIN_BTN:
            window->modalResult = ENTRY_RES_JOIN;
            return 0;
        case ID_ENTRY_BACK_BTN:
            window->modalResult = ENTRY_RES_BACK;
            return 0;
        default:
            break;
        }
        break;
    }
    case DR_RW_MSG_KEYPRESS: {
        unsigned int ascii = static_cast<unsigned int>(p1) & 0xffu;
        if (ascii == 27) {  // ESC
            window->modalResult = ENTRY_RES_BACK;
            return 0;
        }
        if (ascii == '\t') {
            g_ui.focusedField = 1 - g_ui.focusedField;
            refreshEntryFields();
            return 0;
        }
        if (ascii == '\r' || ascii == '\n') {
            window->modalResult = (g_ui.focusedField == 1) ? ENTRY_RES_JOIN : ENTRY_RES_HOST;
            return 0;
        }
        std::string &target = (g_ui.focusedField == 0) ? g_ui.playerName : g_ui.joinAddr;
        size_t maxLen = (g_ui.focusedField == 0) ? 15u : 64u;
        if (ascii == 8 || ascii == 127) {  // Backspace
            if (!target.empty()) target.pop_back();
            refreshEntryFields();
            return 0;
        }
        if (ascii >= 32 && ascii <= 126 && target.size() < maxLen) {
            target.push_back(static_cast<char>(ascii));
            refreshEntryFields();
            return 0;
        }
        return 0;
    }
    default:
        break;
    }
    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}

static void refreshLobbyUi() {
    DrNetStatus st{};
    dr_net_get_status(&st);

    std::string addrLine = st.joinAddress[0] ? st.joinAddress : st.statusText;
    if (addrLine != g_ui.lastLobbyAddr) {
        g_ui.lastLobbyAddr = addrLine;
        setNativeText(g_ui.lobbyAddrText, addrLine.c_str());
    }

    // Update map/faction/credits/ready labels
    const char *curMap = NetSession_GetMapName();
    if (!curMap || !curMap[0]) {
        curMap = (!g_ui.maps.empty()) ? g_ui.maps[g_ui.mapIdx].c_str() : "2ALASKA";
    }
    char buf[128];
    setNativeText(g_ui.lobbyMapText, curMap);

    std::snprintf(buf, sizeof(buf), "FACTION: %s",
                  g_ui.localFaction == 0 ? "FREEDOM GUARD" : "IMPERIUM");
    setNativeText(g_ui.lobbyFactionText, buf);

    std::snprintf(buf, sizeof(buf), "CREDITS: %d", kCreditChoices[g_ui.creditsIdx]);
    setNativeText(g_ui.lobbyCreditsText, buf);

    if (g_ui.lobbyLatencyText) {
        if (g_ui.latencyIdx == 0) {
            std::snprintf(buf, sizeof(buf), "NET: AUTO (%ums)", computeLaunchRoundIntervalMs(0));
        } else if (g_ui.latencyIdx == 1) {
            std::snprintf(buf, sizeof(buf), "NET: LAN (100ms)");
        } else if (g_ui.latencyIdx == 2) {
            std::snprintf(buf, sizeof(buf), "NET: INET (150ms)");
        } else {
            std::snprintf(buf, sizeof(buf), "NET: HIGH (250ms)");
        }
        setNativeText(g_ui.lobbyLatencyText, buf);
    }

    std::snprintf(buf, sizeof(buf), "READY: %s", g_ui.localReady ? "YES" : "NO");
    setNativeText(g_ui.lobbyReadyText, buf);

    // Update 8-row etched roster table only when changed
    std::string sig;
    std::vector<std::string> lines;
    for (int s = 0; s < 8; ++s) {
        if (!NetSlot_IsPlayer(s)) continue;
        char pname[32] = {};
        if (dpGetPlayerName(net_context_20f4f0, g_netSlots[s].playerId, pname, sizeof(pname)) != 0 ||
            pname[0] == '\0') {
            std::snprintf(pname, sizeof(pname), "Player %d", s + 1);
        }
        const char *fac = (g_netSlots[s].side == 0) ? "FREEDOM GUARD" : "IMPERIUM";
        const char *rdy = (g_netSlots[s].flags & 1u) ? "READY" : "WAIT";
        uint32_t rtt = dr_net_get_player_rtt_ms(g_netSlots[s].playerId);
        char line[96];
        if (rtt > 0) {
            std::snprintf(line, sizeof(line), "S%d  %-12s - %s [%s] %ums", s + 1, pname, fac, rdy, rtt);
        } else {
            std::snprintf(line, sizeof(line), "S%d  %-12s - %s [%s]", s + 1, pname, fac, rdy);
        }
        lines.emplace_back(line);
        sig += line;
        sig += '\n';
    }
    if (sig != g_ui.lastPlayersSig) {
        g_ui.lastPlayersSig = sig;
        for (int row = 0; row < 8; ++row) {
            if (row < static_cast<int>(lines.size())) {
                setNativeText(g_ui.lobbyPlayerRowText[row], lines[row].c_str());
            } else {
                setNativeText(g_ui.lobbyPlayerRowText[row], "");
            }
        }
    }

    int count = countActivePlayerSlots();
    if (g_ui.isHost) {
        std::snprintf(buf, sizeof(buf), "%d PLAYER(S) CONNECTED", count);
    } else {
        std::snprintf(buf, sizeof(buf), "%s (%d PLAYERS)",
                      st.sessionLost ? "HOST DISCONNECTED" : "WAITING FOR HOST", count);
    }
    setNativeText(g_ui.lobbyStatusText, buf);
}

static void syncLocalSlotChanges() {
    int slot = NetSlot_GetConsoleSlot();
    if (slot < 0 || slot >= 8) slot = 0;
    g_netSlots[slot].side = static_cast<int8_t>(g_ui.localFaction);
    g_netSlots[slot].team = static_cast<int8_t>(slot);
    g_netSlots[slot].colorBits = static_cast<uint8_t>(slot);
    if (g_ui.localReady) {
        g_netSlots[slot].flags |= 1u;
    } else {
        g_netSlots[slot].flags &= static_cast<uint8_t>(~1u);
    }
    if (g_ui.isHost) {
        Net_BroadcastSlots();
    } else {
        NetSlot_BroadcastLocalPlayerInfo();
    }
}

static int __fastcall MpLobbyDialogProc(DrShellDialogWindow *window, dr_uptr msg,
                                        dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    switch (msg & 0xffffffffUL) {
    case DR_RW_MSG_CREATE: {
        // Aligned to "instant" shell background (matching SkirmishDialogProc):
        //   Top header bars: x=24..446 y=48..66, x=458..614 y=48..66
        //   Top-left 8-row etched roster: x=24..446, y=68..172 (13px per row)
        //   Bottom-left dark panel: x=20..298, y=191..374
        //   Bottom-middle map box: x=323..450, y=191..374
        //   Right column option bars: x=458..614, y=91..372
        //   Bottom hex buttons: left (30,416,104,28), center (270,411,106,28)
        createNativeText(window, 24, 48, 422, 18,
                         g_ui.isHost ? "MULTIPLAYER LOBBY - HOST" : "MULTIPLAYER LOBBY - CLIENT",
                         0x80, 0);
        createNativeText(window, 458, 48, 156, 18, "MATCH OPTIONS", 0xa0, 0);

        for (int row = 0; row < 8; ++row) {
            g_ui.lobbyPlayerRowText[row] = createNativeText(
                window, 28, 68 + row * 13, 414, 13, "", 0x80, 0);
        }

        // Bottom-left panel: connection info & local player settings
        createNativeText(window, 28, 198, 262, 16, "CONNECTION", 0x80, 0);
        g_ui.lobbyAddrText = createNativeText(window, 28, 218, 262, 18, "", 0x80, 0);
        g_ui.lobbyStatusText = createNativeText(window, 28, 240, 262, 18, "", 0x80, 0);

        createNativeText(window, 28, 276, 262, 16, "YOUR TEAM", 0x80, 0);
        createNativeButton(window, 28, 296, 262, 22, ID_LOBBY_FACTION_BTN,
                           "FACTION", &g_ui.lobbyFactionText, 0x83, 0, 2, 3);
        createNativeButton(window, 28, 324, 262, 22, ID_LOBBY_READY_BTN,
                           "READY", &g_ui.lobbyReadyText, 0x83, 0, 2, 3);

        // Bottom-middle box: map selection
        createNativeText(window, 322, 209, 130, 16, "SELECTED MAP", 0xa0, 0);
        createNativeButton(window, 324, 248, 126, 24, ID_LOBBY_MAP_BTN,
                           "MAP", &g_ui.lobbyMapText, 0xa3, 2, 3, 4);
        createNativeText(window, 324, 282, 126, 18,
                         g_ui.isHost ? "CLICK TO CYCLE" : "HOST SELECTS", 0xa0, 0);

        // Right column option bars: starting credits + network latency mode
        createNativeButton(window, 460, 239, 152, 18, ID_LOBBY_CREDITS_BTN,
                           "CREDITS", &g_ui.lobbyCreditsText, 0xa3, 0, 2, 3);
        createNativeButton(window, 460, 265, 152, 18, ID_LOBBY_LATENCY_BTN,
                           "NET: AUTO", &g_ui.lobbyLatencyText, 0xa3, 0, 2, 3);

        // Bottom hexagonal buttons
        createNativeButton(window, 30, 416, 104, 28, ID_LOBBY_LEAVE_BTN,
                           "LEAVE", nullptr, 0xa3, 2, 3, 4);
        if (g_ui.isHost) {
            createNativeButton(window, 270, 411, 106, 28, ID_LOBBY_START_BTN,
                               "START", nullptr, 0xa3, 2, 3, 4);
        }

        g_ui.lastLobbyAddr.clear();
        g_ui.lastPlayersSig.clear();
        refreshLobbyUi();
        return 0;
    }
    case DR_RW_MSG_COMMAND: {
        switch (static_cast<int>(p1)) {
        case ID_LOBBY_MAP_BTN:
            if (g_ui.isHost && !g_ui.maps.empty()) {
                g_ui.mapIdx = (g_ui.mapIdx + 1) % static_cast<int>(g_ui.maps.size());
                NetSession_SetMapName(g_ui.maps[g_ui.mapIdx].c_str());
                Net_BroadcastSlots();
                refreshLobbyUi();
            }
            return 0;
        case ID_LOBBY_FACTION_BTN:
            g_ui.localFaction = 1 - g_ui.localFaction;
            syncLocalSlotChanges();
            refreshLobbyUi();
            return 0;
        case ID_LOBBY_CREDITS_BTN:
            if (g_ui.isHost) {
                g_ui.creditsIdx = (g_ui.creditsIdx + 1) % 4;
                refreshLobbyUi();
            }
            return 0;
        case ID_LOBBY_LATENCY_BTN:
            if (g_ui.isHost) {
                g_ui.latencyIdx = (g_ui.latencyIdx + 1) % 4;
                refreshLobbyUi();
            }
            return 0;
        case ID_LOBBY_READY_BTN:
            g_ui.localReady = !g_ui.localReady;
            syncLocalSlotChanges();
            refreshLobbyUi();
            return 0;
        case ID_LOBBY_START_BTN:
            if (g_ui.isHost) {
                for (int s = 0; s < 8; ++s) {
                    if (NetSlot_IsPlayer(s)) {
                        g_netSlots[s].team = static_cast<int8_t>(s);
                        g_netSlots[s].colorBits = static_cast<uint8_t>(s);
                    }
                }
                Net_BroadcastSlots();
                uint32_t intervalMs = computeLaunchRoundIntervalMs(g_ui.latencyIdx);
                std::fprintf(stderr, "[mp-ui] Launching with roundInterval=%u ms (worstRtt=%u ms)\n",
                             intervalMs, dr_net_get_worst_rtt_ms());
                Timer_SetRate(intervalMs);
                if (NetSession_Launch()) {
                    Net_Pump();
                    window->modalResult = LOBBY_RES_LAUNCH;
                }
            }
            return 0;
        case ID_LOBBY_LEAVE_BTN:
            window->modalResult = LOBBY_RES_LEAVE;
            return 0;
        default:
            break;
        }
        break;
    }
    case DR_RW_MSG_KEYPRESS: {
        unsigned int ascii = static_cast<unsigned int>(p1) & 0xffu;
        if (ascii == 27) {  // ESC
            window->modalResult = LOBBY_RES_LEAVE;
            return 0;
        }
        return 0;
    }
    case DR_RW_MSG_IDLE: {
        if (g_netActive) {
            Net_Pump();
        }
        DrNetStatus st{};
        dr_net_get_status(&st);
        if (!g_ui.isHost && st.sessionLost) {
            window->modalResult = LOBBY_RES_DISCONNECT;
            return 0;
        }
        if (!g_ui.isHost && NetSession_GetState() == 1) {
            window->modalResult = LOBBY_RES_LAUNCH;
            return 0;
        }
        uint64_t now = SDL_GetTicks();
        if (now - g_ui.lastIdleMs >= 100) {
            g_ui.lastIdleMs = now;
            if (g_ui.isHost) {
                for (int s = 0; s < 8; ++s) {
                    if (NetSlot_IsPlayer(s) && g_netSlots[s].team != s) {
                        g_netSlots[s].team = static_cast<int8_t>(s);
                        g_netSlots[s].colorBits = static_cast<uint8_t>(s);
                        Net_BroadcastSlots();
                    }
                }
            }
            refreshLobbyUi();
        }
        return 0;
    }
    default:
        break;
    }
    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}

static int runInteractiveMultiplayerMenu() {
    if (g_tacticsPlayerName[0] != '\0' && g_ui.playerName == "Commander") {
        g_ui.playerName = g_tacticsPlayerName;
    }
    discoverMultiMaps();
    g_ui.entryStatus.clear();

    // Initialize Dark Reign's native Shell/RedWin resources (shell.res, fonts, palette, click sounds)
    provisional_shell_c_routine_at_0x186480();
    Redwin_RestorePalette();

    for (;;) {
        void *entryDlg = RedWin_CreateControl(
            DR_RW_TAG_DIAL, nullptr, 0, 0, 0, 640, 480,
            reinterpret_cast<dr_iptr>("options"),
            reinterpret_cast<dr_iptr>(&MpEntryDialogProc), 0, 0);
        if (!entryDlg) {
            std::fprintf(stderr, "[mp-ui] Failed to create Multiplayer Entry dialog\n");
            break;
        }
        Redwin_RestorePalette();
        int entryRes = Redwin_RunModalLoop(entryDlg);
        Redwin_SendMessage(entryDlg, DR_RW_MSG_DESTROY, 0, 0, 0, 0);

        if (entryRes == ENTRY_RES_BACK || entryRes == ENTRY_RES_QUIT) {
            if (entryRes == ENTRY_RES_QUIT) {
                g_runMode = 6;
            } else {
                g_shellNextScreen = 3;
                g_runMode = 0;
            }
            Shell_ShutdownResources();
            return 0;
        }

        // Prepare Host or Join session
        std::snprintf(g_netSessionLocalPlayerName, 32, "%s",
                      g_ui.playerName.empty() ? "Commander" : g_ui.playerName.c_str());

        bool sessionOk = false;
        if (entryRes == ENTRY_RES_HOST) {
            g_ui.isHost = true;
            g_ui.localReady = false;
            g_ui.localFaction = 0;
            uint16_t hostPort = 26214;
            char dummyHost[128] = {};
            dr_net_parse_host_port(g_ui.joinAddr.c_str(), dummyHost, sizeof(dummyHost), &hostPort, 26214);
            dr_net_configure_host(hostPort, true);
            if (Net_Init(1) && NetSession_Create("DarkReignDirectIP", 1, 0, "")) {
                NetSession_SetMapName(g_ui.maps[g_ui.mapIdx].c_str());
                g_netSlots[0].team = 0;
                g_netSlots[0].side = 0;
                g_netSlots[0].colorBits = 0;
                Net_BroadcastSlots();
                sessionOk = true;
            } else {
                g_ui.entryStatus = "FAILED TO START HOST SESSION";
                if (g_netActive) Net_Done();
                dr_net_shutdown_all();
            }
        } else if (entryRes == ENTRY_RES_JOIN) {
            g_ui.isHost = false;
            g_ui.localReady = false;
            g_ui.localFaction = 1;
            char hostBuf[128] = {};
            uint16_t port = 26214;
            if (!dr_net_parse_host_port(g_ui.joinAddr.c_str(), hostBuf, sizeof(hostBuf), &port, 26214)) {
                g_ui.entryStatus = "INVALID HOST IP:PORT";
            } else {
                dr_net_configure_join(hostBuf, port);
                DrNetSessionDescriptor desc{};
                desc.sessionType = 0x29d;
                desc.maxPlayers = 8;
                if (Net_Init(1) && NetSession_Join(&desc, "")) {
                    sessionOk = true;
                } else {
                    DrNetStatus st{};
                    dr_net_get_status(&st);
                    g_ui.entryStatus = st.lastError[0] ? st.lastError : "COULD NOT CONNECT TO HOST";
                    if (g_netActive) Net_Done();
                    dr_net_shutdown_all();
                }
            }
        }

        if (!sessionOk) {
            continue;
        }

        // Run Lobby Screen (uses "instant" etched-roster background)
        void *lobbyDlg = RedWin_CreateControl(
            DR_RW_TAG_DIAL, nullptr, 0, 0, 0, 640, 480,
            reinterpret_cast<dr_iptr>("instant"),
            reinterpret_cast<dr_iptr>(&MpLobbyDialogProc), 0, 0);
        if (!lobbyDlg) {
            NetSession_Leave();
            Net_Done();
            dr_net_shutdown_all();
            break;
        }
        Redwin_RestorePalette();
        int lobbyRes = Redwin_RunModalLoop(lobbyDlg);
        Redwin_SendMessage(lobbyDlg, DR_RW_MSG_DESTROY, 0, 0, 0, 0);

        if (lobbyRes == LOBBY_RES_LAUNCH) {
            const char *mapName = NetSession_GetMapName();
            if (!mapName || !mapName[0]) {
                mapName = g_ui.maps[g_ui.mapIdx].c_str();
            }
            setupScenarioForMap(mapName);
            applyMultiplayerGameSettings(kCreditChoices[g_ui.creditsIdx]);
            Tactics_ConfigureMultiplayerLaunch();
            g_runMode = 2;
            Shell_ShutdownResources();
            return 1;
        }

        // Leave, Disconnect, or Quit: cleanly tear down session & UPnP mapping
        NetSession_Leave();
        Net_Done();
        dr_net_shutdown_all();

        if (lobbyRes == LOBBY_RES_QUIT) {
            g_runMode = 6;
            Shell_ShutdownResources();
            return 0;
        }
        if (lobbyRes == LOBBY_RES_DISCONNECT) {
            g_ui.entryStatus = "DISCONNECTED FROM HOST";
        } else {
            g_ui.entryStatus.clear();
        }
    }

    g_shellNextScreen = 3;
    g_runMode = 0;
    Shell_ShutdownResources();
    return 0;
}

// ---------------------------------------------------------------------------
// Native RedWin Instant Action (Skirmish vs AI) Setup Screen
// ---------------------------------------------------------------------------

enum SkirmishControlId {
    ID_SKIRM_MAP_PREV_BTN   = 301,
    ID_SKIRM_MAP_NAME_BTN   = 302,
    ID_SKIRM_MAP_NEXT_BTN   = 303,
    ID_SKIRM_HUM_FAC_BTN    = 304,
    ID_SKIRM_HUM_COL_BTN    = 305,
    ID_SKIRM_HUM_SLOT_BTN   = 306,
    ID_SKIRM_AI_COUNT_BTN   = 307,
    ID_SKIRM_AI_SELECT_BTN  = 308,
    ID_SKIRM_AI_FAC_BTN     = 309,
    ID_SKIRM_AI_DIFF_BTN    = 310,
    ID_SKIRM_AI_COL_BTN     = 311,
    ID_SKIRM_CREDITS_BTN    = 312,
    ID_SKIRM_UNITS_BTN      = 313,
    ID_SKIRM_FOG_BTN        = 314,
    ID_SKIRM_LAUNCH_BTN     = 315,
    ID_SKIRM_BACK_BTN       = 316,
    ID_SKIRM_ROSTER_ROW_0   = 320,  // 320..327 (row 0 = human, 1..7 = AI 1..7)
};

enum SkirmishModalResult {
    SKIRM_RES_BACK   = 1,
    SKIRM_RES_LAUNCH = 2,
    SKIRM_RES_QUIT   = 0xff,
};

struct SkirmishMapInfo {
    std::string name;
    int maxPlayers = 2;
};

struct SkirmishAiSlot {
    int faction = 1;     // 0 = Freedom Guard, 1 = Imperium
    int color = 1;       // 0..7
    int difficulty = 1;  // 0 = Easy, 1 = Medium, 2 = Hard
};

struct SkirmishUiState {
    std::vector<SkirmishMapInfo> maps;
    int mapIdx = 0;
    int humanFaction = 0;  // 0 = Freedom Guard, 1 = Imperium
    int humanColor = 0;    // 0..7
    int humanSlot = 0;     // 0 .. maxPlayers-1
    int aiCount = 1;       // 1 .. maxPlayers-1
    int selectedAi = 0;    // 0 .. aiCount-1
    SkirmishAiSlot ai[7];
    int creditsIdx = 1;    // index into kSkirmishCreditChoices
    bool useThreeRigs = false;
    bool fogEnabled = true;
    bool initialized = false;

    // Controls
    void *rosterRowText[8] = {};
    void *mapNameText = nullptr;
    void *mapPlayersText = nullptr;
    void *mapTeamsText = nullptr;
    void *mapIndexText = nullptr;
    void *humanFactionText = nullptr;
    void *humanColorText = nullptr;
    void *humanSlotText = nullptr;
    void *aiCountText = nullptr;
    void *aiSelectText = nullptr;
    void *aiFactionText = nullptr;
    void *aiDiffText = nullptr;
    void *aiColorText = nullptr;
    void *creditsText = nullptr;
    void *unitsText = nullptr;
    void *fogText = nullptr;
};

static const int kSkirmishCreditChoices[5] = {5000, 10000, 15000, 25000, 0};
static const char *const kColorNames[8] = {
    "BLUE", "RED", "GREEN", "YELLOW", "CYAN", "PURPLE", "ORANGE", "WHITE"
};
static const char *const kDifficultyNames[3] = {"EASY", "MEDIUM", "HARD"};
static const char *const kDifficultyShort[3] = {"Easy", "Med", "Hard"};

static SkirmishUiState g_skirm;

static int parseMapMaxPlayers(const std::filesystem::path &mapDir) {
    std::error_code ec;
    std::filesystem::path scnPath;
    for (const auto &ent : std::filesystem::directory_iterator(mapDir, ec)) {
        if (!ent.is_regular_file(ec)) continue;
        std::string ext = ent.path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (ext == ".scn") {
            scnPath = ent.path();
            break;
        }
    }
    if (scnPath.empty()) return 2;

    std::ifstream in(scnPath);
    if (!in) return 2;
    int startCount = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (line.find("SetStartLocation(") != std::string::npos) {
            ++startCount;
        }
    }
    if (startCount < 2) startCount = 2;
    if (startCount > 8) startCount = 8;
    return startCount;
}

static void discoverSkirmishMaps() {
    g_skirm.maps.clear();
    for (const auto &dir : installedMaps())
        g_skirm.maps.push_back({dir.filename().string(), parseMapMaxPlayers(dir)});
    if (g_skirm.maps.empty()) {
        g_skirm.maps.push_back({"2ALASKA", 2});
        g_skirm.maps.push_back({"2CANYON", 2});
        g_skirm.maps.push_back({"2FACEOFF", 2});
    }
    if (!g_skirm.initialized) {
        g_skirm.initialized = true;
        g_skirm.mapIdx = 0;
        for (int i = 0; i < 7; ++i) {
            g_skirm.ai[i].faction = (i % 2 == 0) ? 1 : 0;
            g_skirm.ai[i].color = (i + 1) % 8;
            g_skirm.ai[i].difficulty = 1;  // Medium
        }
    }
    if (g_skirm.mapIdx >= static_cast<int>(g_skirm.maps.size())) {
        g_skirm.mapIdx = 0;
    }
}

static void clampSkirmishConfigToMap() {
    const int maxP = g_skirm.maps[g_skirm.mapIdx].maxPlayers;
    const int maxAi = std::max(1, maxP - 1);
    if (g_skirm.aiCount < 1) g_skirm.aiCount = 1;
    if (g_skirm.aiCount > maxAi) g_skirm.aiCount = maxAi;
    if (g_skirm.selectedAi >= g_skirm.aiCount) g_skirm.selectedAi = g_skirm.aiCount - 1;
    if (g_skirm.selectedAi < 0) g_skirm.selectedAi = 0;
    if (g_skirm.humanSlot >= maxP) g_skirm.humanSlot = 0;
    if (g_skirm.humanSlot < 0) g_skirm.humanSlot = 0;
}

static void computeSkirmishTeamSlots(int &outHumanTeam, int outAiTeams[7]) {
    const int maxP = g_skirm.maps[g_skirm.mapIdx].maxPlayers;
    outHumanTeam = g_skirm.humanSlot % maxP;
    int assigned = 0;
    for (int slot = 0; slot < maxP && assigned < g_skirm.aiCount; ++slot) {
        if (slot == outHumanTeam) continue;
        outAiTeams[assigned++] = slot;
    }
}

static void refreshSkirmishUi() {
    clampSkirmishConfigToMap();
    const SkirmishMapInfo &map = g_skirm.maps[g_skirm.mapIdx];

    char buf[128];
    setNativeText(g_skirm.mapNameText, map.name.c_str());

    std::snprintf(buf, sizeof(buf), "%d-PLAYER MAP", map.maxPlayers);
    setNativeText(g_skirm.mapPlayersText, buf);

    std::snprintf(buf, sizeof(buf), "1 HUMAN VS %d AI", g_skirm.aiCount);
    setNativeText(g_skirm.mapTeamsText, buf);

    std::snprintf(buf, sizeof(buf), "%d / %zu", g_skirm.mapIdx + 1, g_skirm.maps.size());
    setNativeText(g_skirm.mapIndexText, buf);

    std::snprintf(buf, sizeof(buf), "FACTION: %s",
                  g_skirm.humanFaction == 0 ? "FREEDOM GUARD" : "IMPERIUM");
    setNativeText(g_skirm.humanFactionText, buf);

    std::snprintf(buf, sizeof(buf), "COLOR: %s", kColorNames[g_skirm.humanColor & 7]);
    setNativeText(g_skirm.humanColorText, buf);

    std::snprintf(buf, sizeof(buf), "SLOT: %d", g_skirm.humanSlot + 1);
    setNativeText(g_skirm.humanSlotText, buf);

    std::snprintf(buf, sizeof(buf), "AI OPPONENTS: %d", g_skirm.aiCount);
    setNativeText(g_skirm.aiCountText, buf);

    const int aiIdx = g_skirm.selectedAi;
    std::snprintf(buf, sizeof(buf), "EDITING: AI %d (%d/%d)",
                  aiIdx + 1, aiIdx + 1, g_skirm.aiCount);
    setNativeText(g_skirm.aiSelectText, buf);

    std::snprintf(buf, sizeof(buf), "FACTION: %s",
                  g_skirm.ai[aiIdx].faction == 0 ? "FREEDOM GUARD" : "IMPERIUM");
    setNativeText(g_skirm.aiFactionText, buf);

    std::snprintf(buf, sizeof(buf), "DIFF: %s",
                  kDifficultyNames[g_skirm.ai[aiIdx].difficulty % 3]);
    setNativeText(g_skirm.aiDiffText, buf);

    std::snprintf(buf, sizeof(buf), "COLOR: %s",
                  kColorNames[g_skirm.ai[aiIdx].color & 7]);
    setNativeText(g_skirm.aiColorText, buf);

    const int creds = kSkirmishCreditChoices[g_skirm.creditsIdx];
    if (creds > 0) {
        std::snprintf(buf, sizeof(buf), "CREDITS: %d", creds);
    } else {
        std::snprintf(buf, sizeof(buf), "CREDITS: DEFAULT");
    }
    setNativeText(g_skirm.creditsText, buf);

    std::snprintf(buf, sizeof(buf), "UNITS: %s",
                  g_skirm.useThreeRigs ? "3 RIGS" : "DEFAULT");
    setNativeText(g_skirm.unitsText, buf);

    std::snprintf(buf, sizeof(buf), "FOG: %s", g_skirm.fogEnabled ? "ON" : "OFF");
    setNativeText(g_skirm.fogText, buf);

    // Populate the 8-row native roster table (row 0 = human, rows 1..aiCount = AI 1..N)
    int humanTeam = 0;
    int aiTeams[7] = {};
    computeSkirmishTeamSlots(humanTeam, aiTeams);

    char line[128];
    std::snprintf(line, sizeof(line), "  S%d   YOU - %s (%s)",
                  humanTeam + 1,
                  g_skirm.humanFaction == 0 ? "FREEDOM GUARD" : "IMPERIUM",
                  kColorNames[g_skirm.humanColor & 7]);
    setNativeTextWithFonts(g_skirm.rosterRowText[0], line, 0, 0, 0);

    for (int i = 0; i < 7; ++i) {
        if (i < g_skirm.aiCount) {
            const SkirmishAiSlot &a = g_skirm.ai[i];
            const bool sel = (i == g_skirm.selectedAi);
            std::snprintf(line, sizeof(line), "%s S%d   AI %d [%s] - %s (%s)",
                          sel ? ">" : " ",
                          aiTeams[i] + 1, i + 1,
                          kDifficultyShort[a.difficulty % 3],
                          a.faction == 0 ? "FREEDOM GUARD" : "IMPERIUM",
                          kColorNames[a.color & 7]);
            setNativeTextWithFonts(g_skirm.rosterRowText[i + 1], line,
                                   sel ? 11 : 10, 11, 12);
        } else {
            setNativeText(g_skirm.rosterRowText[i + 1], "");
        }
    }
}

static int __fastcall SkirmishDialogProc(DrShellDialogWindow *window, dr_uptr msg,
                                         dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    switch (msg & 0xffffffffUL) {
    case DR_RW_MSG_CREATE: {
        // Top header bars (aligned to "instant" background top strips)
        createNativeText(window, 24, 48, 422, 18, "INSTANT ACTION - MATCH ROSTER", 0x80, 13);
        createNativeText(window, 458, 48, 156, 18, "MATCH OPTIONS", 0xa0, 13);

        // Top-left 8-row etched roster table (x=24..446, y=68..172, 13px per row)
        for (int row = 0; row < 8; ++row) {
            createNativeButton(window, 24, 68 + row * 13, 422, 13,
                               ID_SKIRM_ROSTER_ROW_0 + row, "",
                               &g_skirm.rosterRowText[row], 0x83,
                               row == 0 ? 0 : 10, row == 0 ? 0 : 11, row == 0 ? 0 : 12);
        }

        // Bottom-left black panel (x=20..298, y=191..374): Player & AI setup
        createNativeText(window, 28, 198, 262, 16, "YOUR TEAM", 0x80, 13);
        createNativeButton(window, 28, 216, 262, 20, ID_SKIRM_HUM_FAC_BTN,
                           "FACTION", &g_skirm.humanFactionText, 0x83, 10, 11, 12);
        createNativeButton(window, 28, 238, 148, 20, ID_SKIRM_HUM_COL_BTN,
                           "COLOR", &g_skirm.humanColorText, 0x83, 10, 11, 12);
        createNativeButton(window, 180, 238, 110, 20, ID_SKIRM_HUM_SLOT_BTN,
                           "SLOT", &g_skirm.humanSlotText, 0x83, 10, 11, 12);

        createNativeText(window, 28, 270, 262, 16, "AI OPPONENT", 0x80, 13);
        createNativeButton(window, 28, 288, 262, 20, ID_SKIRM_AI_SELECT_BTN,
                           "EDITING", &g_skirm.aiSelectText, 0x83, 10, 11, 12);
        createNativeButton(window, 28, 310, 262, 20, ID_SKIRM_AI_FAC_BTN,
                           "FACTION", &g_skirm.aiFactionText, 0x83, 10, 11, 12);
        createNativeButton(window, 28, 332, 148, 20, ID_SKIRM_AI_DIFF_BTN,
                           "DIFF", &g_skirm.aiDiffText, 0x83, 10, 11, 12);
        createNativeButton(window, 180, 332, 110, 20, ID_SKIRM_AI_COL_BTN,
                           "COLOR", &g_skirm.aiColorText, 0x83, 10, 11, 12);

        // Bottom-middle map summary box (x=323..450, y=191..374)
        createNativeText(window, 322, 209, 130, 16, "SELECTED MAP", 0xa0, 13);
        createNativeButton(window, 324, 248, 126, 24, ID_SKIRM_MAP_NAME_BTN,
                           "MAP", &g_skirm.mapNameText, 0xa3, 2, 3, 4);
        g_skirm.mapPlayersText = createNativeText(window, 324, 282, 126, 18, "", 0xa0, 13);
        g_skirm.mapTeamsText = createNativeText(window, 324, 304, 126, 18, "", 0xa0, 13);

        // Right column option bars (x=458..614, aligned to etched horizontal bands)
        createNativeButton(window, 460, 91, 152, 18, ID_SKIRM_AI_COUNT_BTN,
                           "AI OPPONENTS", &g_skirm.aiCountText, 0xa3, 10, 11, 12);
        createNativeButton(window, 460, 239, 152, 18, ID_SKIRM_CREDITS_BTN,
                           "CREDITS", &g_skirm.creditsText, 0xa3, 10, 11, 12);
        createNativeButton(window, 460, 265, 152, 18, ID_SKIRM_UNITS_BTN,
                           "UNITS", &g_skirm.unitsText, 0xa3, 10, 11, 12);
        createNativeButton(window, 460, 289, 152, 18, ID_SKIRM_FOG_BTN,
                           "FOG", &g_skirm.fogText, 0xa3, 10, 11, 12);
        createNativeText(window, 460, 331, 152, 18, "SELECT MAP", 0xa0, 13);

        // Bottom-right etched <  > arrow selector bar (y=356..372, x=514..608)
        createNativeButton(window, 514, 355, 20, 18, ID_SKIRM_MAP_PREV_BTN,
                           "", nullptr, 0xa3, 10, 11, 12);
        g_skirm.mapIndexText = createNativeText(window, 534, 356, 54, 16, "", 0xa0, 13);
        createNativeButton(window, 588, 355, 20, 18, ID_SKIRM_MAP_NEXT_BTN,
                           "", nullptr, 0xa3, 10, 11, 12);

        // Bottom hexagonal buttons (exact match to "instant" left & center frames)
        createNativeButton(window, 30, 416, 104, 28, ID_SKIRM_BACK_BTN,
                           "BACK", nullptr, 0xa3, 10, 11, 12);
        createNativeButton(window, 270, 411, 106, 28, ID_SKIRM_LAUNCH_BTN,
                           "LAUNCH", nullptr, 0xa3, 2, 3, 4);

        refreshSkirmishUi();
        return 0;
    }
    case DR_RW_MSG_COMMAND: {
        const int nMaps = static_cast<int>(g_skirm.maps.size());
        switch (static_cast<int>(p1)) {
        case ID_SKIRM_MAP_PREV_BTN:
            if (nMaps > 0) {
                g_skirm.mapIdx = (g_skirm.mapIdx + nMaps - 1) % nMaps;
                refreshSkirmishUi();
            }
            return 0;
        case ID_SKIRM_MAP_NAME_BTN:
        case ID_SKIRM_MAP_NEXT_BTN:
            if (nMaps > 0) {
                g_skirm.mapIdx = (g_skirm.mapIdx + 1) % nMaps;
                refreshSkirmishUi();
            }
            return 0;
        case ID_SKIRM_HUM_FAC_BTN:
            g_skirm.humanFaction = 1 - g_skirm.humanFaction;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_HUM_COL_BTN:
            g_skirm.humanColor = (g_skirm.humanColor + 1) % 8;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_HUM_SLOT_BTN: {
            const int maxP = g_skirm.maps[g_skirm.mapIdx].maxPlayers;
            g_skirm.humanSlot = (g_skirm.humanSlot + 1) % maxP;
            refreshSkirmishUi();
            return 0;
        }
        case ID_SKIRM_AI_COUNT_BTN: {
            const int maxAi = std::max(1, g_skirm.maps[g_skirm.mapIdx].maxPlayers - 1);
            g_skirm.aiCount = (g_skirm.aiCount % maxAi) + 1;
            refreshSkirmishUi();
            return 0;
        }
        case ID_SKIRM_AI_SELECT_BTN:
            if (g_skirm.aiCount > 1) {
                g_skirm.selectedAi = (g_skirm.selectedAi + 1) % g_skirm.aiCount;
                refreshSkirmishUi();
            }
            return 0;
        case ID_SKIRM_AI_FAC_BTN:
            g_skirm.ai[g_skirm.selectedAi].faction = 1 - g_skirm.ai[g_skirm.selectedAi].faction;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_AI_DIFF_BTN:
            g_skirm.ai[g_skirm.selectedAi].difficulty =
                (g_skirm.ai[g_skirm.selectedAi].difficulty + 1) % 3;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_AI_COL_BTN:
            g_skirm.ai[g_skirm.selectedAi].color =
                (g_skirm.ai[g_skirm.selectedAi].color + 1) % 8;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_CREDITS_BTN:
            g_skirm.creditsIdx = (g_skirm.creditsIdx + 1) % 5;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_UNITS_BTN:
            g_skirm.useThreeRigs = !g_skirm.useThreeRigs;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_FOG_BTN:
            g_skirm.fogEnabled = !g_skirm.fogEnabled;
            refreshSkirmishUi();
            return 0;
        case ID_SKIRM_LAUNCH_BTN:
            window->modalResult = SKIRM_RES_LAUNCH;
            return 0;
        case ID_SKIRM_BACK_BTN:
            window->modalResult = SKIRM_RES_BACK;
            return 0;
        default: {
            int cmd = static_cast<int>(p1);
            if (cmd >= ID_SKIRM_ROSTER_ROW_0 + 1 && cmd <= ID_SKIRM_ROSTER_ROW_0 + 7) {
                int aiIdx = cmd - (ID_SKIRM_ROSTER_ROW_0 + 1);
                if (aiIdx < g_skirm.aiCount) {
                    g_skirm.selectedAi = aiIdx;
                    refreshSkirmishUi();
                }
                return 0;
            }
            break;
        }
        }
        break;
    }
    case DR_RW_MSG_KEYPRESS: {
        unsigned int ascii = static_cast<unsigned int>(p1) & 0xffu;
        if (ascii == 27) {  // ESC
            window->modalResult = SKIRM_RES_BACK;
            return 0;
        }
        if (ascii == '\r' || ascii == '\n') {
            window->modalResult = SKIRM_RES_LAUNCH;
            return 0;
        }
        return 0;
    }
    default:
        break;
    }
    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}

// Reserve part of the unused first stats tail in Instant Action headers.
// The shell needs the starting roster before it loads the scenario and AI.
struct SkirmishStart {
    uint32_t signature;
    uint8_t faction, color, slot, count, credits, rigs, fog;
    struct { uint8_t faction, color, difficulty; } ai[7];
};
static_assert(sizeof(SkirmishStart) == 32);
static constexpr uint32_t kSkirmishStart = 0x31414b53;
extern "C" SaveHeaderSettings headerSettings;

static void applySkirmishGameSettings() {
    clampSkirmishConfigToMap();
    const SkirmishMapInfo &map = g_skirm.maps[g_skirm.mapIdx];

    // Local single-player skirmish: NOT a network lockstep session
    g_netActive = 0;
    g_tacticsUsePrimarySession = 1;
    g_shellMode = 0xee;

    for (int i = 0; i < 8; ++i) {
        g_teamData[i].value04 = 0;
        g_teamData[i].type = 0;
        g_teamData[i].unknown08[0] = 0;
        for (int j = 0; j < 8; ++j) {
            g_teamData[i].relationships[j] = (i == j) ? 4 : 2;
        }
    }

    g_mpFogOfWarDisabled = g_skirm.fogEnabled ? 0 : 1;
    g_mpShroudDisabled = g_skirm.fogEnabled ? 0 : 1;
    g_mpCratesDisabled = 0;
    g_mpOptionDisabled = 0;
    g_mpUseThreeRigs = g_skirm.useThreeRigs ? 1 : 0;
    teamsConfigured = 1;
    g_teamLockRelationships = 1;
    g_mpUnitLimit = 100;

    int humanTeam = 0;
    int aiTeams[7] = {};
    computeSkirmishTeamSlots(humanTeam, aiTeams);

    bool activeTeam[8] = {};
    activeTeam[humanTeam] = true;
    for (int i = 0; i < g_skirm.aiCount; ++i) {
        activeTeam[aiTeams[i]] = true;
    }

    const int credits = kSkirmishCreditChoices[g_skirm.creditsIdx];
    slot_34f179 = (credits > 0) ? 1 : 0;

    // Configure human player team
    g_viewTeam = humanTeam;
    g_teamData[humanTeam].value04 = 1;
    g_teamData[humanTeam].type = 1;
    g_teamData[humanTeam].side = g_skirm.humanFaction;
    const char *humName = (g_tacticsPlayerName[0] != '\0') ? g_tacticsPlayerName : "Commander";
    std::snprintf(reinterpret_cast<char *>(g_teamData[humanTeam].unknown08), 16, "%s", humName);
    provisional_Team_c_routine_at_0x2000(humanTeam, g_skirm.humanColor & 7);
    if (credits > 0) {
        std::memcpy(g_teamData[humanTeam].unknown90, &credits, sizeof(int));
        Team_SetFunds(humanTeam, credits);
    } else {
        int zero = 0;
        std::memcpy(g_teamData[humanTeam].unknown90, &zero, sizeof(int));
    }

    // Configure AI opponent teams
    for (int i = 0; i < g_skirm.aiCount; ++i) {
        const int t = aiTeams[i];
        const SkirmishAiSlot &a = g_skirm.ai[i];
        Ai_SetTeamFsmVariation(t, a.difficulty % 3);
        g_teamData[t].value04 = 2;
        g_teamData[t].type = 2;
        g_teamData[t].side = a.faction;
        std::snprintf(reinterpret_cast<char *>(g_teamData[t].unknown08), 16,
                      "AI %d (%s)", i + 1, kDifficultyShort[a.difficulty % 3]);
        provisional_Team_c_routine_at_0x2000(t, a.color & 7);
        if (credits > 0) {
            std::memcpy(g_teamData[t].unknown90, &credits, sizeof(int));
            Team_SetFunds(t, credits);
        } else {
            int zero = 0;
            std::memcpy(g_teamData[t].unknown90, &zero, sizeof(int));
        }
    }

    // Set mutually hostile relationships between all active teams (FFA skirmish)
    for (int i = 0; i < 8; ++i) {
        if (!activeTeam[i]) continue;
        for (int j = 0; j < 8; ++j) {
            if (i == j) {
                g_teamData[i].relationships[j] = 4;  // Ally/self
            } else if (activeTeam[j]) {
                g_teamData[i].relationships[j] = 1;  // Enemy
            } else {
                g_teamData[i].relationships[j] = 2;  // Neutral (inactive slot)
            }
        }
    }

    setupScenarioForMap(map.name.c_str());
    Tactics_ConfigureSinglePlayerLaunch();

    SkirmishStart start{};
    start.signature = kSkirmishStart;
    start.faction = g_skirm.humanFaction;
    start.color = g_skirm.humanColor;
    start.slot = g_skirm.humanSlot;
    start.count = g_skirm.aiCount;
    start.credits = g_skirm.creditsIdx;
    start.rigs = g_skirm.useThreeRigs;
    start.fog = g_skirm.fogEnabled;
    for (int i = 0; i < start.count; ++i) {
        start.ai[i].faction = g_skirm.ai[i].faction;
        start.ai[i].color = g_skirm.ai[i].color;
        start.ai[i].difficulty = g_skirm.ai[i].difficulty;
    }
    std::memcpy(headerSettings.stats[0].pad28, &start, sizeof(start));

    std::fprintf(stderr,
                 "[skirmish] Configured Instant Action: map=%s humanTeam=%d(side=%d) aiCount=%d credits=%d rigs=%d fog=%d\n",
                 map.name.c_str(), humanTeam, g_skirm.humanFaction,
                 g_skirm.aiCount, credits, g_skirm.useThreeRigs ? 1 : 0,
                 g_skirm.fogEnabled ? 1 : 0);
}

extern "C" void dr_restore_skirmish(const SaveHeader *header) {
    if (header->directory != 2 || header->settings.gameType != 0xee) return;
    SkirmishStart start;
    std::memcpy(&start, header->settings.stats[0].pad28, sizeof(start));
    if (start.signature != kSkirmishStart || start.faction > 1 || start.color >= 8 ||
        !start.count || start.count > 7 || start.credits >= std::size(kSkirmishCreditChoices))
        return;
    for (int i = 0; i < start.count; ++i) {
        if (start.ai[i].faction > 1 || start.ai[i].color >= 8 || start.ai[i].difficulty > 2)
            return;
    }
    discoverSkirmishMaps();
    for (size_t i = 0; i < g_skirm.maps.size(); ++i) {
        if (g_skirm.maps[i].name != header->name) continue;
        g_skirm.mapIdx = static_cast<int>(i);
        g_skirm.humanFaction = start.faction;
        g_skirm.humanColor = start.color;
        g_skirm.humanSlot = start.slot;
        g_skirm.aiCount = start.count;
        g_skirm.creditsIdx = start.credits;
        g_skirm.useThreeRigs = start.rigs;
        g_skirm.fogEnabled = start.fog;
        for (int j = 0; j < start.count; ++j)
            g_skirm.ai[j] = {start.ai[j].faction, start.ai[j].color, start.ai[j].difficulty};
        applySkirmishGameSettings();
        return;
    }
}

static int runInteractiveSkirmishMenu() {
    discoverSkirmishMaps();

    // Initialize Dark Reign's native Shell/RedWin resources (shell.res, fonts, palette, click sounds)
    provisional_shell_c_routine_at_0x186480();

    void *dlg = RedWin_CreateControl(
        DR_RW_TAG_DIAL, nullptr, 0, 0, 0, 640, 480,
        reinterpret_cast<dr_iptr>("instant"),
        reinterpret_cast<dr_iptr>(&SkirmishDialogProc), 0, 0);
    if (!dlg) {
        g_tacticsUsePrimarySession = 0;
        g_shellNextScreen = 3;
        g_runMode = 0;
        Shell_ShutdownResources();
        return 0;
    }

    Redwin_RestorePalette();
    int res = Redwin_RunModalLoop(dlg);
    Redwin_SendMessage(dlg, DR_RW_MSG_DESTROY, 0, 0, 0, 0);

    if (res == SKIRM_RES_LAUNCH) {
        applySkirmishGameSettings();
        g_runMode = 2;
        Shell_ShutdownResources();
        return 1;
    }

    g_tacticsUsePrimarySession = 0;
    if (res == SKIRM_RES_QUIT) {
        g_runMode = 6;
        Shell_ShutdownResources();
        return 0;
    }

    g_shellNextScreen = 3;
    g_runMode = 0;
    Shell_ShutdownResources();
    return 0;
}

extern "C" {

int MultiMenu_Run(void) {
    if (g_cli.enabled) {
        return runCliMultiplayer();
    }
    if (g_tacticsUsePrimarySession != 0 || g_shellMode == 0xee) {
        return runInteractiveSkirmishMenu();
    }
    return runInteractiveMultiplayerMenu();
}

}  // extern "C"
