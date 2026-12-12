#pragma once

struct ReportOption {
    const char *key;
    unsigned mask;
};

extern "C" ReportOption g_reportOptionTable[13];
