#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace NativeSave {
void resetOrders();
void captureOrders();
void appendOrders(std::vector<unsigned char> &out);
bool validateOrders(std::span<const unsigned char> data, uint32_t tick);
void restoreOrders(std::span<const unsigned char> data, uint32_t tick, bool simulate);
}
