#pragma once

#include "debug_allocation_layout.h"

extern "C" void __fastcall Debug_InsertAllocation(AllocationTreeNode **link, const char *name, AllocationTotals *totals);
