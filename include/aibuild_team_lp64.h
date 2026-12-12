#pragma once

// Canonical LP64 offsets for AiTeam (0x1028 bytes on i386, 4568 bytes on LP64).
// All aibuild_* and ai_team_* LP64 overrides static_assert against these offsets
// so that the five embedded 40-byte LinkLists (+0x288..+0x34f), the build
// request queue (+0x350..+0x85f), the 200-entry searchState/timer array
// (+0x860..+0x11bf), powerToggleTimer (+0x11c0), and squad_grid (+0x11c8)
// never collide.

enum {
    AITEAM_LP64_OPTIONS               = 136,   // i386 +0x048
    AITEAM_LP64_PRESPENT              = 236,   // i386 +0x0f4
    AITEAM_LP64_ACCOUNTS              = 240,   // i386 +0x0f0
    AITEAM_LP64_CREDIT                = 248,   // i386 +0x0f8
    AITEAM_LP64_BUDGETED              = 636,   // i386 +0x27c
    AITEAM_LP64_BASE_X                = 640,   // i386 +0x280
    AITEAM_LP64_BASE_Y                = 644,   // i386 +0x284
    AITEAM_LP64_UNASSIGNED_CCS        = 648,   // i386 +0x288 (LinkList, 40B)
    AITEAM_LP64_UNASSIGNED_TRANSPORTS = 688,   // i386 +0x29c (LinkList, 40B)
    AITEAM_LP64_ASSIGNED_TRANSPORTS   = 728,   // i386 +0x2b0 (LinkList, 40B)
    AITEAM_LP64_RESOURCE_BUILDINGS_0  = 768,   // i386 +0x2c4 (LinkList, 40B)
    AITEAM_LP64_RESOURCE_BUILDINGS_1  = 808,   // i386 +0x2d8 (LinkList, 40B)
    AITEAM_LP64_PROVISIONAL_AMOUNT    = 848,   // i386 +0x2ec
    AITEAM_LP64_NEXT_ACCOUNT_INDEX    = 852,   // i386 +0x2f0
    AITEAM_LP64_REQUEST_COUNT         = 856,   // i386 +0x2f4
    AITEAM_LP64_NEXT_REQUEST_INDEX    = 860,   // i386 +0x2f8
    AITEAM_LP64_REQUESTS              = 864,   // i386 +0x2fc (40 * 32B = 1280B -> 864..2143)
    // Offsets 3968..4043 hold AiSquadPlan fields (squadPlanFlags, priorityList,
    // matchTable, targetList, selectedMatches, matchCursor, allocatedWeight,
    // squadPlanComplete) in port/overrides/ai_team_init_strategic_grid.cpp and
    // port/overrides/ai_squad_plan_*.cpp. Place searchState[200] after them so
    // timers[0..199] never clobbers squadPlan pointers.
    AITEAM_LP64_SQUAD_PLAN_FLAGS      = 3968,
    AITEAM_LP64_PRIORITY_LIST         = 4000,
    AITEAM_LP64_MATCH_TABLE           = 4008,
    AITEAM_LP64_TARGET_LIST           = 4016,
    AITEAM_LP64_SELECTED_MATCHES      = 4024,
    AITEAM_LP64_SEARCH_STATE          = 4048,  // i386 +0x6bc (200 * 12B = 2400B -> 4048..6447)
    AITEAM_LP64_TIMERS_COOLDOWN       = 4052,  // i386 +0x6c0 (&searchState[0].cooldown)
    AITEAM_LP64_POWER_TOGGLE_TIMER    = 6448,  // i386 +0x101c
    AITEAM_LP64_SQUAD_GRID            = 6456,  // i386 +0x1020
    AITEAM_LP64_TRAILING_FLAGS        = 6464,  // i386 +0x1024
    AITEAM_LP64_SIZE                  = 6472   // i386  0x1028
};
