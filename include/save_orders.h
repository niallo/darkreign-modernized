#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace NativeSave {
// Local build-panel edits bypass the simulation order chain. They are
// stored only in single-player saves, never sent as network orders.
enum class ProductionEdit : uint8_t { Add, RemoveOne, RemoveType, TogglePause, Resume, Move, RemoveAt, Repeat };
void editProduction(ProductionEdit edit, int unitType, int buildingId);
void resetOrders();
void captureOrders();
uint32_t orderVersion();
void appendOrders(std::vector<unsigned char> &out);
bool validateOrders(std::span<const unsigned char> data, uint32_t tick, uint32_t version);
void restoreOrders(std::span<const unsigned char> data, uint32_t tick, uint32_t version, bool simulate);
}
