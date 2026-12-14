#include "save_orders.h"
#include "production_queue.h"
#include <algorithm>
#include "player_path.h"
#include "orders_payload_views.h"
#include "unit_id_handle.h"
#include <cstring>
#include <cstdio>

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

extern "C" {
extern unsigned g_gameTick;
FileRecord *__fastcall File_AllocateRecord(unsigned kind, unsigned size, unsigned team);
void __fastcall File_AppendRecord(FileRecordList *, FileRecord *);
void Tactics_RunSinglePlayerTick();
int NetSession_IsActive();
int __fastcall Units_UnitTypeCount();
struct Building;
Building *__fastcall Resource_FindById(int id);
int __fastcall BuildQueue_Enqueue(int type, int buildingId);
void __fastcall BuildQueue_RemoveType(int type);
void __fastcall BuildQueue_RemoveUnit(int type, Building *building);
void __fastcall Ap_UpdateBuildingQueue(Building *building, int type);
void __fastcall Ap_ResumeBuildingQueue(Building *building, int type);
void __fastcall File_RecycleRecord(FileRecord *record);
}

namespace NativeSave {
namespace {
// Commands are queued before the tick that consumes them. Selection lists
// contain pointers in memory, so persist only the stable unit IDs.
struct Command {
    uint32_t tick;
    uint16_t size;
    uint8_t kind;
    uint8_t team;
};
static_assert(sizeof(Command) == 8);
std::vector<unsigned char> history;
// Keep the existing save format until the first enhanced order.
uint32_t historyVersion = 3;

constexpr uint8_t kProductionEdit = 72;
// This local marker applies only to commands dispatched on its tick.
// Unmarked ticks (including all pre-option saves) use the retail scheduler.
constexpr uint8_t kEnhancedOrders = 73;
struct QueueChange {
    int32_t buildingId;
    uint16_t type;
    ProductionEdit action;
    uint8_t reserved;
};
static_assert(sizeof(QueueChange) == 8);
std::vector<QueueChange> pending;

bool valid(Command cmd, const unsigned char *data) {
    if (cmd.kind == kEnhancedOrders) return !cmd.size && !cmd.team;
    if (cmd.kind == kProductionEdit) {
        if (cmd.size != sizeof(QueueChange) || cmd.team) return false;
        QueueChange edit;
        memcpy(&edit, data, sizeof(edit));
        return edit.type < 200 && edit.action <= ProductionEdit::Repeat &&
               edit.buildingId >= -1 && !edit.reserved;
    }
    if (cmd.team >= 9 || cmd.kind > 71 || (cmd.kind >= 66 && cmd.kind <= 68))
        return false; // Never dispatch network save, leave or progress hooks.
    if (cmd.kind == 1) return cmd.size % 4 == 0;
    if (cmd.size > 12) return false;
    switch (cmd.kind) {
    case 0: return cmd.size == 0;
    case 3: case 4: case 5: return cmd.size == 6;
    case 11: case 12: return cmd.size == (cmd.kind == 11 ? 8 : 1) && data[0] < 30;
    case 14: return cmd.size == 12;
    case 15: return cmd.size == 8;
    case 21: case 24: return cmd.size && data[0] < 9;
    case 61: {
        int speed;
        if (cmd.size != sizeof(speed)) return false;
        memcpy(&speed, data, sizeof(speed));
        return speed > 0 && speed <= 60;
    }
    default: return true;
    }
}

bool applyProductionEdit(QueueChange edit) {
    // Position edits reuse the two integer fields as source and destination.
    if (edit.action == ProductionEdit::Move || edit.action == ProductionEdit::RemoveAt) {
        int from = edit.type, to = edit.buildingId;
        if (from >= g_provisional_lineCount) return false;
        auto line = g_buildQueueEntries;
        if (edit.action == ProductionEdit::RemoveAt) {
            --g_provisional_lineBuckets[line[from].unitTypeIndex];
            std::move(line + from + 1, line + g_provisional_lineCount, line + from);
            --g_provisional_lineCount;
        } else {
            if (to < 0 || to >= g_provisional_lineCount || from == to) return false;
            if (from < to) std::rotate(line + from, line + from + 1, line + to + 1);
            else std::rotate(line + to, line + from, line + from + 1);
        }
        return true;
    }
    if (edit.type >= Units_UnitTypeCount()) return false;
    auto *building = Resource_FindById(edit.buildingId);
    if (edit.buildingId != -1 && !building) return false;
    switch (edit.action) {
    case ProductionEdit::Repeat:
        repeatProduction[edit.type] = !repeatProduction[edit.type];
        break;
    case ProductionEdit::Move:
    case ProductionEdit::RemoveAt: return false;
    case ProductionEdit::Add: return BuildQueue_Enqueue(edit.type, edit.buildingId) != 0;
    case ProductionEdit::RemoveOne: BuildQueue_RemoveUnit(edit.type, building); break;
    case ProductionEdit::RemoveType: BuildQueue_RemoveType(edit.type); break;
    case ProductionEdit::TogglePause: Ap_UpdateBuildingQueue(building, edit.type); break;
    case ProductionEdit::Resume: Ap_ResumeBuildingQueue(building, edit.type); break;
    }
    return true;
}

void enqueue(Command cmd, const unsigned char *data) {
    if (cmd.kind == kProductionEdit) {
        QueueChange edit;
        memcpy(&edit, data, sizeof(edit));
        // Resuming a queue can also emit a construct order. It is already
        // in the saved order chain, so retain only the local queue changes.
        const auto saved = g_fileRecordChain1;
        g_fileRecordChain1 = {};
        applyProductionEdit(edit);
        while (auto *r = g_fileRecordChain1.head) {
            g_fileRecordChain1.head = r->next;
            File_RecycleRecord(r);
        }
        g_fileRecordChain1 = saved;
        return;
    }
    FileRecord *record = File_AllocateRecord(cmd.kind, cmd.kind == 1 ? 12 : cmd.size, cmd.team);
    memset(record->payload, 0, sizeof(record->payload));
    if (cmd.kind == 1) {
        auto *list = reinterpret_cast<UnitList *>(record->payload);
        UnitList_Init(list);
        for (unsigned i = 0; i < cmd.size; i += 4) {
            unsigned id;
            memcpy(&id, data + i, 4);
            UnitList_Append(list, 0, id);
        }
    } else {
        memcpy(record->payload, data, cmd.size);
    }
    File_AppendRecord(&g_fileRecordChain1, record);
}
} // namespace

void editProduction(ProductionEdit edit, int unitType, int buildingId) {
    if (unitType < 0 || unitType >= 200) return;
    QueueChange change{buildingId, static_cast<uint16_t>(unitType), edit, 0};
    if (applyProductionEdit(change) && !NetSession_IsActive())
        pending.push_back(change);
}

uint32_t orderVersion() { return historyVersion; }

void resetOrders() {
    historyVersion = 3;
    history.clear();
    pending.clear();
}

void captureOrders() {
    for (const auto &edit : pending) {
        Command cmd{g_gameTick, sizeof(edit), kProductionEdit, 0};
        const auto pos = history.size();
        history.resize(pos + sizeof(cmd) + sizeof(edit));
        memcpy(history.data() + pos, &cmd, sizeof(cmd));
        memcpy(history.data() + pos + sizeof(cmd), &edit, sizeof(edit));
    }
    pending.clear();
    bool marked = false;
    for (auto *r = g_fileRecordChain1.head; r; r = r->next) {
        Command cmd{g_gameTick, r->payloadSize, r->kind, r->flags};
        const auto &list = ORDERS_PAYLOAD(UnitList, r);
        if (cmd.kind == 1) {
            if (list.count > UINT16_MAX / 4) continue;
            cmd.size = static_cast<uint16_t>(list.count * 4);
        }
        if (cmd.kind >= kProductionEdit || !valid(cmd, r->payload)) continue;
        if (!marked && PlayerPath::enhanced() &&
            (cmd.kind == 3 || cmd.kind == 5 || cmd.kind == 6 || cmd.kind == 7 ||
             cmd.kind == 33 || cmd.kind == 50)) {
            Command marker{g_gameTick, 0, kEnhancedOrders, 0};
            const auto start = history.size();
            history.resize(start + sizeof(marker));
            memcpy(history.data() + start, &marker, sizeof(marker));
            historyVersion = 4;
            marked = true;
        }
        const auto pos = history.size();
        history.resize(pos + sizeof(cmd) + cmd.size);
        memcpy(history.data() + pos, &cmd, sizeof(cmd));
        auto *dest = history.data() + pos + sizeof(cmd);
        if (cmd.kind == 1) {
            for (auto *node = list.head; node; node = node->next) {
                memcpy(dest, &node->id.id, 4);
                dest += 4;
            }
        } else {
            memcpy(dest, r->payload, cmd.size);
            // Remove unused bytes from recycled command records.
            if (cmd.kind == 3 || cmd.kind == 4) dest[1] = 0;
            if (cmd.kind >= 5 && cmd.kind <= 7 && cmd.size > 5) memset(dest + 5, 0, cmd.size - 5);
            if (cmd.kind >= 14 && cmd.kind <= 17 && cmd.size >= 4) memset(dest + 1, 0, 3);
        }
    }
}

void appendOrders(std::vector<unsigned char> &out) {
    out.insert(out.end(), history.begin(), history.end());
}

bool validateOrders(std::span<const unsigned char> data, uint32_t tick, uint32_t version) {
    // Validate the complete sequence before changing any game state.
    uint32_t previous = 0;
    for (size_t pos = 0; pos < data.size();) {
        Command cmd;
        if (data.size() - pos < sizeof(cmd)) return false;
        memcpy(&cmd, data.data() + pos, sizeof(cmd));
        pos += sizeof(cmd);
        if ((version < 4 && cmd.kind == kEnhancedOrders) || (version < 3 && cmd.kind == kProductionEdit) ||
            cmd.size > data.size() - pos || cmd.tick >= tick || cmd.tick < previous ||
            !valid(cmd, data.data() + pos)) return false;
        pos += cmd.size;
        previous = cmd.tick;
    }
    return true;
}

void restoreOrders(std::span<const unsigned char> data, uint32_t tick, uint32_t version, bool simulate) {
    historyVersion = version < 3 ? 3 : version;
    pending.clear();
    history.assign(data.begin(), data.end());
    if (!simulate) return;

    // Regenerate AI, paths, production queues and dynamic entities before
    // applying the snapshot. Keep input polling and rendering out of replay.
    size_t pos = 0;
    const bool preference = PlayerPath::enhanced();
    while (g_gameTick < tick) {
        PlayerPath::setEnhanced(false);
        while (pos < history.size()) {
            Command cmd;
            memcpy(&cmd, history.data() + pos, sizeof(cmd));
            if (cmd.tick != g_gameTick) break;
            pos += sizeof(cmd);
            if (cmd.kind == kEnhancedOrders)
                PlayerPath::setEnhanced(true);
            else
                enqueue(cmd, history.data() + pos);
            pos += cmd.size;
        }
        Tactics_RunSinglePlayerTick();
    }
    PlayerPath::setEnhanced(preference);
    fprintf(stderr, "[save] replayed %u ticks (%zu order bytes)\n", tick, pos);
}
} // namespace NativeSave
