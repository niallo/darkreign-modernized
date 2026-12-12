#pragma once
// Shared observed Unitlist.c layout; same fields as the owner in unitlist.cpp.
struct UnitListNode;
struct UnitList {
    unsigned count;
    UnitListNode *head;
    UnitListNode *tail;
};
